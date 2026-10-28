"""World bots: server-run players who roam the open world, so it feels populated.

Data: data/catalog/world_zones.json (scripts/build_world_zones.py, from the client's zones table,
creature spawns, quest givers and vendors [C data]): per open-world zone its level range, its
hunting spots (wildlife clusters with their median level) and its hubs (towns and camps: quest
givers, vendors). Every point is on the map's navmesh.

How a world bot is built [I]: it is a party bot (bots.Bot: looks, level gear from
bot_brain.best_gear, hero stats, the class spellbook with every talent line, MoveInfo runs on the
navmesh, casts, potions, sitting, death and revive) whose "master" is a Crowd: a stand-in session
whose send() goes to every hero who sees the bot. Clients see it as another player (0x0094 with a
0x20a guid, as visibility.py shows heroes) within VIEW_RANGE, and lose it (0x009C) past HIDE_RANGE,
on a map change or at logout. Its guid is a bot guid (bots.is_bot_guid), so invites, trades and
the bot menus leave it alone: a world bot never joins anyone's group.

Policy [I]:
  * Population: per zone `world_bots_density` x its hunting spots (spots of level NEWBIE or less
    count NEWBIE_WEIGHT times: starter areas are busy), at least `world_bots_per_zone`; classes
    in turn, random race and gender. `world_bots_enabled`; `.worldbots on|off|count N|density X`
    at runtime. A bot's level is a hunting spot's level (weighted the same way, and by its
    creatures) -2..+1, inside the zone's range; it hunts spots near that level, so it stays in
    the part of the zone that fits it.
  * Cost: a bot thinks every TICK only while a hero sees it. Otherwise it coasts every
    SLOW_TICK: no packets, no path search; it jumps to its goal once the trip time has passed.
  * Life: pick a goal (a hunting spot near its level, a quest hub, now and then a vendor town),
    run there on the navmesh (mounted above MOUNT_LEVEL for trips over MOUNT_TRIP), hunt there
    for a while, sit to rest under half HP/mana, drink potions in a fight, die and get up
    again. After LIFETIME it logs out (while nobody sees it) and a new one logs in.
  * Fighting the zone's creatures: creatures are per hero here (gameplay.py), so the bot fights
    the copies of one creature in every watching hero's world at once: they get ai 'world'
    (CreatureAI leaves such a creature alone), run to the bot, swing at it, take the bot's spell
    damage as HP updates, and die (0x0507, gone after LOOT_SECONDS; back after their respawn
    time). No hero gets XP, loot or quest credit from it; the bot loots its own kill.
  * Fair play: a bot only takes an idle, full-HP creature of its level band that no watching hero
    targets, that stands more than GRIEF_RANGE from every hero, and that no watching hero needs
    for a quest (a kill objective, or a quest item it may drop). A hero who hits that creature
    takes it over (it turns 'chase' for them and the bot drops it). Creatures a bot gives up, or
    that kill it, evade home with full HP.
  * A hero's world holds only its nearest creatures (gameplay_max_creatures), mostly inside
    GRIEF_RANGE, so a hunting bot with nothing free now and then brings in the creature of a free
    spawn point near itself (WorldBot.bring, same rules) to fight where the heroes can see it.
"""
import json
import logging
import math
import random
import time
from pathlib import Path

from . import bot_brain as brain
from . import bots as bt
from . import navmesh, server_tables
from .gameplay import DUMMY, load_spell_book
from .mounts import RIDE_DOWN, RIDE_ON, build_ride_down, build_ride_on
from .mounts import load as load_mounts
from .protocol import character as ch, world
from .protocol import item as it
from .protocol.combat import UNIT_DEAD, UPDATE_POSITION, build_creature_move, build_unit_dead
from .protocol.services import build_stand_state

log = logging.getLogger(__name__)

ZONES = Path(__file__).resolve().parents[1] / 'data' / 'catalog' / 'world_zones.json'
LOAD_MAP, MAP_LOADED = 0x004d, 0x004e
SERIAL_BASE = 0x400000          # world bot guids: bots.bot_guid(SERIAL_BASE + n), past party bots
TICK, SLOW_TICK = 0.5, 5.0
VIEW_RANGE, HIDE_RANGE = 100.0, 120.0       # as visibility.py
GRIEF_RANGE = 30.0              # [I] never take a creature this close to a hero
PREY_RANGE = 35.0               # [I] look for creatures this close to the bot
LEVEL_BAND = (-4, 2)            # [I] creature level - bot level a bot hunts
HUNT_BAND = (-3, 2)             # [I] hunting spot level - bot level it travels to
HUNT_TIME = (60.0, 240.0)       # [I] seconds at a hunting spot before moving on
TOWN_TIME = (15.0, 45.0)        # [I] seconds at a hub (talking to NPCs, selling)
TOWN_CHANCE, HUB_CHANCE = 0.15, 0.15     # [I] next goal: a vendor town, a quest hub, else a hunt
WANDER = 15.0                   # [I] idle steps around a hunting spot
SPREAD = 8.0                    # [I] arrival points around a spot
MOUNT_LEVEL, MOUNT_TRIP = 20, 150.0     # [I] ride for trips this long from this level
LOOT_SECONDS = 6.0              # [I] a bot's kill lies there this long (being looted)
REVIVE_AFTER = (20.0, 40.0)     # [I] a dead bot "runs back" and gets up after this long
LIFETIME = (1800.0, 5400.0)     # [I] seconds before a bot logs out for a new one
CREATURE_RUN = 5.0              # combat.CHASE_SPEED
MELEE_REACH = 2.5
POTION_HP, POTION_COOLDOWN = 0.3, 60.0
HEAL_BELOW = 0.5
BRING_CHANCE = 0.1              # [I] per half-second check with nothing to fight: bring() one
SPAWN_CELL = 50.0
RACES = (0, 1, 2, 3, 7)
NEWBIE, NEWBIE_WEIGHT = 12, 3
# [I] player-like names: race/gender syllables, at most 12 letters, never a real hero's name
SYLLABLES = {
    0: (('Al', 'Bran', 'Ced', 'Ed', 'Gar', 'Ro', 'Tho', 'Wil', 'Ka', 'Le'),
        ('ric', 'don', 'win', 'mund', 'ath', 'land', 'mas', 'bert', 'den', 'ius')),
    1: (('Ae', 'Cae', 'Ela', 'Fae', 'Ith', 'Lor', 'Sae', 'Tha', 'Syl', 'Nae'),
        ('lar', 'lum', 'ndor', 'rion', 'ien', 'lis', 'thil', 'vain', 'riel', 'wyn')),
    2: (('Dur', 'Gru', 'Kor', 'Mog', 'Rok', 'Thra', 'Ur', 'Zug', 'Gor', 'Naz'),
        ('gash', 'kk', 'gath', 'har', 'zog', 'dar', 'mak', 'rok', 'nar', 'thul')),
    3: (('Cor', 'Dra', 'Mal', 'Mor', 'Sev', 'Vor', 'Wen', 'Yor', 'Nyx', 'Sab'),
        ('vin', 'vek', 'ric', 'ten', 'rin', 'ath', 'del', 'ick', 'is', 'le')),
    7: (('Bao', 'Jin', 'Kai', 'Long', 'Ming', 'Shen', 'Tao', 'Wen', 'Hua', 'Lan'),
        ('feng', 'yu', 'lin', 'hao', 'jun', 'wei', 'xin', 'mei', 'yue', 'zhi')),
}
SUFFIXES = ('', '', '', 'a', 'o', 'x', 'z', 'us', 'el', 'ar')


def load_zones(server=None):
    data = getattr(server, 'world_zones', None) if server is not None else None
    if data is None:
        data = json.loads(ZONES.read_text()).get('zones', []) if ZONES.exists() else []
        if server is not None:
            server.world_zones = data
    return data


def make_name(rng, race, gender, taken):
    first, last = SYLLABLES.get(race, SYLLABLES[0])
    for _ in range(50):
        name = rng.choice(first) + rng.choice(last) + (rng.choice(SUFFIXES) if gender else rng.choice(SUFFIXES[:6]))
        if len(name) <= 12 and name.lower() not in taken:
            return name
    return f'{rng.choice(first)}{rng.randint(10, 99)}'


def weight(spot):
    return NEWBIE_WEIGHT if spot['level'] <= NEWBIE else 1


def zone_size(zone, per_zone, density):
    return max(per_zone, round(density * sum(weight(h) for h in zone['hunts'])))


def pick_level(zone, rng):
    """A hunting spot's level (weighted by its creatures and weight()) -2..+1, in the zone's range."""
    spot = rng.choices(zone['hunts'], weights=[h['count'] * weight(h) for h in zone['hunts']])[0]
    lo, hi = zone['levels']
    return max(1, min(brain.LEVEL_CAP, max(lo, min(hi, spot['level'] + rng.randint(-2, 1))))), spot


class Crowd:
    """A world bot's stand-in master (bots.Bot talks to `master`): sends go to its viewers."""
    selected_guid = None
    instance = None
    world_ready = True
    peer = 'world'

    def __init__(self, manager, race, pos, map_id):
        self.manager = manager
        self.server = manager.server
        self.selected_row = {'race': race, 'level': 1, 'class': 0, 'name': ''}
        self.hero_fields = {}
        self.bot = None
        self._pos, self._map = tuple(pos), map_id

    @property
    def cfg(self):
        return self.server.cfg

    @property
    def hero_pos(self):
        return self.bot.pos if self.bot is not None else self._pos

    @property
    def map_id(self):
        return self.bot.map_id if self.bot is not None else self._map

    @property
    def gameplay(self):
        """The nearest viewer's world: the creatures, spells and navmesh the bot acts in."""
        host = self.bot.host() if self.bot is not None else None
        return host.gameplay if host is not None else None

    def send(self, opcode, payload=b''):
        for viewer in list(self.bot.viewers if self.bot is not None else ()):
            if viewer.world_ready:
                viewer.send(opcode, payload)


class WorldBot(bt.Bot):
    shown = True                    # always in the world; bots.Bot only sends while shown

    def __init__(self, manager, serial, zone, rng, klass=None):
        self.manager = manager
        self.zone = zone
        self.rng = rng
        race = rng.choice(RACES)
        level, spot = pick_level(zone, rng)
        crowd = Crowd(manager, race, spot['pos'], zone['map'])
        self.viewers = set()
        super().__init__(crowd, serial, klass or rng.choice(tuple(bt.CLASSES.values())), '', level)
        crowd.bot = self
        self.shown = True
        self.race = race                # bots.look picked one of the race's side; keep this one
        self.map_id = zone['map']
        x, y, z = spot['pos']
        a, r = rng.uniform(0, 2 * math.pi), SPREAD * math.sqrt(rng.random())
        self.pos = (x + r * math.cos(a), y, z + r * math.sin(a))     # not all on the spot's point
        self.goal = None                # (kind, pos) of the trip under way or the place it is at
        self.stay_until = 0.0
        self.arrive_at = 0.0            # coasting: when the trip is over
        self.target = 0
        self.struck = False             # the bot hit it: it comes for the bot
        self.trip_from = None
        self.copies = {}                # viewer -> its copy of the creature fought
        self.swing_at = 0.0
        self.loot_at = None
        self.mounted = None             # mountprototype id while riding
        self.potion_at = 0.0
        self.resting = False
        self.kills = 0
        self.born = time.monotonic()
        self.lifetime = rng.uniform(*LIFETIME)

    def setup(self, level):
        super().setup(level)
        self.book = brain.sort_spells(self.manager.book(), self.klass, self.level)

    @property
    def online(self):
        return True

    def nav(self):
        return navmesh.for_map(self.manager.nav_root(), self.map_id)

    def host(self):
        """The nearest viewer (whose creature list decides what the bot may fight)."""
        live = [v for v in self.viewers if v.world_ready and getattr(v, 'gameplay', None) is not None]
        return min(live, key=lambda v: math.dist(v.hero_pos, self.pos), default=None)

    # -- the client's view ----------------------------------------------------------
    def show_to(self, viewer):
        if not self.viewers and self.walking is None:
            self.pos = self.snap(self.pos)      # it coasted here: onto the ground
        here = self.where()
        viewer.send(0x0094, world.build_hero_object_create(
            self.guid, self.map_id, *here, name=self.name, fields=self.fields(), equip=self.equipment()))
        if self.mounted is not None:
            viewer.send(RIDE_ON, build_ride_on(self.guid, self.mounted))
        if not self.alive:
            viewer.send(UNIT_DEAD, build_unit_dead(self.guid, self.pos))
        elif self.resting:
            viewer.send(0x0503, build_stand_state(self.guid, bt.SIT))
        elif self.walking is not None:
            points, start, speed = self.walking
            spot, rest = navmesh.walk(points, speed * (time.monotonic() - start))
            if len(rest) > 1:
                dx, dz = rest[1][0] - spot[0], rest[1][2] - spot[2]
                d = math.hypot(dx, dz) or 1.0
                viewer.send(0x0223, bt.build_move_info(self.guid, tuple(spot), bt.facing_of(dx / d, dz / d),
                                                       (speed, dx / d, 0.0, dz / d)))
        self.viewers.add(viewer)
        if self.target:
            self.join_fight(viewer)

    def hide_from(self, viewer, send=True):
        self.viewers.discard(viewer)
        copy = self.copies.pop(viewer, None)
        if copy is not None:
            self.release_copy(viewer, copy)
        if send and viewer.world_ready:
            viewer.send(0x009c, it.build_object_remove(self.guid))

    # -- travel ----------------------------------------------------------------------
    def speed(self):
        mount = self.manager.mount_speed(self.mounted)
        return self.server_cfg().run_speed * (1 + mount / 100)

    def server_cfg(self):
        return self.manager.server.cfg

    def next_goal(self):
        """(kind, pos): a vendor town now and then, a quest hub, else a hunting spot near the
        bot's level (nearer spots more likely)."""
        rng, zone = self.rng, self.zone
        towns = [h for h in zone['hubs'] if h['vendor']]
        hubs = [h for h in zone['hubs'] if h['quests'] and (h['level'] is None or h['level'] <= self.level + 3)]
        roll = rng.random()
        if towns and (roll < TOWN_CHANCE or self.kills >= 25):
            self.kills = 0
            town = min(towns, key=lambda h: math.dist(h['pos'], self.pos))
            return 'town', tuple(town['pos'])
        if hubs and roll < TOWN_CHANCE + HUB_CHANCE:
            hub = min(hubs, key=lambda h: abs((h['level'] or self.level) - self.level) * 50 + math.dist(h['pos'], self.pos))
            return 'hub', tuple(hub['pos'])
        lo, hi = HUNT_BAND
        spots = [h for h in zone['hunts'] if lo <= h['level'] - self.level <= hi] or \
            sorted(zone['hunts'], key=lambda h: abs(h['level'] - self.level))[:5]
        weights = [1.0 / (1.0 + math.dist(h['pos'], self.pos) / 200.0) for h in spots]
        return 'hunt', tuple(rng.choices(spots, weights=weights)[0]['pos'])

    def mount(self, on):
        if on == (self.mounted is not None):
            return
        if on:
            self.mounted = self.manager.pick_mount(self.rng)
            if self.mounted is None:
                return
            self.master.send(RIDE_ON, build_ride_on(self.guid, self.mounted))
        else:
            self.mounted = None
            self.master.send(RIDE_DOWN, build_ride_down(self.guid))

    def near(self, pos, radius):
        """A navmesh point within `radius` of pos (bots meeting at one spot don't stand in one
        another), else pos."""
        nav = self.nav()
        a, r = self.rng.uniform(0, 2 * math.pi), radius * math.sqrt(self.rng.random())
        spot = (pos[0] + r * math.cos(a), pos[1], pos[2] + r * math.sin(a))
        hit = nav.find_poly(spot, reach=4.0, climb=bt.SNAP_CLIMB) if nav is not None else None
        return tuple(hit[1]) if hit is not None else tuple(pos)

    def travel(self, goal):
        if goal is not self.goal and self.viewers:
            goal = (goal[0], self.near(goal[1], SPREAD))
        elif goal is not self.goal:
            # unseen: a plain offset (no navmesh), so bots that reach a hub while nobody looks
            # do not all stand on its one point when a hero arrives
            a, r = self.rng.uniform(0, 2 * math.pi), SPREAD * math.sqrt(self.rng.random())
            goal = (goal[0], (goal[1][0] + r * math.cos(a), goal[1][1], goal[1][2] + r * math.sin(a)))
        self.goal = goal
        self.sit(False)
        far = math.dist(self.pos, goal[1]) > MOUNT_TRIP
        self.mount(bool(far and self.level >= MOUNT_LEVEL and self.viewers))
        self.trip_from = self.pos
        if self.viewers:
            path = self.route(goal[1])
            self.move_along(path, self.speed())
            self.ready_at = time.monotonic() + navmesh.path_length(path) / max(self.speed(), 0.1)
        else:
            self.stop_walk()
            self.arrive_at = time.monotonic() + math.dist(self.pos, goal[1]) / max(self.speed(), 0.1)

    def arrived(self, now):
        kind, pos = self.goal
        self.mount(False)
        self.stay_until = now + self.rng.uniform(*(TOWN_TIME if kind in ('town', 'hub') else HUNT_TIME))
        self.goal = ('at_' + kind, pos)

    def wander(self):
        spot = self.near(self.goal[1], WANDER)
        if math.dist(spot, self.pos) > 1.0:
            self.move_along(self.route(spot), self.server_cfg().run_speed)

    # -- a slow tick while nobody sees it -------------------------------------------
    def coast(self, now):
        if not self.alive:
            if self.manager.loop_time() - self.dead_since >= self.revive_after:
                self.dead_since = None
            return
        self.hp, self.mana, self.resting = self.max_hp, self.max_mana, False
        if self.goal is None or (self.goal[0].startswith('at_') and now >= self.stay_until):
            self.travel(self.next_goal())
        elif not self.goal[0].startswith('at_') and now >= self.arrive_at:
            x, y, z = self.goal[1]
            a = self.rng.uniform(0, 2 * math.pi)
            self.pos = (x + SPREAD * math.cos(a) / 2, y, z + SPREAD * math.sin(a) / 2)    # snapped when seen
            self.arrived(now)

    # -- a full tick while heroes see it -------------------------------------------------
    def think(self, now):
        loop_now = self.manager.loop_time()
        if not self.alive:
            if loop_now - self.dead_since >= self.revive_after:
                self.revive()
            return
        self.regen(TICK)
        if self.target:
            return self.fight(now)
        if self.loot_at is not None:
            if now < self.loot_at:
                return
            self.loot_at = None
        if self.resting:
            if self.full():
                self.sit(False)
            return
        if self.low():
            self.stop_walk()
            self.sit(True)
            return
        if self.walking is not None and self.where() != self.pos:
            return                                      # still running there
        if self.goal is None:
            return self.travel(self.next_goal())
        kind, pos = self.goal
        if not kind.startswith('at_'):
            if math.dist(self.pos, pos) > 5.0 and math.dist(self.pos, self.trip_from or pos) > 1.0:
                return self.travel(self.goal)           # a long trip goes in path-length pieces
            return self.arrived(now)
        if now >= self.stay_until:
            return self.travel(self.next_goal())
        if kind == 'at_hunt' and now >= self.ready_at:
            guid = self.prey() or self.bring()
            if guid:
                return self.engage(guid, now)
        if self.rng.random() < 0.08:
            self.wander()

    # -- fair play --------------------------------------------------------------------
    def prey(self):
        """The nearest creature the bot may take (see the module text), or 0."""
        host = self.host()
        if host is None or not self.book['single']:
            return 0
        lo, hi = LEVEL_BAND
        best = None
        for guid, mob in host.gameplay.creatures.items():
            d = math.dist(mob['pos'], self.pos)
            if (d > PREY_RANGE or mob.get('ai') is not None or mob['hp'] < mob['max_hp'] or not mob.get('spawned')
                    or mob.get('pvp') is not None or DUMMY.search(mob['name'])
                    or not lo <= mob['level'] - self.level <= hi or bt.controlled(mob)):
                continue
            if best is not None and d >= best[0]:
                continue
            if self.manager.fair(guid, mob, self.viewers):
                best = (d, guid)
        return best[1] if best else 0

    def bring(self):
        """Nothing in the nearest hero's world is free (it holds only the creatures nearest the
        hero, and those within GRIEF_RANGE are the hero's): now and then the creature of a free
        spawn point near the bot joins every watcher's world, over their creature limit, for the
        bot to fight. Same rules as prey(); never rare spawns or quest spawns."""
        host = self.host()
        if host is None or not self.book['single'] or self.rng.random() > BRING_CHANCE:
            return 0
        game, now = host.gameplay, time.monotonic()
        rare = server_tables.load_server_tables(self.manager.server).get('rare_spawns') or {}
        lo, hi = LEVEL_BAND
        found = []
        for row in self.manager.spawns_near(game, self.map_id, self.pos, PREY_RANGE):
            guid = (0x40a << 32) | row['id']
            t = game.templates.get(row['entry'])
            if (t is None or row.get('quest') or str(row['id']) in rare or guid in game.creatures
                    or guid in game.corpses.corpses or game.dead_until.get(guid, 0) > now):
                continue
            raw = t.get('raw') or {}
            level = int(raw.get('4', 1) or 1)
            if ((game.npcs.is_npc_template(t) and not row.get('hostile')) or int(raw.get('3', 0) or 0) >= 3
                    or DUMMY.search(t['name']) or not lo <= level - self.level <= hi or not game.shown(row['entry'])):
                continue
            point = (row['x'], row['y'], row['z'])
            if self.manager.fair(guid, {'pos': point, 'entry': row['entry'], 'level': level}, self.viewers):
                found.append((math.dist(point, self.pos), guid, row, point))
        if not found:
            return 0
        _, guid, row, point = min(found, key=lambda f: f[0])
        for viewer in list(self.viewers):
            g = getattr(viewer, 'gameplay', None)
            if g is None or guid in g.creatures or guid in g.corpses.corpses or g.dead_until.get(guid, 0) > now:
                continue
            try:
                g.add_creature(row['entry'], point, guid, spawn=row, ignore_limit=True)
            except ValueError:
                pass
        return guid if guid in game.creatures else 0

    # -- fighting ---------------------------------------------------------------------
    def engage(self, guid, now):
        self.target = guid
        self.struck = False
        self.copies = {}
        for viewer in list(self.viewers):
            self.join_fight(viewer)
        if not self.copies:
            self.target = 0
            return
        self.swing_at = now + 1.0
        log.info('world bot %s (%d) fights %s', self.name, self.level, next(iter(self.copies.values()))['name'])

    def join_fight(self, viewer):
        game = getattr(viewer, 'gameplay', None)
        mob = game.creatures.get(self.target) if game is not None else None
        if mob is None or mob.get('ai') is not None or viewer in self.copies:
            return
        mob['ai'], mob['world_bot'] = 'world', self.guid
        mob['roam_to'] = mob['roam_path'] = None
        lead = next(iter(self.copies.values()), None)
        if lead is not None and lead['hp'] < mob['hp']:          # a late viewer: same HP as the rest
            mob['hp'] = lead['hp']
            viewer.send(0x009e, world.build_value_update(self.target, {ch.F_HP: mob['hp']}))
        self.copies[viewer] = mob

    def live_copies(self):
        out = {}
        for viewer, mob in list(self.copies.items()):
            game = getattr(viewer, 'gameplay', None)
            if (game is not None and game.creatures.get(self.target) is mob and mob.get('ai') == 'world'
                    and mob.get('world_bot') == self.guid):
                out[viewer] = mob
            else:
                del self.copies[viewer]                  # a hero took it over, or it left their world
        return out

    def release_copy(self, viewer, mob):
        """Give a creature back: it walks home with full HP (combat.CreatureAI's evade)."""
        if mob.get('world_bot') == self.guid and mob.get('ai') == 'world':
            mob['ai'] = 'evade'
            mob.pop('world_bot', None)

    def give_up(self):
        for viewer, mob in list(self.copies.items()):
            self.release_copy(viewer, mob)
        self.copies = {}
        self.target = 0

    def fight(self, now):
        copies = self.live_copies()
        host = self.host()
        lead = copies.get(host) if host is not None else None
        if lead is None:
            return self.give_up()
        guid = self.target
        # the creature comes for the bot
        if self.struck and math.dist(lead['pos'], self.pos) > bt.MELEE + 0.5:
            self.close_in(copies)
        if math.dist(lead['pos'], self.pos) <= bt.MELEE + 1.0 and now >= self.swing_at:
            self.swing_at = now + lead.get('swing', 2.0)
            self.take_swing(guid, lead)
            if not self.alive:
                return
        if self.hp < POTION_HP * self.max_hp and now >= self.potion_at and self.potion():
            return
        if self.casting or now < self.ready_at:
            return
        if self.hp < HEAL_BELOW * self.max_hp:
            heal = next((s for s in self.book['heal'] + self.book['group_heal'] if self.ready(s, now)), None)
            if heal is not None:
                amount = self.roll(heal)
                self.cast_spell(heal, self.guid, self.pos, lambda g: self.set_hp(self.hp + amount))
                return
        spell = next((s for s in self.book['single'] if self.ready(s, now)), None)
        if spell is None:
            return
        reach = self.reach(spell)
        if math.dist(self.pos, lead['pos']) > reach:
            self.move_along(self.route(lead['pos'], reach * 0.8), self.server_cfg().run_speed)
            return
        amount = self.roll(spell)
        self.cast_spell(spell, guid, lead['pos'], lambda g: self.strike(guid, amount))

    def close_in(self, copies):
        """Every copy of the creature runs to the bot."""
        for viewer, mob in copies.items():
            dest = self.pos
            d = math.dist(mob['pos'], dest)
            if d > 0.1:
                k = max(0.0, (d - 1.5) / d)
                dest = tuple(a + (b - a) * k for a, b in zip(mob['pos'], dest))
            path = [tuple(mob['pos']), tuple(dest)]
            viewer.send(UPDATE_POSITION, build_creature_move(self.target, path[0], path[-1], CREATURE_RUN, path))
            mob['pos'] = dest

    def strike(self, guid, amount):
        if guid != self.target:
            return
        self.struck = True
        dead = False
        for viewer, mob in self.live_copies().items():
            mob['hp'] = max(0, mob['hp'] - amount)
            viewer.send(0x009e, world.build_value_update(guid, {ch.F_HP: mob['hp']}))
            if mob['hp'] == 0:
                self.manager.kill_copy(viewer, guid, mob)
                dead = True
        if dead:
            self.copies = {}
            self.target = 0
            self.kills += 1
            self.loot_at = time.monotonic() + 2.0
            log.info('world bot %s killed %#x', self.name, guid)

    def potion(self):
        catalog = getattr(self.manager.server, 'item_catalog', {})
        found = brain.best_potion(self.manager.book(), catalog, self.level, bt.spl.E_HEAL)
        if found is None:
            return False
        spell, effect = found
        from .protocol import spell as sp
        self.potion_at = time.monotonic() + POTION_COOLDOWN
        self.master.send(0x024b, sp.build_spell_go(self.guid, spell.id, spell.visual, self.guid, self.pos, 0))
        self.set_hp(self.hp + effect.base + (self.rng.randint(0, effect.rand) if effect.rand > 0 else 0))
        return True

    revive_after = REVIVE_AFTER[0]

    def die(self, killer=0):
        self.dead_since = self.manager.loop_time()
        self.revive_after = self.rng.uniform(*REVIVE_AFTER)
        self.casting = False
        self.stop_walk()
        self.mount(False)
        self.give_up()
        self.master.send(UNIT_DEAD, build_unit_dead(self.guid, self.pos))
        log.info('world bot %s died (killer %#x)', self.name, killer)

    def sit(self, on):
        if on == self.resting:
            return
        self.resting = on
        self.master.send(0x0503, build_stand_state(self.guid, bt.SIT if on else bt.STAND))


class WorldBots:
    """Server-wide: the world bots and their ticker."""

    def __init__(self, server):
        self.server = server
        cfg = getattr(server, 'cfg', None)
        self.enabled = bool(getattr(cfg, 'world_bots_enabled', False))
        self.per_zone = max(0, int(getattr(cfg, 'world_bots_per_zone', 4)))
        self.density = max(0.0, float(getattr(cfg, 'world_bots_density', 0.12)))
        self.bots = []
        self.serial = SERIAL_BASE
        self.names = set()
        self.timer = None
        self.rng = random.Random()
        self.loot_items = {}            # (entry, level) -> item entries its loot rows can drop
        self._book = None
        self.slow_at = {}
        self.pending = []               # zones still to fill, one per tick (populate(gradual=True))
        self.spawn_cells = {}           # map -> {(cx, cz): [spawn rows]} of a hero's world's spawns

    @staticmethod
    def of(server):
        wb = getattr(server, 'world_bots', None)
        if wb is None:
            wb = server.world_bots = WorldBots(server)
        return wb

    # -- shared data --------------------------------------------------------------------
    def book(self):
        if self._book is None:
            data = getattr(self.server, 'gameplay_data', None) or {}
            spells = {r['id']: r for r in data.get('spells', ())}
            self._book = load_spell_book(self.server, spells) if spells else None
        return self._book

    def nav_root(self):
        return Path(self.server.cfg.gameplay_data_path).parent.parent / 'navmesh'

    def loop_time(self):
        loop = getattr(self.server, 'loop', None)
        return loop.time() if loop is not None else time.monotonic()

    def pick_mount(self, rng):
        mounts = [m for m in load_mounts(self.server)['mounts'].values() if m.get('speed', 0) <= 30]
        return rng.choice(mounts)['mount'] if mounts else None

    def mount_speed(self, mount_id):
        if mount_id is None:
            return 0
        return next((m['speed'] for m in load_mounts(self.server)['mounts'].values() if m['mount'] == mount_id), 0)

    def drops(self, entry, level):
        key = (entry, level)
        if key not in self.loot_items:
            tables = server_tables.load_server_tables(self.server)
            self.loot_items[key] = frozenset(i[0] for f in server_tables.creature_features(tables, entry, level)
                                             for i in f['items'])
        return self.loot_items[key]

    def fair(self, guid, mob, viewers):
        """May a world bot take this creature with these heroes watching? (module text)"""
        for v in viewers:
            game = getattr(v, 'gameplay', None)
            if game is None:
                continue
            if math.dist(v.hero_pos, mob['pos']) <= GRIEF_RANGE or game.target == guid:
                return False
            quests = getattr(game, 'quests', None)
            if quests is None:
                continue
            if quests.wanted(mob['entry']):
                return False
            items = self.drops(mob['entry'], mob['level']) & quests.quest_items
            if any(quests.wants_item(e) for e in items):
                return False
        return True

    def spawns_near(self, game, map_id, pos, radius):
        """Spawn rows of `game` (festival filtered, as Gameplay.refresh sees them) within
        radius, through a SPAWN_CELL grid built once per map."""
        cells = self.spawn_cells.get(map_id)
        if cells is None:
            cells = self.spawn_cells[map_id] = {}
            for row in game.spawns:
                if row['map'] == map_id:
                    cells.setdefault((int(row['x'] // SPAWN_CELL), int(row['z'] // SPAWN_CELL)), []).append(row)
        cx, cz = int(pos[0] // SPAWN_CELL), int(pos[2] // SPAWN_CELL)
        reach = int(radius // SPAWN_CELL) + 1
        return [row for i in range(cx - reach, cx + reach + 1) for j in range(cz - reach, cz + reach + 1)
                for row in cells.get((i, j), ()) if math.dist((row['x'], row['y'], row['z']), pos) <= radius]

    def kill_copy(self, viewer, guid, mob):
        """One hero's copy dies by a world bot: no XP, loot or quest credit; back after its
        respawn time (Gameplay.refresh)."""
        game = viewer.gameplay
        game.creatures.pop(guid, None)
        if mob.get('respawn'):
            game.dead_until[guid] = time.monotonic() + mob['respawn']
        if game.target == guid:
            game.target = 0
        viewer.send(UNIT_DEAD, build_unit_dead(guid, mob['pos']))
        loop = getattr(self.server, 'loop', None)

        def gone():
            if viewer.world_ready and guid not in game.creatures:
                viewer.send(0x009c, it.build_object_remove(guid))
        if loop is not None:
            loop.call_later(LOOT_SECONDS, gone)

    # -- population -------------------------------------------------------------------
    def zones(self):
        return [z for z in load_zones(self.server) if z['hunts']]

    def spawn(self, zone, klass=None):
        self.serial += 1
        rng = random.Random(self.rng.random())
        bot = WorldBot(self, self.serial, zone, rng, klass)
        taken = self.names | {b.name.lower() for b in self.bots}
        db = getattr(self.server, 'db', None)
        for _ in range(10):
            bot.name = make_name(rng, bot.race, bot.gender, taken)
            if db is None or not hasattr(db, 'find_character') or db.find_character(bot.name) is None:
                break
            taken.add(bot.name.lower())
        self.names.add(bot.name.lower())
        self.bots.append(bot)
        return bot

    def populate(self, gradual=False, first=None):
        """Bring every zone to zone_size bots (classes in turn). `gradual`: one zone per tick
        (a bot's gear and stats take a few ms; 200 of them would stall the loop), the zones on
        map `first` first."""
        if not self.enabled:
            return
        if gradual:
            self.pending = sorted(self.zones(), key=lambda z: z['map'] != first)
            return
        self.pending = []
        for zone in self.zones():
            self.fill(zone)
        log.info('world bots: %d in %d zones', len(self.bots), len(self.zones()))

    def fill(self, zone):
        size = zone_size(zone, self.per_zone, self.density)
        here = [b for b in self.bots if b.zone is zone]
        for bot in here[size:]:
            self.remove(bot)
        classes = tuple(bt.CLASSES.values())
        for i in range(len(here), size):
            self.spawn(zone, classes[i % len(classes)])

    def remove(self, bot):
        bot.stop_walk()
        bot.give_up()
        for v in list(bot.viewers):
            bot.hide_from(v)
        if bot in self.bots:
            self.bots.remove(bot)
        self.names.discard(bot.name.lower())

    def clear(self):
        for bot in list(self.bots):
            self.remove(bot)

    def set_enabled(self, on):
        self.enabled = on
        if on:
            self.populate()
            self.start()
        else:
            self.clear()

    def set_count(self, n, density=0.0):
        """`n` bots in every zone, more in big zones with `density`."""
        self.per_zone = max(0, min(50, n))
        self.density = max(0.0, min(1.0, density))
        self.populate()
        self.start()

    # -- who sees whom ------------------------------------------------------------------
    @staticmethod
    def watching(s):
        return (s.world_ready and s.selected_guid is not None and getattr(s, 'instance', None) is None
                and getattr(s, 'gameplay', None) is not None)

    def forget(self, session):
        """A map load or logout: the client drops its objects; the bots drop the viewer."""
        for bot in self.bots:
            if session in bot.viewers:
                bot.hide_from(session, send=False)

    def look(self, bot, sessions):
        for s in list(bot.viewers):
            if s not in sessions or s.map_id != bot.map_id or math.dist(s.hero_pos, bot.where()) > HIDE_RANGE:
                bot.hide_from(s, send=s in sessions)
        for s in sessions:
            if s not in bot.viewers and s.map_id == bot.map_id and math.dist(s.hero_pos, bot.where()) <= VIEW_RANGE:
                bot.show_to(s)

    # -- ticking ------------------------------------------------------------------------
    def start(self):
        loop = getattr(self.server, 'loop', None)
        if self.timer is None and loop is not None and self.enabled and (self.bots or self.pending):
            self.timer = loop.call_later(TICK, self.tick)

    def entered(self, session):
        """A hero entered a map: populate once, start ticking, show the bots near it."""
        if not self.enabled:
            return
        if not self.bots and not self.pending:
            self.populate(gradual=True, first=session.map_id)
        self.start()
        if self.watching(session):
            for bot in self.bots:
                if bot.map_id == session.map_id:
                    self.look(bot, [s for s in self.server.sessions if self.watching(s)])

    def tick(self):
        self.timer = None
        if self.pending:
            self.fill(self.pending.pop(0))
            if not self.pending:
                log.info('world bots: %d in %d zones', len(self.bots), len(self.zones()))
        now = time.monotonic()
        sessions = [s for s in list(getattr(self.server, 'sessions', ())) if self.watching(s)]
        for bot in list(self.bots):
            try:
                was = bool(bot.viewers)
                self.look(bot, sessions)
                if bot.viewers:
                    if not was:
                        bot.pos = bot.snap(bot.pos)
                    bot.think(now)
                elif now >= self.slow_at.get(bot, 0):
                    self.slow_at[bot] = now + SLOW_TICK
                    if now - bot.born > bot.lifetime:          # logs out; someone else logs in
                        self.remove(bot)
                        self.slow_at.pop(bot, None)
                        self.spawn(bot.zone, bot.klass)
                        continue
                    bot.coast(now)
            except Exception:                                  # one bad bot must not stop the rest
                log.exception('world bot %s tick failed', bot.name)
        self.start()


def handlers(session, current) -> dict:
    """Wraps 0x004E (map loaded: show the bots), send (a map load drops them) and close."""
    send, close = session.send, session.close

    def manager():
        return WorldBots.of(session.server)

    def sending(opcode, payload=b''):
        if opcode == LOAD_MAP and getattr(session.server, 'world_bots', None) is not None:
            manager().forget(session)
        send(opcode, payload)

    def closing():
        if getattr(session.server, 'world_bots', None) is not None:
            manager().forget(session)
        close()

    session.send, session.close = sending, closing
    out = {}
    if MAP_LOADED in current:
        loaded = current[MAP_LOADED]

        def on_loaded(payload):
            loaded(payload)
            if getattr(session.server, 'gameplay_data', None) is not None:
                manager().entered(session)
        out[MAP_LOADED] = on_loaded
    return out

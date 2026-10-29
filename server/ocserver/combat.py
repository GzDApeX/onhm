"""Hostile creature AI: idle roaming, aggro, chase, melee, leash, hero death and release.

Wire shapes are in protocol/combat.py. Everything numeric here is [I] local policy, not
reversed server rules: radii, speeds, the HP
refill after a leash, roam pauses and the respawn point. Swing damage and attack time are the
template's own creature_proto columns [C data] (creature_damage below). Training dummies never aggro or move.

Roaming: an idle creature with a wander radius (creature_spawns col 27, gameplay.wander_radius)
walks to a random point within that radius of its spawn point, waits, and picks another. Each
leg is one 0x0096 move packet (position, destination, speed): MoveBase::Update @0x1001253b8
walks the unit straight to the destination at field19 * (1 + field20) and puts it in the idle
state within 0.02 of it, so no further packet is needed; the server advances its own copy of
the position by the same speed each tick.

Patrols: a spawn with a patrol route (creature_spawns col 26 -> the APK's way_points,
server_tables.py) walks its points in order instead of roaming, pausing at each for the point's
time (way_points col 9 ms), looping where the route closes and turning back where it does not
([I] for open routes). It leashes from, and evades back to, where it was pulled, then carries on.

Threat: a fighting creature keeps mob['threat'] (unit guid -> points). Damage adds its amount
(bots.THREAT_MULT: 3x for a warrior bot), a bot's heal adds half its amount to every creature
fighting the master, and the creature chases and swings at the unit with the most threat
(the hero when the table is empty: proximity pulls). Switching sends 0x013A ChangeTarget.
Party bots (bots.py) take the swings aimed at them and can die; the master's death still ends
the fight for everyone.

Pathing (navmesh.py): where the map has navmesh data, chase, evade and roam legs follow a path
around walls and buildings, sent as one 0x0096 with the corner points (the client walks them in
turn), and the server keeps its copy of the position on the mesh's ground. Without data (or
while it loads, or when either end is off the mesh) they keep the straight line.
"""
import logging
import math
import random
import time
from pathlib import Path

from . import navmesh
from .protocol import character as ch, combat as wire, spell, world

TICK_SECONDS = 0.5
AGGRO_RADIUS = 6.0          # proximity pull
MELEE_RANGE = 3.0           # stop and swing inside this
# [I] the hero's melee reach (auto attack, melee spells: col 21 == 0). Hero::CanCast @0x10011477c
# allows max(spell range, own radius + target bounding radius x scale (fields 50 x 51)), so melee is
# the two bodies touching; 3.5 m = creatures' MELEE_RANGE + slack for MoveInfo lag. It was 6 m,
# which let a hero hit from several metres away (owner, 2026-10-29).
HERO_MELEE_REACH = 3.5
LEASH_RADIUS = 40.0         # from the creature's spawn point, or hero distance
CHASE_SPEED = 5.0           # hero walk/run is 7.0 by default, so the hero can escape
EVADE_SPEED = 8.0
SWING_SECONDS = 2.0
FIRST_SWING_SECONDS = 0.5
REVIVE_GRACE_SECONDS = 5.0  # no proximity aggro right after a revive (attacking still pulls)
WANDER_SPEED = 2.5          # half the chase speed: a walk
WANDER_PAUSE = (4.0, 12.0)  # seconds idle between roam legs
WANDER_MIN_STEP = 1.0       # skip roam targets closer than this
WANDER_DETOUR = 3.0         # [I] skip a roam leg whose path is longer than this x its radius
REPATH_DISTANCE = 0.5       # keep the current path while its goal moved less than this
SOCIAL_RADIUS = 5.0         # [I] hostile creatures this close join a fight (group mentality)
DUNGEON_SOCIAL_RADIUS = 8.0  # [I] inside dungeons (some, e.g. Sky-Summit, have few pack links)
log = logging.getLogger(__name__)


def melee_damage(level, mob=None, rng=random):
    """One swing's damage: the creature's range (creature_damage, set on spawn), else the old
    flat 4 + 2 x level for creatures made without templates (tests, GM proxies)."""
    if mob is not None and mob.get('dmg'):
        lo, hi = mob['dmg']
        return rng.randint(lo, max(lo, hi))
    return 4 + 2 * max(1, level)


def average_damage(level, mob=None):
    if mob is not None and mob.get('dmg'):
        return sum(mob['dmg']) / 2
    return 4 + 2 * max(1, level)


# Creature melee [C data] creature_proto col 14/15 = damage per swing (min, max), col 12 = attack
# time in ms, col 3 rank. The table follows ArcEmu's creature_proto order: col 7/8 HP, 9 mana,
# 10 scale, 11 NPC flags, 12 attack time, 14/15 damage, 16 ranged attack time, 17/18 ranged
# damage, 19 respawn, 22 armour [I data]; col 53/54 is the money range (copper): humanoids carry
# it, beasts mostly and critters never do, and its spread (max/min ~1.8) is a coin roll's, not a
# weapon's (14/15: ~1.1). Col 14/15 is on 3399 of the 3879 templates; the rest use the median of
# ranks 0-2 at their level (interpolated) times RANK_FACTOR: the medians of each rank's col 14/15
# over the rank-0..2 median of its level [C data]. No cap: the data's bosses hit 4-7x a normal.
RANK_FACTOR = {1: 1.3, 2: 1.4, 3: 5.0, 4: 6.6, 5: 3.8}
DAMAGE_SPREAD = 0.05                   # [I] +- around the median for templates without a range
DAMAGE_COLS = ('14', '15')


def damage_curve(templates):
    """level -> median per-swing damage of ranks 0-2 templates with col 14/15, every level 1..80."""
    import statistics
    by = {}
    for c in templates.values():
        raw = c.get('raw') or {}
        hi = int(raw.get(DAMAGE_COLS[1], 0) or 0)
        if hi and int(raw.get('3', 0) or 0) in (0, 1, 2):
            lo = int(raw.get(DAMAGE_COLS[0], 0) or 0)
            by.setdefault(int(raw.get('4', 1) or 1), []).append((lo + hi) / 2)
    known = sorted((lvl, statistics.median(v)) for lvl, v in by.items())
    curve = {}
    for level in range(1, 81):
        below = [k for k in known if k[0] <= level]
        above = [k for k in known if k[0] >= level]
        if below and above:
            (l0, d0), (l1, d1) = below[-1], above[0]
            curve[level] = d0 if l1 == l0 else d0 + (d1 - d0) * (level - l0) / (l1 - l0)
        elif below or above:
            l0, d0 = (below or above)[-1 if below else 0]
            curve[level] = d0 * level / max(1, l0)
        else:
            curve[level] = 4 + 2 * level
    return curve


def armor_cut(mob, amount, attacker_level):
    """Physical damage on a creature after its armour: creature_proto col 22 [C data, as hero
    armour: median 54 at levels 0-9, 252 at 20s, 636 at 70s, bosses 1000-6000] with the hero's
    mitigation curve hero_stats.armor_mitigation at the attacker's level [I]: about 6-11 % off
    on normal creatures, up to ~14 % on bosses."""
    from .hero_stats import armor_mitigation
    armor = mob.get('armor', 0) if mob else 0
    if armor <= 0 or amount <= 0:
        return amount
    return max(1, round(amount * (1 - armor_mitigation(armor, max(1, attacker_level)))))


def physical(effect):
    """Melee, weapon and ranged-weapon effects (school 0, or weapon damage such as Rapid Shot's
    school 7 ranged hit); spells of a magic school ignore armour."""
    from . import spells as sp
    return effect.school == 0 or effect.type in sp.WEAPON_EFFECTS


PHYSICAL_CRIT, SPELL_CRIT = 2.0, 1.5     # [I, WoW] melee / ranged / weapon crits double, spells x1.5


def crit_multiplier(effect=None):
    """A crit's multiplier: weapon and physical hits (swings: effect None) x2, magic x1.5."""
    return PHYSICAL_CRIT if effect is None or physical(effect) else SPELL_CRIT


def weapon_damage(effect, attributes, rng):
    """A weapon skill's hit (Rapid Shot, Snipe, Swift Strike...: effect types sp.WEAPON_EFFECTS):
    the weapon's roll x the effect's weapon % (misc, 100 when 0) + its flat base + attack power /
    14 x the weapon's speed, as an auto attack swing (autoattack.py) [I, WoW's weapon damage]. The
    ranged weapon uses ranged attack power, the off hand half the main hand's. No ranged or off-hand
    weapon: the main hand. Before 2026-10-29 attack power was left out (a level-70 ranger's Rapid
    Shot hit for its bow roll + 224)."""
    from . import hero_stats as hs
    from . import spells as sp
    a = attributes
    if a is None:
        return effect.base + rng.randint(1, 2)
    if effect.type == sp.E_RANGED_WEAPON and a[hs.RANGED_MAX]:
        lo, hi, speed, ap_dps = a[hs.RANGED_MIN], a[hs.RANGED_MAX], a[hs.RANGED_SPEED], a[hs.RANGED_AP_DPS]
    elif effect.type == sp.E_OFF_WEAPON and a[hs.OH_MAX]:
        lo, hi, speed, ap_dps = a[hs.OH_MIN], a[hs.OH_MAX], a[hs.OH_SPEED], a[hs.AP_DPS] / 2
    else:
        lo, hi, speed, ap_dps = a[hs.MH_MIN], a[hs.MH_MAX], a[hs.MH_SPEED], a[hs.AP_DPS]
    roll = rng.randint(int(min(lo, hi)), int(max(lo, hi))) if hi else 1
    return (roll + ap_dps * (speed or 2000) / 1000) * (effect.misc or 100) / 100 + effect.base


def hasted(ms, spell, attributes):
    """A cast time (or swing) after haste: the client's tip "Haste Level and Spell Haste Level can
    increase your attack and casting speeds" [C data: loading tip]. Weapon skills and swings
    (spell None) use the haste ratio, magic spells the spell haste ratio (hero_stats)."""
    from . import hero_stats as hs
    if not ms or attributes is None:
        return ms
    weapon = spell is None or any(physical(e) for e in spell.effects)
    ratio = attributes[hs.HASTE_RATIO if weapon else hs.SPELL_HASTE_RATIO]
    return ms / (1 + max(0.0, ratio))


def creature_damage(curve, template, level, native=None):
    """(min, max) per swing for a creature of `template` at `level` (a legend creature is
    raised from `native` along the curve)."""
    raw = (template or {}).get('raw') or {}
    native = native or level
    rank = int(raw.get('3', 0) or 0)
    lo, hi = (int(raw.get(c, 0) or 0) for c in DAMAGE_COLS)
    if not hi:
        mid = curve.get(min(80, max(1, native)), 4 + 2 * native) * RANK_FACTOR.get(rank, 1.0)
        lo, hi = mid * (1 - DAMAGE_SPREAD), mid * (1 + DAMAGE_SPREAD)
    if level != native:
        k = curve.get(min(80, max(1, level)), 1) / max(1.0, curve.get(min(80, max(1, native)), 1))
        lo, hi = lo * k, hi * k
    return max(1, round(lo)), max(1, round(hi))


MISS_CHANCE = 0.05          # [I] a creature swing misses the hero this often


def defend(damage, attributes, rng):
    """[I] Resolve a creature swing against the hero's defence (hero_stats attributes):
    miss, then dodge, parry and block chances in turn, then armour mitigation. A block takes
    off the hero's block value. Returns (result code, damage taken)."""
    from . import hero_stats as hs
    roll = rng.random()
    for code, chance in ((spell.DAMAGE_MISS, MISS_CHANCE),
                         (spell.DAMAGE_DODGE, attributes[hs.DODGE_CHANCE]),
                         (spell.DAMAGE_PARRY, attributes[hs.PARRY_CHANCE])):
        if roll < chance:
            return code, 0
        roll -= chance
    blocked = roll < attributes[hs.BLOCK_CHANCE]
    damage = max(1, round(damage * (1 - attributes[hs.MITIGATION])))
    if blocked:
        damage = max(0, damage - max(1, attributes[hs.BLOCK_VALUE]))
        if damage == 0:
            return spell.DAMAGE_BLOCK, 0
    return spell.DAMAGE_HIT, damage


AVOIDED = {spell.DAMAGE_PARRY: 'parry', spell.DAMAGE_DODGE: 'dodge'}     # proc events (procs.py)


class CreatureAI:
    def __init__(self, gameplay, rng=random):
        self.g = gameplay
        self.s = gameplay.s
        self.rng = rng
        self.timer = None
        self.hero_dead = False
        self.hero_in_combat = False
        self.death_pos = None
        self.grace_until = 0.0

    @property
    def enabled(self):
        return self.s.cfg.creature_ai_enabled

    def hero(self):
        return ch.wire_guid(self.s.selected_guid)

    def reset(self):
        if self.timer:
            self.timer.cancel()
        self.timer = None
        self.hero_dead = self.hero_in_combat = False

    def start(self):
        if self.timer:
            self.timer.cancel()
            self.timer = None
        if self.enabled:
            self.timer = self.s.server.loop.call_later(TICK_SECONDS, self._scheduled)

    def _scheduled(self):
        self.timer = None
        if self.g.closed or not self.s.world_ready:
            return
        self.tick()
        self.timer = self.s.server.loop.call_later(TICK_SECONDS, self._scheduled)

    # -- state changes ------------------------------------------------------
    def pack(self, guid):
        """The other live creatures that fight with this one [C data / I]: its spawn pack
        (creature_spawns col 34 names the pack leader's spawn; guid low = spawn id) and hostile
        spawned creatures within SOCIAL_RADIUS (group mentality, no chaining from those)."""
        packs = getattr(self.s.server, 'creature_packs', None)
        if packs is None:
            packs = {}
            data = getattr(self.s.server, 'gameplay_data', None) or {}
            for s in data.get('spawns', ()):
                root = s.get('leader') or s['id']
                if s.get('leader'):
                    packs.setdefault(root, {root}).add(s['id'])
            self.s.server.creature_packs = packs = {sid: members for members in packs.values() for sid in members}
        mob = self.g.creatures.get(guid)
        if mob is None:
            return []
        linked = {(0x40a << 32) | sid for sid in packs.get(guid & 0xffffffff, ())} if guid >> 32 == 0x40a else set()
        radius = DUNGEON_SOCIAL_RADIUS if getattr(self.s, 'instance', None) is not None else SOCIAL_RADIUS
        near = {g for g, m in self.g.creatures.items()
                if m.get('spawned') and not m.get('passive') and m['hp'] > 0 and not self.g.is_dummy(m)
                and math.dist(m['pos'], mob['pos']) <= radius}
        return [g for g in (linked | near) if g != guid and g in self.g.creatures]

    def aggro(self, guid, pack=True):
        mob = self.g.creatures.get(guid)
        if (not self.enabled or self.hero_dead or mob is None or mob['hp'] <= 0
                or self.g.is_dummy(mob) or mob.get('ai') == 'chase'):
            return False
        if pack:
            self._pull_pack(guid)
        mob.setdefault('home', mob['pos'])
        if mob.get('patrol'):
            mob['pulled_at'] = mob['pos']       # leash and evade from here, not the spawn point
        mob['ai'] = 'chase'
        mob.pop('roam_to', None)
        mob['next_swing'] = time.monotonic() + FIRST_SWING_SECONDS
        self.s.send(wire.CHANGE_TARGET, wire.build_change_target(guid, self.hero()))
        self.s.send(wire.COMBAT_ON, wire.build_unit_only(guid))
        log.info('%s %s (%#x) aggro', self.s.peer, mob['name'], guid)
        return True

    def _pull_pack(self, guid):
        for other in self.pack(guid):
            self.aggro(other, pack=False)

    def on_damaged(self, guid, attacker=0, amount=0):
        """Hook from Gameplay.hit for a creature that survived the hit."""
        self.aggro(guid)
        self.add_threat(guid, attacker or self.hero(), amount)

    # -- threat -------------------------------------------------------------------------
    def bots(self):
        bots = getattr(self.s.server, 'bots', None)
        return {b.guid: b for b in bots.mine(self.s)} if bots is not None else {}

    def add_threat(self, guid, unit, amount):
        mob = self.g.creatures.get(guid)
        if mob is None or amount <= 0:
            return
        from .bots import threat_mult
        bot = self.bots().get(unit)
        mob.setdefault('threat', {})
        mob['threat'][unit] = mob['threat'].get(unit, 0) + amount * (threat_mult(bot) if bot else 1.0)

    def victim(self, mob):
        """(guid, position, bot or None) of the unit this creature fights."""
        hero = self.hero()
        bots = self.bots()
        alive = {g: t for g, t in (mob.get('threat') or {}).items()
                 if (g == hero and not self.hero_dead) or (g in bots and bots[g].alive and bots[g].map_id == self.s.map_id)}
        if not alive and self.hero_dead:
            # the hero is down: the creature turns on the nearest bot still standing
            standing = self.party_alive()
            if standing:
                b = min(standing, key=lambda b: math.dist(b.pos, mob['pos']))
                return b.guid, b.pos, b
        best = max(alive, key=alive.get) if alive else hero
        current = mob.get('victim', hero)
        # [I] stickiness: keep the current target until another has 10 % more threat
        if current in alive and best != current and alive[best] < 1.1 * alive[current]:
            best = current
        if best == hero:
            return hero, self.s.hero_pos, None
        return best, bots[best].pos, bots[best]

    def forget(self, unit):
        """A bot died or left: drop it from every threat table."""
        for mob in self.g.creatures.values():
            (mob.get('threat') or {}).pop(unit, None)

    def evade(self, guid, mob):
        self.g.creature_spells.drop(mob)
        mob['ai'] = 'evade'
        mob['moving'] = False
        mob.pop('threat', None)
        mob.pop('victim', None)
        self.s.send(wire.STOP_ATTACK, wire.build_unit_only(guid))
        self.s.send(wire.CHANGE_TARGET, wire.build_change_target(guid, 0))
        self.s.send(wire.COMBAT_OFF, wire.build_unit_only(guid))

    def nav(self):
        """This map's navmesh (navmesh.py), or None: the data lives in data/navmesh beside the
        catalog that gameplay.json is in."""
        root = Path(self.s.cfg.gameplay_data_path).parent.parent / 'navmesh'
        return navmesh.for_map(root, self.s.map_id)

    def _path(self, mob, dest, nav=None):
        """[pos, ..., dest] around obstacles where there is navmesh data, else the straight line."""
        nav = nav or self.nav()
        path = nav.find_path(mob['pos'], dest) if nav else None
        return path if path and len(path) >= 2 else [mob['pos'], dest]

    def _send_path(self, guid, path, speed):
        path = path[:wire.MAX_PATH_POINTS]
        self.s.send(wire.UPDATE_POSITION, wire.build_creature_move(guid, path[0], path[-1], speed, path))

    def _move(self, guid, mob, dest, speed, dt, short=0.0):
        """One tick toward dest (stopping `short` units before it along the path). True once
        the end of the path is reached."""
        nav = self.nav()
        cached = mob.get('path')
        if cached and math.dist(cached[0], dest) < REPATH_DISTANCE:
            path = cached[1]
        else:
            path = self._path(mob, dest, nav)
            if short:
                path = navmesh.trim_end(path, short)
        pos, rest = navmesh.walk(path, speed * dt)
        if nav and len(rest) > 1:
            pos = rest[0] = nav.ground(pos)
        mob['pos'] = pos
        mob['path'] = (dest, rest) if len(rest) > 1 else None
        self._send_path(guid, rest if len(rest) > 1 else [pos, pos], speed)
        return len(rest) == 1

    def _stop(self, guid, mob):
        mob['path'] = None
        self.s.send(wire.UPDATE_POSITION, wire.build_creature_move(guid, mob['pos'], mob['pos'], 0.))

    # -- tick ---------------------------------------------------------------
    def tick(self, dt=TICK_SECONDS):
        if not self.enabled:
            return
        hero_pos = self.s.hero_pos
        now = time.monotonic()
        for guid, mob in list(self.g.creatures.items()):
            if guid not in self.g.creatures or self.g.is_dummy(mob) or mob.get('pvp') is not None:
                continue                           # hostile players (pvp.py) act on their own
            if mob.get('cc_until', 0) > now:       # [I] stunned / asleep (spellcast.py)
                if mob.get('cast') is not None:
                    self.g.creature_spells.interrupt(guid, mob)
                if mob.get('moving') or mob.pop('roam_to', None) is not None:
                    mob['moving'] = False
                    self._stop(guid, mob)
                continue
            state = mob.get('ai')
            if state is None:
                # Passive creatures (creature_proto col 6 == 2) only fight back once hit.
                if (not self.hero_dead and now >= self.grace_until and not mob.get('passive')
                        and math.dist(hero_pos, mob['pos']) <= AGGRO_RADIUS):
                    self.aggro(guid)
                    state = mob.get('ai')
                else:
                    self._roam(guid, mob, now, dt)
                    continue
            if state == 'chase':
                self._chase(guid, mob, hero_pos, now, dt)
            elif state == 'evade':
                home = mob.get('pulled_at') or mob['home']
                # Home itself may be off the mesh: the end of the path home counts too.
                if math.dist(mob['pos'], home) < 0.05 or mob.pop('evaded', False):
                    mob['ai'] = None
                    mob.pop('pulled_at', None)
                    mob['roam_at'] = now + self.rng.uniform(*WANDER_PAUSE)
                    self._stop(guid, mob)
                    mob['hp'] = mob['max_hp']
                    self.s.send(0x009e, world.build_value_update(guid, {ch.F_HP: mob['hp']}))
                else:
                    mob['evaded'] = self._move(guid, mob, home, EVADE_SPEED, dt)
        chasing = any(m.get('ai') == 'chase' for m in self.g.creatures.values())
        if chasing != self.hero_in_combat and not self.hero_dead:
            self.hero_in_combat = chasing
            self.s.send(wire.COMBAT_ON if chasing else wire.COMBAT_OFF, wire.build_unit_only(self.hero()))

    def _walk_leg(self, mob, dt):
        """Advance an idle leg (roam or patrol) by one tick; True on arrival."""
        path = mob.get('roam_path') or [mob['pos'], mob['roam_to']]
        mob['pos'], mob['roam_path'] = navmesh.walk(path, WANDER_SPEED * dt)
        nav = self.nav()
        if nav and len(mob['roam_path']) > 1:
            mob['pos'] = mob['roam_path'][0] = nav.ground(mob['pos'])
        if len(mob['roam_path']) == 1:          # arrived: the client idles on its own
            mob['roam_to'] = mob['roam_path'] = None
            return True
        return False

    def _patrol(self, guid, mob, now, dt):
        points, loop = mob['patrol']
        i = mob.get('patrol_i', 0)
        if mob.get('roam_to') is not None:
            if self._walk_leg(mob, dt):
                mob['roam_at'] = now + points[i][3]
                self._next_point(mob, len(points), loop)
            return
        if now < mob.get('roam_at', 0):
            return
        dest = points[i][:3]
        path = self._path(mob, dest)[:wire.MAX_PATH_POINTS]
        if math.dist(mob['pos'], path[-1]) < WANDER_MIN_STEP:
            mob['roam_at'] = now + max(points[i][3], TICK_SECONDS)
            self._next_point(mob, len(points), loop)
            return
        mob['roam_to'], mob['roam_path'] = path[-1], path
        self._send_path(guid, path, WANDER_SPEED)

    @staticmethod
    def _next_point(mob, count, loop):
        """Next point index: wrap on a loop, turn back at either end of an open route [I]."""
        if count < 2:
            return
        step = mob.get('patrol_dir', 1)
        nxt = mob.get('patrol_i', 0) + step
        if loop:
            nxt %= count
        elif not 0 <= nxt < count:
            step = -step
            nxt = mob['patrol_i'] + step
        mob['patrol_i'], mob['patrol_dir'] = nxt, step

    def _roam(self, guid, mob, now, dt):
        if mob.get('patrol'):
            self._patrol(guid, mob, now, dt)
            return
        radius = mob.get('wander', 0)
        if radius <= 0:
            return
        dest = mob.get('roam_to')
        if dest is not None:
            if self._walk_leg(mob, dt):
                mob['roam_at'] = now + self.rng.uniform(*WANDER_PAUSE)
            return
        if 'roam_at' not in mob:                # first idle tick: stagger the herd
            mob['roam_at'] = now + self.rng.uniform(0, WANDER_PAUSE[1])
        if now < mob['roam_at']:
            return
        home = mob['home']
        angle = self.rng.uniform(0, 2 * math.pi)
        reach = radius * math.sqrt(self.rng.random())   # uniform over the disc
        dest = (home[0] + reach * math.cos(angle), home[1], home[2] + reach * math.sin(angle))
        path = self._path(mob, dest)[:wire.MAX_PATH_POINTS]
        if (math.dist(mob['pos'], path[-1]) < WANDER_MIN_STEP
                or navmesh.path_length(path) > radius * WANDER_DETOUR):
            mob['roam_at'] = now + self.rng.uniform(*WANDER_PAUSE)
            return
        mob['roam_to'], mob['roam_path'] = path[-1], path
        self._send_path(guid, path, WANDER_SPEED)

    def _chase(self, guid, mob, hero_pos, now, dt):
        victim, target_pos, bot = self.victim(mob)
        if victim != mob.get('victim', self.hero()):
            mob['victim'] = victim
            self.s.send(wire.CHANGE_TARGET, wire.build_change_target(guid, victim))
        if ((self.hero_dead and bot is None) or math.dist(mob['pos'], mob.get('pulled_at') or mob['home']) > LEASH_RADIUS
                or math.dist(mob['pos'], target_pos) > LEASH_RADIUS):
            self.evade(guid, mob)
            return
        if self.g.creature_spells.update(guid, mob, victim, target_pos, bot, now):
            return                              # casting (creature_spells.py)
        if math.dist(mob['pos'], target_pos) > MELEE_RANGE:
            # Aim a little inside melee range so the next tick finds it in reach.
            self._move(guid, mob, target_pos, CHASE_SPEED, dt, short=MELEE_RANGE * 0.8)
            mob['moving'] = True
            return
        if mob.get('moving'):
            mob['moving'] = False
            self._stop(guid, mob)
        if now >= mob.get('next_swing', 0):
            mob['next_swing'] = now + mob.get('swing', SWING_SECONDS) * mob.get('swing_scale', 1.0)
            if bot is not None:
                bot.take_swing(guid, mob, self.rng)
            else:
                self.swing(guid, mob)

    def swing(self, guid, mob):
        hero = self.hero()
        fields = self.s.hero_fields
        before = fields.get(ch.F_HP, fields.get(ch.F_MAX_HP, 100))
        result, amount = defend(melee_damage(mob['level'], mob, self.rng), self.s._hero_stats()['attributes'], self.rng)
        from . import hero_buffs
        amount = min(before, hero_buffs.scaled(self.s, 'damage_taken', amount))
        self.s.send(wire.MELEE_RESULT, wire.build_melee_result(guid, hero, result, amount))
        caster = getattr(self.g, 'caster', None)
        if caster is not None and result in AVOIDED:
            caster.proc(AVOIDED[result], target=guid)        # Warpath, Riposte (procs.py)
            from . import power
            caster.gain_power(power.on_avoid(self.s.selected_row['class'] if self.s.selected_row else 0))
        if amount == 0:
            return
        self.s.gm.set_fields({ch.F_HP: before - amount})
        if before - amount <= 0:
            self.hero_died(guid)
        elif caster is not None:
            from . import power                            # morale up, vigor down (power.py)
            klass = self.s.selected_row['class'] if self.s.selected_row else 0
            level = self.s.hero_fields.get(ch.F_LEVEL, 1)
            caster.set_power(power.after_hit_taken(klass, self.s.hero_fields.get(ch.F_RESOURCE, 0), amount, level))
            caster.hurt(guid, amount, 'melee')

    def hero_died(self, killer=0):
        # Leave combat on the client too: without COMBAT_OFF it keeps refusing logout with
        # "Cannot log out during battle" after the hero dies (Mac client, 2026-10-18).
        if self.hero_in_combat:
            self.s.send(wire.COMBAT_OFF, wire.build_unit_only(self.hero()))
        self.hero_dead = True
        self.hero_in_combat = False
        self.death_pos = self.s.hero_pos
        self.s.send(wire.UNIT_DEAD, wire.build_unit_dead(self.hero(), self.s.hero_pos))
        self.forget(self.hero())
        log.info('%s hero died (killer %#x)', self.s.peer, killer)
        self.party_check()

    def party_alive(self):
        """Living party bots of the hero on this map (bots.py)."""
        return [b for b in self.bots().values() if b.alive and b.map_id == self.s.map_id]

    def party_check(self):
        """[I] The hero's death ends the fight only when no party bot is left standing: the
        bots finish it (and a monk bot may resurrect the hero, bots.py), or they wipe too and
        every creature in the fight evades."""
        if not self.hero_dead or self.party_alive():
            return
        for guid, mob in self.g.creatures.items():
            if mob.get('ai') == 'chase':
                self.evade(guid, mob)

    def respawn_point(self):
        """Nearest map_graveyard row on this map to where the hero died, else the start point."""
        near = self.death_pos or self.s.hero_pos
        graves = [g for g in self.g.graveyards if g['map'] == self.s.map_id]
        if graves:
            g = min(graves, key=lambda g: math.dist(near, (g['x'], g['y'], g['z'])))
            return (g['x'], g['y'], g['z'])
        cfg = self.s.cfg
        if self.s.map_id == cfg.spawn_map_id:
            return (cfg.spawn_x, cfg.spawn_y, cfg.spawn_z)
        return self.s.spawn_pos

    def release_soul(self, pos=None, hp_pct=100, mana_pct=100):
        """C2S 0x0501 from DlgRevival: revive at the respawn point with full HP/resource.
        `pos` revives elsewhere (revive here: the place the hero died; a monk bot's Resurrect
        with its Revive effect's HP / resource percentages)."""
        if not self.hero_dead:
            return False
        fields = self.s.hero_fields
        max_hp = max(1, fields.get(ch.F_MAX_HP, 100))
        max_res = fields.get(ch.F_MAX_RESOURCE, 0)
        hp, res = max(1, max_hp * hp_pct // 100), max_res * mana_pct // 100
        pos = pos or self.respawn_point()
        self.hero_dead = False
        self.grace_until = time.monotonic() + REVIVE_GRACE_SECONDS
        self.s.hero_pos = pos
        fields.update({ch.F_HP: hp, ch.F_RESOURCE: res})
        self.s.send(wire.PLAYER_REVIVE, wire.build_player_revive(
            self.hero(), pos, hp, max_hp, res, max_res))
        log.info('%s hero released at %s', self.s.peer, pos)
        return True

    def teleport(self, pos):
        """[I] GM move on the current map. 0x0502 PlayerRevive sets the hero's position (SetPosition
        in HandlePlayerRevive @0x10002050c) and is the one hero-position packet confirmed on the
        client; it is sent with the hero's current HP/resource so nothing else changes."""
        f = self.s.hero_fields
        hp, max_hp = f.get(ch.F_HP, 100), max(1, f.get(ch.F_MAX_HP, 100))
        res, max_res = f.get(ch.F_RESOURCE, 0), f.get(ch.F_MAX_RESOURCE, 0)
        for guid, mob in self.g.creatures.items():
            if mob.get('ai') == 'chase':
                self.evade(guid, mob)
        self.s.hero_pos = tuple(pos)
        self.s.send(wire.PLAYER_REVIVE, wire.build_player_revive(self.hero(), pos, hp, max_hp, res, max_res))
        log.info('%s hero teleported to %s', self.s.peer, pos)

    def revive_here(self):
        """[C] DlgRevival "revive here" sends SendRuneConsumptionRequest 0x002B with u32 type 2
        (SendRuneConsumptionRequest @0x10003f3c0; type seen in a Mac client capture). The dialog
        offers it for 0 runes, so [I] it always succeeds: revive in place via 0x0502. Failure
        replies (0x002C status 2 / sub 3, HandleRuneConsumptionResponse @0x10003f4c8) are unused."""
        return self.release_soul(self.death_pos or self.s.hero_pos)

"""Party bots: server-controlled players that join the hero's group, follow and (combat, next
step) fight beside them. Design ideas from AzerothCore's mod-playerbots (via 0xVe1L/the-lab:
pick a slot by role -> class -> level, bots are teleported to their master) and BloogBot (one
combat routine per class on a shared core); no code is taken from either.

How the client sees a bot [C]:
  * ObjectServer::SpawnUnit @0x10012f848: a 0x0094 whose guid has high word 0x20a and is not the
    hero's own builds a new Player and runs the same LoadFromCreatePacket chain as the hero, so a
    bot is sent with world.build_hero_object_create (the Hero-only tail is simply not read).
  * Moves: 0x0096 ObjectUpdatePosition (protocol/combat.build_creature_move), as for creatures.
  * Group: a bot is a groups.Member, so the party frames, invites and kill sharing just work.

Policy [I]:
  * Seamless dungeons: entering a dungeon (walking in or from the queue, dungeon_queue.py) fills
    the master's group to four with `.bot party` bots at the dungeon's level; those auto bots leave
    again when the master comes out (bots added by hand stay). `.bot auto off` / `on` toggles it.
  * `.bot clear` / `.bot stop`: clear mode. The tank bot (else the first damage bot) pulls the
    nearest hostile creature within PULL_RANGE of the master whenever no fight is on and everyone
    is above REST_BELOW HP; the master only has to keep up (creatures load around the master).
  * `.bot add <warrior|mage|ranger|monk> [name]` (GM) makes a bot of the master's level and race
    with its class's start kit worn; `.bot remove [name|all]`, `.bot list`. At most
    groups.MAX_MEMBERS - 1 bots; they live only while the master is logged in.
  * Bots stand in a fan behind the master (FORMATION) and walk to their spot at run speed once the
    master is more than FOLLOW_SLACK from it, checked every TICK seconds. After a map change or
    dungeon entry they appear beside the master again.
  * Combat (ROUTINES, one per class; spells from the class start kit): a bot attacks the master's
    target once that creature is fighting (it chases the master or was hit), else any creature
    chasing the master within ASSIST_RANGE. It walks into its range (melee or ranged), casts with
    the spell's own cast time and visual (0x024A/0x024B from the bot), and the hit lands through
    Gameplay.hit, so XP, loot and quests work as for the hero's hits. A monk bot first heals the
    master below HEAL_BELOW of max HP. Damage per cast is 8 + 2 x level (the hero's simple
    formula, slightly lower).
  * Threat (combat.py): creatures hit whoever has the most threat. A warrior bot's damage counts
    THREAT_MULT x and it goes after creatures that are hitting someone else first (tanking); heals
    add half their amount to every creature fighting the master.
  * HP and death: a bot has a hero's max HP and defence for its class, level and kit
    (hero_stats.compute); creature swings roll miss/dodge/parry/block like against the hero; HP shows on the bot's bar and party frame. At 0 the bot dies (0x0507 UnitDead), drops
    out of every threat table and stands still; REVIVE_AFTER seconds after the fight ends (no
    creature chasing the master) it gets up with full HP (0x0502 PlayerRevive). The master's own
    death no longer ends the fight while a bot stands: creatures turn on the bots, the bots finish
    the fight, and a monk bot then walks to the body and casts Resurrect (its Revive effect: 50 %
    HP and resource). When the last bot falls too it is a wipe (creatures evade); dead bots get up
    only once the master is alive again.
  * Tactics: the tank taunts (Shield Slap) enemies hitting someone else, the healer first, and
    keeps the morale for it; a damage bot puts one extra add of a 3+ pack to sleep / stuns it
    (Winter Sleep, Shadow Strike) and bots leave it alone; interrupts in creature_spells.bot_react;
    melee damage bots stand behind their target; no walk ends inside an area spell (unsafe).
  * Talents and spells: each bot has a full talent spec for its role and level (bot_talents.py)
    and a priority brain over its whole kit (bot_rotation.py; spells land through bot_spells.py):
    defensives at low HP, group / emergency heals, buffs and DoTs kept up, area spells on packs,
    resource and cooldown management. docs/GAMEPLAY.md "Party bot talents and spells".
  * Orders: follow, stay (hold the place), clear, stop (`.bot ...` or the client-UI menus in
    bot_menu.py: Trade on a bot, Invite, Kick).
"""
import logging
import math
import random
import struct
import time

from . import bot_brain as brain
from . import hero_buffs, power
from . import bot_rotation, bot_spells, bot_talents
from . import groups as gr
from . import bot_gear, hero_stats, server_tables
from . import navmesh, procs
from . import spells as spl
from .protocol import character as ch, world
from .protocol import item as it
from .protocol.combat import (MAX_PATH_POINTS, MELEE_RESULT, UNIT_DEAD, build_creature_move, build_melee_result,
                              build_player_revive, build_unit_dead)
from .protocol import spell as sp
from .protocol import team as tp

log = logging.getLogger(__name__)

BOT_LOW_BASE = 0x7E000000           # [I] bot guids: 0x20a << 32 | BOT_LOW_BASE + n (no DB row)
CLASSES = {'warrior': 1, 'mage': 2, 'ranger': 3, 'monk': 4}
TANK, HEALER = 1, 4
DPS = (2, 3)
# [I] a dungeon group: one tank, one healer, two damage dealers; the master fills one place
ROLE_OF = {1: 'tank', 4: 'healer', 2: 'dps', 3: 'dps'}


def party_for(master_class, present=()):
    """The classes to add so the group is tank + healer + 2 dps, given the master's class and
    the bots already there (warrior tank, monk healer, mage and ranger damage)."""
    want = [TANK, HEALER, *DPS]
    for k in (master_class, *present):
        if k in want:
            want.remove(k)
        elif ROLE_OF.get(k) == 'dps':
            want.remove(next(d for d in DPS if d in want)) if any(d in want for d in DPS) else None
    return want[:3]
# [I] looks: a race from the master's side (Human/Elf, Orc/Undead; Mendel with Mendel), a
# random gender and appearance bytes (fields 34, 35, 36, 37, 79 like a created hero) kept inside
# values every race has art for (8 bodies x 8 faces in texture/avatar, 5 hair styles and 6 hair
# colours seen on live heroes), and a name that fits race and gender.
FACTIONS = ({0, 1}, {2, 3}, {7})
LOOKS = ((1, 8), (1, 8), (1, 5), (1, 6), (1, 1))
NAMES = {
    (0, 0): ('Aldric', 'Bram', 'Cedric', 'Edmund', 'Gareth', 'Hal', 'Roland', 'Tobias'),
    (0, 1): ('Adela', 'Brienne', 'Clara', 'Elinor', 'Greta', 'Isolde', 'Maren', 'Rosalind'),
    (1, 0): ('Aelar', 'Caelum', 'Elandor', 'Faelar', 'Ithil', 'Lorien', 'Saelis', 'Thalion'),
    (1, 1): ('Aerith', 'Elowen', 'Ilyana', 'Lirael', 'Mirabel', 'Nymeria', 'Sylvi', 'Thalia'),
    (2, 0): ('Durgash', 'Grukk', 'Korgath', 'Morgash', 'Rokhar', 'Thrag', 'Urzog', 'Zugdar'),
    (2, 1): ('Agra', 'Druka', 'Garna', 'Kezra', 'Murla', 'Shagra', 'Urga', 'Zarna'),
    (3, 0): ('Corvin', 'Dravek', 'Malric', 'Morten', 'Sevrin', 'Vorath', 'Wendel', 'Yorick'),
    (3, 1): ('Ashra', 'Calyx', 'Morwen', 'Nyx', 'Sable', 'Vesna', 'Wraith', 'Zelda'),
    (7, 0): ('Bao', 'Jin', 'Kai', 'Long', 'Ming', 'Shen', 'Tao', 'Wen'),
    (7, 1): ('Ai', 'Hua', 'Lan', 'Lian', 'Mei', 'Ning', 'Xia', 'Yue'),
}
TICK = 0.5
FOLLOW_SLACK = 2.5                  # metres off its spot before a bot walks
FORMATION = ((-2.5, -2.0), (2.5, -2.0), (0.0, -4.0))    # (right, forward) metres per bot slot
ASSIST_RANGE = 30.0                 # [I] metres from the master
HEAL_BELOW = 0.7                    # [I] simple routine: the monk heals the master under 70 % HP
# Heal thresholds from mod-playerbots' playerbots.conf.dist (CriticalHealth 25, LowHealth 45,
# MediumHealth 65, AlmostFullHealth 85; numbers only, GPL-2 project, no code taken):
CRITICAL, LOW, MEDIUM, ALMOST_FULL = 0.25, 0.45, 0.65, 0.85
MELEE, RANGED = 2.2, 16.0           # [I] attack ranges in metres
# class -> (attack spell, range, heal spell or 0)  [C data] start-kit spells (player_create)
ROUTINES = {1: (10258, MELEE, 0),          # Warrior: Swift Strike
            2: (10000, RANGED, 0),         # Mage: Fireball (2.5 s cast)
            3: (10716, RANGED, 0),         # Ranger: Rapid Shot
            4: (10588, RANGED, 10473)}     # Monk: Arrow of Faith; Rapid Healing
GLOBAL_COOLDOWN = 1.5               # [I] seconds between a bot's casts
AREA_COUNT = 3                      # [I] enemies inside an area spell before a dps uses it
PULL_RANGE = 40.0                   # [I] clear mode: pull creatures this close to the master
PULL_REACH = 20.0                   # [I] the tank pulls from this far (taunt / charge range)
PACK_RADIUS = 10.0                  # [I] creatures this close to the pulled one come along
REST_BELOW = 0.6                    # [I] clear mode: wait for everyone above 60 % HP
THREAT_MULT = {1: 3.0}              # [I] warrior bots hold aggro
HEAL_THREAT = 0.5                   # [I] threat per point healed, on every creature in the fight
REVIVE_AFTER = 10.0                 # [I] seconds out of combat before a dead bot gets up
# Mana and resting [I]: costs as the hero's spells (col 41 in the spell's power type); regen as the
# hero's (power.py: vigor, morale from fighting, mana by combat state). After a fight a
# bot under REST_HP / REST_MANA sits down (0x0503 stand state SIT) and gets REST_RATE of its max
# back per second until REST_UNTIL, standing up early when its master walks on.
REST_HP, REST_MANA, REST_UNTIL, REST_RATE = 0.5, 0.4, 0.95, 0.05
REST_LEAVE = 8.0                    # metres the master may walk away before a resting bot follows
SIT, STAND = 1, 0                   # stand states [I values]
UPDATE_EVERY = 2.0                  # seconds between resource updates to the client
# Potions [I]: in a fight a bot under POTION_HP drinks its best healing potion (bot_brain.
# best_potion), a caster under POTION_MANA its best mana potion; POTION_COOLDOWN between drinks.
POTION_HP, POTION_MANA, POTION_COOLDOWN = 0.3, 0.2, 60.0
# Positioning [I]: ranged bots stand RANGED_STAND metres from their target on their master's side,
# fanned out by SPREAD degrees per slot so one area spell does not catch them all.
RANGED_STAND, SPREAD = 12.0, 35.0
SNAP_CLIMB = 15.0                   # [I] metres above/below the mesh a bot position is snapped from
# Crowd control and taunts [I]: with CONTROL_PACK+ awake enemies in the fight a damage bot puts
# one extra add (not the tank's or the master's target) to sleep / stuns it with its longest
# control spell (bot_brain 'control': Winter Sleep, Shadow Strike), one add per bot at a time;
# bots leave controlled adds alone while others are awake. The tank taunts (Shield Slap's Threat
# effect) an enemy hitting anyone else, the healer first: its threat becomes TAUNT_OVER x the top.
CONTROL_PACK = 3
TAUNT_OVER = 1.3
# Melee damage bots stand behind their target (out of frontal cleaves): they move once they are
# in its front half, to BEHIND x melee range straight behind it (the target faces its victim).
BEHIND = 0.7


def build_move_info(guid, pos, facing, motion=None):
    """S2C 0x0223..0x022c body (HandlePlayerMovement @0x100062a80, MoveInfo::init) as a hero's
    own client writes it [C data, captures]: u64 guid, f32 x/y/z, f32 facing, u32 0, u8 moving,
    then when moving f32 speed and the f32 x/y/z direction (unit vector, y 0)."""
    body = struct.pack('<Q4fIB', guid, *pos, facing, 0, 1 if motion else 0)
    return body + struct.pack('<4f', *motion) if motion else body


def facing_of(dx, dz):
    """MoveInfo facing for a run along world (dx, dz) [C data: the hero's own runs; the
    direction field is world space, facing 0 runs towards -z, (-0.50, -0.87) is -0.56 and
    (0.17, -0.99) is 0.23]."""
    return math.atan2(dx, -dz)


def controlled(mob):
    """A creature a bot holds in crowd control (asleep / stunned) right now."""
    return bool(mob.get('cc_by')) and mob.get('cc_until', 0) > time.monotonic()


def threat_mult(bot):
    return THREAT_MULT.get(bot.klass, 1.0) if bot is not None else 1.0


def look(master_race, rng):
    """(race, gender, five appearance bytes) for a bot on the master's side."""
    side = next((f for f in FACTIONS if master_race in f), {master_race})
    race = rng.choice(sorted(side))
    return race, rng.randint(0, 1), tuple(rng.randint(lo, hi) for lo, hi in LOOKS)


def bot_guid(serial):
    return (0x20a << 32) | (BOT_LOW_BASE + serial)


def is_bot_guid(guid):
    return guid >> 32 == 0x20a and guid & 0xffffffff >= BOT_LOW_BASE


class Bot(gr.Member):
    def __init__(self, master, serial, klass, name, level=None):
        self.master = master                # WorldSession
        self.guid = bot_guid(serial)
        self.name = name
        self.klass = klass
        row = master.selected_row
        self.race, self.gender, self.looks = look(row['race'], random.Random(serial * 7919 + row['race']))
        self.cooldowns = {}             # spell id -> monotonic ready time
        self.setup(level or brain.place_level(master))
        self.slot = 0
        self.pos = tuple(master.hero_pos)
        self.map_id = master.map_id
        self.shown = False
        self.auto = False               # added on dungeon entry; leaves when the master leaves
        self.dead_since = None          # loop time it died, None while alive
        self.calm_since = None          # loop time its master's fight ended

    def setup(self, level):
        """Level, gear, stats and spellbook (bot_brain.py) for `level`."""
        self.level = max(1, min(brain.LEVEL_CAP, level))
        catalog = getattr(self.master.server, 'item_catalog', {})
        self.auto_worn = brain.best_gear(catalog, self.klass, self.level, self.name) or self.wear()
        # the master's gifts over its own pick (bot_gear.py: given through the trade window)
        self.worn, prefixes = bot_gear.dress(self, self.auto_worn)
        kit = server_tables.player_create(server_tables.load_server_tables(self.master.server), self.race, self.klass)
        # the same formulas as a hero of this class, level and gear (hero_stats.py)
        self.stats = hero_stats.compute(self.klass, self.level, {slot: raw for slot, (_, raw) in self.worn.items()},
                                        start=kit['stats'] if kit else None, extra_stats=prefixes)
        game = self.master.gameplay
        book = game.book if game is not None else None
        # a full talent spec for its role and level (bot_talents.py): its spell lines join the kit,
        # its spell modifiers change the bot's spells, its attribute auras its stats
        self.role = bot_talents.role_of(self.klass)
        self.talents = bot_talents.spec(book, self.klass, self.level, self.role) if book else {}
        # item set bonuses (hero_buffs.set_bonus_spells): passives like the talents'
        sets = hero_buffs.set_bonus_spells(book, [raw for _, raw in self.worn.values()])
        self.talent_mods = (bot_talents.modifiers(book, self.talents) if book else []) + hero_buffs.set_modifiers(sets)
        self.stats['level'] = self.level
        passive = bot_talents.passive_spells(book, self.talents) + sets if book else []
        self.talent_extra = bot_talents.apply_stats(self.stats, bot_talents.attribute_effects(passive) if book else [])
        self.passive_procs = procs.of(passive)        # set bonus / talent procs (procs.py, bot_spells.proc)
        self.base_stats = {k: (list(v) if k == 'attributes' else v) for k, v in self.stats.items()}
        self.buffs = {}
        self.stacks = {}                # spell id -> (expiry, count) of its stacking buffs
        self.proc_ready = {}
        self.shield = 0
        self.max_hp = self.hp = self.stats['max_hp']
        self.max_mana = self.mana = max(1, self.stats.get('max_resource', 100))
        a = self.stats['attributes']
        weapon = (a[hero_stats.MH_MIN] + a[hero_stats.MH_MAX]) / 2 or brain.WEAPON_GUESS
        self.book = brain.sort_spells(book, self.klass, self.level, self.talents, self.role, weapon)

    @property
    def alive(self):
        return self.dead_since is None

    # -- groups.Member ------------------------------------------------------------
    @property
    def online(self):
        return self.master is not None and self.master.world_ready

    def info(self):
        x, y, z = self.pos
        return tp.Member(self.guid, self.name, race=self.race, klass=self.klass, gender=self.gender,
                         level=self.level, hp_pct=max(0, min(100, round(100 * self.hp / self.max_hp))),
                         power_pct=max(0, min(100, round(100 * self.mana / self.max_mana))), online=self.online, map_id=self.map_id or 0,
                         instance=gr.instance_id(self.master) if self.master else 0, x=x, y=y, z=z)

    def same_place(self, other):
        return (self.online and other.online and isinstance(other, gr.PlayerMember)
                and other.s is self.master and math.dist(self.pos, other.s.hero_pos) <= gr.SHARE_RANGE)

    # -- the client's view --------------------------------------------------------
    def equipment(self):
        return it.equip_block(self.worn)

    def wear(self):
        """slot -> (entry, raw): the class start kit's equippable items (no catalog match)."""
        kit = server_tables.player_create(server_tables.load_server_tables(self.master.server),
                                          self.race, self.klass) or {}
        catalog = getattr(self.master.server, 'item_catalog', {})
        worn = {}
        for entry, _count in kit.get('items', ()):
            raw = (catalog.get(entry) or {}).get('raw') or {}
            if not it.can_equip(raw):
                continue
            slot = it.equip_slot_for(raw, set(worn))
            if slot is not None:
                worn[slot] = (entry, raw)
        return worn

    def fields(self):
        f = {ch.F_LEVEL: self.level, ch.F_GENDER: self.gender, ch.F_RACE: self.race,
             ch.F_CLASS: self.klass, ch.F_DISPLAY_ID: ch.player_display_id(self.race, self.gender),
             ch.F_HP: self.hp, ch.F_MAX_HP: self.max_hp, ch.F_RESOURCE: int(self.mana),
             ch.F_MAX_RESOURCE: self.max_mana,
             ch.F_WALK_SPEED: ch.f32_bits(self.master.cfg.walk_speed),
             ch.F_RUN_SPEED: ch.f32_bits(self.master.cfg.run_speed)}
        f.update(zip(ch.F_APPEARANCE, self.looks))
        return f

    def show(self):
        from .guilds import tag
        s = self.master
        self.map_id = s.map_id
        s.send(0x0094, world.build_hero_object_create(
            self.guid, s.map_id, *self.pos, name=self.name, fields=self.fields(), equip=self.equipment(),
            instance=gr.instance_id(s), guild_name=tag(s)[1]))     # the master's guild (guilds.py)
        self.shown = True

    def hide(self):
        self.stop_walk()
        if self.shown and self.online:
            self.master.send(0x009c, it.build_object_remove(self.guid))
        self.shown = False

    def spot(self):
        """Where this bot should stand: its FORMATION slot behind the master's facing [I]. In a
        narrow corridor the slot can fall inside a wall: then the nearest navmesh point to it,
        else straight behind the master."""
        s = self.master
        x, y, z = s.hero_pos
        fx, fz = getattr(s, 'hero_facing', (0.0, 1.0))
        right, forward = FORMATION[self.slot % len(FORMATION)]
        # right-hand vector of facing (fx, fz) is (fz, -fx)
        spot = (x + right * fz + forward * fx, y, z - right * fx + forward * fz)
        nav = self.nav()
        if nav is None:
            return spot
        hit = nav.find_poly(spot, reach=2.0, climb=SNAP_CLIMB)
        if hit is not None:
            return hit[1]
        behind = (x + forward * fx, y, z + forward * fz)
        hit = nav.find_poly(behind, reach=2.0, climb=SNAP_CLIMB)
        return hit[1] if hit is not None else self.snap(s.hero_pos)

    def snap(self, pos, nav=None):
        """pos on the navmesh (some arrival points, e.g. dungeon entries, float metres above the
        floor), unchanged where there is no mesh near it."""
        nav = nav or self.nav()
        hit = nav.find_poly(pos, reach=4.0, climb=SNAP_CLIMB) if nav is not None else None
        return hit[1] if hit is not None else tuple(pos)

    def nav(self):
        """The master's map navmesh (navmesh.py, as creatures path with), or None."""
        game = self.master.gameplay if self.master is not None else None
        try:
            return game.combat.nav() if game is not None else None
        except Exception:                      # fixtures without data paths
            return None

    def route(self, goal, short=0.0):
        """[pos, corner, ..., end] on the navmesh to `goal`, stopping `short` before it; the
        straight line where the map has no navmesh or no path is found."""
        nav = self.nav()
        start = self.where()                  # mid-walk: from where the client shows the bot
        path = None
        if nav is not None:
            start, goal = self.snap(start, nav), self.snap(goal, nav)
            path = nav.find_path(start, goal)
        if not path or len(path) < 2:
            path = [tuple(start), tuple(goal)]
        if short:
            path = navmesh.trim_end(path, short)
        if len(path) > MAX_PATH_POINTS:
            path = path[:MAX_PATH_POINTS]
        return path

    walk_timer = None
    facing = 0.0

    def move_along(self, path, speed):
        """Walk the path as a player runs (MoveInfo, build_move_info): one 0x0223 per leg, then
        0x0224 stop at the end; the client's Player::PredictMove animates it. The end is the
        bot's place for the server at once."""
        self.stop_walk()
        points = [tuple(p) for p in path]
        self.walking = (points, time.monotonic(), speed)
        self.leg(points, 0, speed)
        self.pos = points[-1]
        return navmesh.path_length(points)

    walking = None                  # (points, start time, speed) of the walk under way

    def where(self):
        """Where the client shows the bot now: along its walk, else its place."""
        if self.walking is None:
            return self.pos
        points, start, speed = self.walking
        here, rest = navmesh.walk(points, speed * (time.monotonic() - start))
        if len(rest) <= 1:
            self.walking = None
            return self.pos
        return tuple(here)

    def leg(self, points, i, speed):
        self.walk_timer = None
        if not (self.online and self.shown):
            return
        while i < len(points) - 1 and math.dist(points[i], points[i + 1]) < 0.05:
            i += 1
        if i >= len(points) - 1:
            # standing: face the way the master faces (its own MoveInfo value, session.py)
            self.facing = getattr(self.master, 'hero_orientation', self.facing)
            self.master.send(0x0224, build_move_info(self.guid, points[-1], self.facing))
            return
        a, b = points[i], points[i + 1]
        d = math.dist(a, b)
        dx, dz = (b[0] - a[0]) / d, (b[2] - a[2]) / d
        self.facing = facing_of(dx, dz)
        self.master.send(0x0223, build_move_info(self.guid, a, self.facing, (speed, dx, 0.0, dz)))
        self.walk_timer = self.master.server.loop.call_later(d / max(speed, 0.1), self.leg, points, i + 1, speed)

    def stop_walk(self):
        if self.walk_timer is not None:
            self.walk_timer.cancel()
            self.walk_timer = None
        self.walking = None

    # -- combat -------------------------------------------------------------------
    casting = False
    ready_at = 0.0

    def game(self):
        """The master's gameplay while it can fight beside the master: also while the master
        lies dead, as long as the fight goes on (the bots finish it, or wipe)."""
        g = self.master.gameplay if self.online else None
        return g if g is not None and not g.closed else None

    target = 0                      # the creature this bot last attacked

    def enemy(self, game):
        """The master's target once it fights, else the nearest creature chasing the master.
        A warrior first goes for the nearest creature that is hitting someone else. Adds a bot
        put under crowd control are left alone while another enemy is awake."""
        mobs = game.creatures
        awake = {g: m for g, m in mobs.items() if m.get('ai') == 'chase' and m['hp'] > 0 and not controlled(m)}
        if not awake:
            awake = {g: m for g, m in mobs.items() if m.get('ai') == 'chase' and m['hp'] > 0}
        hero = self.master.hero_pos
        if self.klass == 1:
            loose = [(math.dist(m['pos'], self.pos), g) for g, m in awake.items()
                     if m.get('victim', 0) != self.guid and math.dist(m['pos'], hero) <= ASSIST_RANGE]
            if loose:
                return min(loose)[1]
        if game.target in awake:
            return game.target
        chasing = [(math.dist(m['pos'], hero), g) for g, m in awake.items() if math.dist(m['pos'], hero) <= ASSIST_RANGE]
        return min(chasing)[1] if chasing else 0

    def spell(self, entry):
        info = self.master.gameplay.spells.get(entry) or {}
        row = info.get('raw') or {}
        return (max(0, min(5000, int(row.get('16', 0) or 0))), info.get('visual_id', 0),
                float(row.get('39', 0) or 0))

    def cast(self, entry, target, point, done):
        duration, visual, speed = self.spell(entry)
        s = self.master
        s.send(0x024a, sp.build_spell_start(self.guid, entry, duration, visual, target, point))
        self.casting = True

        def complete():
            self.casting = False
            self.ready_at = time.monotonic() + GLOBAL_COOLDOWN
            game = self.game()
            if game is None or (target != ch.wire_guid(s.selected_guid) and target not in game.creatures):
                return
            s.send(0x024b, sp.build_spell_go(self.guid, entry, visual, target, point, speed))
            delay = math.dist(self.pos, point) / speed if speed > 0 else 0
            if delay > 0:
                s.server.loop.call_later(min(delay, 3.0), done, game)
            else:
                done(game)
        s.server.loop.call_later(duration / 1000, complete) if duration else complete()

    # -- smart casting (bot_brain spellbook) --------------------------------------
    def party(self):
        """(guid, hp, max hp, position, bot or None) for the master and its living bots."""
        s, f = self.master, self.master.hero_fields
        game = s.gameplay
        dead = game is not None and game.combat.hero_dead
        out = [] if dead else [(ch.wire_guid(s.selected_guid), f.get(ch.F_HP, 0), f.get(ch.F_MAX_HP, 1) or 1, s.hero_pos, None)]
        for b in Bots.of(s.server).mine(s):
            if b.alive and b.map_id == s.map_id:
                out.append((b.guid, b.hp, b.max_hp, b.pos, b))
        return out

    def ready(self, spell, now):
        return self.cooldowns.get(spell.id, 0) <= now and bot_spells.cost_of(self, spell) <= self.mana

    def affordable(self, spell, now):
        """ready, and for the tank: its attacks leave the morale its next taunt needs [I]."""
        if not self.ready(spell, now):
            return False
        taunts = [s for s in self.book.get('taunt', ()) if s is not spell]
        if self.klass != TANK or not taunts or not spell.cost:
            return True
        reserve = min(bot_spells.cost_of(self, s) for s in taunts)
        return self.mana - bot_spells.cost_of(self, spell) >= reserve

    def reach(self, spell):
        return min(spell.range, RANGED) if spell.range else MELEE

    def roll(self, spell, rng=random):
        """[I] Immediate value of the spell's damage/heal effects, as the hero's (spellcast.py):
        base + rand, weapon effects from the bot's weapon damage, AP effects from its AP."""
        a = self.stats['attributes']
        total = 0
        for e in spell.effects:
            if e.aura == 0 and e.type in spl.WEAPON_EFFECTS:
                lo, hi = a[hero_stats.MH_MIN], a[hero_stats.MH_MAX]
                total += rng.randint(min(lo, hi), max(lo, hi)) * (e.misc or 100) / 100 + e.base
            elif e.aura == 0 and e.type == spl.E_AP_DAMAGE:
                total += a[hero_stats.ATTACK_POWER] * e.base / 100
            elif (e.aura == 0 and e.type in brain.DAMAGE_TYPES) or brain.is_heal(e):
                from .spellcast import power_bonus
                total += e.base + (rng.randint(0, e.rand) if e.rand > 0 else 0) + power_bonus(spell, e, a)
        return max(1, int(total))

    def cast_spell(self, spell, target, point, done):
        """Cast with the spell's cost, cast time and cooldown after talent and buff modifiers."""
        now = time.monotonic()
        self.cooldowns[spell.id] = now + bot_spells.cooldown_of(self, spell) / 1000
        cost = bot_spells.cost_of(self, spell)
        if cost:
            self.set_mana(self.mana - cost)
        s = self.master
        duration = max(0, min(5000, bot_spells.cast_ms_of(self, spell)))
        s.send(0x024a, sp.build_spell_start(self.guid, spell.id, duration, spell.visual, target, point))
        self.casting = True

        def complete():
            self.casting = False
            self.ready_at = time.monotonic() + max(spell.gcd, 1000) / 1000
            game = self.game()
            if game is None or not self.alive:
                return
            s.send(0x024b, sp.build_spell_go(self.guid, spell.id, spell.visual, target, point, spell.speed))
            delay = math.dist(self.pos, point) / spell.speed if spell.speed > 0 else 0
            if delay > 0:
                s.server.loop.call_later(min(delay, 3.0), done, game)
            else:
                done(game)
        s.server.loop.call_later(duration / 1000, complete) if duration else complete()

    def heal_unit(self, game, spell, unit, amount):
        hero = ch.wire_guid(self.master.selected_guid)
        if unit == hero:
            game.heal_hero(spell.id, amount, healer=self.guid)
        else:
            bot = next((b for b in Bots.of(self.master.server).mine(self.master) if b.guid == unit), None)
            if bot is None or not bot.alive:
                return
            before = bot.hp
            bot.set_hp(bot.hp + round(amount * (100 + bot.taken('healing_taken')) / 100))
            self.master.send(0x0256, sp.build_spell_damage_log(self.guid, bot.guid, spell.id, sp.DAMAGE_HEAL,
                                                               bot.hp - before, hero))
        for guid, mob in game.creatures.items():
            if mob.get('ai') == 'chase':
                game.combat.add_threat(guid, self.guid, amount * HEAL_THREAT)

    def try_heal(self, now, idle=False):
        """Healer: the heal part of the priority brain (bot_rotation.heal)."""
        game = self.game()
        return game is not None and bot_rotation.heal(self, game, now, idle)

    def try_attack(self, game, now):
        """The attack part of the priority brain (bot_rotation.attack)."""
        return bot_rotation.attack(self, game, now)

    # -- buffs, talents and spell effects (bot_spells.py, bot_talents.py) ----------------
    role = 'dps'
    talents = {}
    talent_mods = ()
    talent_extra = {}
    buffs = {}
    stacks = {}
    passive_procs = ()
    proc_ready = {}
    shield = 0
    enchant = None

    def modifiers(self):
        """Spell modifiers: the talents' and those of running buffs (Skyfire)."""
        now = time.monotonic()
        mods = list(self.talent_mods)
        for spell_id, (expiry, auras, spell) in self.buffs.items():
            if expiry > now:
                mods.extend(spl.modifiers_of(spell))
        return mods

    def mates(self):
        return Bots.of(self.master.server).mine(self.master)

    def hero_auras(self):
        """spell id -> expiry of the bots' buffs on the master."""
        return Bots.of(self.master.server).hero_auras.setdefault(ch.wire_guid(self.master.selected_guid), {})

    def has_buff(self, spell_id):
        return self.buffs.get(spell_id, (0,))[0] > time.monotonic()

    def add_buff(self, spell, auras, until):
        self.buffs = dict(self.buffs)
        self.buffs[spell.id] = (until, auras, spell)
        for e in auras:
            if e.type == brain.A_ABSORB:
                self.shield = max(self.shield, e.base)
        self.restat()

    def remove_buff(self, spell_id):
        """Dispelled before its time (procs.py: Flame and Frost on a spell crit)."""
        if spell_id in self.buffs:
            self.buffs = {k: v for k, v in self.buffs.items() if k != spell_id}
            self.stacks.pop(spell_id, None)
            self.restat()
            return True
        return False

    def drop_buff(self, spell_id):
        if spell_id in self.buffs and self.buffs[spell_id][0] <= time.monotonic() + 0.05:
            self.buffs = {k: v for k, v in self.buffs.items() if k != spell_id}
            if not any(e.type == brain.A_ABSORB for _t, auras, _s in self.buffs.values() for e in auras):
                self.shield = 0
            self.restat()

    def restat(self):
        """Stats = the talented base + the running buffs' attribute auras (bot_talents)."""
        stats = {k: (list(v) if k == 'attributes' else v) for k, v in self.base_stats.items()}
        now = time.monotonic()
        effects = []
        for expiry, auras, spell in self.buffs.values():
            if expiry > now:
                effects += bot_talents.attribute_effects([spl.Spell(id=spell.id, name=spell.name, effects=auras)])
        extra = bot_talents.apply_stats(stats, effects)
        self.buff_extra = extra
        self.stats = stats
        if stats['max_hp'] != self.max_hp:
            gain = stats['max_hp'] - self.max_hp
            self.max_hp = stats['max_hp']
            self.set_hp(max(1, self.hp + max(0, gain)) if self.alive else 0)

    buff_extra = {}

    def taken(self, kind):
        """Damage / healing taken in % from talents and buffs (Guardian Stance, Vigor)."""
        return self.talent_extra.get(kind, 0) + self.buff_extra.get(kind, 0)

    def invincible(self):
        now = time.monotonic()
        return any(expiry > now and any(e.type == brain.A_INVINCIBLE for e in auras)
                   for expiry, auras, _s in self.buffs.values())

    def mitigate(self, amount, physical=True):
        """A hit after invincibility, damage-taken auras (Rampart's Extra Physics Damage for
        physical hits) and an absorb shield (Energy Field)."""
        if self.invincible():
            return 0
        pct = self.taken('damage_taken')
        if physical:
            now = time.monotonic()
            pct += sum(e.base for expiry, auras, _s in self.buffs.values() if expiry > now
                       for e in auras if e.type == brain.A_EXTRA_PHYSICAL)
        amount = max(0, round(amount * max(0, 100 + pct) / 100))
        if self.shield > 0 and amount > 0:
            soak = min(self.shield, amount)
            self.shield -= soak
            amount -= soak
        return amount

    def later(self, delay, fn):
        """Run fn(game) after `delay` seconds while the bot and its master's game are still on."""
        def run():
            game = self.game()
            if game is not None and self.alive:
                fn(game)
        self.master.server.loop.call_later(delay, run)

    def note(self, spell, why):
        log.info('%s bot %s casts %s: %s', self.master.peer, self.name, spell.name, why)

    def approach(self, goal, reach, game=None, mob=None):
        """Melee: walk up to the target (a damage bot to its back, behind_spot). Ranged: to this
        bot's stand spot (stand_spot)."""
        if reach <= MELEE * 1.5:
            behind = self.behind_spot(game, mob, reach, always=True) if mob is not None else None
            return self.walk(behind) if behind is not None else self.walk(goal, reach * 0.8)
        self.walk(self.stand_spot(goal, reach))

    def behind_spot(self, game, mob, reach, always=False):
        """For a melee damage bot: the spot BEHIND x reach straight behind `mob` (it faces its
        victim) when this bot stands in its front half (or `always`); None when it is already
        behind, is a tank, fights at range, or the creature is hitting this very bot."""
        if self.klass == TANK or reach > MELEE * 1.5 or game is None:
            return None
        victim, vpos, _bot = game.combat.victim(mob)
        if victim == self.guid:
            return None
        fx, fz = mob['pos'][0] - vpos[0], mob['pos'][2] - vpos[2]      # victim -> creature
        norm = math.hypot(fx, fz)
        if norm < 0.3:
            return None                          # on top of its victim: no front to speak of
        fx, fz = fx / norm, fz / norm
        bx, bz = self.pos[0] - mob['pos'][0], self.pos[2] - mob['pos'][2]
        if not always and bx * fx + bz * fz >= 0:
            return None                          # already in its back half
        d = reach * BEHIND
        return (mob['pos'][0] + fx * d, mob['pos'][1], mob['pos'][2] + fz * d)

    def stand_spot(self, goal, reach):
        """RANGED_STAND (or less, inside `reach`) from `goal` towards the master, turned by
        SPREAD degrees per slot (0, +1, -1, +2 ...)."""
        hx, _hy, hz = self.master.hero_pos
        dx, dz = hx - goal[0], hz - goal[2]
        norm = math.hypot(dx, dz)
        if norm < 0.5:                                  # the master stands on it: use the bot's side
            dx, dz = self.pos[0] - goal[0], self.pos[2] - goal[2]
            norm = math.hypot(dx, dz) or 1.0
        step = (self.slot + 1) // 2 * (1 if self.slot % 2 else -1)
        angle = math.radians(SPREAD * step)
        ux, uz = dx / norm, dz / norm
        rx, rz = ux * math.cos(angle) - uz * math.sin(angle), ux * math.sin(angle) + uz * math.cos(angle)
        d = min(RANGED_STAND, reach * 0.8)
        return (goal[0] + rx * d, goal[1], goal[2] + rz * d)

    def puller(self):
        """Clear mode: is this the bot that pulls (the tank bot, else the first damage bot)?"""
        mine = [b for b in Bots.of(self.master.server).mine(self.master) if b.alive]
        tanks = [b for b in mine if b.klass == TANK]
        dps = [b for b in mine if b.klass != HEALER]
        return (tanks or dps or [None])[0] is self

    def pull(self, game):
        """Clear mode, the tank leads: once the fight is over and everyone has rested, walk (on the
        navmesh) towards the nearest pack within PULL_RANGE of the master, and from PULL_REACH
        pull it: every hostile creature within PACK_RADIUS of the target aggroes on the tank."""
        if game.combat.hero_dead or any(m.get('ai') == 'chase' for m in game.creatures.values()):
            return False
        if any(p[1] < REST_BELOW * p[2] for p in self.party()):
            return False                      # rest: the healer tops up meanwhile
        if any(b.resting for b in Bots.of(self.master.server).mine(self.master)):
            return False                      # someone is sitting down to drink
        hero = self.master.hero_pos

        def hostile(m):
            return (m['hp'] > 0 and not m.get('passive') and not game.is_dummy(m)
                    and m.get('ai') != 'evade')
        targets = [(math.dist(m['pos'], self.pos), g) for g, m in game.creatures.items()
                   if hostile(m) and math.dist(m['pos'], hero) <= PULL_RANGE]
        if not targets:
            return False
        target = min(targets)[1]
        mob = game.creatures[target]
        if math.dist(self.pos, mob['pos']) > PULL_REACH:
            self.walk(mob['pos'], PULL_REACH * 0.8)      # lead the way to the pack
            return True
        pack = [g for g, m in game.creatures.items()
                if hostile(m) and math.dist(m['pos'], mob['pos']) <= PACK_RADIUS]
        for g in pack:
            game.combat.aggro(g)
            game.combat.add_threat(g, self.guid, 1)
        log.info('%s bot %s pulls %s (%d in the pack)', self.master.peer, self.name, mob['name'], len(pack))
        return True

    def fighting(self, game):
        return {g: m for g, m in game.creatures.items() if m.get('ai') == 'chase' and m['hp'] > 0}

    def try_taunt(self, game, now):
        """Tank: taunt an enemy that hits someone else (the healer first, then the nearest)."""
        spell = next((s for s in self.book.get('taunt', ()) if self.ready(s, now)), None)
        if spell is None:
            return False
        mine = {b.guid: b for b in Bots.of(self.master.server).mine(self.master)}
        hero = self.master.hero_pos
        loose = []
        for g, m in self.fighting(game).items():
            victim = m.get('victim')
            if victim in (None, self.guid) or controlled(m) or math.dist(m['pos'], hero) > ASSIST_RANGE:
                continue
            on_healer = victim in mine and mine[victim].klass == HEALER
            loose.append((not on_healer, math.dist(m['pos'], self.pos), g))
        if not loose:
            return False
        target = min(loose)[2]
        mob = game.creatures[target]
        if math.dist(self.pos, mob['pos']) > self.reach(spell):
            self.walk(mob['pos'], self.reach(spell) * 0.8)
            return True
        amount = self.roll(spell)

        def done(g):
            m = g.creatures.get(target)
            if m is None:
                return
            threat = m.setdefault('threat', {})
            threat[self.guid] = max(threat.values(), default=0) * TAUNT_OVER + amount
            g.hit(spell.id, target, amount, attacker=self.guid)
            log.info('%s bot %s taunts %s', self.master.peer, self.name, m['name'])
        self.target = target
        self.cast_spell(spell, target, mob['pos'], done)
        return True

    def try_control(self, game, now):
        """Damage bot: with CONTROL_PACK+ awake enemies, sleep / stun one extra add."""
        if self.klass in (TANK, HEALER):
            return False
        spells = [s for s in self.book.get('control', ()) if self.ready(s, now)]
        fighting = self.fighting(game)
        awake = {g: m for g, m in fighting.items() if not controlled(m)}
        if not spells or len(awake) < CONTROL_PACK:
            return False
        if any(m.get('cc_by') == self.guid and controlled(m) for m in fighting.values()):
            return False                          # one add at a time
        tank = next((b for b in Bots.of(self.master.server).mine(self.master) if b.klass == TANK and b.alive), None)
        busy = {game.target, tank.target if tank else 0}
        hero = self.master.hero_pos
        adds = [(-m['hp'], g) for g, m in awake.items()
                if g not in busy and not m.get('cast') and math.dist(m['pos'], hero) <= ASSIST_RANGE]
        if not adds:
            return False
        target = min(adds)[1]
        mob = game.creatures[target]
        spell = spells[0]
        if math.dist(self.pos, mob['pos']) > self.reach(spell):
            self.approach(mob['pos'], self.reach(spell), game, mob)
            return True
        ms = brain.control_ms(game.book, spell) if game.book else spell.aura_ms

        def done(g):
            m = g.creatures.get(target)
            if m is None:
                return
            m['cc_until'] = max(m.get('cc_until', 0), time.monotonic() + ms / 1000)
            m['cc_by'] = self.guid
            g.creature_spells.interrupt(target, m, by=self.guid)
            self.master.send(0x02b6, sp.build_aura_add(target, self.guid, spell.id, spell.visual, ms, ms, True))
            log.info('%s bot %s controls %s with %s (%d ms)', self.master.peer, self.name, m['name'], spell.name, ms)
        self.cast_spell(spell, target, mob['pos'], done)
        return True

    def try_resurrect(self, game, now):
        """Monk: the master lies dead and the fight is over: walk to the body and Resurrect it
        (the spell's Revive effect: base % HP, misc % resource)."""
        if not game.combat.hero_dead or self.fighting(game):
            return False
        spell = next((s for s in self.book.get('resurrect', ()) if self.ready(s, now)), None)
        if spell is None:
            return False
        body = game.combat.death_pos or self.master.hero_pos
        reach = min(spell.range or RANGED, RANGED)
        if math.dist(self.pos, body) > reach:
            self.walk(body, reach * 0.8)
            return True
        effect = next(e for e in spell.effects if e.aura == 0 and e.type == brain.E_REVIVE)
        hero = ch.wire_guid(self.master.selected_guid)

        def done(g):
            if g.combat.hero_dead and g.combat.release_soul(body, hp_pct=effect.base or 50, mana_pct=effect.misc or 50):
                log.info('%s bot %s resurrects its master', self.master.peer, self.name)
        log.info('%s bot %s casts %s on its master', self.master.peer, self.name, spell.name)
        self.cast_spell(spell, hero, body, done)
        return True

    def fight(self):
        """One combat step; False when there is nothing to do (the bot just follows)."""
        game = self.game()
        if game is None or self.casting or self.master.map_id != self.map_id:
            return bool(self.casting)
        cs = getattr(game, 'creature_spells', None)
        if cs is not None and cs.bot_react(self, time.monotonic()):
            return True                       # controlled, dodging an area spell or interrupting
        if self.drink(game):
            return True
        if Bots.of(self.master.server).clearing(self.master) and self.puller() and self.pull(game):
            return True
        if not any(self.book.values()):
            return self.fight_simple(game)
        now = time.monotonic()
        if now < self.ready_at:
            return True
        return bot_rotation.step(self, game, now)

    def fight_simple(self, game):
        """Without spell data (tests, protocol-only servers): the class's first kit spell."""
        attack, reach, heal = ROUTINES.get(self.klass, ROUTINES[1])
        now = time.monotonic()
        f = self.master.hero_fields
        hero = ch.wire_guid(self.master.selected_guid)
        if heal and not game.combat.hero_dead and f.get(ch.F_MAX_HP) and f.get(ch.F_HP, 0) < HEAL_BELOW * f[ch.F_MAX_HP]:
            if math.dist(self.pos, self.master.hero_pos) > RANGED:
                self.walk(self.master.hero_pos, RANGED * 0.8)
            elif now >= self.ready_at:
                amount = 10 + 3 * self.level
                self.cast(heal, hero, self.master.hero_pos, lambda g: self.healed(g, heal, amount))
            return True
        target = self.enemy(game)
        if not target:
            return False
        mob = game.creatures[target]
        if math.dist(self.pos, mob['pos']) > reach:
            self.walk(mob['pos'], reach * 0.8)
        elif now >= self.ready_at:
            amount = 8 + 2 * self.level
            self.cast(attack, target, mob['pos'], lambda g: g.hit(attack, target, amount, attacker=self.guid))
        return True

    def healed(self, game, heal, amount):
        game.heal_hero(heal, amount, healer=self.guid)
        for guid, mob in game.creatures.items():
            if mob.get('ai') == 'chase':
                game.combat.add_threat(guid, self.guid, amount * HEAL_THREAT)

    # -- mana, potions and rest ------------------------------------------------------
    resting = False
    potion_at = 0.0                 # monotonic time the next potion is allowed
    mana_sent = 0.0                 # loop time of the last resource update

    def set_mana(self, mana, send=True):
        self.mana = max(0.0, min(float(self.max_mana), mana))
        if send:
            self.mana_sent = self.master.server.loop.time()
            self.master.send(0x009e, world.build_value_update(self.guid, {ch.F_RESOURCE: int(self.mana)}))

    def regen(self, dt):
        """Every tick: the hero's resource regeneration, or REST_RATE while sitting."""
        if not self.alive:
            return
        if self.resting:
            self.set_hp(self.hp + max(1, round(REST_RATE * self.max_hp * dt)))
            gain = REST_RATE * self.max_mana * dt
        else:
            restore = self.stats['attributes'][hero_stats.RESOURCE_REGEN] if self.stats else 0
            game = self.master.gameplay
            fight = bool(game is not None and (game.combat.hero_in_combat or self.fighting(game)))
            gain = power.regen(self.klass, self.max_mana, dt, fight, restore)
        if self.mana < self.max_mana:
            now = self.master.server.loop.time()
            self.set_mana(self.mana + gain, send=self.resting or now - self.mana_sent >= UPDATE_EVERY
                          or self.mana + gain >= self.max_mana)

    def uses_mana(self):
        return power.uses_mana(self.klass)

    def low(self):
        return self.hp < REST_HP * self.max_hp or (self.uses_mana() and self.mana < REST_MANA * self.max_mana)

    def full(self):
        return self.hp >= REST_UNTIL * self.max_hp and (not self.uses_mana() or self.mana >= REST_UNTIL * self.max_mana)

    def sit(self, on):
        if on == self.resting:
            return
        from .protocol.services import build_stand_state
        self.resting = on
        self.master.send(0x0503, build_stand_state(self.guid, SIT if on else STAND))
        log.info('%s bot %s %s', self.master.peer, self.name, 'sits down to rest' if on else 'stands up')

    def rest(self):
        """Out of combat: sit while low and the master stays near; True while resting."""
        if not self.resting and not self.low():
            return False
        if self.full() or math.dist(self.pos, self.home()) > REST_LEAVE:
            self.sit(False)
            return False
        self.sit(True)
        return True

    def drink(self, game):
        """In a fight: a potion under POTION_HP (healing) / POTION_MANA (mana)."""
        now = time.monotonic()
        if now < self.potion_at or not game.creatures:
            return False
        catalog = getattr(self.master.server, 'item_catalog', {})
        if self.hp < POTION_HP * self.max_hp:
            kind = spl.E_HEAL
        elif self.uses_mana() and self.mana < POTION_MANA * self.max_mana:
            kind = spl.E_POWER
        else:
            return False
        found = brain.best_potion(game.book, catalog, self.level, kind)
        if found is None:
            return False
        spell, effect = found
        amount = effect.base + (random.randint(0, effect.rand) if effect.rand > 0 else 0)
        self.potion_at = now + POTION_COOLDOWN
        s = self.master
        s.send(0x024b, sp.build_spell_go(self.guid, spell.id, spell.visual, self.guid, self.pos, 0))
        if kind == spl.E_HEAL:
            before = self.hp
            self.set_hp(self.hp + amount)
            s.send(0x0256, sp.build_spell_damage_log(self.guid, self.guid, spell.id, sp.DAMAGE_HEAL,
                                                     self.hp - before, ch.wire_guid(s.selected_guid)))
        else:
            self.set_mana(self.mana + amount)
        log.info('%s bot %s drinks %s', s.peer, self.name, spell.name)
        return True

    # -- taking hits ----------------------------------------------------------------
    def set_hp(self, hp):
        self.hp = max(0, min(self.max_hp, hp))
        self.master.send(0x009e, world.build_value_update(self.guid, {ch.F_HP: self.hp}))

    def take_swing(self, mob_guid, mob, rng=None):
        from .combat import AVOIDED, defend, melee_damage
        if not self.alive:
            return
        result, amount = defend(melee_damage(mob['level'], mob, rng or random), self.stats['attributes'], rng or random)
        amount = min(self.hp, self.mitigate(amount))
        self.master.send(MELEE_RESULT, build_melee_result(mob_guid, self.guid, result, amount))
        if result in AVOIDED:
            bot_spells.proc(self, self.game(), AVOIDED[result], target=mob_guid)
        if amount == 0:
            return
        self.set_hp(self.hp - amount)
        if self.hp == 0:
            self.die(mob_guid)
        else:
            self.set_mana(self.mana + power.on_hit_taken(self.klass))      # warriors: morale
            bot_spells.hurt(self, mob_guid, 'melee')

    def take_spell(self, caster, spell_id, amount, rng=None):
        """A creature spell's hit (creature_spells.py); `rng` = a weapon effect, which the
        bot's defence rolls against like a swing."""
        if not self.alive:
            return
        result = sp.DAMAGE_HIT
        if rng is not None:
            from .combat import defend
            result, amount = defend(amount, self.stats['attributes'], rng)
        amount = min(self.hp, self.mitigate(amount, physical=rng is not None))
        hero = ch.wire_guid(self.master.selected_guid)
        self.master.send(0x0256, sp.build_spell_damage_log(caster, self.guid, spell_id, result, amount, hero))
        if amount == 0:
            return
        self.set_hp(self.hp - amount)
        if self.hp == 0:
            self.die(caster)
        else:
            bot_spells.hurt(self, caster, 'melee' if rng is not None else 'spell')

    def die(self, killer=0):
        self.dead_since = self.master.server.loop.time()
        self.casting = False
        self.master.send(UNIT_DEAD, build_unit_dead(self.guid, self.pos))
        game = self.master.gameplay
        if game is not None:
            game.combat.forget(self.guid)
            game.combat.party_check()            # the master dead too and no bot left: a wipe
        log.info('%s bot %s died (killer %#x)', self.master.peer, self.name, killer)

    def revive(self):
        self.dead_since = None
        self.buffs = {}
        self.shield = 0
        self.restat()
        self.hp = self.max_hp
        self.mana = self.max_mana
        self.resting = False
        self.master.send(0x0502, build_player_revive(self.guid, self.pos, self.hp, self.max_hp, 100, 100))
        log.info('%s bot %s revived', self.master.peer, self.name)

    def recover(self):
        """Dead: get up REVIVE_AFTER seconds after the master's fight is over, once the master is
        alive again (released, or resurrected by a monk bot)."""
        game = self.master.gameplay
        fighting = game is not None and any(m.get('ai') == 'chase' for m in game.creatures.values())
        now = self.master.server.loop.time()
        if fighting or (game is not None and game.combat.hero_dead):    # wait for the master
            self.calm_since = None
            return
        if self.calm_since is None:
            self.calm_since = now
        elif now - self.calm_since >= REVIVE_AFTER:
            self.calm_since = None
            self.revive()

    def walk(self, goal, short=0.0):
        """Walk towards `goal` along the navmesh, stopping `short` metres before it. A goal inside
        a creature's area spell (creature_spells danger zones) waits until the area is over."""
        if math.dist(self.pos, goal) <= short:
            return
        if self.unsafe(goal, short):
            return
        path = self.route(goal, short)
        if len(path) < 2:
            return
        speed = self.master.cfg.run_speed
        length = self.move_along(path, speed)
        # the client walks it there; no casting before it arrives
        self.ready_at = max(self.ready_at, time.monotonic() + length / max(speed, 0.1))

    def unsafe(self, goal, short=0.0):
        """Would the walk end inside an area spell that is still on?"""
        game = self.master.gameplay if self.master is not None else None
        cs = getattr(game, 'creature_spells', None) if game is not None else None
        if cs is None or not cs.zones:
            return False
        end = goal
        d = math.dist(self.pos, goal)
        if short and d > 0:
            k = (d - short) / d
            end = tuple(a + (b - a) * k for a, b in zip(self.pos, goal))
        return cs.danger(end, time.monotonic()) is not None

    pvp = None                      # the duel this bot fights its master in (pvp.py)

    def tick(self):
        if not (self.online and self.shown):
            return
        if self.pvp is not None and self.alive:
            return self.pvp.drive(self)
        if not self.alive:
            return self.recover()
        self.regen(TICK)
        if self.fight():
            self.sit(False)
            bot_spells.proc(self, self.game(), 'tick')       # aura 37 passive talents
        elif not self.rest():
            self.follow()

    hold = None                     # `stay`: the place this bot keeps to, else it follows

    def home(self):
        return self.hold or self.spot()

    def follow(self):
        if not (self.online and self.shown) or self.master.map_id != self.map_id:
            return
        dest = self.home()
        if math.dist(self.pos, dest) <= FOLLOW_SLACK:
            return
        if math.dist(self.pos, dest) > 60 and self.hold is None:   # far behind (teleport, fell off): catch up
            self.stop_walk()
            self.pos = dest
            return self.show()
        self.move_along(self.route(dest), self.master.cfg.run_speed)


class Bots:
    """Server-wide: every master's bots and the follow ticker."""

    def __init__(self, server):
        self.server = server
        self.by_master = {}         # master wire guid -> [Bot]
        self.clear_mode = set()     # master wire guids whose bots pull on their own
        self.auto_off = set()       # master wire guids that don't want auto-filled dungeon groups
        self.clear_off = set()      # master wire guids that stopped clear mode by hand
        self.hero_auras = {}        # master wire guid -> {spell id: expiry} of bot buffs on it
        self.serial = 0
        self.timer = None

    @staticmethod
    def of(server):
        bots = getattr(server, 'bots', None)
        if bots is None:
            bots = server.bots = Bots(server)
        return bots

    def mine(self, session):
        return self.by_master.get(ch.wire_guid(session.selected_guid), [])

    def add(self, session, klass, name=None, level=None):
        groups = gr.Groups.of(self.server)
        me = ch.wire_guid(session.selected_guid)
        group = groups.group_of(me)
        if group is None:
            leader = session.party.me()
            group = gr.Group(leader)
            groups.by_member[leader.guid] = group
            session.party.member = leader
        elif group.leader != me:
            raise ValueError('only the group leader can add bots')
        if group.full():
            raise ValueError('your group is full')
        taken = {m.name.lower() for m in group.members.values()}
        if name and name.lower() in taken:
            raise ValueError(f'{name} is already in your group')
        self.serial += 1
        bot = Bot(session, self.serial, klass, name or '')
        keep = None if name else bot_gear.remembered(session.db, session.selected_guid, klass, taken)
        if keep is not None:                  # the bot that wears the master's gifts comes back
            bot_gear.adopt(bot, keep)
        elif not name:
            pool = [n for n in NAMES.get((bot.race, bot.gender), ()) if n.lower() not in taken]
            bot.name = random.Random(self.serial).choice(pool) if pool else f'Bot{self.serial}'
        if level is not None or keep is not None or bot_gear.given(session.db, session.selected_guid, bot.name):
            bot.setup(level if level is not None else bot.level)
        bot.slot = len(self.mine(session))
        bot.pos = bot.spot()
        self.by_master.setdefault(me, []).append(bot)
        bot.show()
        groups.add(group, bot)
        self._start()
        log.info('%s added bot %s (class %d, level %d)', session.peer, bot.name, klass, bot.level)
        return bot

    def clearing(self, session):
        return ch.wire_guid(session.selected_guid) in self.clear_mode

    def set_clearing(self, session, on, by_hand=True):
        me = ch.wire_guid(session.selected_guid)
        (self.clear_mode.add if on else self.clear_mode.discard)(me)
        if by_hand:                       # `.bot stop` keeps dungeons from turning it back on
            (self.clear_off.discard if on else self.clear_off.add)(me)

    def order(self, session, what):
        """Orders from the bot menu (bot_menu.py) or `.bot follow|stay|clear|stop`:
        follow = come along in formation (and stop pulling), stay = hold the place each bot
        stands on (fighting what comes near; no pulling), clear = follow and the tank pulls packs
        on its own, stop = no pulling, keep following or holding. Returns a line for the master."""
        mine = self.mine(session)
        if not mine:
            raise ValueError('no bots: .bot party first')
        if what in ('follow', 'clear'):
            for b in mine:
                b.hold = None
        if what == 'stay':
            for b in mine:
                b.hold = b.where()
        if what != 'clear':
            self.set_clearing(session, False)
        else:
            self.set_clearing(session, True)
        return {'follow': 'Your bots follow you.',
                'stay': 'Your bots hold their places.',
                'clear': 'Your bots start clearing: the tank leads and pulls the packs near you, rests, and pulls again.',
                'stop': 'Your bots stop pulling.'}[what]

    def fill_party(self, session):
        """`.bot party`: add the bots that make tank + healer + 2 dps around the master."""
        present = [b.klass for b in self.mine(session)]
        added = []
        for klass in party_for(session.selected_row['class'], present):
            try:
                added.append(self.add(session, klass))
            except ValueError:
                break
        return added

    def remove(self, session, bot):
        bot.hide()
        if session.gameplay is not None:
            session.gameplay.combat.forget(bot.guid)
        gr.Groups.of(self.server).remove(bot.guid)
        mine = self.mine(session)
        if bot in mine:
            mine.remove(bot)
        for i, b in enumerate(mine):
            b.slot = i
        log.info('%s removed bot %s', session.peer, bot.name)

    def remove_all(self, session):
        self.set_clearing(session, False)
        for bot in list(self.mine(session)):
            self.remove(session, bot)
        self.by_master.pop(ch.wire_guid(session.selected_guid), None)

    def entered(self, session):
        """Master entered a map (login, map change, dungeon): bots appear at their spots."""
        level = brain.place_level(session)
        me = ch.wire_guid(session.selected_guid)
        in_dungeon = getattr(session, 'instance', None) is not None
        if not in_dungeon:
            for bot in [b for b in self.mine(session) if b.auto]:
                self.remove(session, bot)         # auto bots stay in their dungeon
        for bot in self.mine(session):
            bot.master = session
            bot.hold = None                   # a new place: everyone follows again
            if level != bot.level:            # a dungeon (or back outside): fit the place
                bot.setup(level)
            bot.pos = bot.spot()
            bot.show()
        if in_dungeon and me not in self.auto_off and getattr(session.cfg, 'bots_auto_fill', True):
            group = gr.Groups.of(self.server).group_of(me)
            if group is None or (group.leader == me and not group.full()):
                for bot in self.fill_party(session):
                    bot.auto = True
        if in_dungeon and self.mine(session) and me not in self.clear_off:
            self.set_clearing(session, True, by_hand=False)   # the tank leads and pulls [I]
        elif not in_dungeon and me in self.clear_mode and me not in self.clear_off:
            self.set_clearing(session, False, by_hand=False)

    def _start(self):
        loop = getattr(self.server, 'loop', None)
        if self.timer is None and loop is not None and self.by_master:
            self.timer = loop.call_later(TICK, self.tick)

    def tick(self):
        self.timer = None
        for bots in list(self.by_master.values()):
            for bot in bots:
                try:
                    bot.tick()
                except Exception:                       # one bad bot must not stop the rest
                    log.exception('bot %s tick failed', bot.name)
        self._start()

"""Scripted dungeon bosses and dungeon events: boss abilities on timers, HP phases, adds, enrage,
gates that hold creatures back until an event, escorts and event sequences (waves, rituals).

The original server ran these from AI/event scripts (the APK's .graphml names) that were never
shipped, so the behaviour comes from a public field guide written from the live game (credited in
docs/GAMEPLAY.md "Dungeon scripts"; its project was read for facts only, no code taken), mapped
onto our own client data:
  - spell ids [C data]: spell_new has a skill line per boss (col 2: 104 Executioner, 105 Ariel,
    106 Cosmo, 108-110 their legend copies, 188 Titehelm, 221 Zargis, 250 Wethvive, 1087 Brand,
    ...). Only the visual and the cast bar come from the row (gameplay.json spells); what an
    ability does is the script's own [I] rule (damage = a multiple of the caster's average swing,
    stun / silence seconds, areas), so the numbers follow the creature (and its legend twin).
  - lines [C data]: the yells and notices are String_Script_en rows (the id is kept beside each).
    The few the table lacks use the guide's wording [I].
  - creatures [C data]: the boss / add / escort templates and spawn rows of gameplay.json. Event
    bosses without a spawn row appear where the map's "Create BOSS Judgement" trigger stands.

Wire:
  - creature chat 0x0421 [C prefix, HandleChatMessage @0x10005ba9c]: u64 creature guid, u32
    String_Creature id (a 0x40a guid reads a name id where a player guid reads a str16), u64 0,
    u32 type (1 yell), str16 text, u32 0.
  - notices: 0x0421 system lines (groups.Party.system).
  - casts reuse creature_spells' flow (0x024a cast bar from the creature, 0x024b, 0x0256 damage,
    0x02b6/0x02b8 aura icons); a scripted cast sits in mob['cast'] like a kit spell, so the
    creature stands still while casting and interruptible ones can be broken by bots or stuns.

Engine [I]:
  - Boss scripts key on the creature entry (a legend creature keeps its entry, dungeon_mode.py);
    an ability's spell may be a (normal, legend) pair. A scripted creature casts nothing from its
    generic kit. Its fight starts when it enters combat and resets (adds removed, buffs off) when it
    evades; abilities run on per-phase timers, phases switch at HP fractions.
  - Damage modifiers live in mob['mods'] {key: dict(taken, dealt, haste, floor)}: 'taken'
    scales damage the creature takes, 'floor' keeps its HP at or above a fraction (immortal),
    'dealt' scales its swing range, 'haste' its swing time.
  - Dungeon scripts (per map) own the instance's event state: gates (spawn rows held back in
    instance.held until released), event spawns shared by everyone in the instance (synthetic
    spawn ids, so kills stay in instance.dead), escorts walking navmesh paths, proximity triggers,
    and the final boss that finishes the dungeon (dungeon_mode.on_kill asks final_bosses()).
"""
import logging
import math
import random
import time
from dataclasses import dataclass, field

from . import combat
from . import spells as sp
from .protocol import character as ch, spell as wire, world
from .protocol.item import build_object_remove
from .protocol.packet import PacketWriter

log = logging.getLogger(__name__)

YELL, SAY = 1, 0
LEGEND_MAPS = {16}
OBJECT_GUID_BASE = 0x300000             # [I] script objects: above quest_objects' 0x200000 range                     # Swamp Eye Legend: its own map, always legend
EVENT_SPAWN_BASE = 0x7E000000          # synthetic spawn ids for event creatures [I]
ADD_LEASH = 60.0
DOT_PERIOD = 2.0
WALK_SPEED = 3.0
ESCORT_SPEED = 2.5


def spell_id(spell, legend):
    if isinstance(spell, tuple):
        return spell[1] if legend and len(spell) > 1 and spell[1] else spell[0]
    return spell or 0


# -- script data ----------------------------------------------------------------------------------
@dataclass(frozen=True)
class Ability:
    """One timed boss ability. `every` seconds apart, the first `first` seconds into its phase.
    target: victim (the creature's current target), random (any living party member), near
    (random within 10 m), far (the farthest), self, all (whole party). Effects on each unit hit:
    `hit` x the caster's average swing, `stun` / `silence` seconds, `dot` (x swing per 2 s tick,
    seconds), `aura` seconds of the spell's icon only. `radius` turns it into an area around the
    target point (or the caster for self/all); `windup` is a cast bar during which the area is
    marked for bots. `heal` heals the caster by that fraction of its max HP; `mod` is a self
    buff (key, mods, seconds; 0 = until removed). `then(fight, units)` runs after it lands."""
    name: str
    every: float
    first: float = None
    spell: object = 0
    target: str = 'victim'
    hit: float = 0.0
    radius: float = 0.0
    windup: float = 0.0
    stun: float = 0.0
    silence: float = 0.0
    dot: tuple = None
    aura: float = 0.0
    heal: float = 0.0
    mod: tuple = None
    say: tuple = None
    notice: tuple = None
    repeat: int = 1
    gap: float = 1.5
    legend_every: float = None
    legend_first: float = None
    at: object = None              # fn(fight) -> point: an area at a fixed point (target 'self')
    interruptible: bool = False
    charge: bool = False
    when: object = None
    then: object = None


@dataclass(frozen=True)
class Phase:
    below: float                   # starts once HP <= this fraction (1.0: from the pull)
    abilities: tuple = ()
    enter: tuple = ()              # fn(fight) run once on entering
    keep: bool = False             # keep the ability timers of the previous phase


@dataclass(frozen=True)
class Boss:
    entries: tuple
    phases: tuple
    pull: tuple = ()               # fn(fight) on entering combat
    death: tuple = ()              # fn(fight) on death (adds already gone)
    tick: object = None            # fn(fight, now) every AI tick in combat
    enrage: tuple = None           # (seconds, fn(fight))
    keep_adds: bool = False        # adds outlive the boss (default: they vanish with it)


@dataclass
class Dungeon:
    """Event script of one dungeon map (both map ids of a legend copy)."""
    maps: tuple
    bosses: tuple = ()
    final: tuple = ()              # entries whose death finishes the dungeon
    held: tuple = ()               # spawn entries held back until released
    start: object = None           # fn(run) once per instance, on the first entry
    kill: object = None            # fn(run, entry, mob, session) on every creature death
    tick: object = None            # fn(run, session, now) every AI tick (proximity triggers)
    arrived: object = None         # fn(run, session, guid, mob) when a walking add arrives
    item: object = None            # fn(run, session, use spell, target guid) -> True: an item used here
    objects: tuple = ()            # static objects the script shows (Obj rows)
    tap: object = None             # fn(run, session, Obj) when the hero taps one (casts its spell)
    note: str = ''


@dataclass(frozen=True)
class Obj:
    """A static object row the script shows [C data: staticobject_spawns id, staticobject_proto
    entry, display (col 3), type (col 1), tap spell (col 12), range cm (col 17), position]."""
    spawn: int
    entry: int
    display: int
    kind: int
    spell: int
    range_cm: int
    pos: tuple

    @property
    def guid(self):
        from .protocol import staticobject as so
        return so.static_guid(OBJECT_GUID_BASE + self.spawn)


# -- actions (fn(fight)) for phases / pulls --------------------------------------------------------
def yell(sid, text, kind=YELL):
    return lambda f: f.yell(sid, text, kind)


def notice(sid, text):
    return lambda f: f.run.notice(text) if f.run else f.s.party.system(text)


def mod(key, seconds=0, **mods):
    return lambda f: f.mod(key, seconds, **mods)


def unmod(key):
    return lambda f: f.unmod(key)


def use(ability):
    """Use an ability now (a phase change during a cast: right after it)."""
    return lambda f: f.use(ability) or f.after(1.0, lambda f: f.use(ability))


def adds(entry, count=1, dist=6.0, ttl=0, aggro=True, tag='add'):
    return lambda f: [f.summon(entry, f.around(f.mob['pos'], dist), ttl=ttl, aggro=aggro, tag=tag)
                      for _ in range(count)]


# -- a creature's fight ------------------------------------------------------------------------------
class Fight:
    def __init__(self, ds, guid, mob, boss, now):
        self.ds, self.s, self.g = ds, ds.s, ds.g
        self.guid, self.mob, self.boss = guid, mob, boss
        self.run = ds.run()
        self.legend = ds.legend()
        self.started = self.now = now
        self.phase = -1
        self.next = {}
        self.queue = []                  # (when, fn)
        self.adds = {}                   # guid -> tag
        self.state = {}
        self.enraged = False

    # helpers used by scripts
    @property
    def hp(self):
        return self.mob['hp'] / max(1, self.mob['max_hp'])

    def party(self):
        return self.g.creature_spells.party()

    def victim(self):
        return self.g.combat.victim(self.mob)

    def yell(self, sid, text, kind=YELL):
        self.ds.chat(self.guid, self.mob, text, kind)

    def after(self, seconds, fn):
        self.queue.append((self.now + seconds, fn))

    def mod(self, key, seconds=0, **mods):
        set_mod(self.mob, key, **mods)
        if seconds:
            self.after(seconds, lambda f: f.unmod(key))

    def unmod(self, key):
        clear_mod(self.mob, key)

    def stacks(self, key, step, most=99, **per):
        """Add one stack of a stacking self buff (Endless Power, Bloody Contract)."""
        n = min(most, self.state.get(key, 0) + 1)
        self.state[key] = n
        set_mod(self.mob, key, **{k: (1 + v * n) for k, v in per.items()})
        return n

    def heal(self, frac, spell=0):
        cs = self.g.creature_spells
        cs.heal_creature(self.guid, self.guid, spell, max(1, round(frac * self.mob['max_hp'])))

    def around(self, centre, dist):
        return self.ds.around(centre, dist)

    def summon(self, entry, pos, ttl=0, aggro=True, tag='add', hp=None):
        guid = self.ds.summon(entry, pos, aggro=aggro, owner=self.guid, ttl=ttl)
        if guid is not None:
            self.adds[guid] = tag
            if hp is not None:
                add = self.g.creatures[guid]
                add['hp'] = add['max_hp'] = max(1, hp)
                self.s.send(0x009e, world.build_value_update(guid, {ch.F_HP: add['hp'], ch.F_MAX_HP: add['max_hp']}))
        return guid

    def living(self, tag=None):
        return [g for g, t in self.adds.items() if g in self.g.creatures and self.g.creatures[g]['hp'] > 0
                and (tag is None or t == tag)]

    def despawn(self, guid):
        self.adds.pop(guid, None)
        self.ds.despawn(guid)

    def kill_self(self):
        self.ds.kill(self.guid)

    def use(self, ability, now=None):
        return self.ds.use(self, ability, self.now if now is None else now)

    def find(self, entry):
        """(guid, mob) of a living creature of that entry in this session."""
        return next(((g, m) for g, m in self.g.creatures.items() if m.get('entry') == entry and m['hp'] > 0),
                    (None, None))

    def pos_of(self, unit):
        for u, pos, _b in self.party():
            if u == unit:
                return pos
        return None

    def blast(self, centre, radius, delay, power, spell=0, stun=0.0):
        """A marked circle that hurts whoever still stands in it after `delay` s."""
        self.g.creature_spells.zones.append((tuple(centre), radius, time.monotonic() + delay + 0.5))

        def go(f):
            for u, pos, _b in f.party():
                if math.dist(pos, centre) <= radius:
                    f.hurt(u, power, spell)
                    if stun:
                        f.g.creature_spells.control(u, sp.A_STUN, time.monotonic() + stun, f.guid)
        self.after(delay, go)

    def ground(self, centre, radius, seconds, power, spell=0):
        """A burning patch: hurts whoever stands in it every 2 s while it lasts."""
        self.g.creature_spells.zones.append((tuple(centre), radius, time.monotonic() + seconds))
        for k in range(1, int(seconds // DOT_PERIOD) + 1):
            self.after(k * DOT_PERIOD, lambda f: [f.hurt(u, power, spell) for u, pos, _b in f.party()
                                                   if math.dist(pos, centre) <= radius])

    def ring(self, unit, radius, seconds, power, spell=0):
        """Fire around a party member: hurts the others near them every 2 s (they should run off)."""
        for k in range(1, int(seconds // DOT_PERIOD) + 1):
            def tick(f):
                at = f.pos_of(unit)
                if at is not None:
                    for u, pos, _b in f.party():
                        if u != unit and math.dist(pos, at) <= radius:
                            f.hurt(u, power, spell)
            self.after(k * DOT_PERIOD, tick)

    def lane(self, start, end, width, delay, power, spell=0):
        """A wave down a line: hurts whoever stands within `width` of it after `delay` s."""
        n = max(2, int(math.dist(start, end) // width) + 1)
        for i in range(n + 1):
            p = tuple(start[k] + (end[k] - start[k]) * i / n for k in range(3))
            self.g.creature_spells.zones.append((p, width, time.monotonic() + delay + 0.5))

        def go(f):
            for u, pos, _b in f.party():
                if seg_dist(pos, start, end) <= width:
                    f.hurt(u, power, spell)
        self.after(delay, go)

    def moved_check(self, delay, power, spell=0, stun=0.0):
        """Lethargy: whoever has not moved 1 m within `delay` s is swallowed by their nightmare.
        Party bots take a few steps."""
        start = {u: pos for u, pos, _b in self.party()}
        for u, pos, bot in self.party():
            if bot is not None:
                bot.walk(self.around(pos, 3.0))

        def go(f):
            for u, pos, _b in f.party():
                if u in start and math.dist(pos, start[u]) < 1.0:
                    f.hurt(u, power, spell)
                    if stun:
                        f.g.creature_spells.control(u, sp.A_STUN, time.monotonic() + stun, f.guid)
        self.after(delay, go)

    def hurt(self, unit, power, spell=0):
        self.ds.hurt(self, unit, power, spell)


class DungeonScripts:
    """Per session (its Gameplay); the instance-wide event state is a Run on the instance."""

    def __init__(self, session, rng=random):
        self.s = session
        self.g = session.gameplay
        self.rng = rng
        self.fights = {}                       # guid -> Fight
        self.event_guids = {}                  # event key -> guid on this session
        self.walkers = {}                      # guid -> (dest, speed)
        self.ttl = {}                          # add guid -> expiry (now)
        self.owner = {}                        # add guid -> boss guid
        self.gone = []                         # adds of a reset fight, removed on the next tick
        self.objects = set()                   # script object guids shown on this map visit

    # -- lookups ---------------------------------------------------------------------------------
    def dungeon(self):
        return content()[1].get(self.s.map_id) if getattr(self.s, 'instance', None) is not None else None

    def run(self):
        inst = getattr(self.s, 'instance', None)
        d = self.dungeon()
        if inst is None or d is None:
            return None
        run = getattr(inst, 'script_run', None)
        if run is None:
            run = inst.script_run = Run(inst, d, self.s.server, self.rng)
        return run

    def legend(self):
        inst = getattr(self.s, 'instance', None)
        return bool(getattr(inst, 'legend', False)) or self.s.map_id in LEGEND_MAPS

    def boss_for(self, mob):
        return content()[0].get(mob.get('entry'))

    def reset(self):
        self.objects.clear()
        self.fights.clear()
        self.event_guids.clear()
        self.walkers.clear()
        self.ttl.clear()
        self.owner.clear()

    # -- wire ------------------------------------------------------------------------------------
    def chat(self, guid, mob, text, kind=YELL):
        name_id = (self.g.templates.get(mob.get('entry')) or {}).get('name_id', 0)
        body = (PacketWriter().u64(guid).u32(name_id).u64(0).u32(kind).str16(text).u32(0).bytes())
        run = self.run()
        for s in (run.sessions() if run else [self.s]):
            if s.gameplay is not None and guid in s.gameplay.creatures:
                s.send(0x0421, body)
        log.info('%s %s says: %s', self.s.peer, mob.get('name'), text)

    def aura(self, unit, caster, spell, seconds, hostile=True):
        if not spell or seconds <= 0:
            return
        visual = (self.g.spells.get(spell) or {}).get('visual_id', 0)
        ms = int(seconds * 1000)
        self.s.send(0x02b6, wire.build_aura_add(unit, caster, spell, visual, ms, ms, hostile))
        self.g.creature_spells.later(seconds, self.s.send, 0x02b8, wire.build_aura_remove(unit, spell, visual, caster))

    # -- creatures ---------------------------------------------------------------------------------
    def around(self, centre, dist):
        angle = self.rng.uniform(0, 2 * math.pi)
        pos = (centre[0] + dist * math.cos(angle), centre[1], centre[2] + dist * math.sin(angle))
        nav = self.g.combat.nav() if self.s.cfg else None
        if nav:
            try:
                pos = nav.ground(pos) or pos
            except Exception:
                pass
        return pos

    def summon(self, entry, pos, aggro=True, owner=0, ttl=0, guid=None):
        if entry not in self.g.templates:
            log.warning('script summon: no template %s', entry)
            return None
        guid = self.g.add_creature(entry, pos, guid, ignore_limit=True)
        mob = self.g.creatures[guid]
        mob['summoned'] = True
        if owner:
            self.owner[guid] = owner
        if ttl:
            self.ttl[guid] = time.monotonic() + ttl
        if aggro:
            mob['passive'] = False
            self.g.combat.aggro(guid, pack=False)
        return guid

    def despawn(self, guid):
        mob = self.g.creatures.pop(guid, None)
        self.ttl.pop(guid, None)
        self.owner.pop(guid, None)
        self.walkers.pop(guid, None)
        if mob is not None:
            self.g.creature_spells.drop(mob)
            self.s.send(0x009c, build_object_remove(guid))
            if self.g.target == guid:
                self.g.target = 0

    def kill(self, guid):
        """A scripted death (Ariel's Detonation, Khaphichelur's End): the kill counts."""
        mob = self.g.creatures.get(guid)
        if mob is not None and mob['hp'] > 0:
            mob['script_kill'] = True
            self.g.hit(0, guid, mob['hp'])

    def walk(self, guid, dest, speed=WALK_SPEED):
        """An idle creature walks to dest (navmesh path, one move packet; the server follows)."""
        mob = self.g.creatures.get(guid)
        if mob is None:
            return
        path = self.g.combat._path(mob, dest)[:16]
        self.walkers[guid] = (path, speed)
        self.g.combat._send_path(guid, path, speed)

    # -- casting ------------------------------------------------------------------------------------
    def targets(self, fight, ability):
        party = fight.party()
        if not party:
            return []
        kind = ability.target
        if kind == 'victim':
            v, pos, _ = fight.victim()
            return [(v, pos)]
        if kind in ('self', 'all'):
            return [(fight.guid, fight.mob['pos'])]
        pool = party
        if kind == 'near':
            pool = [p for p in party if math.dist(p[1], fight.mob['pos']) <= 10] or party
        if kind == 'far':
            p = max(party, key=lambda p: math.dist(p[1], fight.mob['pos']))
            return [(p[0], p[1])]
        p = self.rng.choice(pool)
        return [(p[0], p[1])]

    def use(self, fight, ability, now):
        """Start an ability (cast bar if it has a windup). False when it cannot be used now."""
        mob = fight.mob
        if mob.get('cast') is not None or mob['hp'] <= 0:
            return False
        if ability.when is not None and not ability.when(fight):
            return True                      # skipped this round, timer moves on
        aims = self.targets(fight, ability)
        if not aims:
            return False
        target, point = aims[0]
        sid = spell_id(ability.spell, fight.legend)
        row = self.g.spells.get(sid) or {}
        visual = row.get('visual_id', 0)
        if ability.say:
            fight.yell(*ability.say)
        if ability.notice:
            (fight.run.notice if fight.run else self.s.party.system)(ability.notice[1])
        if ability.charge and target != fight.guid:
            mob['pos'] = self.around(point, 1.5)
            self.g.combat._send_path(fight.guid, [mob['pos'], mob['pos']], 0.0)
        centre = fight.mob['pos'] if ability.target in ('self', 'all') else point
        if ability.at is not None:
            centre = tuple(ability.at(fight))
        windup = ability.windup or (int((row.get('raw') or {}).get('16', 0) or 0) / 1000 if ability.interruptible else 0)
        if windup > 0:
            if mob.get('moving'):
                mob['moving'] = False
                self.g.combat._stop(fight.guid, mob)
            self.s.send(0x024a, wire.build_spell_start(fight.guid, sid, int(windup * 1000), visual,
                                                       target if target != fight.guid else 0, centre))
            if ability.radius:
                self.g.creature_spells.zones.append((centre, ability.radius, time.monotonic() + windup + 0.5))
            mob['cast'] = dict(spell=_Cast(sid, ability.name), target=target, point=centre,
                               end=now + windup, script=(fight, ability, target, centre),
                               uninterruptible=not ability.interruptible)
            return True
        self.land(fight, ability, target, centre, now)
        return True

    def finish(self, guid, mob, now):
        """creature_spells.finish for a scripted cast."""
        cast = mob.pop('cast')
        fight, ability, target, centre = cast['script']
        if ability.target not in ('self', 'all') and ability.at is None and target in self.g.creatures:
            centre = self.g.creatures[target]['pos']
        self.land(fight, ability, target, centre, now)

    def land(self, fight, ability, target, centre, now):
        sid = spell_id(ability.spell, fight.legend)
        visual = (self.g.spells.get(sid) or {}).get('visual_id', 0)
        if ability.radius or ability.target == 'all':
            units = [(u, pos) for u, pos, _b in fight.party()
                     if not ability.radius or math.dist(pos, centre) <= ability.radius]
        elif ability.target == 'self':
            units = []
        else:
            alive = {u: pos for u, pos, _b in fight.party()}
            units = [(target, alive[target])] if target in alive else []
        hits = [u for u, _ in units] or None
        self.s.send(0x024b, wire.build_spell_go(fight.guid, sid, visual, target if target != fight.guid else 0,
                                                centre, 0.0, hits=hits))
        for unit, _pos in units:
            if ability.hit:
                self.hurt(fight, unit, ability.hit, sid)
            if ability.stun:
                self.g.creature_spells.control(unit, sp.A_STUN, time.monotonic() + ability.stun, fight.guid)
            if ability.silence:
                self.g.creature_spells.control(unit, sp.A_SILENCE, time.monotonic() + ability.silence, fight.guid)
            if ability.dot:
                power, seconds = ability.dot
                for k in range(1, int(seconds // DOT_PERIOD) + 1):
                    fight.queue.append((now + k * DOT_PERIOD, lambda f, u=unit, p=power: f.hurt(u, p, sid)))
            shown = max(ability.aura, ability.stun, ability.silence, (ability.dot or (0, 0))[1])
            self.aura(unit, fight.guid, sid, shown)
        if ability.heal:
            fight.heal(ability.heal, sid)
        if ability.mod:
            key, mods, seconds = ability.mod
            fight.mod(key, seconds, **mods)
            self.aura(fight.guid, fight.guid, sid, seconds or 30, hostile=False)
        if ability.then is not None:
            ability.then(fight, [u for u, _ in units])

    def hurt(self, fight, unit, power, spell=0):
        amount = max(1, round(power * combat.average_damage(fight.mob['level'], fight.mob)))
        self.g.creature_spells.hurt(fight.guid, unit, spell, amount)

    # -- hooks ----------------------------------------------------------------------------------
    def incoming(self, guid, mob, amount, entry=0):
        """Gameplay.hit: damage a creature takes after its script modifiers ('taken', 'taken_melee'
        for auto attack, 'taken_spell' for the rest, an 'absorb' pool, an HP 'floor')."""
        if mob.get('script_kill'):
            return amount
        mods = mob.get('mods')
        if not mods:
            return amount
        from .spells import AUTO_ATTACK
        k = 1.0
        floor = 0.0
        for m in mods.values():
            k *= m.get('taken', 1.0)
            k *= m.get('taken_melee' if entry == AUTO_ATTACK else 'taken_spell', 1.0)
            floor = max(floor, m.get('floor', 0.0))
        amount = round(amount * k)
        for key, m in list(mods.items()):
            if m.get('absorb', 0) > 0 and amount > 0:
                soak = min(amount, m['absorb'])
                m['absorb'] -= soak
                amount -= soak
                if m['absorb'] <= 0:
                    clear_mod(mob, key)
        if floor:
            amount = min(amount, max(0, mob['hp'] - math.ceil(floor * mob['max_hp'])))
        return max(0, amount)

    def died(self, guid, mob):
        self.ttl.pop(guid, None)
        self.walkers.pop(guid, None)
        owner = self.owner.pop(guid, None)
        fight = self.fights.pop(guid, None)
        if fight is not None:
            for fn in fight.boss.death:
                fn(fight)
            if not fight.boss.keep_adds:
                for add in list(fight.adds):
                    self.despawn(add)
        if owner and owner in self.fights:                 # the boss sees its add die (Patridon's bugs)
            boss = self.fights[owner]
            boss.state.setdefault('dead_adds', []).append(boss.adds.pop(guid, None))
        run = self.run()
        if run is not None:
            run.died(self.s, guid, mob)

    def evaded(self, guid, mob):
        """Called from combat.evade, often inside a loop over the creatures: adds go next tick."""
        fight = self.fights.pop(guid, None)
        if fight is None:
            return
        self.gone.extend(fight.adds)
        mob.pop('mods', None)
        restore(mob)
        log.info('%s %s (%#x) script reset', self.s.peer, mob['name'], guid)

    def tick(self, now):
        mono = time.monotonic()
        while self.gone:
            self.despawn(self.gone.pop())
        for guid, until in list(self.ttl.items()):
            if mono >= until:
                self.despawn(guid)
        self.step_walkers(now)
        for guid, mob in list(self.g.creatures.items()):
            boss = self.boss_for(mob)
            if boss is None:
                continue
            mob['kit'] = []                       # the script decides what it casts
            if mob.get('ai') == 'chase' and mob['hp'] > 0:
                fight = self.fights.get(guid)
                if fight is None:
                    fight = self.fights[guid] = Fight(self, guid, mob, boss, now)
                    log.info('%s %s (%#x) scripted fight starts', self.s.peer, mob['name'], guid)
                    for fn in boss.pull:
                        fn(fight)
                self.step(fight, now)
            elif guid in self.fights and mob.get('ai') != 'chase':
                self.evaded(guid, mob)
        run = self.run()
        if run is not None:
            run.tick(self.s, now)

    def step(self, fight, now):
        fight.now = now
        due = [q for q in fight.queue if q[0] <= now]
        if due:
            fight.queue = [q for q in fight.queue if q[0] > now]
            for _, fn in sorted(due, key=lambda q: q[0]):
                fn(fight)
                if fight.guid not in self.fights:
                    return
        phases = fight.boss.phases
        target = max((i for i, p in enumerate(phases) if fight.hp <= p.below), default=0)
        while fight.phase < target:
            fight.phase += 1
            phase = phases[fight.phase]
            if not phase.keep:
                fight.next = {}
            for a in phase.abilities:
                if a.name not in fight.next:
                    first = a.first if a.first is not None else self.period(fight, a)
                    if fight.legend and a.legend_first is not None:
                        first = a.legend_first
                    fight.next[a.name] = now + first
            for fn in phase.enter:
                fn(fight)
            log.info('%s %s (%#x) phase %d', self.s.peer, fight.mob['name'], fight.guid, fight.phase + 1)
            if fight.guid not in self.fights:
                return
        if fight.boss.enrage and not fight.enraged and now - fight.started >= fight.boss.enrage[0]:
            fight.enraged = True
            fight.boss.enrage[1](fight)
        if fight.boss.tick is not None:
            fight.boss.tick(fight, now)
        cast = fight.mob.get('cast')
        if cast is not None and cast.get('script') is not None and now >= cast['end']:
            self.finish(fight.guid, fight.mob, now)        # also done by creature_spells.update
            if fight.guid not in self.fights:
                return
        if fight.mob.get('cast') is not None or fight.mob.get('cc_until', 0) > time.monotonic():
            return
        for a in phases[fight.phase].abilities:
            if now >= fight.next.get(a.name, now + 1) and self.use(fight, a, now):
                fight.next[a.name] = now + self.period(fight, a)
                for k in range(1, a.repeat):
                    fight.queue.append((now + k * a.gap, lambda f, a=a: self.repeat(f, a)))
                break                              # one ability per tick

    def repeat(self, fight, ability):
        if fight.mob['hp'] > 0 and fight.mob.get('cast') is None:
            self.use(fight, ability, fight.now)

    @staticmethod
    def period(fight, ability):
        if fight.legend and ability.legend_every:
            return ability.legend_every
        return ability.every

    def step_walkers(self, now):
        dt = combat.TICK_SECONDS
        for guid, (path, speed) in list(self.walkers.items()):
            mob = self.g.creatures.get(guid)
            if mob is None or mob.get('ai') is not None:
                self.walkers.pop(guid, None)
                continue
            from . import navmesh
            mob['pos'], rest = navmesh.walk([mob['pos']] + list(path[1:]), speed * dt)
            if len(rest) <= 1:
                self.walkers.pop(guid, None)
                run = self.run()
                if run is not None:
                    run.arrived(self.s, guid, mob)
            else:
                self.walkers[guid] = (rest, speed)


class _Cast:
    """What creature_spells / bots read from mob['cast']['spell']."""
    def __init__(self, sid, name):
        self.id, self.name, self.cast, self.speed = sid, name, 0, 0.0


def seg_dist(p, a, b):
    ax, az, bx, bz, px, pz = a[0], a[2], b[0], b[2], p[0], p[2]
    dx, dz = bx - ax, bz - az
    L = dx * dx + dz * dz
    t = 0.0 if L == 0 else max(0.0, min(1.0, ((px - ax) * dx + (pz - az) * dz) / L))
    return math.hypot(px - ax - t * dx, pz - az - t * dz)


def set_mod(mob, key, **mods):
    mob.setdefault('mods', {})[key] = mods
    apply_mods(mob)


def clear_mod(mob, key):
    if (mob.get('mods') or {}).pop(key, None) is not None:
        apply_mods(mob)


def apply_mods(mob):
    """Recompute swing damage / time from the creature's own and its active 'dealt' / 'haste'."""
    if 'base_dmg' not in mob and mob.get('dmg'):
        mob['base_dmg'] = tuple(mob['dmg'])
    mods = (mob.get('mods') or {}).values()
    dealt = math.prod(m.get('dealt', 1.0) for m in mods)
    haste = math.prod(m.get('haste', 1.0) for m in mods)
    if mob.get('base_dmg'):
        lo, hi = mob['base_dmg']
        mob['dmg'] = (max(1, round(lo * dealt)), max(1, round(hi * dealt)))
    if haste != 1.0:
        mob['swing_scale'] = 1.0 / haste
    else:
        mob.pop('swing_scale', None)


def restore(mob):
    if mob.get('base_dmg'):
        mob['dmg'] = mob.pop('base_dmg')
    mob.pop('swing_scale', None)


# -- the instance's event state ---------------------------------------------------------------------
class Run:
    """Event state of one dungeon instance, shared by everyone inside it."""

    def __init__(self, inst, dungeon, server, rng=random):
        self.inst, self.d, self.server, self.rng = inst, dungeon, server, rng
        self.flags = {}
        self.counts = {}
        self.events = {}                     # key -> dict(entry, pos, id, alive)
        self.timers = []                     # (monotonic when, fn(run))
        self.serial = 0
        self.escorts = {}                    # key -> dict(path, speed, t0, arrive fn)
        self.started = False
        if not hasattr(inst, 'held'):
            inst.held = set()
        self.hold(set(dungeon.held))

    # -- sessions -------------------------------------------------------------------------------
    def sessions(self):
        return [s for s in list(self.inst.players) if getattr(s, 'gameplay', None) is not None and s.world_ready]

    def notice(self, text):
        for s in self.sessions():
            s.party.system(text)
        log.info('instance %d notice: %s', self.inst.id, text)

    def say(self, key_or_entry, text, kind=YELL):
        """A line from an event creature (by event key) or a spawned entry."""
        for s in self.sessions():
            ds = scripts_of(s)
            guid = ds.event_guids.get(key_or_entry)
            if guid is None:
                guid = next((g for g, m in s.gameplay.creatures.items() if m.get('entry') == key_or_entry), None)
            if guid is not None and guid in s.gameplay.creatures:
                ds.chat(guid, s.gameplay.creatures[guid], text, kind)
                return

    def later(self, seconds, fn):
        self.timers.append((time.monotonic() + seconds, fn))

    def legend(self):
        return bool(getattr(self.inst, 'legend', False)) or self.inst.dungeon.map_id in LEGEND_MAPS

    # -- gates -------------------------------------------------------------------------------------
    def hold(self, entries):
        for row in spawn_rows(self.server, self.inst.dungeon.map_id):
            if row['entry'] in entries:
                self.inst.held.add((0x40a << 32) | row['id'])

    def release(self, entry, delay=0.0, then=None):
        def go(run):
            for row in spawn_rows(run.server, run.inst.dungeon.map_id):
                if row['entry'] == entry:
                    run.inst.held.discard((0x40a << 32) | row['id'])
            if then:
                then(run)
        if delay:
            self.later(delay, go)
        else:
            go(self)

    def spawned(self, entry):
        """guid of a held spawn row once released (the first row of that entry)."""
        for row in spawn_rows(self.server, self.inst.dungeon.map_id):
            if row['entry'] == entry:
                return (0x40a << 32) | row['id']
        return None

    # -- event creatures ------------------------------------------------------------------------------
    def spawn(self, key, entry, pos, hostile=True, aggro=False):
        """A creature every session in the instance shares (same guid, kills stay in instance.dead)."""
        self.serial += 1
        guid = (0x40a << 32) | (EVENT_SPAWN_BASE + self.inst.id % 0x10000 * 0x100 + self.serial % 0x100)
        self.events[key] = dict(entry=entry, pos=tuple(pos), guid=guid, hostile=hostile, aggro=aggro)
        for s in self.sessions():
            self.show(s, key)
        return guid

    def show(self, s, key):
        ev = self.events[key]
        g = s.gameplay
        if ev['guid'] in self.inst.dead or ev['guid'] in g.creatures or ev['guid'] in g.corpses.corpses:
            return
        ds = scripts_of(s)
        pos = ev['pos']
        esc = self.escorts.get(key)
        if esc is not None:
            pos = esc['pos']
        guid = ds.summon(ev['entry'], pos, aggro=False, guid=ev['guid'])
        if guid is None:
            return
        ds.event_guids[key] = guid
        mob = g.creatures[guid]
        if not ev['hostile']:
            mob['npc'] = mob['passive'] = True
        if ev['aggro']:
            make_hostile(s, guid)
            g.combat.aggro(guid)
        if esc is not None and esc['path']:
            g.combat._send_path(guid, esc['path'], esc['speed'])

    def unspawn(self, key):
        ev = self.events.pop(key, None)
        if ev is None:
            return
        for s in self.sessions():
            scripts_of(s).despawn(ev['guid'])
            scripts_of(s).event_guids.pop(key, None)

    def alive(self, key):
        ev = self.events.get(key)
        return ev is not None and ev['guid'] not in self.inst.dead

    def mob(self, s, key):
        ev = self.events.get(key)
        return s.gameplay.creatures.get(ev['guid']) if ev else None

    def aggro(self, key):
        ev = self.events.get(key)
        if ev is None:
            return
        ev['hostile'] = ev['aggro'] = True
        for s in self.sessions():
            make_hostile(s, ev['guid'])
            s.gameplay.combat.aggro(ev['guid'])

    def escort(self, key, dest, speed=ESCORT_SPEED, arrive=None):
        """An event creature walks to dest along the navmesh; arrive(run) when it gets there."""
        ev = self.events.get(key)
        if ev is None:
            return
        sessions = self.sessions()
        start = ev['pos']
        path = [start, tuple(dest)]
        if sessions:
            g = sessions[0].gameplay
            mob = g.creatures.get(ev['guid']) or dict(pos=start)
            path = g.combat._path(dict(pos=start, **{k: v for k, v in mob.items() if k != 'pos'}), tuple(dest))[:16]
        self.escorts[key] = dict(path=path, speed=speed, pos=start, arrive=arrive)
        for s in sessions:
            if ev['guid'] in s.gameplay.creatures:
                s.gameplay.combat._send_path(ev['guid'], path, speed)

    # -- hooks ------------------------------------------------------------------------------------------
    def entered(self, s):
        if not self.started:
            self.started = True
            if self.d.start:
                self.d.start(self)
        for key in list(self.events):
            self.show(s, key)
        ds = scripts_of(s)
        from .protocol import staticobject as so
        for obj in self.d.objects:
            if obj.guid not in ds.objects:
                ds.objects.add(obj.guid)
                s.send(0x0094, so.build_static_object_create(
                    obj.guid, obj.entry, obj.display, self.inst.dungeon.map_id, obj.pos, obj.kind, obj.spell,
                    range_cm=obj.range_cm, state=self.flags.get(('state', obj.spawn), so.STATE_CLOSED)))

    def set_state(self, obj, state):
        """0x009F: an object opened (1) or closed (0) for everyone inside."""
        from .protocol import staticobject as so
        self.flags[('state', obj.spawn)] = state
        for s in self.sessions():
            if obj.guid in scripts_of(s).objects:
                s.send(0x009f, so.build_so_update_state(obj.guid, state))

    def died(self, s, guid, mob):
        self.counts[mob.get('entry')] = self.counts.get(mob.get('entry'), 0) + 1
        for key, ev in list(self.events.items()):
            if ev['guid'] == guid:
                ev['dead'] = True
        if self.d.kill:
            self.d.kill(self, mob.get('entry'), mob, s)

    def arrived(self, s, guid, mob):
        if self.d.arrived:
            self.d.arrived(self, s, guid, mob)

    def tick(self, s, now):
        mono = time.monotonic()
        if not self.started:
            self.entered(s)
        due = [t for t in self.timers if t[0] <= mono]
        if due:
            self.timers = [t for t in self.timers if t[0] > mono]
            for _, fn in sorted(due, key=lambda t: t[0]):
                fn(self)
        from . import navmesh
        for key, esc in list(self.escorts.items()):
            last = esc.get('mono', mono)
            esc['mono'] = mono
            esc['pos'], rest = navmesh.walk(esc['path'], esc['speed'] * max(0.0, mono - last))
            esc['path'] = rest
            ev = self.events.get(key)
            if ev is not None:
                ev['pos'] = esc['pos']
                for other in self.sessions():
                    m = other.gameplay.creatures.get(ev['guid'])
                    if m is not None:
                        m['pos'] = esc['pos']
            if len(rest) <= 1:
                del self.escorts[key]
                if esc['arrive']:
                    esc['arrive'](self)
        if self.d.tick:
            self.d.tick(self, s, now)

    # -- helpers for triggers -------------------------------------------------------------------------
    def near(self, s, pos, radius):
        """Is the hero (or one of its bots) within radius of pos?"""
        if math.dist(s.hero_pos, pos) <= radius:
            return True
        return False

    def finish(self, s):
        from . import dungeon_mode
        dungeon_mode.finish_instance(self.inst)


def make_hostile(s, guid):
    """A friendly-faction template the script turns on the party (Spirit Ancestors): 0x009B
    ChangeFaction to the hostile team, as pvp.py does for players [U for creatures]."""
    from .protocol import pvp as pw
    mob = s.gameplay.creatures.get(guid)
    if mob is None:
        return
    mob['passive'] = mob['npc'] = False
    raw = (s.gameplay.templates.get(mob.get('entry')) or {}).get('raw') or {}
    if int(raw.get('6', 0) or 0) == 1:
        s.send(pw.CHANGE_FACTION, pw.build_change_faction(guid, 5))


def spawn_rows(server, map_id):
    data = getattr(server, 'gameplay_data', None) or {}
    cache = getattr(server, '_script_rows', None)
    if cache is None:
        cache = server._script_rows = {}
    if map_id not in cache:
        cache[map_id] = [r for r in data.get('spawns', ()) if r.get('map') == map_id]
    return cache[map_id]


def scripts_of(session):
    ds = getattr(session, 'dungeon_scripts', None)
    if ds is None or ds.g is not session.gameplay:
        ds = session.dungeon_scripts = DungeonScripts(session)
    return ds


def final_bosses(map_id):
    """dungeon_mode: the entries whose death finishes a scripted dungeon (else None)."""
    d = content()[1].get(map_id)
    return set(d.final) if d and d.final else None


def held_entries(map_id):
    d = content()[1].get(map_id)
    return set(d.held) if d else set()


# -- registration -------------------------------------------------------------------------------------
def handlers(session, current):
    """Wraps the session's Gameplay (hit, combat tick/evade, creature_spells.finish/interrupt,
    refresh, reset) so scripted creatures and dungeon events run; no packets of its own."""
    g = session.gameplay
    if g is None:
        return {}
    ds = scripts_of(session)
    hit = g.hit

    def scripted_hit(entry, target, amount, *args, **kwargs):
        mob = g.creatures.get(target)
        if mob is None or mob.get('pvp') is not None:
            return hit(entry, target, amount, *args, **kwargs)
        if mob.get('npc'):
            return None                                   # friendly event creatures
        amount = ds.incoming(target, mob, amount, entry)
        if mob.get('copy') and amount >= mob['hp']:
            ds.despawn(target)                             # mirror images vanish, no kill
            return None
        result = hit(entry, target, amount, *args, **kwargs)
        if target not in g.creatures and mob['hp'] <= 0:
            ds.died(target, mob)
        return result
    g.hit = scripted_hit

    tick = g.combat.tick

    def scripted_tick(dt=combat.TICK_SECONDS):
        tick(dt)
        if not g.closed and session.world_ready:
            try:
                ds.tick(time.monotonic())
            except Exception:
                log.exception('%s dungeon script tick', session.peer)
    g.combat.tick = scripted_tick

    evade = g.combat.evade

    def scripted_evade(guid, mob):
        evade(guid, mob)
        ds.evaded(guid, mob)
    g.combat.evade = scripted_evade

    cs = g.creature_spells
    finish = cs.finish

    def scripted_finish(guid, mob, now):
        if (mob.get('cast') or {}).get('script') is not None:
            return ds.finish(guid, mob, now)
        return finish(guid, mob, now)
    cs.finish = scripted_finish

    interrupt = cs.interrupt

    def scripted_interrupt(guid, mob, by=0):
        if (mob.get('cast') or {}).get('uninterruptible'):
            return False
        return interrupt(guid, mob, by)
    cs.interrupt = scripted_interrupt

    use_item = current.get(0x031B)
    cast = current.get(0x0247)

    def hero_cast_shown(spell_id, target, pos):
        """The hero's own SpellStart/Go for an item or object the script took over."""
        hero = ch.wire_guid(session.selected_guid)
        visual = (g.spells.get(spell_id) or {}).get('visual_id', 0)
        session.send(0x024a, wire.build_spell_start(hero, spell_id, 0, visual, target or hero, pos))
        session.send(0x024b, wire.build_spell_go(hero, spell_id, visual, target or hero, pos))

    def scripted_use_item(payload):
        run = ds.run()
        if run is not None and run.d.item is not None and session.world_ready and not g.closed:
            try:
                from .crafting import parse_use_item
                from .quest_objects import item_spells
                slot, item_guid, _mask, target, _pos = parse_use_item(payload)
                row = next((r for r in session.db.list_items(session.selected_guid)
                            if r['slot'] == slot and r['guid'] == item_guid), None)
                spell_id = item_spells(session.server).get(row['entry_id']) if row else None
                if spell_id and run.d.item(run, session, spell_id, target or g.target):
                    hero_cast_shown(spell_id, target, session.hero_pos)
                    return
            except Exception:
                log.exception('%s dungeon script item use', session.peer)
        if use_item is not None:
            use_item(payload)

    def scripted_cast(payload):
        run = ds.run()
        if run is not None and run.d.tap is not None and len(payload) >= 12 and session.world_ready:
            import struct
            spell_id, target = struct.unpack_from('<IQ', payload)
            obj = next((o for o in run.d.objects if o.guid == target), None)
            if obj is not None:
                if spell_id == obj.spell and math.dist(session.hero_pos, obj.pos) <= obj.range_cm / 100 + 4:
                    hero_cast_shown(spell_id, target, obj.pos)
                    run.d.tap(run, session, obj)
                return
        if cast is not None:
            cast(payload)

    reset = g.reset

    def scripted_reset():
        reset()
        ds.reset()
    g.reset = scripted_reset

    refresh = g.refresh

    def scripted_refresh():
        run = ds.run()                       # first: a new instance holds its gated spawns
        refresh()
        if run is not None and session.world_ready and not g.closed:
            run.entered(session)
    g.refresh = scripted_refresh
    out = {}
    if use_item is not None:
        out[0x031B] = scripted_use_item
    if cast is not None:
        out[0x0247] = scripted_cast
    return out


def content():
    """(BOSSES, DUNGEONS) from dungeon_bosses.py (imported late: it builds on this module)."""
    from .dungeon_bosses import BOSSES, DUNGEONS
    return BOSSES, DUNGEONS

"""Creatures cast their spells: cast bars, effects on the hero and party bots, heals on allies,
crowd control, interrupts, and boss phases. Kits and spell rows come from creature_spells.json
(creature_spell_data.py, which says where they come from); combat.py calls in from its chase
step. Everything numeric here is [I] local policy: the original rules lived in the unshipped
.graphml AI scripts.

Wire, all from the creature's guid [C readers, protocol/spell.py]:
  0x024a SpellStart (HandleSpellStart @0x10006a214 runs Unit::SetSpellCastTime for any unit,
  so creatures get a cast bar), 0x024b SpellGo with the hit list, 0x0256 SpellDamageLog per
  unit (source = the hero, or the client draws no number), 0x009e HP, 0x02b6 / 0x02b8 auras.
  Interrupt = 0x0251 SpellCastFailed from the creature with 0x8006: HandleSpellCastFailed
  @0x100069e8c clears that unit's cast time and removes its spell effects (any unit).

Policy [I]:
  - when: the first spell 2..4 s after the pull, then one every SPELL_GAP seconds by rank
    (normal 6..10, rare/elite 5..9, boss 4..7); stuns and heals also wait 15 / 10 s for
    themselves, self buffs only while they are off.
  - what: heals when the creature or an ally within 20 m is under 50 % HP; self buffs once;
    otherwise a random ready attack whose range reaches the victim (range 0 = melee).
  - values are scaled to the creature: a spell's numeral rank n ("Bite VII") is a level-5n
    spell, so base x level / 5n, clamped against the creature's melee swing (combat.melee_damage):
    hits 0.5..3x, periodic ticks 0.15..0.8x, weapon effects swing x misc %; heals 10..25 % of the
    target's max HP. Magic always lands; weapon effects roll the hero's / bot's defence.
  - crowd control on the hero (stun, sleep, fear) and silence block the hero's casts and break
    a cast in progress; on a bot they stop it acting. Slows and stat changes show as auras only.
  - a stunned or slept creature (spellcast.py cc_until, or a bot's interrupt) loses its cast.
  - bosses (creature_proto col 3 = 4/5) fight in three phases by HP: above 66 % their first two
    spells, then the area spell joins, under 33 % everything and they enrage (swings and spells
    come 25 % faster). Their area spells telegraph: at least BOSS_WINDUP s of cast, during which
    the area is marked so party bots can step out.
  - danger zones: an area spell being cast (around the caster or a point), and periodic area
    auras while they last; party bots walk out of them (bot_react).
  - bot interrupts: a bot whose kit has a stun / sleep / silence or "Spell Interrupt" (effect 43)
    spell (or a trigger that always fires one) of at most 1 s cast (warrior Charge / Ankle Slash,
    mage Cyclone / Winter Sleep, ranger Shadow Strike / Cutthroat, monk Phoenix Storm / Dragon
    Tail Kick) uses it on a creature casting within its reach, when it
    lands with at least 0.4 s of the cast left. A warrior (melee) bot waits at the edge of an
    area until it is over; the others step out again whenever they wander in.
"""
import logging
import math
import random
import time
from pathlib import Path

from . import combat
from . import spells as sp
from .creature_spell_data import BOSS_RANKS, RANK_NORMAL, stem_rank
from .protocol import character as ch, spell as wire, world

log = logging.getLogger(__name__)

SPELL_GAP = {RANK_NORMAL: (6.0, 10.0), 'boss': (4.0, 7.0)}
DEFAULT_GAP = (5.0, 9.0)                      # rare / elite
FIRST_SPELL = (2.0, 4.0)
CC_COOLDOWN, HEAL_COOLDOWN = 15.0, 10.0
HEAL_BELOW = 0.5
ALLY_RANGE = 20.0
MELEE_REACH = combat.MELEE_RANGE + 1.0
PHASES = (0.66, 0.33)
ENRAGE = 0.75                                  # phase 3: swing and spell gaps x this
BOSS_WINDUP = 2.0                              # s of cast on a boss's area spell
ZONE_MARGIN = 1.5                              # bots stop this far outside a zone
INTERRUPT_MIN_LEFT = 0.4
INTERRUPT_MAX_CAST = 1000
TANK = 1                                       # bots.TANK: warrior (melee)
CONTROL = {sp.A_STUN, sp.A_SLEEP, 44}          # stun, sleep, fear
SPELL_INTERRUPT = 43                           # [C data] effect label "Spell Interrupt" (Cyclone, Dragon Tail Kick)
AROUND_CASTER = sp.ENEMY_AREAS | {sp.AFFECT_FRONT_AREA}
DAMAGE = {sp.E_DAMAGE, sp.E_AP_DAMAGE}
MELEE_HASTE = 26                               # spell_aura_sub: MeleeAttack Speed Modifier
MAX_FLIGHT = 3.0


def load_data(server):
    """creature_spells.json beside gameplay.json, cached on the server (tests set it)."""
    data = getattr(server, 'creature_spell_data', None)
    if data is None:
        cfg = getattr(server, 'cfg', None)
        path = Path(cfg.gameplay_data_path).with_name('creature_spells.json') if cfg else Path('missing')
        data = {}
        if path.exists():
            import json
            data = json.loads(path.read_text())
        else:
            log.info('%s missing: creatures only melee', path)
        server.creature_spell_data = data
    return data


def book(server):
    """{spell id: spells.Spell} for the creature pool, cached beside the data."""
    cached = getattr(server, 'creature_spell_book', None)
    data = load_data(server)
    if cached is None or cached[0] is not data:
        effects = data.get('effects', {})
        spells = {int(k): sp.Spell.from_record(v, effects) for k, v in data.get('spells', {}).items()}
        cached = server.creature_spell_book = (data, spells)
    return cached[1]


def is_heal(spell):
    return any((e.aura == 0 and e.type == sp.E_HEAL) or (e.aura and e.type == sp.A_PERIODIC_HEAL)
               for e in spell.effects)


def is_self_buff(spell):
    return bool(spell.effects) and all(e.affect == sp.AFFECT_SELF for e in spell.effects)


def is_control(spell):
    return any(e.aura and e.type in CONTROL for e in spell.effects)


def area_effects(spell):
    return [e for e in spell.effects if e.affect in AROUND_CASTER or e.affect in sp.TARGET_AREAS]


def rank_level(spell):
    return 5 * stem_rank(spell.name)[1]


def creature_rank(mob):
    return mob.get('rank', 0)


def interrupts(game_book, bot):
    """Stun / sleep / silence spells of at most 1 s cast in a bot's kit (one trigger deep)."""
    if not game_book:
        return []
    # the bot's own talent spec (bot_talents.py); without one, every talent line of its class
    talents = getattr(bot, 'talents', None) or {
        line['talent'] for line in game_book.classes.get(bot.klass, {}).get('lines', ()) if line['talent']}
    out = []
    for spell_id in game_book.kit(bot.klass, bot.level, talents):
        spell = game_book.get(spell_id)
        if spell is None or spell.cast > INTERRUPT_MAX_CAST:
            continue
        effects = list(spell.effects)
        for e in spell.effects:
            # a triggered stun counts only when it always fires (col 9 = chance, 0 = always)
            if e.aura == 0 and e.type == sp.E_TRIGGER and game_book.get(e.misc) and (e.base or 100) >= 100:
                effects += game_book.get(e.misc).effects
        if any(((e.aura and e.type in (sp.A_STUN, sp.A_SLEEP, sp.A_SILENCE)) or (not e.aura and e.type == SPELL_INTERRUPT))
               and e.affect not in sp.FRIEND_AFFECTS for e in effects):
            out.append(spell)
    return out


class CreatureSpells:
    def __init__(self, gameplay, rng=random):
        self.g = gameplay
        self.s = gameplay.s
        self.rng = rng
        self.timers = set()
        self.zones = []                       # (centre, radius, until monotonic)
        self.hero_cc_until = 0.0
        self.hero_silenced_until = 0.0

    # -- plumbing ------------------------------------------------------------------
    def hero(self):
        return ch.wire_guid(self.s.selected_guid)

    def reset(self):
        for t in self.timers:
            t.cancel()
        self.timers.clear()
        self.zones.clear()
        self.hero_cc_until = self.hero_silenced_until = 0.0

    def later(self, delay, fn, *args):
        def run():
            self.timers.discard(handle)
            if not self.g.closed and self.s.world_ready:
                fn(*args)
        handle = self.s.server.loop.call_later(delay, run)
        self.timers.add(handle)
        return handle

    def kit(self, mob):
        if 'kit' not in mob:
            data = load_data(self.s.server)
            pool = book(self.s.server)
            mob['kit'] = [pool[s] for s in data.get('kits', {}).get(str(mob['entry']), ()) if s in pool]
            raw = (self.g.templates.get(mob['entry']) or {}).get('raw') or {}
            mob['rank'] = int(raw.get('3', 0) or 0)
        return mob['kit']

    def bots(self):
        return self.g.combat.bots()

    def party(self):
        """(guid, position, bot or None) for the hero and its living bots on this map."""
        out = [] if self.g.combat.hero_dead else [(self.hero(), self.s.hero_pos, None)]
        for guid, bot in self.bots().items():
            if bot.alive and bot.map_id == self.s.map_id:
                out.append((guid, bot.pos, bot))
        return out

    # -- hero state (Gameplay.cast asks) -------------------------------------------------
    def hero_blocked(self):
        now = time.monotonic()
        return now < self.hero_cc_until or now < self.hero_silenced_until

    # -- boss phases ---------------------------------------------------------------------
    def phase(self, mob):
        if creature_rank(mob) not in BOSS_RANKS:
            return 0
        frac = mob['hp'] / max(1, mob['max_hp'])
        return 1 if frac > PHASES[0] else 2 if frac > PHASES[1] else 3

    def usable(self, guid, mob):
        """The kit spells this creature may use now (bosses: by phase)."""
        kit = self.kit(mob)
        phase = self.phase(mob)
        if phase == 0:
            return kit
        if phase != mob.get('phase'):
            mob['phase'] = phase
            if phase == 3:
                mob['swing_scale'] = ENRAGE
            log.info('%s %s (%#x) phase %d', self.s.peer, mob['name'], guid, phase)
        return kit[:2] if phase == 1 else kit[:3] if phase == 2 else kit

    def gap(self, mob):
        rank = creature_rank(mob)
        lo, hi = SPELL_GAP['boss'] if rank in BOSS_RANKS else SPELL_GAP.get(rank, DEFAULT_GAP)
        scale = ENRAGE if mob.get('phase') == 3 else 1.0
        return self.rng.uniform(lo, hi) * scale

    # -- chase hook ----------------------------------------------------------------------
    def update(self, guid, mob, victim, target_pos, bot, now):
        """One chase step from combat.py. True while the creature is casting (it neither moves
        nor swings), False to let it chase and swing as usual."""
        cast = mob.get('cast')
        if cast is not None:
            if now >= cast['end']:
                self.finish(guid, mob, now)
            return True
        if not self.kit(mob):
            return False
        if 'next_spell' not in mob:
            mob['next_spell'] = now + self.rng.uniform(*FIRST_SPELL)
            return False
        if now < mob['next_spell']:
            return False
        choice = self.choose(guid, mob, victim, target_pos, now)
        if choice is None:
            return False
        spell, target, point = choice
        self.start(guid, mob, spell, target, point, now)
        return True

    def ready(self, mob, spell, now):
        return mob.setdefault('spell_cd', {}).get(spell.id, 0) <= now

    def hurt_ally(self, guid, mob):
        """(guid, mob) of the most hurt creature in a fight within ALLY_RANGE under HEAL_BELOW."""
        hurt = [(m['hp'] / max(1, m['max_hp']), g, m) for g, m in self.g.creatures.items()
                if m['hp'] > 0 and m['hp'] < HEAL_BELOW * m['max_hp'] and m.get('pvp') is None
                and (g == guid or m.get('ai') == 'chase') and math.dist(m['pos'], mob['pos']) <= ALLY_RANGE]
        return min(hurt, key=lambda t: t[0])[1:] if hurt else None

    def choose(self, guid, mob, victim, target_pos, now):
        spells = [s for s in self.usable(guid, mob) if self.ready(mob, s, now)]
        heals = [s for s in spells if is_heal(s)]
        if heals:
            ally = self.hurt_ally(guid, mob)
            if ally is not None:
                return heals[0], ally[0], ally[1]['pos']
        buffs = [s for s in spells if is_self_buff(s) and not mob.get('buffed', {}).get(s.id, 0) > now]
        if buffs:
            return buffs[0], guid, mob['pos']
        distance = math.dist(mob['pos'], target_pos)
        attacks = [s for s in spells if not is_heal(s) and not is_self_buff(s)
                   and distance <= (s.range + combat.MELEE_RANGE if s.range else MELEE_REACH)]
        if not attacks:
            return None
        spell = self.rng.choice(attacks)
        around_me = area_effects(spell) and all(e.affect in AROUND_CASTER for e in area_effects(spell))
        return spell, (0 if around_me else victim), (mob['pos'] if around_me else target_pos)

    def cast_ms(self, mob, spell):
        ms = max(0, min(10000, spell.cast))
        if creature_rank(mob) in BOSS_RANKS and area_effects(spell):
            ms = max(ms, int(BOSS_WINDUP * 1000))
        return ms

    def start(self, guid, mob, spell, target, point, now):
        ms = self.cast_ms(mob, spell)
        if mob.get('moving'):
            mob['moving'] = False
            self.g.combat._stop(guid, mob)
        self.s.send(0x024a, wire.build_spell_start(guid, spell.id, ms, spell.visual, target, point))
        mob['cast'] = dict(spell=spell, target=target, point=point, end=now + ms / 1000)
        for e in area_effects(spell):
            centre = mob['pos'] if e.affect in AROUND_CASTER else point
            self.zones.append((centre, e.radius or combat.MELEE_RANGE, now + ms / 1000 + 0.5))
        log.info('%s %s (%#x) casts %s (%d) %d ms', self.s.peer, mob['name'], guid, spell.name, spell.id, ms)

    def interrupt(self, guid, mob, by=0):
        cast = mob.pop('cast', None)
        if cast is None:
            return False
        self.s.send(0x0251, wire.build_spell_failed(guid, cast['spell'].id, wire.INTERRUPTED))
        mob['next_spell'] = time.monotonic() + self.gap(mob)
        log.info('%s %s (%#x) interrupted (%s) by %#x', self.s.peer, mob['name'], guid,
                 cast['spell'].name, by)
        return True

    def drop(self, mob):
        """Evade / death: forget a cast without a packet (the creature leaves the fight)."""
        mob.pop('cast', None)
        mob.pop('next_spell', None)
        mob.pop('phase', None)
        mob.pop('swing_scale', None)

    # -- spell go --------------------------------------------------------------------------
    def finish(self, guid, mob, now):
        cast = mob.pop('cast')
        spell, target, point = cast['spell'], cast['target'], cast['point']
        hostile = not is_heal(spell) and not is_self_buff(spell)
        if hostile and target and target not in [p[0] for p in self.party()]:
            return                                          # victim died or left meanwhile
        if target and target in self.g.creatures:
            point = self.g.creatures[target]['pos']
        units = self.affected(guid, mob, spell, target, point)
        self.s.send(0x024b, wire.build_spell_go(guid, spell.id, spell.visual, target, point, spell.speed,
                                                hits=[u for u, _ in units] or None))
        mob['next_spell'] = now + self.gap(mob)
        cd = CC_COOLDOWN if is_control(spell) else HEAL_COOLDOWN if is_heal(spell) else 0
        mob.setdefault('spell_cd', {})[spell.id] = now + max(cd, spell.cooldown / 1000)
        if is_self_buff(spell):
            mob.setdefault('buffed', {})[spell.id] = now + max(1, spell.aura_ms) / 1000
        delay = min(math.dist(mob['pos'], point) / spell.speed, MAX_FLIGHT) if spell.speed > 0 and target else 0
        if delay > 0:
            self.later(delay, self.apply, guid, spell, target, point, 0)
        else:
            self.apply(guid, spell, target, point, 0)

    def affected(self, guid, mob, spell, target, point):
        """[(unit guid, kind)] where kind is 'party' (hero / bot) or 'creature'."""
        out = []
        for e in spell.effects or ():
            for unit in self.select(guid, mob, e, target, point):
                if unit not in out:
                    out.append(unit)
        return out

    def select(self, guid, mob, effect, target, point):
        affect = effect.affect
        if affect == sp.AFFECT_SELF:
            return [(guid, 'creature')]
        if affect in sp.FRIEND_AFFECTS:
            if affect in (sp.AFFECT_AREA_FRIEND, sp.AFFECT_PARTY, sp.AFFECT_POS_FRIEND, sp.AFFECT_POS_PARTY):
                radius = effect.radius or ALLY_RANGE
                return [(g, 'creature') for g, m in self.g.creatures.items()          # not hostile players (pvp.py)
                        if m['hp'] > 0 and m.get('pvp') is None and math.dist(m['pos'], mob['pos']) <= radius]
            return [(target if target in self.g.creatures else guid, 'creature')]
        if affect in AROUND_CASTER or affect in sp.TARGET_AREAS:
            centre = mob['pos'] if affect in AROUND_CASTER else point
            radius = effect.radius or combat.MELEE_RANGE
            return [(u, 'party') for u, pos, _b in self.party() if math.dist(pos, centre) <= radius]
        return [(target, 'party')] if target in [p[0] for p in self.party()] else []

    # -- values ------------------------------------------------------------------------------
    def roll(self, effect):
        return effect.base + (self.rng.randint(0, effect.rand) if effect.rand > 0 else 0)

    def scaled(self, spell, effect, level):
        base = self.roll(effect)
        n = rank_level(spell)
        return base * level / n if n else base

    def damage(self, mob, spell, effect, periodic=False):
        ref = combat.average_damage(mob['level'], mob)
        if effect.type in sp.WEAPON_EFFECTS:
            value = ref * (effect.misc or 100) / 100 + self.scaled(spell, effect, mob['level']) * 0.25
            return max(1, round(min(value, 3 * ref)))
        value = self.scaled(spell, effect, mob['level'])
        lo, hi = (0.15, 0.8) if periodic else (0.5, 3.0)
        return max(1, round(min(max(value, lo * ref), hi * ref)))

    def heal_amount(self, mob, spell, effect, ally):
        value = self.scaled(spell, effect, mob['level'])
        top = ally['max_hp']
        return max(1, round(min(max(value, 0.1 * top), 0.25 * top)))

    # -- effects -------------------------------------------------------------------------
    def apply(self, guid, spell, target, point, depth):
        mob = self.g.creatures.get(guid)
        if mob is None or mob['hp'] <= 0:
            return
        shown = set()                                  # one aura icon per unit and spell
        for e in spell.effects:
            units = self.select(guid, mob, e, target, point)
            if e.aura:
                self.apply_aura(guid, mob, spell, e, units, point, shown)
            elif e.type in DAMAGE or e.type in sp.WEAPON_EFFECTS:
                for unit, kind in units:
                    if kind == 'party':
                        self.hurt(guid, unit, spell.id, self.damage(mob, spell, e), weapon=e.type in sp.WEAPON_EFFECTS)
            elif e.type == sp.E_HEAL:
                for unit, kind in units:
                    ally = self.g.creatures.get(unit)
                    if kind == 'creature' and ally is not None:
                        self.heal_creature(guid, unit, spell.id, self.heal_amount(mob, spell, e, ally))
            elif e.type == sp.E_TRIGGER and depth < 2:
                triggered = book(self.s.server).get(e.misc)
                if triggered and self.rng.random() * 100 < (e.base or 100):
                    self.apply(guid, triggered, target, point, depth + 1)

    def apply_aura(self, guid, mob, spell, effect, units, point, shown):
        duration = spell.aura_ms
        if duration <= 0 or not units:
            return
        until = time.monotonic() + duration / 1000
        hostile = effect.affect not in sp.FRIEND_AFFECTS
        for unit, _kind in units:
            if unit not in shown:
                shown.add(unit)
                self.s.send(0x02b6, wire.build_aura_add(unit, guid, spell.id, spell.visual, duration, duration, hostile))
                self.later(duration / 1000, self.aura_off, unit, spell, guid)
        kind = effect.type
        if kind in (sp.A_PERIODIC_DAMAGE, sp.A_PERIODIC_HEAL):
            period = spell.period or duration
            ground = effect.affect in AROUND_CASTER or effect.affect in sp.TARGET_AREAS
            centre = None
            if ground:
                centre = mob['pos'] if effect.affect in AROUND_CASTER else point
                self.zones.append((centre, effect.radius or combat.MELEE_RANGE, until))
            for k in range(1, max(1, duration // period) + 1):
                self.later(k * period / 1000, self.tick, guid, spell, effect, [u for u, _ in units], centre)
        elif not hostile:
            if kind == MELEE_HASTE and effect.base > 0:
                mob['swing_scale'] = min(mob.get('swing_scale', 1.0), 100 / (100 + effect.base))
                self.later(duration / 1000, self.unhaste, guid)
        elif kind in CONTROL or kind == sp.A_SILENCE:
            for unit, _k in units:
                self.control(unit, kind, until, guid)

    def unhaste(self, guid):
        mob = self.g.creatures.get(guid)
        if mob is not None and mob.get('phase') != 3:
            mob.pop('swing_scale', None)

    def aura_off(self, unit, spell, caster):
        self.s.send(0x02b8, wire.build_aura_remove(unit, spell.id, spell.visual, caster))

    def tick(self, guid, spell, effect, units, centre):
        mob = self.g.creatures.get(guid)
        if mob is None or mob['hp'] <= 0:
            return
        if effect.type == sp.A_PERIODIC_HEAL:
            for unit in units:
                ally = self.g.creatures.get(unit)
                if ally is not None:
                    self.heal_creature(guid, unit, spell.id, self.heal_amount(mob, spell, effect, ally) // 3)
            return
        if centre is not None:                        # ground effect: whoever stands in it now
            radius = effect.radius or combat.MELEE_RANGE
            units = [u for u, pos, _b in self.party() if math.dist(pos, centre) <= radius]
        for unit in units:
            self.hurt(guid, unit, spell.id, self.damage(mob, spell, effect, periodic=True))

    def control(self, unit, kind, until, caster):
        if unit == self.hero():
            if kind == sp.A_SILENCE:
                self.hero_silenced_until = max(self.hero_silenced_until, until)
            else:
                self.hero_cc_until = max(self.hero_cc_until, until)
            g = self.g
            if g.casting and g.cast_timer is not None:      # the hero's own cast breaks
                g.cast_timer.cancel()
                g.cast_timer = None
                g.casting = False
                self.s.send(0x0251, wire.build_spell_failed(unit, 0, wire.INTERRUPTED))
            return
        bot = self.bots().get(unit)
        if bot is not None:
            attr = 'silenced_until' if kind == sp.A_SILENCE else 'cc_until'
            setattr(bot, attr, max(getattr(bot, attr, 0.0), until))

    # -- hitting units -------------------------------------------------------------------------
    def hurt(self, caster, unit, spell_id, amount, weapon=False):
        hero = self.hero()
        if unit == hero:
            if self.g.combat.hero_dead:
                return
            result = wire.DAMAGE_HIT
            if weapon:
                result, amount = combat.defend(amount, self.s._hero_stats()['attributes'], self.rng)
            f = self.s.hero_fields
            before = f.get(ch.F_HP, f.get(ch.F_MAX_HP, 100))
            amount = min(before, amount)
            self.s.send(0x0256, wire.build_spell_damage_log(caster, hero, spell_id, result, amount, hero))
            if amount:
                self.s.gm.set_fields({ch.F_HP: before - amount})
                if before - amount <= 0:
                    self.g.combat.hero_died(caster)
                else:
                    self.g.caster.hurt(caster, amount, 'melee' if weapon else 'spell')   # procs.py
            return
        bot = self.bots().get(unit)
        if bot is None or not bot.alive:
            return
        bot.take_spell(caster, spell_id, amount, self.rng if weapon else None)

    def heal_creature(self, caster, unit, spell_id, amount):
        ally = self.g.creatures.get(unit)
        if ally is None or ally['hp'] <= 0:
            return
        before = ally['hp']
        ally['hp'] = min(ally['max_hp'], before + amount)
        self.s.send(0x009e, world.build_value_update(unit, {ch.F_HP: ally['hp']}))
        self.s.send(0x0256, wire.build_spell_damage_log(caster, unit, spell_id, wire.DAMAGE_HEAL,
                                                        ally['hp'] - before, self.hero()))

    # -- party bots ------------------------------------------------------------------------------
    def danger(self, pos, now):
        """The zone `pos` stands in, else None (expired zones are dropped)."""
        self.zones = [z for z in self.zones if z[2] > now]
        inside = [z for z in self.zones if math.dist(pos, z[0]) < z[1]]
        return min(inside, key=lambda z: math.dist(pos, z[0])) if inside else None

    def near_zone(self, pos, now):
        return any(math.dist(pos, z[0]) < z[1] + 2 * ZONE_MARGIN for z in self.zones if z[2] > now)

    def escape(self, pos, zone):
        centre, radius, _ = zone
        dx, dz = pos[0] - centre[0], pos[2] - centre[2]
        d = math.hypot(dx, dz)
        if d < 0.01:
            dx, dz, d = 1.0, 0.0, 1.0
        k = (radius + ZONE_MARGIN) / d
        return (centre[0] + dx * k, pos[1], centre[2] + dz * k)

    def bot_react(self, bot, now):
        """From Bot.fight: True when the bot spent its step (controlled, dodging, interrupting)."""
        mono = time.monotonic()
        if getattr(bot, 'cc_until', 0) > mono:
            return True
        zone = self.danger(bot.pos, mono)
        if zone is not None:
            bot.walk(self.escape(bot.pos, zone))
            log.info('%s bot %s steps out of an area spell', self.s.peer, bot.name)
            return True
        if bot.klass == TANK and self.near_zone(bot.pos, mono):
            return True                         # wait at the edge until the area spell is over
        if getattr(bot, 'silenced_until', 0) > mono:
            return True
        if mono < bot.ready_at:
            return False
        if not hasattr(bot, 'interrupts'):
            bot.interrupts = interrupts(self.g.book, bot)
        if not bot.interrupts:
            return False
        for guid, mob in self.g.creatures.items():
            cast = mob.get('cast')
            if cast is None:
                continue
            left = cast['end'] - mono
            for spell in bot.interrupts:
                flight = math.dist(bot.pos, mob['pos']) / spell.speed if spell.speed > 0 else 0
                if (not bot.ready(spell, mono) or math.dist(bot.pos, mob['pos']) > bot.reach(spell)
                        or left - spell.cast / 1000 - flight < INTERRUPT_MIN_LEFT):
                    continue                     # not ready, out of reach, or it would land too late
                stun = max(1000, spell.aura_ms)

                def done(game, guid=guid, stun=stun):
                    target = game.creatures.get(guid)
                    if target is not None and self.interrupt(guid, target, by=bot.guid):
                        target['cc_until'] = max(target.get('cc_until', 0), time.monotonic() + stun / 1000)
                log.info('%s bot %s interrupts %s with %s', self.s.peer, bot.name, mob['name'], spell.name)
                bot.cast_spell(spell, guid, mob['pos'], done)
                return True
        return False

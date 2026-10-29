"""Hero spell casting from the client's spell data (spells.py / spell_data.py).

Wire per cast (all [C] readers, protocol/spell.py):
  C2S 0x0247 cast (u32 spell, u64 target)
  -> 0x0251 SpellCastFailed with a Hero::CanCast-style code, or
  -> 0x024a SpellStart (cast time; 0 for instants) ... then, when the cast completes,
     0x024b SpellGo (missile speed col 39, hit list), 0x024f SpellCooldown (spell, then the
     global cooldown), 0x009e field 10 (resource after the cost), and per affected unit
     0x009e HP + 0x0256 SpellDamageLog (0x14 hit, 5 crit, 0x0e heal). Projectiles apply
     their effects distance / speed after the SpellGo. Auras: 0x02b6 AuraAdd / 0x02b8 AuraRemove.

Server rules are [I] local policy (the client ships no damage formulas):
  - values from spell_effect: base + rand(0..col 10); weapon effects use the hero's weapon
    damage x misc % + base; AP effects AP x base %; crits from the hero's (spell) crit chance
    plus crit-chance modifiers, x1.5; no misses, resists, armour or spell power yet.
  - spells outside skills.json (Auto Attack without a weapon effect, legacy fixtures) hit for
    10 + 2 x level and heal for the same, as the first prototype did.
  - targets by spell_affect_type: area types use effect radius (col 5) around the caster or the
    target; chain types add up to 3 creatures within the radius of the target; friend types
    are always the hero (there are no parties).
  - periodic auras tick every col 32 ms for col 31 ms; stun/sleep/root-like states stop the
    creature AI for their duration; other states are shown (aura icon) but have no effect.
  - resource: costs are paid when the spell goes off; regeneration is power.py's (shared with
    the party bots).
"""
import logging
import math
import random
import time

from . import spells as sp
from . import hero_buffs, power, procs
from .combat import HERO_MELEE_REACH, SPELL_CRIT, armor_cut, crit_multiplier, hasted, physical, weapon_damage
from .protocol import character as ch, spell as wire

log = logging.getLogger(__name__)

MELEE_RANGE = HERO_MELEE_REACH  # range of col-21 == 0 spells (melee): combat.HERO_MELEE_REACH
AREA_RADIUS = 6.0            # [I] an area effect without a radius (col 5 == 0)
RANGE_SLACK = 3.0            # [I] CanCast adds the target's bounding radius to col 21
MAX_FLIGHT = 3.0             # seconds
LEGACY_GCD = 0.5             # [I] spells without col 28 data
REGEN_SECONDS = 1.0           # power.py: vigor / morale every second, mana and health every 8 s
PROC_TICK_SECONDS = 2.0       # aura 37 passive talents (procs.py 'tick')
# [I] Spell power / healing power add to a spell's damage / heal by a WoW-like coefficient:
# cast time / 3.5 s (instant spells count 1.5 s); a periodic aura spreads it over its ticks.
POWER_CAST_FLOOR, POWER_CAST_REF = 1500, 3500


def power_bonus(spell, effect, attributes, ticks=1):
    """Extra damage/heal from the caster's spell power (damage) or healing power (heals)."""
    from . import hero_stats as hs
    if attributes is None:
        return 0.0
    heal = effect.type == sp.E_HEAL or (effect.aura and effect.type in (sp.A_PERIODIC_HEAL, sp.A_EAT))
    if heal:
        power = attributes[hs.HEALING_POWER]
    elif effect.type == sp.E_DAMAGE or (effect.aura and effect.type == sp.A_PERIODIC_DAMAGE):
        power = max(attributes[s] for s in hs.SPELL_POWER)
    else:
        return 0.0
    coef = max(POWER_CAST_FLOOR, spell.cast or 0) / POWER_CAST_REF
    return power * coef / max(1, ticks)
CHAIN_EXTRA = 3
CONTROL_AURAS = {sp.A_STUN, sp.A_SLEEP, 44, 45}      # stun, sleep, fear, charm
E_REMOVE_AURA, E_RESET_COOLDOWN, E_HEAL_PCT, E_POWER_PCT = 12, 15, 26, 32   # [C data] effect labels
NO_POWER_ERROR = {sp.POWER_MANA: wire.NO_MANA, sp.POWER_MORALE: wire.NO_MORALE, sp.POWER_VIGOR: wire.NO_VIGOR}


class SpellCaster:
    def __init__(self, gameplay):
        self.g = gameplay
        self.s = gameplay.s
        self.rng = random.Random()
        self.cooldowns = {}          # spell id -> monotonic ready time
        self.buffs = {}              # spell id -> (expiry, [Modifier])
        self.stacks = {}             # spell id -> (expiry, count) of the auras on the hero
        self.proc_ready = {}         # triggered spell id -> monotonic time its proc can fire again
        self.proc_auras = {}         # spell id -> (expiry, Spell): running buffs with procs (Counter Stance)
        self.timers = set()
        self.regen_timer = None

    # -- plumbing -------------------------------------------------------------
    @property
    def book(self):
        return self.g.book

    def hero(self):
        return ch.wire_guid(self.s.selected_guid)

    def later(self, delay, fn, *args):
        def run():
            self.timers.discard(handle)
            if not self.g.closed and self.s.world_ready:
                fn(*args)
        handle = self.s.server.loop.call_later(delay, run)
        self.timers.add(handle)
        return handle

    def reset(self):
        for t in self.timers:
            t.cancel()
        self.timers.clear()
        if self.regen_timer:
            self.regen_timer.cancel()
        self.regen_timer = None
        self.buffs.clear()
        self.stacks.clear()
        self.proc_auras.clear()

    def start(self):
        if self.regen_timer:
            self.regen_timer.cancel()
        self.regen_timer = self.s.server.loop.call_later(REGEN_SECONDS, self._regen)

    def modifiers(self):
        now = time.monotonic()
        mods = list(self.g.talents.modifiers()) if self.g.talents else []
        mods += hero_buffs.set_modifiers(getattr(self.s, 'set_spells', ()))    # item set bonuses
        for spell_id, (expiry, buff_mods) in list(self.buffs.items()):
            if expiry <= now:
                del self.buffs[spell_id]
            else:
                mods.extend(buff_mods)
        return mods

    # -- procs (procs.py) ------------------------------------------------------------
    def procs(self):
        """The hero's procs: worn set bonuses, gear spells and Legendary gems, learned passive talents,
        running proc buffs."""
        passive = list(getattr(self.s, 'set_spells', ())) + list(getattr(self.s, 'gem_spells', ()))
        talents = self.g.talents
        if talents is not None and talents.learned:
            from .bot_talents import passive_spells
            passive += passive_spells(talents.book, talents.learned)
        now = time.monotonic()
        running = [spell for expiry, spell in self.proc_auras.values() if expiry > now]
        return procs.of(passive) + procs.of(running, periodic=False)

    def proc(self, event, spell=None, target=0, crit=False, detail=()):
        """Something happened to / by the hero: cast what it sets off."""
        if self.g.closed or not self.s.world_ready or self.g.combat.hero_dead:
            return
        found = self.procs()
        if not found:
            return
        for p, triggered in procs.roll(found, self.book, self.proc_ready, self.rng, event, spell, crit, detail):
            mob = self.g.creatures.get(target)
            point = mob['pos'] if mob is not None else self.s.hero_pos
            log.info('%s proc %s -> %s (%s)', self.s.peer, p.source, triggered.name or triggered.id, event)
            self.apply(triggered, target if mob is not None else 0, point, self.modifiers(), 1)

    def hurt(self, attacker, amount, kind):
        """The hero took `amount` from a creature's swing ('melee') or spell ('spell')."""
        if amount <= 0:
            return
        f = self.s.hero_fields
        tags = [kind]
        if time.monotonic() < getattr(self.g.creature_spells, 'hero_cc_until', 0):
            tags.append('cc')
        if f.get(ch.F_HP, 0) < f.get(ch.F_MAX_HP, 0) * procs.LOW_HP:
            tags.append('low')
        self.proc('hurt', target=attacker, detail=tuple(tags))

    def remove_aura(self, spell_id):
        """Dispel Spell Aura (Flame and Frost on a spell crit) / a used-up buff: off the hero."""
        spell = self.book.get(spell_id)
        had = spell_id in self.stacks or spell_id in self.buffs or spell_id in hero_buffs.buffs(self.s)
        self.stacks.pop(spell_id, None)
        self.buffs.pop(spell_id, None)
        self.proc_auras.pop(spell_id, None)
        hero_buffs.remove(self.s, spell_id)
        if had and spell is not None:
            self.s.send(0x02b8, wire.build_aura_remove(self.hero(), spell_id, spell.visual, self.hero()))

    def used_up(self, spell, mods):
        """Buffs spent by this cast ("next Winter Sleep spell"): col 24 bit 4, their modifier applied."""
        for m in mods:
            if m.source in self.buffs and m.applies(spell):
                buff = self.book.get(m.source)
                if buff is not None and procs.used_up(buff):
                    self.remove_aura(buff.id)

    def attributes(self):
        try:
            return self.s._hero_stats()['attributes']
        except Exception:                      # fixtures without an item catalog / row
            return None

    # -- validation ------------------------------------------------------------
    def fail(self, entry, code):
        self.s.send(0x0251, wire.build_spell_failed(self.hero(), entry, code))
        return False

    def resolve(self, spell, target):
        """-> (target guid, point, error)"""
        hero = self.hero()
        if spell.friendly:
            return hero, self.s.hero_pos, None   # [I] no other friends: heals land on the hero
        target = target or self.g.target
        mob = self.g.creatures.get(target)
        if mob is None or mob['hp'] <= 0:
            if spell.needs_enemy or not spell.effects:
                return 0, None, wire.NEED_TARGET
            return 0, self.s.hero_pos, None      # self-centred area spell
        limit = (spell.range or MELEE_RANGE) + (RANGE_SLACK if spell.range else 0)
        distance = math.dist(self.s.hero_pos, mob['pos'])
        if distance > limit or distance < spell.min_range:
            return target, mob['pos'], wire.OUT_OF_RANGE
        return target, mob['pos'], None

    def cast(self, entry, target, item=False):
        """`item`: the use spell of a consumable (consumables.py): not in the spellbook, no cost."""
        g = self.g
        if g.combat.hero_dead:
            return False
        spell = self.book.get(entry)
        if (entry not in g.known and not item) or spell is None:
            return self.fail(entry, wire.INVALID_SPELL)       # [C] CanCast: unknown spell
        now = time.monotonic()
        if g.casting or now < g.ready_at:
            return self.fail(entry, wire.CASTING)              # [C] CanCast: currently casting
        if now < self.cooldowns.get(entry, 0):
            return self.fail(entry, wire.NOT_READY)
        target, point, error = self.resolve(spell, target)
        if error:
            return self.fail(entry, error)
        mods = self.modifiers()
        cost = 0 if item else max(0, round(sp.modified(spell.cost, spell, mods, sp.OP_COST)))
        if cost > self.s.hero_fields.get(ch.F_RESOURCE, 0):
            return self.fail(entry, NO_POWER_ERROR.get(spell.power, wire.NO_MANA))
        cast_ms = sp.modified(spell.cast, spell, mods, sp.OP_CAST_TIME)
        cast_ms = max(0, min(10000, round(hasted(cast_ms, spell, self.attributes()))))
        hero = self.hero()
        self.s.send(0x024a, wire.build_spell_start(hero, entry, cast_ms, spell.visual, target, point))
        g.casting = True
        # The global cooldown runs from the press, alongside the cast bar [I, as WoW-style clients]:
        # before 2026-10-29 it started when the cast finished, adding 1 s after every cast.
        if spell.gcd:
            self.s.send(0x024f, wire.build_spell_cooldown(wire.CD_GLOBAL, 0, spell.gcd))
        g.ready_at = time.monotonic() + (spell.gcd / 1000 if spell.gcd else LEGACY_GCD)

        def complete():
            g.cast_timer = None
            g.casting = False
            if g.closed or not self.s.world_ready or g.combat.hero_dead:
                return
            aim = point
            if target and target != hero:
                mob = g.creatures.get(target)
                if mob is None:
                    self.fail(entry, wire.NEED_TARGET)
                    return
                aim = mob['pos']
            self.go(spell, target, aim, cost, mods)
        if cast_ms:
            g.cast_timer = self.s.server.loop.call_later(cast_ms / 1000, complete)
        else:
            complete()
        return True

    # -- spell go ----------------------------------------------------------------
    def go(self, spell, target, point, cost, mods):
        g, hero = self.g, self.hero()
        targets = self.affected(spell, target, point, mods)
        hits = [t for t in targets if t != hero] or ([target] if target else [])
        self.s.send(0x024b, wire.build_spell_go(hero, spell.id, spell.visual, target, point,
                                                spell.speed, hits=hits))
        g.quests.on_cast(spell.id, target)          # cast objectives (quests.py)
        self.used_up(spell, mods)
        cooldown = max(0, round(sp.modified(spell.cooldown, spell, mods, sp.OP_COOLDOWN)))
        if cooldown:
            self.cooldowns[spell.id] = time.monotonic() + cooldown / 1000
            self.s.send(0x024f, wire.build_spell_cooldown(wire.CD_SPELL, spell.id, cooldown))
        if cost:
            have = self.s.hero_fields.get(ch.F_RESOURCE, 0)
            self.s.gm.set_fields({ch.F_RESOURCE: max(0, have - cost)})
        distance = math.dist(self.s.hero_pos, point) if point else 0
        delay = min(distance / spell.speed, MAX_FLIGHT) if spell.speed > 0 and target != hero else 0
        if delay > 0:
            self.later(delay, self.apply, spell, target, point, mods, 0)
        else:
            self.apply(spell, target, point, mods, 0)

    def affected(self, spell, target, point, mods):
        """Union of the units the spell's effects select (for the SpellGo hit list)."""
        out = []
        for e in spell.effects or [None]:
            for t in self.select(e, spell, target, point, mods):
                if t not in out:
                    out.append(t)
        return out

    def select(self, effect, spell, target, point, mods):
        hero = self.hero()
        if effect is None:
            return [hero] if spell.friendly else ([target] if target else [])
        affect = effect.affect
        if affect in sp.FRIEND_AFFECTS:
            return [hero]
        radius = sp.modified(effect.radius, spell, mods, sp.OP_RADIUS) or AREA_RADIUS
        if affect in sp.ENEMY_AREAS or (affect in sp.TARGET_AREAS and not target):
            centre = self.s.hero_pos
        elif affect in sp.TARGET_AREAS:
            centre = point
        elif affect == sp.AFFECT_CHAIN and target:
            near = [g for g, m in self.g.creatures.items() if g != target and math.dist(m['pos'], point) <= radius]
            near.sort(key=lambda g: math.dist(self.g.creatures[g]['pos'], point))
            return [target] + near[:CHAIN_EXTRA]
        elif affect == sp.AFFECT_NEARBY:
            near = sorted(self.g.creatures, key=lambda g: math.dist(self.g.creatures[g]['pos'], self.s.hero_pos))
            return [g for g in near[:1] if math.dist(self.g.creatures[g]['pos'], self.s.hero_pos) <= radius]
        else:
            return [target] if target in self.g.creatures else []
        return [g for g, m in self.g.creatures.items() if math.dist(m['pos'], centre) <= radius]

    # -- effects ------------------------------------------------------------------
    def roll(self, effect):
        return effect.base + (self.rng.randint(0, effect.rand) if effect.rand > 0 else 0)

    def crit(self, spell, effect, mods, attributes):
        if attributes is None:
            return False
        from .hero_stats import CRIT_CHANCE, SPELL_CRIT_CHANCE
        physical = effect.school in (0, 7) or effect.type in sp.WEAPON_EFFECTS
        chance = attributes[CRIT_CHANCE if physical else SPELL_CRIT_CHANCE]
        chance += sum(m.value for m in mods if m.op == sp.OP_CRIT and m.applies(spell)) / 100
        return self.rng.random() < chance

    def weapon(self, effect, attributes):
        from . import hero_stats as hs
        if attributes is None:
            return 1, 2
        lo, hi = {sp.E_OFF_WEAPON: (hs.OH_MIN, hs.OH_MAX),
                  sp.E_RANGED_WEAPON: (hs.RANGED_MIN, hs.RANGED_MAX)}.get(effect.type, (hs.MH_MIN, hs.MH_MAX))
        if not attributes[hi]:
            lo, hi = hs.MH_MIN, hs.MH_MAX            # [I] no off-hand / ranged weapon: main hand
        return attributes[lo], attributes[hi]

    def amount(self, spell, effect, mods, attributes):
        if effect.type in sp.WEAPON_EFFECTS:
            value = weapon_damage(effect, attributes, self.rng)          # roll + AP, combat.py
        elif effect.type == sp.E_AP_DAMAGE and attributes is not None:
            from .hero_stats import ATTACK_POWER
            value = attributes[ATTACK_POWER] * effect.base / 100
        else:
            value = self.roll(effect) + power_bonus(spell, effect, attributes)
        return sp.modified(value, spell, mods, sp.OP_VALUE)

    def legacy_amount(self):
        return 10 + 2 * self.s.hero_fields.get(ch.F_LEVEL, 1)

    def apply(self, spell, target, point, mods, depth):
        """Run a spell's effects. depth > 0 for triggered spells (no cost / cooldown)."""
        hero = self.hero()
        immediate = [e for e in spell.effects if not e.aura]
        auras = [e for e in spell.effects if e.aura]
        attributes = self.attributes() if spell.effects else None
        if not spell.effects or spell.id == sp.AUTO_ATTACK:
            # [I] no effect data (or Auto Attack's "switch melee" effect): flat prototype values.
            amount = self.legacy_amount()
            if spell.id == sp.AUTO_ATTACK and attributes is not None:
                lo, hi = self.weapon(sp.Effect(0, 2, 0, 0, sp.E_MAIN_WEAPON, 0, 0, 0, 100), attributes)
                amount = max(1, self.rng.randint(min(lo, hi), max(lo, hi)))
            if spell.friendly:
                self.g.heal_hero(spell.id, amount)
            elif target in self.g.creatures:
                self.g.hit(spell.id, target, amount)
            return
        crits, melee, ranged = False, False, False
        for e in immediate:
            units = self.select(e, spell, target, point, mods)
            if e.type in (sp.E_DAMAGE, sp.E_AP_DAMAGE) or e.type in sp.WEAPON_EFFECTS:
                for unit in units:
                    if unit == hero or unit not in self.g.creatures:
                        continue
                    crit = self.crit(spell, e, mods, attributes)
                    crits = crits or crit
                    melee = melee or e.type in sp.WEAPON_EFFECTS
                    ranged = ranged or e.type == sp.E_RANGED_WEAPON
                    value = self.amount(spell, e, mods, attributes) * (crit_multiplier(e) if crit else 1)
                    value = hero_buffs.scaled(self.s, 'damage_done', value)
                    if physical(e):
                        value = armor_cut(self.g.creatures[unit], value, self.s.hero_fields.get(ch.F_LEVEL, 1))
                    self.g.hit(spell.id, unit, max(1, round(value)), wire.DAMAGE_CRIT if crit else wire.DAMAGE_HIT)
            elif e.type == sp.E_HEAL:
                crit = self.crit(spell, e, mods, attributes)
                crits = crits or crit
                value = self.amount(spell, e, mods, attributes) * (SPELL_CRIT if crit else 1)
                self.g.heal_hero(spell.id, max(1, round(value)), crit)
            elif e.type == sp.E_POWER:
                if e.affect not in (sp.AFFECT_ENEMY, sp.AFFECT_CHAIN):    # not Thunder Void's burn on the target
                    self.restore(self.roll(e))
            elif e.type == E_POWER_PCT and e.affect in sp.FRIEND_AFFECTS:
                self.restore(round(self.s.hero_fields.get(ch.F_MAX_RESOURCE, 0) * e.base / 10000))
            elif e.type == E_HEAL_PCT and e.affect in sp.FRIEND_AFFECTS:
                self.g.heal_hero(spell.id, max(1, round(self.s.hero_fields.get(ch.F_MAX_HP, 0) * e.base / 10000)))
            elif e.type == E_REMOVE_AURA and e.affect in sp.FRIEND_AFFECTS:
                self.remove_aura(e.misc)
            elif e.type == E_RESET_COOLDOWN and e.affect in sp.FRIEND_AFFECTS:
                self.reset_cooldowns(spell)
            elif e.type == sp.E_TELEPORT and depth == 0:
                self.later(0, self.s.travel.go_spot, e.misc)
            elif e.type == sp.E_TRIGGER and depth < 2:
                triggered = self.book.get(e.misc)
                if triggered and self.rng.random() * 100 < (e.base or 100):
                    self.apply(triggered, target, point, mods, depth + 1)
            elif e.type == sp.E_ETHEREAL_AOE and depth < 2:
                self.periodic_trigger(spell, e.misc, target, point, mods, depth, on_caster=False)
            else:
                log.debug('spell %d effect %d type %d [U] not simulated', spell.id, e.id, e.type)
        if auras:
            self.apply_auras(spell, auras, target, point, mods, depth)
        if depth == 0:                              # the hero's own cast: its procs (procs.py)
            self.proc('cast', spell, target, crits)
            if melee:
                self.proc('melee', spell, target, crits, ('ranged',) if ranged else ('melee',))

    def reset_cooldowns(self, spell):
        """Reset Cooldown: the spells in its group mask (Bloodthirsty: Shadow Blink), else all."""
        now = time.monotonic()
        for sid, ready in list(self.cooldowns.items()):
            other = self.book.get(sid)
            if ready <= now or other is None or other.id == spell.id:
                continue
            if (spell.mask or spell.mask2) and not ((spell.mask & other.mask) or (spell.mask2 & other.mask2)):
                continue
            self.cooldowns[sid] = now
            self.s.send(0x024f, wire.build_spell_cooldown(wire.CD_SPELL, sid, 0))

    def apply_auras(self, spell, auras, target, point, mods, depth):
        hero = self.hero()
        duration = round(sp.modified(spell.aura_ms, spell, mods, sp.OP_DURATION))
        on_hero = all(e.affect in sp.FRIEND_AFFECTS for e in auras)
        units = [hero] if on_hero else [u for u in self.select(auras[0], spell, target, point, mods)
                                        if u in self.g.creatures]
        if duration <= 0 or not units:
            return
        debuff = not on_hero and any(e.type in sp.DEBUFF_AURAS for e in auras)
        now = time.monotonic()
        until = now + duration / 1000
        count = procs.stack(self.stacks, spell, now, until) if on_hero else 1
        for unit in units:
            self.s.send(0x02b6, wire.build_aura_add(unit, hero, spell.id, spell.visual, duration, duration, debuff, count))
            self.later(duration / 1000, self.aura_expired, unit, spell)
        if on_hero:
            hero_buffs.add(self.s, spell, auras * count, duration)    # scrolls, food, self-buffs: real stats
            if any(e.type == sp.A_TRIGGER for e in auras):
                self.proc_auras[spell.id] = (until, spell)          # Counter Stance: procs while it runs
        for e in auras:
            if e.type in (sp.A_PERIODIC_DAMAGE, sp.A_PERIODIC_HEAL, sp.A_EAT, sp.A_DRINK):
                period = spell.period or duration
                ticks = max(1, duration // period)
                value = max(1, round(sp.modified(self.roll(e) + power_bonus(spell, e, self.attributes(), ticks),
                                                 spell, mods, sp.OP_PERIODIC)))
                for unit in units:
                    for k in range(1, ticks + 1):
                        self.later(k * period / 1000, self.tick, spell.id, unit, e.type, value)
            elif e.type in (sp.A_MOD_FLAT, sp.A_MOD_PCT) and on_hero:
                self.buffs[spell.id] = (until, sp.modifiers_of(spell) * count)
            elif e.type == sp.A_PERIODIC_TRIGGER and depth < 2:
                self.periodic_trigger(spell, e.misc, target, point, mods, depth, on_caster=on_hero)
            elif e.type in CONTROL_AURAS or (e.type == sp.A_SLOW and e.base >= 100):
                until = time.monotonic() + duration / 1000
                for unit in units:
                    mob = self.g.creatures.get(unit)
                    if mob is not None:
                        mob['cc_until'] = max(mob.get('cc_until', 0), until)

    def periodic_trigger(self, spell, triggered_id, target, point, mods, depth, on_caster):
        """Lightning Shield / Flame Storm / Permafrost: cast the named spell every period."""
        triggered = self.book.get(triggered_id)
        period = spell.period or 1000
        if triggered is None or spell.aura_ms <= 0:
            return
        for k in range(1, max(1, spell.aura_ms // period) + 1):
            self.later(k * period / 1000, self.retrigger, triggered, target, point, mods, depth + 1, on_caster)

    def retrigger(self, spell, target, point, mods, depth, on_caster):
        if on_caster:
            point = self.s.hero_pos
            target = 0
        self.apply(spell, target if target in self.g.creatures else 0, point, mods, depth)

    def tick(self, spell_id, unit, kind, value):
        if kind in (sp.A_PERIODIC_HEAL, sp.A_EAT):
            if unit == self.hero() and not self.g.combat.hero_dead:
                self.g.heal_hero(spell_id, value)
        elif kind == sp.A_DRINK:
            if unit == self.hero() and not self.g.combat.hero_dead:
                self.restore(value)
        elif unit in self.g.creatures:
            self.g.hit(spell_id, unit, value)

    def aura_expired(self, unit, spell):
        if unit == self.hero() and self.stacks.get(spell.id, (0,))[0] > time.monotonic() + 0.05:
            return                                   # refreshed since (a proc stacked it again)
        if unit == self.hero():
            if self.stacks.pop(spell.id, None) is None:
                return                               # dispelled already (remove_aura)
        if unit == self.hero() or unit in self.g.creatures:
            self.s.send(0x02b8, wire.build_aura_remove(unit, spell.id, spell.visual, self.hero()))

    def gain_power(self, amount):
        """Morale from fighting (power.on_swing / on_avoid); no message, the bar moves."""
        if amount > 0 and not self.g.combat.hero_dead:
            self.restore(amount)

    def set_power(self, value):
        f = self.s.hero_fields
        value = max(0, min(f.get(ch.F_MAX_RESOURCE, 0), int(value)))
        if value != f.get(ch.F_RESOURCE, 0):
            self.s.gm.set_fields({ch.F_RESOURCE: value})

    def restore(self, amount):
        f = self.s.hero_fields
        cur, top = f.get(ch.F_RESOURCE, 0), f.get(ch.F_MAX_RESOURCE, 0)
        if cur < top:
            self.s.gm.set_fields({ch.F_RESOURCE: min(top, cur + amount)})

    # -- resource regeneration ---------------------------------------------------------
    def _regen(self):
        """Every second: vigor and morale (power.passive); every TICK_SECONDS: mana and, out of
        combat, health (hero_stats RESOURCE_REGEN / HP_REGEN: the live game's per-8 s ticks)."""
        self.regen_timer = None
        if self.g.closed or not self.s.world_ready:
            return
        from . import hero_stats as hs
        f, combat = self.s.hero_fields, self.g.combat
        self.regen_clock = getattr(self, 'regen_clock', 0) + 1
        tick = self.regen_clock % round(power.TICK_SECONDS / REGEN_SECONDS) == 0
        if not combat.hero_dead:
            klass = self.s.selected_row['class'] if self.s.selected_row else 0
            cur = f.get(ch.F_RESOURCE, 0)
            change = power.passive(klass, cur, REGEN_SECONDS, combat.hero_in_combat)
            attributes = self.attributes() if tick else None
            if tick and power.uses_mana(klass) and attributes is not None:
                change += power.mana_per_tick(attributes[hs.RESOURCE_REGEN], combat.hero_in_combat)
            if change:
                self.set_power(cur + change)
            hp, top_hp = f.get(ch.F_HP, 0), f.get(ch.F_MAX_HP, 0)
            if tick and 0 < hp < top_hp and not combat.hero_in_combat and attributes is not None:
                self.s.gm.set_fields({ch.F_HP: min(top_hp, hp + max(1, attributes[hs.HP_REGEN]))})
        if combat.hero_in_combat and self.regen_clock % round(PROC_TICK_SECONDS / REGEN_SECONDS) == 0:
            self.proc('tick')                        # aura 37 passive talents (Martial Master)
        self.regen_timer = self.s.server.loop.call_later(REGEN_SECONDS, self._regen)

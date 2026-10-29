"""The hero's auto attack: C2S 0x0137 SendStartAttack starts a swing loop on the current target.

Wire [C] (CGameSession::HandleObjectCombat @0x100024ab8, docs/PROTOCOL.md):
  S2C 0x013B u64 unit, u64 target: sets the unit's target (vfunc +0x200) and starts its auto
      attack (vfunc +0x1d0).
  S2C 0x013E (protocol/combat.build_melee_result): one swing record, plays the attacker's swing
      toward the victim and shows the number (result 0x14 hit, 0x05 crit, 0x00 miss).
  S2C 0x013D u64 unit: Unit::StopAttack.
Before this the server answered 0x0137 with a cast of spell 5 "Auto Attack", whose only effect
is a self effect, so it landed on the hero as a 0-point heal: no swing and no damage.

Policy [I]:
  - Weapon: the ranged slot when the hero wears a ranged weapon (hero_stats RANGED_*), else the
    main hand (MH_*); a hero without a weapon swings for 1-2 every 2 s. Damage = a weapon roll +
    attack power DPS x speed; HIT_CHANCE / CRIT_CHANCE from hero_stats (crit x CRIT_MULTIPLIER).
  - Reach: MELEE_REACH metres for melee, RANGED_REACH for ranged. Out of reach the loop waits
    (the client walks the hero in) and swings once in reach.
  - The loop follows the hero's target (0x0138): a new live creature target is attacked next
    swing, no target / a dead one / the hero's death / a map change stops it (0x013D).
"""
import logging
import math
import random
import struct

from . import combat, hero_buffs as hs_buffs, hero_stats as hs, power
from .protocol import character as ch, combat as wire, spell as sp

log = logging.getLogger(__name__)

START_ATTACK = 0x013B
MELEE_REACH = combat.HERO_MELEE_REACH  # [I] combat.py; melee spells use the same
RANGED_REACH = 30.0             # [I] bow / gun range
DEFAULT_SWING_MS = 2000
CRIT_MULTIPLIER = 1.5
AUTO_ATTACK = 5                 # spell id the HP/kill path is booked under (no spell log sent)


def build_start_attack(unit, target):
    return struct.pack('<QQ', unit, target)


def build_stop_attack(unit):
    return struct.pack('<Q', unit)


class AutoAttack:
    def __init__(self, gameplay, rng=random):
        self.g = gameplay
        self.s = gameplay.s
        self.rng = rng
        self.target = 0
        self.timer = None
        self.map_id = None

    def hero(self):
        return ch.wire_guid(self.s.selected_guid)

    @property
    def active(self):
        return self.timer is not None

    # -- weapon ---------------------------------------------------------------------------
    def weapon(self, attributes):
        """(min, max, speed ms, reach)."""
        a = attributes
        if a[hs.RANGED_SPEED]:
            return a[hs.RANGED_MIN], a[hs.RANGED_MAX], a[hs.RANGED_SPEED], RANGED_REACH, a[hs.RANGED_AP_DPS]
        if a[hs.MH_SPEED]:
            return a[hs.MH_MIN], a[hs.MH_MAX], a[hs.MH_SPEED], MELEE_REACH, a[hs.AP_DPS]
        return 1, 2, DEFAULT_SWING_MS, MELEE_REACH, a[hs.AP_DPS]

    def attributes(self):
        try:
            return self.s._hero_stats()['attributes']
        except Exception:                       # fixtures without an item catalog / row
            return None

    # -- loop -----------------------------------------------------------------------------
    def start(self):
        target = self.g.target
        mob = self.g.creatures.get(target)
        if mob is None or mob['hp'] <= 0 or self.g.combat.hero_dead:
            return False
        self.target, self.map_id = target, self.s.map_id
        self.send_both(START_ATTACK, build_start_attack(self.hero(), target))
        if self.timer is None:
            self.swing()                                  # the first swing at once
        log.info('%s auto attack on %s', self.s.peer, mob['name'])
        return True

    def stop(self, notify=True):
        if self.timer is not None:
            self.timer.cancel()
            self.timer = None
        if self.target and notify and self.s.world_ready and self.s.selected_guid is not None:
            self.send_both(wire.STOP_ATTACK, build_stop_attack(self.hero()))
        self.target = 0

    def swing(self):
        self.timer = None
        g = self.g
        if g.closed or not self.s.world_ready or g.combat.hero_dead or self.s.map_id != self.map_id:
            return self.stop(notify=not g.closed and self.s.world_ready)
        if g.target != self.target:                       # the hero picked another target
            if g.target in g.creatures and g.creatures[g.target]['hp'] > 0:
                self.target = g.target
                self.send_both(START_ATTACK, build_start_attack(self.hero(), self.target))
            else:
                return self.stop()
        mob = g.creatures.get(self.target)
        if mob is None or mob['hp'] <= 0:
            return self.stop()
        attributes = self.attributes()
        lo, hi, speed, reach, ap_dps = self.weapon(attributes) if attributes else (1, 2, DEFAULT_SWING_MS, MELEE_REACH, 0)
        delay = max(500, int(combat.hasted(speed, None, attributes))) / 1000      # haste: faster swings
        if math.dist(self.s.hero_pos, mob['pos']) <= reach:
            self.hit(mob, lo, hi, speed, ap_dps, attributes)
        else:
            delay = 0.25                                  # wait for the hero to walk in
        if self.target and not g.closed:
            self.timer = self.s.server.loop.call_later(delay, self.swing)

    def hit(self, mob, lo, hi, speed, ap_dps, attributes):
        hero, target = self.hero(), self.target
        roll = self.rng.random()
        hit_chance = attributes[hs.HIT_CHANCE] if attributes else 0.0
        crit_chance = attributes[hs.CRIT_CHANCE] if attributes else 0.0
        if roll < max(0.0, 0.05 - hit_chance):            # [I] 5 % base miss, less with hit
            result, amount = sp.DAMAGE_MISS, 0
        else:
            amount = self.rng.randint(int(min(lo, hi)), int(max(lo, hi))) + ap_dps * speed / 1000
            crit = self.rng.random() < crit_chance
            result = sp.DAMAGE_CRIT if crit else sp.DAMAGE_HIT
            amount = max(1, round(hs_buffs.scaled(self.s, 'damage_done', amount * (CRIT_MULTIPLIER if crit else 1))))
            from .combat import armor_cut
            amount = armor_cut(mob, amount, self.s.hero_fields.get(ch.F_LEVEL, 1))
            if not self.g.is_dummy(mob):                   # dummies show every hit in full
                amount = min(amount, mob['hp'])
        self.send_both(wire.MELEE_RESULT, wire.build_melee_result(hero, target, result, amount))
        if amount:
            self.g.hit(AUTO_ATTACK, target, amount, result, log_damage=False)
            klass = self.s.selected_row['class'] if self.s.selected_row else 0
            self.g.caster.gain_power(power.on_swing(klass))          # warriors: morale
            self.g.caster.proc('melee', target=target, crit=result == sp.DAMAGE_CRIT,   # procs.py
                               detail=('ranged',) if attributes and attributes[hs.RANGED_SPEED] else ('melee',))
        else:
            self.g.combat.on_damaged(target, hero, 0)     # a miss still pulls the creature

    def send_both(self, opcode, payload):
        self.s.send(opcode, payload)
        try:
            from .visibility import Visibility
            Visibility.of(self.s.server).relay(self.s, opcode, payload)
        except Exception:
            log.debug('relay failed', exc_info=True)


def of(gameplay):
    a = getattr(gameplay, '_autoattack', None)
    if a is None:
        a = gameplay._autoattack = AutoAttack(gameplay)
    return a

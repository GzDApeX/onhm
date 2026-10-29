"""The hero's auto attack: C2S 0x0137 SendStartAttack (always u32 0 [C]) starts a swing loop on the
current target; the server picks melee or a ranged shot by distance.

Wire [C] (CGameSession::HandleObjectCombat @0x100024ab8, docs/PROTOCOL.md):
  S2C 0x013B u64 unit, u64 target: sets the unit's target and Unit::StartMeleeAttack() (+0x1d0).
  S2C 0x013C u64 unit, u64 target, u32 visual: Unit::StartRangeAttack(visual) (+0x1d8): the
      ranged stance (state 0x68); visual 0x51 = 81 "BOW ARROW EFFECT" (c_spellvisual) or 0 plays
      the bow-draw sound, another visual its own SpellVisualState sound.
  S2C 0x013F u64 unit, u64 target, u32 visual, f32 speed: Unit::RangeAttackLaunch (+0x1e0):
      launches the missile (SpellEffectMgr::AddMissileEffect) and plays the shot animation.
  S2C 0x013E (protocol/combat.build_melee_result): one swing record, the number (result 0x14 hit,
      0x05 crit, 0x00 miss); for a melee swing it also plays the swing.
  S2C 0x013D u64 unit: Unit::StopAttack.
Before 2026-10-29 every hero got 0x013B, so a ranger shooting a bow animated a melee swing.

Policy [I]:
  - Mode by distance: melee with the main hand (MH_*) within MELEE_REACH; else a shot with the
    ranged weapon (RANGED_*) between SHOT_MIN and SHOT_MAX, the range of Auto Shoot (spell_new
    6 / 7 col 20 / 21: 4 / 25 [C data]); otherwise the loop waits for the hero to walk in. A
    change of mode sends its start packet again. No weapon: 1-2 every 2 s.
  - A shot flies at SHOT_SPEED (Auto Shoot col 39 [C data]) and its record and damage land when it
    arrives; bows and guns use visual 81, wands (items col 2 == 20) the wand missile 15 [I].
  - Damage = a weapon roll + attack power DPS x speed; HIT_CHANCE / CRIT_CHANCE from hero_stats
    (a crit doubles, combat.PHYSICAL_CRIT); haste shortens the swing (combat.hasted).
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

START_ATTACK, START_RANGED, RANGED_LAUNCH = 0x013B, 0x013C, 0x013F
MELEE_REACH = combat.HERO_MELEE_REACH  # [I] combat.py; melee spells use the same
SHOT_MIN, SHOT_MAX = 4.0, 25.0  # [C data] Auto Shoot (spell_new 6 / 7) col 20 / 21
SHOT_SPEED = 10.0               # [C data] Auto Shoot col 39
BOW_VISUAL, WAND_VISUAL = 81, 15   # [C data] c_spellvisual "BOW ARROW EFFECT", "Wand_01_red"
WAND_SUBCLASS = 20              # [C data] items col 2; Auto Shoot(Magic) takes item subclass mask bit 20
DEFAULT_SWING_MS = 2000
AUTO_ATTACK = 5                 # spell id the HP/kill path is booked under (no spell log sent)
MELEE, RANGED = 'melee', 'ranged'


def build_start_attack(unit, target):
    return struct.pack('<QQ', unit, target)


def build_start_ranged(unit, target, visual):
    return struct.pack('<QQI', unit, target, visual)


def build_ranged_launch(unit, target, visual, speed):
    return struct.pack('<QQIf', unit, target, visual, speed)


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
        self.mode = None                # MELEE / RANGED: the stance last started on the client

    def hero(self):
        return ch.wire_guid(self.s.selected_guid)

    @property
    def active(self):
        return self.timer is not None

    # -- weapon ---------------------------------------------------------------------------
    def weapon(self, attributes, mode):
        """(min, max, speed ms, AP DPS) of the weapon for `mode`."""
        a = attributes
        if a is None:
            return 1, 2, DEFAULT_SWING_MS, 0
        if mode == RANGED:
            return a[hs.RANGED_MIN], a[hs.RANGED_MAX], a[hs.RANGED_SPEED], a[hs.RANGED_AP_DPS]
        if a[hs.MH_SPEED]:
            return a[hs.MH_MIN], a[hs.MH_MAX], a[hs.MH_SPEED], a[hs.AP_DPS]
        return 1, 2, DEFAULT_SWING_MS, a[hs.AP_DPS]

    def pick_mode(self, attributes, distance):
        """MELEE, RANGED, or None (out of both reaches: wait)."""
        ranged = bool(attributes and attributes[hs.RANGED_SPEED])
        if distance <= MELEE_REACH and (not ranged or attributes[hs.MH_SPEED] or distance < SHOT_MIN):
            return MELEE
        if ranged and SHOT_MIN <= distance <= SHOT_MAX:
            return RANGED
        return None

    def visual(self):
        """The shot's missile: the wand missile for a wand in the ranged slot, else the arrow."""
        try:
            rows = self.s.db.list_items(self.s.selected_guid)
        except Exception:
            return BOW_VISUAL
        for r in rows:
            if r['slot'] == hs.RANGED:                   # the worn ranged slot
                raw = self.s._raw(r['entry_id']) or {}
                return WAND_VISUAL if int(raw.get('2') or 0) == WAND_SUBCLASS else BOW_VISUAL
        return BOW_VISUAL

    def stance(self, mode):
        """Tell the client which attack this is (0x013B melee / 0x013C ranged) when it changes."""
        if mode == self.mode:
            return
        self.mode = mode
        if mode == RANGED:
            self.shot_visual = self.visual()
            self.send_both(START_RANGED, build_start_ranged(self.hero(), self.target, self.shot_visual))
        else:
            self.send_both(START_ATTACK, build_start_attack(self.hero(), self.target))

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
        if target != self.target:
            self.mode = None                              # the next swing sends its start packet
        self.target, self.map_id = target, self.s.map_id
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
        self.mode = None

    def swing(self):
        self.timer = None
        g = self.g
        if g.closed or not self.s.world_ready or g.combat.hero_dead or self.s.map_id != self.map_id:
            return self.stop(notify=not g.closed and self.s.world_ready)
        if g.target != self.target:                       # the hero picked another target
            if g.target in g.creatures and g.creatures[g.target]['hp'] > 0:
                self.target, self.mode = g.target, None
            else:
                return self.stop()
        mob = g.creatures.get(self.target)
        if mob is None or mob['hp'] <= 0:
            return self.stop()
        attributes = self.attributes()
        distance = math.dist(self.s.hero_pos, mob['pos'])
        mode = self.pick_mode(attributes, distance)
        delay = 0.25                                      # out of reach: wait for the hero to walk in
        if mode is not None:
            self.stance(mode)
            lo, hi, speed, ap_dps = self.weapon(attributes, mode)
            delay = max(500, int(combat.hasted(speed, None, attributes))) / 1000      # haste: faster swings
            if mode == RANGED:
                self.shoot(distance, lo, hi, speed, ap_dps, attributes)
            else:
                self.hit(mob, lo, hi, speed, ap_dps, attributes)
        if self.target and not g.closed:
            self.timer = self.s.server.loop.call_later(delay, self.swing)

    def shoot(self, distance, lo, hi, speed, ap_dps, attributes):
        """Launch the missile now (0x013F); the record and the damage land when it arrives."""
        target, visual = self.target, getattr(self, 'shot_visual', BOW_VISUAL)
        self.send_both(RANGED_LAUNCH, build_ranged_launch(self.hero(), target, visual, SHOT_SPEED))

        def land():
            mob = self.g.creatures.get(target)
            if self.g.closed or not self.s.world_ready or mob is None or mob['hp'] <= 0:
                return
            self.hit(mob, lo, hi, speed, ap_dps, attributes, target=target)
        self.s.server.loop.call_later(distance / SHOT_SPEED, land)

    def hit(self, mob, lo, hi, speed, ap_dps, attributes, target=None):
        hero, target = self.hero(), target or self.target
        roll = self.rng.random()
        hit_chance = attributes[hs.HIT_CHANCE] if attributes else 0.0
        crit_chance = attributes[hs.CRIT_CHANCE] if attributes else 0.0
        if roll < max(0.0, 0.05 - hit_chance):            # [I] 5 % base miss, less with hit
            result, amount = sp.DAMAGE_MISS, 0
        else:
            amount = self.rng.randint(int(min(lo, hi)), int(max(lo, hi))) + ap_dps * speed / 1000
            crit = self.rng.random() < crit_chance
            result = sp.DAMAGE_CRIT if crit else sp.DAMAGE_HIT
            amount = max(1, round(hs_buffs.scaled(self.s, 'damage_done', amount * (combat.PHYSICAL_CRIT if crit else 1))))
            from .combat import armor_cut
            amount = armor_cut(mob, amount, self.s.hero_fields.get(ch.F_LEVEL, 1))
            if not self.g.is_dummy(mob):                   # dummies show every hit in full
                amount = min(amount, mob['hp'])
        self.send_both(wire.MELEE_RESULT, wire.build_melee_result(hero, target, result, amount))
        if amount:
            self.g.hit(AUTO_ATTACK, target, amount, result, log_damage=False)
            if self.mode != RANGED:                                  # warriors: morale (power.py)
                klass = self.s.selected_row['class'] if self.s.selected_row else 0
                level = self.s.hero_fields.get(ch.F_LEVEL, 1)
                self.g.caster.gain_power(power.on_swing(klass, amount, level, speed, result == sp.DAMAGE_CRIT))
            self.g.caster.proc('melee', target=target, crit=result == sp.DAMAGE_CRIT,   # procs.py
                               detail=('ranged',) if self.mode == RANGED else ('melee',))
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

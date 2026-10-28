"""Spell book model: class kits by level, spell definitions from skills.json, talent modifiers.

Data comes from spell_data.py (column meanings and their evidence are listed there). This module
holds the local policies on top of it, all [I]:
  - kit: every non-talent line of the class's two trees from level 1; a talent-taught line
    once its talent is learned; rank r of an n-rank line from level rank_level(r, n), so the
    top rank arrives at the level cap 70 (the client ships no trainer / learn-level table).
  - modifiers: talent and self-aura rank spells with aura 8 "Modifier Spell Flat" or 9
    "Modifier Spell Flat by PCT" change the spells whose spell-group mask (spell_new col 44..47 as
    128 bits, spell_data.group_mask; the APK's spell_group names the bits) overlaps the modifier
    spell's own mask. Until 2026-10-20 only cols 44 and 46 were compared, so modifiers on groups
    33..64 and 97..128 (Courage, Winter Sleep, Ring of Healing, ...) never applied. Op meanings (effect col 11) are read off the talent texts:
    1 duration, 3 radius, 4 crit chance, 5 cast time, 6 cooldown, 7 cost, 8 crit damage,
    9 hit chance, 11 direct value, 19 periodic value. Others (12, 20, 25, 26, 29, 30 ...) are
    scripted behaviours [U] and are ignored.
"""
import json
import logging
from dataclasses import dataclass, field
from pathlib import Path

from .spell_data import group_mask

log = logging.getLogger(__name__)

LEVEL_CAP = 70
AUTO_ATTACK = 5
POWER_MANA, POWER_MORALE, POWER_VIGOR = 1, 2, 3
# [C] SpellCastTargetType handlers (SpellCastTarget::CastTarget* @0x1000f9798..): CanCast
# @0x10011477c auto-targets the nearest enemy for 1 and a friend for 6; 4 = friend.
TARGET_NONE, TARGET_ENEMY, TARGET_FRIEND, TARGET_CORPSE, TARGET_OTHER_FRIEND = 0, 1, 4, 5, 6
FRIENDLY_TARGETS = {TARGET_FRIEND, TARGET_OTHER_FRIEND}
# spell_affect_type [C data names]
AFFECT_SELF, AFFECT_ENEMY, AFFECT_ARC, AFFECT_AREA, AFFECT_FRIEND, AFFECT_CHAIN = 1, 2, 3, 4, 6, 7
AFFECT_FRONT_AREA, AFFECT_CHAIN_FRIEND, AFFECT_AREA_FRIEND, AFFECT_PARTY = 8, 9, 10, 11
AFFECT_NEARBY, AFFECT_CORPSE, AFFECT_AREA_TARGET = 12, 13, 14
AFFECT_POS_AREA, AFFECT_POS_FRIEND, AFFECT_POS_PARTY, AFFECT_TARGET_RECT, AFFECT_TARGET_CIRCLE = 16, 17, 18, 22, 23
ENEMY_AREAS = {AFFECT_ARC, AFFECT_AREA, AFFECT_FRONT_AREA}                     # around the caster
TARGET_AREAS = {AFFECT_AREA_TARGET, AFFECT_POS_AREA, AFFECT_TARGET_RECT, AFFECT_TARGET_CIRCLE}
FRIEND_AFFECTS = {AFFECT_SELF, AFFECT_FRIEND, AFFECT_CHAIN_FRIEND, AFFECT_AREA_FRIEND, AFFECT_PARTY,
                  AFFECT_POS_FRIEND, AFFECT_POS_PARTY, 19, 20, 21}
# Immediate effect types (spell_effect col 7 with col 6 == 0) [I data labels]
E_DAMAGE, E_HEAL, E_TRIGGER, E_MAIN_WEAPON, E_OFF_WEAPON, E_RANGED_WEAPON = 1, 3, 9, 23, 27, 28
E_AP_DAMAGE, E_ETHEREAL_AOE = 22, 30
E_POWER, E_TELEPORT = 6, 17          # mana potions ("Power Recover"), teleport scrolls (misc = spot)
WEAPON_EFFECTS = {E_MAIN_WEAPON, E_OFF_WEAPON, E_RANGED_WEAPON}
# Aura types (spell_aura_sub ids, col 7 with col 6 == 1) [C data names]
A_PERIODIC_DAMAGE, A_PERIODIC_HEAL, A_MOD_FLAT, A_MOD_PCT = 1, 2, 8, 9
A_TRIGGER, A_PERIODIC_TRIGGER, A_PERIODIC_HEAL_PCT, A_POWER_PCT = 15, 37, 21, 22
A_EAT, A_DRINK = 5, 6                # food: HP / resource every period [I data labels]
A_STUN, A_SLOW, A_CHILL, A_BURN, A_SLEEP, A_SILENCE, A_BLEED = 10, 7, 11, 12, 13, 31, 32
DEBUFF_AURAS = {A_PERIODIC_DAMAGE, A_SLOW, A_STUN, A_CHILL, A_BURN, A_SLEEP, A_SILENCE, A_BLEED,
                25, 35, 44, 45}
OP_DURATION, OP_RADIUS, OP_CRIT, OP_CAST_TIME, OP_COOLDOWN, OP_COST = 1, 3, 4, 5, 6, 7
OP_CRIT_DAMAGE, OP_HIT, OP_VALUE, OP_PERIODIC = 8, 9, 11, 19
APPLIED_OPS = {OP_DURATION, OP_RADIUS, OP_CRIT, OP_CAST_TIME, OP_COOLDOWN, OP_COST, OP_VALUE, OP_PERIODIC}


def rank_level(rank, ranks, cap=LEVEL_CAP):
    """[I] Level at which rank `rank` (1-based) of an n-rank line is learned."""
    if ranks <= 1 or rank <= 1:
        return 1
    return 1 + (rank - 1) * (cap - 1) // (ranks - 1)


@dataclass
class Effect:
    id: int
    affect: int
    radius: float           # metres (col 5 / 100)
    aura: int               # 0 immediate, 1 aura
    type: int
    school: int
    base: int
    rand: int
    misc: int
    label: str = ''


@dataclass
class Spell:
    id: int
    name: str
    rank: int = 1
    line: int = 0
    category: int = 0
    skillset: int = 0
    cast: int = 0
    cooldown: int = 0
    gcd: int = 0
    target: int = TARGET_ENEMY
    aura_ms: int = 0
    period: int = 0
    power: int = 0
    cost: int = 0
    min_range: float = 0.0
    range: float = 0.0
    speed: float = 0.0
    visual: int = 0
    mask: int = 0
    mask2: int = 0
    stacks: int = 0         # col 52: most stacks of this aura (Flame and Frost 5) [C data]
    interrupt: int = 0      # col 24: aura interrupt flags; 4 = used up by the next spell it modifies [I]
    effects: list = field(default_factory=list)

    @classmethod
    def from_record(cls, rec, effects):
        fx = [Effect(e, **effects[str(e)]) for e in rec.get('effects', ()) if str(e) in effects]
        keys = cls.__dataclass_fields__.keys() - {'effects'}
        return cls(effects=fx, **{k: rec[k] for k in keys if k in rec})

    @classmethod
    def from_raw(cls, spell_id, row):
        """gameplay.json rows only carry spell_new; used for spells outside skills.json (Auto
        Attack and the older 5000-series kit). No effect data: callers fall back to [I] values."""
        g = lambda col, d=0: row.get(str(col), d) if row else d
        return cls(id=spell_id, name=row.get('name', '') if row else '', rank=g(6, 1), line=g(29) or spell_id,
                   category=g(27), skillset=g(1), cast=g(16), cooldown=g(17), gcd=g(28),
                   target=g(30, TARGET_ENEMY), aura_ms=g(31), period=g(32), power=g(40), cost=g(41),
                   min_range=float(g(20, 0.0) or 0.0), range=float(g(21, 0.0) or 0.0),
                   speed=float(g(39, 0.0) or 0.0), visual=g(26), mask=group_mask(row or {}))

    @property
    def friendly(self):
        """Cast on the hero: a friend target type, or only self / friend effects (buffs)."""
        return self.target in FRIENDLY_TARGETS or (
            bool(self.effects) and all(e.affect in FRIEND_AFFECTS for e in self.effects))

    @property
    def needs_enemy(self):
        return self.target == TARGET_ENEMY or any(
            e.affect in (AFFECT_ENEMY, AFFECT_CHAIN) or e.affect in TARGET_AREAS for e in self.effects)


@dataclass
class Modifier:
    op: int
    value: int
    pct: bool
    mask: int
    mask2: int
    source: int

    def applies(self, spell):
        return bool((self.mask and spell.mask & self.mask) or (self.mask2 and spell.mask2 & self.mask2))


def modifiers_of(spell, rank_mult=1):
    """Modifier auras carried by a talent / buff rank spell."""
    out = []
    for e in spell.effects:
        if e.aura and e.type in (A_MOD_FLAT, A_MOD_PCT) and (spell.mask or spell.mask2):
            out.append(Modifier(e.misc, e.base * rank_mult, e.type == A_MOD_PCT, spell.mask, spell.mask2, spell.id))
    return out


def modified(value, spell, mods, op):
    flat = sum(m.value for m in mods if m.op == op and not m.pct and m.applies(spell))
    pct = sum(m.value for m in mods if m.op == op and m.pct and m.applies(spell))
    return (value + flat) * (100 + pct) / 100


class SpellBook:
    """skills.json + gameplay.json rows. Missing skills.json = legacy rows only."""

    def __init__(self, skills=None, raw_spells=None):
        skills = skills or {}
        effects = skills.get('effects', {})
        self.raw = raw_spells or {}
        self.spells = {int(k): Spell.from_record(v, effects) for k, v in skills.get('spells', {}).items()}
        self.item_spells = {int(k): v for k, v in skills.get('item_spells', {}).items()}   # item -> use spell
        self.classes = {int(k): v for k, v in skills.get('classes', {}).items()}
        self.talents = {t['id']: t for t in skills.get('talents', ())}
        self.by_line = {}
        for c in self.classes.values():
            for line in c['lines']:
                self.by_line[line['line']] = line

    @classmethod
    def load(cls, path, raw_spells=None):
        path = Path(path)
        skills = json.loads(path.read_text()) if path.exists() else None
        if skills is None:
            log.warning('%s missing: class kits fall back to the legacy starter spells', path)
        return cls(skills, raw_spells)

    def __bool__(self):
        return bool(self.classes)

    def get(self, spell_id):
        if spell_id in self.spells:
            return self.spells[spell_id]
        if spell_id in self.raw:
            entry = self.raw[spell_id]
            spell = Spell.from_raw(spell_id, entry.get('raw', {}))
            spell.name = entry.get('name', '')
            spell.visual = entry.get('visual_id', spell.visual)
            return spell
        return None

    def kit(self, klass, level, talents=()):
        """[I] Spell ids known by a class at a level with the given learned talent ids:
        the highest available rank of every available line, plus Auto Attack."""
        known = {AUTO_ATTACK}
        talents = set(talents)
        for line in self.classes.get(klass, {}).get('lines', ()):
            if line['talent'] and line['talent'] not in talents:
                continue
            ranks = line['ranks']
            got = [r for i, r in enumerate(ranks, 1) if rank_level(i, len(ranks)) <= level]
            if got:
                known.add(got[-1])
        return known

    def line_of(self, spell_id):
        spell = self.get(spell_id)
        return self.by_line.get(spell.line) if spell else None

    def same_name_in_kit(self, spell_id, kit):
        """Map an older-kit id (5000 series, same English name, e.g. saved bars) to the kit
        spell of that name; None when there is none."""
        spell = self.get(spell_id)
        if spell is None:
            return None
        for k in kit:
            other = self.get(k)
            if other and other.name == spell.name and other.id != spell.id:
                return k
        return None

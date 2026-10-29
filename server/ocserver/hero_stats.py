"""Hero max HP / resource and the 72-word CharacterAttribute block.

Wire facts [C] (client addresses), every number produced here is tagged:
  [C data] item bonuses read from items.tbl columns whose meaning the client code confirms;
  [I]      local base-stat / conversion policies. The client ships no class/level stat table
           (tables.bin has character_class/character_race only; the playercreateinfo tables
           named in the binary are server-side and not shipped), so base values are inferred.

[C] CharacterAttribute::read @0x10010a1fc reads 72 u32 in this order into struct offsets
ATTR_OFFSETS (Hero+0x8508, Hero::LoadFromCharacterStatsPacket @0x10010a1f0). It derives two
floats that are not on the wire: +0x6c melee DPS = ((min+max)/2)/(speed/1000) for main hand
(+0x1c/+0x20/+0x24) plus off hand (+0x34/+0x38/+0x3c), and +0x98 ranged DPS from +0x70/+0x74/+0x78.
Slot readers: ChrBasePage::UpdateProperty @0x10019f268 (page+8 = struct+0, _InitText
@0x10019f080), ChrMeleePage @0x1001a3400, ChrRangedPage @0x1001a54e8, ChrSpellPage @0x1001a6680,
ChrDefensePage @0x1001a1a28. Slots shown with SetSWFAccPropText(.., true) @0x10036265c draw in
a highlight colour when bit 31 is set; it is never set here. Full table: docs/GAMEPLAY.md.
"""
import json
import struct
from pathlib import Path

# Live-game readings per class and level (scripts/build_player_curves.py: Str/Agi/Sta/Wis, base
# HP and mana, XP to level, HP regen), levels 1..60 as read, 61..70 extended.
CURVES_PATH = Path(__file__).resolve().parents[1] / 'data' / 'catalog' / 'player_curves.json'
_CURVES = None


def curves():
    global _CURVES
    if _CURVES is None:
        _CURVES = json.loads(CURVES_PATH.read_text()) if CURVES_PATH.exists() else {}
    return _CURVES


def _at(table, level):
    if not table:
        return None
    level = max(1, min(70, level))
    return table.get(str(level)) if str(level) in table else table.get(level)

ATTR_U32 = 72
ATTR_OFFSETS = (list(range(0x00, 0x6c, 4)) + list(range(0x70, 0x88, 4)) + [0x8c, 0x88, 0x90, 0x94]
                + list(range(0x9c, 0x10c, 4)) + [0x114, 0x10c, 0x118, 0x110, 0x11c, 0x120, 0x124])
assert len(ATTR_OFFSETS) == ATTR_U32

# Wire slot indices (position in the 72-word block) [C labels, see module docstring].
RESOURCE_REGEN, HP_REGEN = 0, 1                     # base page "Restore" lines (per 8 s)
STRENGTH, AGILITY, STAMINA, WISDOM, ARMOR = 2, 3, 4, 5, 6
MH_MIN, MH_MAX, MH_SPEED = 7, 8, 9                  # damage, attack time in ms
OH_MIN, OH_MAX, OH_SPEED = 13, 14, 15
ATTACK_POWER, AP_DPS = 19, 20                       # AP_DPS is f32 ("Attack power: x (y DPS)")
HIT, HIT_CHANCE, CRIT, CRIT_CHANCE, HASTE, HASTE_RATIO = 21, 22, 23, 24, 25, 26   # chances f32 0..1
RANGED_MIN, RANGED_MAX, RANGED_SPEED = 27, 28, 29
RANGED_HIT_CHANCE, RANGED_AP, RANGED_AP_DPS = 34, 35, 36
SPELL_POWER = range(37, 43)                         # six schools; per-slot school is [I]
HEALING_POWER = 43
SPELL_HIT, SPELL_CRIT, SPELL_HASTE = 44, 45, 46
SPELL_HIT_CHANCE, SPELL_CRIT_CHANCE, SPELL_HASTE_RATIO = 47, 48, 49
MITIGATION = 50                                     # f32 "Physical mitigation"
DODGE, PARRY, BLOCK, BLOCK_VALUE = 51, 52, 53, 54
DODGE_CHANCE, PARRY_CHANCE, BLOCK_CHANCE = 55, 56, 57
RESISTANCE = range(58, 64)                          # six schools; per-slot school is [I]
RESILIENCE, PVP_REDUCTION = 70, 71
FLOAT_SLOTS = {AP_DPS, HIT_CHANCE, CRIT_CHANCE, HASTE_RATIO, RANGED_HIT_CHANCE, RANGED_AP_DPS,
               SPELL_HIT_CHANCE, SPELL_CRIT_CHANCE, SPELL_HASTE_RATIO, MITIGATION,
               DODGE_CHANCE, PARRY_CHANCE, BLOCK_CHANCE, PVP_REDUCTION}

# [C] Item stat types: proto+0x70..+0xb4 = 9 (type, value) pairs = items.tbl columns 28..45
# (proto offset = 4 * column, as for columns 1/3/5/11). Summed per type by
# IGM::UpdateHeroAccPropValue @0x10036299c; tooltip text per type is ItemProtoStringMgr
# +0x1a0 (_InitText @0x100344c40), used by Item::GetDesc @0x10011e274.
ITEM_STAT_COLUMNS = tuple((c, c + 1) for c in range(28, 46, 2))
IT_HEALTH, IT_MANA = 1, 2
IT_RESIST = (3, 4, 5, 6, 7, 8)                      # fire, frost, poison, energy, holy, shadow
IT_ALL_RESIST, IT_ARMOR = 9, 10
IT_STR, IT_AGI, IT_STA, IT_WIS = 11, 12, 13, 14
IT_AP, IT_RANGED_AP, IT_HIT, IT_CRIT, IT_DEFENSE = 15, 16, 17, 18, 19
IT_BLOCK, IT_BLOCK_VALUE, IT_DODGE, IT_PARRY = 20, 21, 22, 23
IT_SPELL_POWER, IT_SPELL_HIT, IT_SPELL_CRIT, IT_HEALING = 24, 25, 26, 27
IT_MANA_REGEN, IT_HP_REGEN = 28, 29                 # "per 8 sec"
IT_SCHOOL_SPELL_POWER = (46, 47, 48, 49, 50, 51)    # fire, frost, poison, energy, holy, shadow
IT_RESILIENCE, IT_HASTE, IT_SPELL_HASTE = 59, 60, 61
# [C] Item::GetDesc @0x10011e274 (ItemPrototype copy on the stack): class 4 shows col 54 as
# "%d Armor"; class 2 shows damage from f32 cols 48/49 and "Speed %.1f" from col 55 (ms).
COL_CLASS, COL_ARMOR, COL_DMG_MIN, COL_DMG_MAX, COL_SPEED = '1', '54', '48', '49', '55'
# [I] Weapon slots 13/14/15 (protocol/item.py WEAPON_SLOT_FIELDS) as main hand / off hand /
# ranged; inventory types 0xB/0xF/0x12 -> 13, 0xC/0x13 -> 14, 0xD/0x15 -> 15.
MAIN_HAND, OFF_HAND, RANGED = 13, 14, 15

# [C] Resource label by class (ChrBasePage::UpdateProperty @0x10019f268, field 33):
# 1 -> Morale (0x156), 3 -> Vigor (0x157), otherwise MP (0x155). Classes: catalog.CLASSES.
RESOURCE_NAMES = {1: 'Morale', 3: 'Vigor'}
FIXED_RESOURCE_MAX = 100        # [I] Morale / Vigor pools

# [I] Base primary stats: (level-1 value, gain per level) for Str, Agi, Sta, Wis.
CLASS_PROFILES = {
    1: ((20, 3.0), (14, 1.5), (18, 2.6), (8, 0.6)),     # Warrior
    2: ((8, 0.6), (10, 1.0), (12, 1.8), (22, 3.2)),     # Mage
    3: ((12, 1.2), (20, 3.0), (15, 2.2), (10, 1.0)),    # Ranger
    4: ((10, 1.0), (12, 1.4), (15, 2.2), (20, 2.8)),    # Monk
}
UNARMED = (1, 2, 2000)          # [I] min, max, attack time (ms) without a main-hand weapon


def resource_name(klass: int) -> str:
    return RESOURCE_NAMES.get(klass, 'MP')


def base_primary(klass: int, level: int, start=None) -> list[int]:
    """Str, Agi, Sta, Wis for a class at a level. `start`: the race/class's level-1 values from
    playercreateinfo col 11..14 ([C data], server_tables.py); without it the [I] CLASS_PROFILES
    bases. The per-level gains are [I] either way."""
    table = curves().get('primary', {}).get(str(klass))
    if table:
        # [C data: live readings] a Human of the class; another race adds the same gains to its
        # own level-1 values (playercreateinfo)
        now, first = _at(table, level), _at(table, 1)
        if start and len(start) == 4:
            return [int(s + n - f) for s, n, f in zip(start, now, first)]
        return list(now)
    profile = CLASS_PROFILES.get(klass, CLASS_PROFILES[1])
    if start and len(start) == 4:
        profile = [(base, gain) for base, (_, gain) in zip(start, profile)]
    level = max(1, level)
    return [int(base + gain * (level - 1)) for base, gain in profile]


# Balance notes (2026-10-23 balance pass). No per-level hero stat table exists in either client:
# iOS tables.bin (297 tables), the APK's tables.bin (312) and conf.bin (315) were listed in full;
# only playercreateinfo carries level-1 stats, and no level -> HP/XP array is in the iOS binary
# or the APK's libgame.so (scan for increasing u32 runs). ChrBasePage::UpdateProperty
# @0x10019f268 only shows what 0x0099 sends. So the per-level bases below stay [I], but they are
# fitted to the game's own numbers:
#   * [C data] item budgets are WoW 2.x's: a level-3 gem is +15 Str = +15 Agi = +15 Wis = +22 Sta =
#     +30 AP = +18 spell power = +33 healing = +15 crit/dodge/haste rating (String_Item 11420..),
#     so stamina, wisdom and ratings convert the WoW 2.x way (10 HP per Stamina and 15 MP per
#     Wisdom past the first 20, the 2.x rating tables, the 2.x armour curve).
#   * [C data] creature_proto: a same-level normal (rank 0) has 0.7-1.1x an unequipped hero's HP
#     and needs 10-20 of its swings (col 14/15) to kill one, as in WoW: level 1 93 HP /
#     7 per swing, 20: 738 / 51, 40: 1736 / 208, 60: 3660 / 366, 70 (open world): 3900 / 470.
#   * [C data] spells: max-rank Fireball costs 462 MP and Rapid Healing 945 at 70, rank 1 27 and 56;
#     the MP pool holds ~4 rank-1 nukes at level 1 and ~10 (unequipped) to ~20 (raid gear) at 70.
#   [U] potions and food are bigger than these pools (level-70 Arena Healing Potion 5110-6385 HP,
#     food 10,000 HP / 15,000 MP): they may have been tuned for PvP or the legend content.
def base_max_hp(stamina: int, level: int, klass: int = 0) -> int:
    """[I] 60 + 6 L + 0.75 L^2, plus 1 HP for each of the first 20 Stamina and 10 for each
    point after (WoW 2.x). Unequipped warriors: 86 at 1, 970 at 20, 4650 at 60, 5945 at 70."""
    base = _at(curves().get('base_hp', {}).get(str(klass)), level)
    if base is not None:
        return int(base + 10 * stamina)     # [C data: live readings] class base + 10 per Stamina
    return int(60 + 6 * level + 0.75 * level * level + min(stamina, 20) + 10 * max(0, stamina - 20))


def base_max_resource(klass: int, wisdom: int, level: int) -> int:
    """[I] MP: 60 + 15 L, plus 1 for each of the first 20 Wisdom and 15 for each point after
    (WoW 2.x Intellect). Morale and Vigor are fixed 100-point pools."""
    if klass in RESOURCE_NAMES:
        return FIXED_RESOURCE_MAX
    base = _at(curves().get('base_mana', {}).get(str(klass)), level)
    if base is not None:
        return int(base + 15 * wisdom)      # [C data: live readings] class base + 15 per Wisdom
    return 60 + 15 * level + min(wisdom, 20) + 15 * max(0, wisdom - 20)


# [I] Rating points for 1 % at level 70: WoW 2.x's combat rating table (the item budgets above
# match it). Lower levels need (20 + L) / 90 of that (WoW's own low-level scaling is far steeper,
# and this game's level-10 gear already carries ratings).
RATING_70 = {'hit': 15.77, 'crit': 22.08, 'haste': 15.77, 'spell_hit': 12.62, 'spell_crit': 22.08,
             'spell_haste': 15.77, 'dodge': 18.92, 'parry': 23.65, 'block': 7.88, 'resilience': 39.42}


def rating_chance(rating: int, level: int, base: float = 0.0, cap: float = 0.75, kind: str = 'crit') -> float:
    """[I] Rating -> chance (0..1) for a rating kind of RATING_70 at `level`."""
    per_percent = RATING_70[kind] * (20 + max(1, min(70, level))) / 90
    return min(cap, base + rating / (100 * per_percent))


def armor_mitigation(armor: int, level: int) -> float:
    """[I] WoW 2.x: armour / (armour + 400 + 85 L) below level 60, armour / (armour + 467.5 L -
    22167.5) from 60, at most 75 %. A same-level attacker is assumed."""
    k = 400 + 85 * level if level < 60 else 467.5 * level - 22167.5
    return min(0.75, armor / (armor + k)) if armor > 0 else 0.0


def attack_power(klass: int, level: int, strength: int, agility: int) -> int:
    """[C data: live readings, exact on every row] warrior 3L + 2 Str - 20, mage 3L + Str - 6,
    ranger 2L + Str + Agi - 20, monk 2L + 2 Str - 20."""
    return max(0, {1: 3 * level + 2 * strength - 20, 2: 3 * level + strength - 6,
                   3: 2 * level + strength + agility - 20, 4: 2 * level + 2 * strength - 20}
                  .get(klass, 2 * strength))


def hp_regen(klass: int, stamina: int) -> int:
    """HP back per 8 s out of combat: a + b x Stamina fitted per class to the live readings
    (warrior exactly 9 + 2 Sta)."""
    fit = curves().get('regen', {}).get(str(klass))
    if not fit:
        return 2 + stamina // 10
    return max(1, round(fit[0] + fit[1] * stamina))


def item_bonuses(equipped_raws) -> dict[int, int]:
    """[C data] Sum of the 9 stat pairs of every equipped item (type -> total), plus
    'armor' from col 54 of class-4 items. Values <= 0 are skipped, as in
    UpdateHeroAccPropValue @0x10036299c."""
    totals: dict = {}
    for raw in equipped_raws:
        for type_col, value_col in ITEM_STAT_COLUMNS:
            stat, value = int(raw.get(str(type_col), 0)), int(raw.get(str(value_col), 0))
            if value > 0:
                totals[stat] = totals.get(stat, 0) + value
        if int(raw.get(COL_CLASS, 0)) == 4:
            totals['armor'] = totals.get('armor', 0) + max(0, int(raw.get(COL_ARMOR, 0)))
    return totals


def _weapon(raw):
    """(min, max, speed ms) for a class-2 item [C cols], else None."""
    if not raw or int(raw.get(COL_CLASS, 0)) != 2 or not int(raw.get(COL_SPEED, 0)):
        return None
    return int(raw.get(COL_DMG_MIN, 0)), int(raw.get(COL_DMG_MAX, 0)), int(raw.get(COL_SPEED, 0))


def compute(klass: int, level: int, equipped: dict[int, dict] | None = None, start=None,
            extra_stats=()) -> dict:
    """equipped: equipment slot -> raw item prototype. Returns max_hp, max_resource, resource
    name and the 72 attribute values (ints, or floats for FLOAT_SLOTS)."""
    equipped = equipped or {}
    bonus = item_bonuses(equipped.values())
    for stat, value in extra_stats:          # random item prefixes (server_tables.prefix_stats)
        if value > 0:
            bonus[stat] = bonus.get(stat, 0) + value
    b = lambda stat: bonus.get(stat, 0)
    strength, agility, stamina, wisdom = (
        v + b(t) for v, t in zip(base_primary(klass, level, start), (IT_STR, IT_AGI, IT_STA, IT_WIS)))
    max_hp = base_max_hp(stamina, level, klass) + b(IT_HEALTH)
    max_resource = base_max_resource(klass, wisdom, level)
    if klass not in RESOURCE_NAMES:
        max_resource += b(IT_MANA)

    a = [0] * ATTR_U32
    a[STRENGTH], a[AGILITY], a[STAMINA], a[WISDOM] = strength, agility, stamina, wisdom
    a[ARMOR] = bonus.get('armor', 0) + b(IT_ARMOR) + 2 * agility          # [I] +2 per Agility
    a[HP_REGEN] = hp_regen(klass, stamina) + b(IT_HP_REGEN)                  # per 8 s
    # per 8 s: the live tick from Wisdom (power.mana_tick, readings) + items' mana regen
    from .power import mana_tick
    a[RESOURCE_REGEN] = (0 if klass in RESOURCE_NAMES else mana_tick(klass, wisdom) + b(IT_MANA_REGEN))

    main = _weapon(equipped.get(MAIN_HAND)) or UNARMED
    a[MH_MIN], a[MH_MAX], a[MH_SPEED] = main
    off = _weapon(equipped.get(OFF_HAND))
    if off:
        a[OH_MIN], a[OH_MAX], a[OH_SPEED] = off
    ranged = _weapon(equipped.get(RANGED))
    if ranged:
        a[RANGED_MIN], a[RANGED_MAX], a[RANGED_SPEED] = ranged

    # [I] attack power: 2 per Strength (melee) / Agility (ranged); 14 AP = 1 DPS.
    a[ATTACK_POWER] = attack_power(klass, level, strength, agility) + b(IT_AP)
    a[AP_DPS] = a[ATTACK_POWER] / 14
    # "+Attack Power" on gear counts for ranged too; "+Ranged Attack Power" only for ranged [I, WoW]
    a[RANGED_AP] = (attack_power(3, level, strength, agility) if klass == 3 else 2 * agility) + b(IT_AP) + b(IT_RANGED_AP)
    a[RANGED_AP_DPS] = a[RANGED_AP] / 14
    a[HIT], a[CRIT], a[HASTE] = b(IT_HIT), b(IT_CRIT), b(IT_HASTE)
    a[HIT_CHANCE] = a[RANGED_HIT_CHANCE] = rating_chance(a[HIT], level, kind='hit')
    a[CRIT_CHANCE] = rating_chance(a[CRIT], level, base=0.05, kind='crit')
    a[HASTE_RATIO] = rating_chance(a[HASTE], level, kind='haste')

    spell_power = wisdom + b(IT_SPELL_POWER)                                  # [I] +1 per Wisdom
    for slot, school in zip(SPELL_POWER, IT_SCHOOL_SPELL_POWER):
        a[slot] = spell_power + b(school)
    a[HEALING_POWER] = wisdom + b(IT_HEALING)
    a[SPELL_HIT], a[SPELL_CRIT], a[SPELL_HASTE] = b(IT_SPELL_HIT), b(IT_SPELL_CRIT), b(IT_SPELL_HASTE)
    a[SPELL_HIT_CHANCE] = rating_chance(a[SPELL_HIT], level, kind='spell_hit')
    a[SPELL_CRIT_CHANCE] = rating_chance(a[SPELL_CRIT], level, base=0.05, kind='spell_crit')
    a[SPELL_HASTE_RATIO] = rating_chance(a[SPELL_HASTE], level, kind='spell_haste')

    a[MITIGATION] = armor_mitigation(a[ARMOR], level)
    a[DODGE], a[PARRY], a[BLOCK] = b(IT_DODGE), b(IT_PARRY), b(IT_BLOCK)
    a[BLOCK_VALUE] = b(IT_BLOCK_VALUE)
    a[DODGE_CHANCE] = rating_chance(a[DODGE], level, base=0.05, kind='dodge')
    a[PARRY_CHANCE] = rating_chance(a[PARRY], level, kind='parry')
    a[BLOCK_CHANCE] = rating_chance(a[BLOCK], level, kind='block')
    for slot, school in zip(RESISTANCE, IT_RESIST):
        a[slot] = b(school) + b(IT_ALL_RESIST)
    a[RESILIENCE] = b(IT_RESILIENCE)
    a[PVP_REDUCTION] = rating_chance(a[RESILIENCE], level, cap=0.5, kind='resilience')
    return dict(max_hp=max_hp, max_resource=max_resource, resource=resource_name(klass),
                attributes=a)


def pack_attributes(values) -> bytes:
    """72 u32: ints masked to 31 bits (bit 31 is the client's highlight flag), FLOAT_SLOTS as
    IEEE-754 f32 bits."""
    if len(values) != ATTR_U32:
        raise ValueError('expected 72 attribute values')
    words = [struct.unpack('<I', struct.pack('<f', float(v)))[0] if i in FLOAT_SLOTS
             else max(0, min(0x7fffffff, int(v))) for i, v in enumerate(values)]
    return struct.pack('<72I', *words)


def build_player_attribute_respon(values) -> bytes:
    """S2C 0x0099 [C] CGameSession::HandlePlayerAttributeRespon @0x100020814: the whole body is
    Hero::LoadFromCharacterStatsPacket (72 u32, no guid); it then refreshes
    DlgCharacter::UpdateCharacterAttributes and IGM::UpdateHeroAccPropValue. Answers C2S 0x0098
    SendRequestPlayerAttribute @0x10001d330 (u64 guid)."""
    return pack_attributes(values)

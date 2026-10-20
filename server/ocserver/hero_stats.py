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
import struct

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
    profile = CLASS_PROFILES.get(klass, CLASS_PROFILES[1])
    if start and len(start) == 4:
        profile = [(base, gain) for base, (_, gain) in zip(start, profile)]
    level = max(1, level)
    return [int(base + gain * (level - 1)) for base, gain in profile]


def base_max_hp(stamina: int, level: int) -> int:
    """[I] Tuned so a hero is a little tougher than a median creature_proto row of its level
    (col 7: ~84 HP at level 1, ~290 at 10, ~5100 at 70)."""
    return int(50 + 2 * stamina + 8 * level + 0.9 * level * level)


def base_max_resource(klass: int, wisdom: int, level: int) -> int:
    """[I] MP pool from Wisdom; Morale and Vigor are fixed 100-point pools."""
    if klass in RESOURCE_NAMES:
        return FIXED_RESOURCE_MAX
    return 20 + 3 * wisdom + 5 * level


def rating_chance(rating: int, level: int, base: float = 0.0, cap: float = 0.75) -> float:
    """[I] Rating -> chance (0..1)."""
    return min(cap, base + rating / (100 + 20 * max(1, level)))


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
    max_hp = base_max_hp(stamina, level) + b(IT_HEALTH)
    max_resource = base_max_resource(klass, wisdom, level)
    if klass not in RESOURCE_NAMES:
        max_resource += b(IT_MANA)

    a = [0] * ATTR_U32
    a[STRENGTH], a[AGILITY], a[STAMINA], a[WISDOM] = strength, agility, stamina, wisdom
    a[ARMOR] = bonus.get('armor', 0) + b(IT_ARMOR) + 2 * agility          # [I] +2 per Agility
    a[HP_REGEN] = 2 + stamina // 10 + b(IT_HP_REGEN)                         # [I]
    a[RESOURCE_REGEN] = (0 if klass in RESOURCE_NAMES else 2 + wisdom // 5) + b(IT_MANA_REGEN)  # [I]

    main = _weapon(equipped.get(MAIN_HAND)) or UNARMED
    a[MH_MIN], a[MH_MAX], a[MH_SPEED] = main
    off = _weapon(equipped.get(OFF_HAND))
    if off:
        a[OH_MIN], a[OH_MAX], a[OH_SPEED] = off
    ranged = _weapon(equipped.get(RANGED))
    if ranged:
        a[RANGED_MIN], a[RANGED_MAX], a[RANGED_SPEED] = ranged

    # [I] attack power: 2 per Strength (melee) / Agility (ranged); 14 AP = 1 DPS.
    a[ATTACK_POWER] = 2 * strength + b(IT_AP)
    a[AP_DPS] = a[ATTACK_POWER] / 14
    a[RANGED_AP] = 2 * agility + b(IT_RANGED_AP)
    a[RANGED_AP_DPS] = a[RANGED_AP] / 14
    a[HIT], a[CRIT], a[HASTE] = b(IT_HIT), b(IT_CRIT), b(IT_HASTE)
    a[HIT_CHANCE] = a[RANGED_HIT_CHANCE] = rating_chance(a[HIT], level)
    a[CRIT_CHANCE] = rating_chance(a[CRIT], level, base=0.05)
    a[HASTE_RATIO] = rating_chance(a[HASTE], level)

    spell_power = wisdom + b(IT_SPELL_POWER)                                  # [I] +1 per Wisdom
    for slot, school in zip(SPELL_POWER, IT_SCHOOL_SPELL_POWER):
        a[slot] = spell_power + b(school)
    a[HEALING_POWER] = wisdom + b(IT_HEALING)
    a[SPELL_HIT], a[SPELL_CRIT], a[SPELL_HASTE] = b(IT_SPELL_HIT), b(IT_SPELL_CRIT), b(IT_SPELL_HASTE)
    a[SPELL_HIT_CHANCE] = rating_chance(a[SPELL_HIT], level)
    a[SPELL_CRIT_CHANCE] = rating_chance(a[SPELL_CRIT], level, base=0.05)
    a[SPELL_HASTE_RATIO] = rating_chance(a[SPELL_HASTE], level)

    a[MITIGATION] = min(0.75, a[ARMOR] / (a[ARMOR] + 400 + 85 * level))     # [I] WoW-like curve
    a[DODGE], a[PARRY], a[BLOCK] = b(IT_DODGE), b(IT_PARRY), b(IT_BLOCK)
    a[BLOCK_VALUE] = b(IT_BLOCK_VALUE)
    a[DODGE_CHANCE] = rating_chance(a[DODGE], level, base=0.05)
    a[PARRY_CHANCE] = rating_chance(a[PARRY], level)
    a[BLOCK_CHANCE] = rating_chance(a[BLOCK], level)
    for slot, school in zip(RESISTANCE, IT_RESIST):
        a[slot] = b(school) + b(IT_ALL_RESIST)
    a[RESILIENCE] = b(IT_RESILIENCE)
    a[PVP_REDUCTION] = rating_chance(a[RESILIENCE], level, cap=0.5)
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

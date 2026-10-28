"""Attribute buffs on the hero: what scrolls, food, elixirs, Dan pills and blessings do, the hero's
own buff spells and the party bots' buffs on the hero, plus the hero's learned talents' passive
attribute auras. Before this they only showed their aura icon.

Data [C data: spell_new effects, aura col 6 == 1]: aura 4 "Modifier Attribute" (flat), 14 "by PCT"
and 30 "ConvertAttToAtt" (talents only), misc = the attribute. The meaning of each code is read
off the client's own spell texts (String_Spell_en, the spell's col 7) [C data]:
  aura 4, flat:
    0 armour, 1 max HP, 2 mana, 3..8 resistances, 9 all resistances, 25..28 Str/Agi/Sta/Wis,
    29 attack power, 30/38 spell power, 31 hit level, 32 crit level, 34 block level, 35 block
    value, 36 dodge level, 37 parry level, 39 spell hit level, 40 spell crit level, 41 healing
    power, 42 mana regen, 43 HP and mana regen, 89 resilience, 92 haste level, 94 spell haste
    level (all as item stats, so every derived number follows: HP from Stamina...);
    18 crit, 19 hit, 20 block, 22 parry, 90 spell crit, 93 haste, 95 spell haste chance in
    percentage points (Small Cake: "critical chance, block chance, and critical spell chance by
    5 %": 18, 20, 90).
  aura 14, percent:
    1 max HP, 25..28 the primary stats, 89 resilience (% of the unbuffed value);
    32 / 34 / 40 crit / block / spell crit chance in points (Birthday Cake's text says
    "critical chance, block chance, and critical spell chance by 10 %");
    77 / 78 damage done (Power Bread "The damage you inflict increases by 20 %");
    82 kill XP (Saintly Blessing "Experience gained from killing monsters increased by 50 %");
    83 damage taken (Merciless Potion "all the damage you receive by 10 %", as bot_talents);
    84 healing taken.
  Other codes are [U] and change nothing.
Policy [I]: buffs end with their aura (0x02b8) or on logout, not on death (most of these say
"will not disappear upon dying"); the same spell recast refreshes its timer.
"""
import time

from . import hero_stats as hs

A_MOD_ATTR, A_MOD_ATTR_PCT, A_CONVERT = 4, 14, 30
STAT_AURAS = (A_MOD_ATTR, A_MOD_ATTR_PCT, A_CONVERT)

FLAT_ITEM_STATS = {
    0: (hs.IT_ARMOR,), 1: (hs.IT_HEALTH,), 2: (hs.IT_MANA,), 9: (hs.IT_ALL_RESIST,),
    25: (hs.IT_STR,), 26: (hs.IT_AGI,), 27: (hs.IT_STA,), 28: (hs.IT_WIS,), 29: (hs.IT_AP,),
    30: (hs.IT_SPELL_POWER,), 38: (hs.IT_SPELL_POWER,), 31: (hs.IT_HIT,), 32: (hs.IT_CRIT,),
    34: (hs.IT_BLOCK,), 35: (hs.IT_BLOCK_VALUE,), 36: (hs.IT_DODGE,), 37: (hs.IT_PARRY,),
    39: (hs.IT_SPELL_HIT,), 40: (hs.IT_SPELL_CRIT,), 41: (hs.IT_HEALING,), 42: (hs.IT_MANA_REGEN,),
    43: (hs.IT_MANA_REGEN, hs.IT_HP_REGEN), 89: (hs.IT_RESILIENCE,), 92: (hs.IT_HASTE,),
    94: (hs.IT_SPELL_HASTE,),
    **{3 + i: (school,) for i, school in enumerate(hs.IT_RESIST)},
}
FLAT_CHANCES = {18: (hs.CRIT_CHANCE,), 19: (hs.HIT_CHANCE, hs.RANGED_HIT_CHANCE), 20: (hs.BLOCK_CHANCE,),
                22: (hs.PARRY_CHANCE,), 90: (hs.SPELL_CRIT_CHANCE,), 93: (hs.HASTE_RATIO,),
                95: (hs.SPELL_HASTE_RATIO,)}
PCT_PRIMARY = {25: (hs.STRENGTH, hs.IT_STR), 26: (hs.AGILITY, hs.IT_AGI), 27: (hs.STAMINA, hs.IT_STA),
               28: (hs.WISDOM, hs.IT_WIS), 89: (hs.RESILIENCE, hs.IT_RESILIENCE)}
PCT_CHANCES = {32: (hs.CRIT_CHANCE,), 34: (hs.BLOCK_CHANCE,), 40: (hs.SPELL_CRIT_CHANCE,)}
PCT_EXTRA = {77: 'damage_done', 78: 'damage_done', 82: 'xp', 83: 'damage_taken', 84: 'healing_taken'}
PCT_MAX_HP = 1
EXTRAS = ('damage_done', 'xp', 'damage_taken', 'healing_taken')


def stat_effects(effects):
    """The aura effects that change attributes (aura 4/14/30)."""
    return [e for e in effects if e.aura and e.type in STAT_AURAS]


def buffs(session):
    b = getattr(session, 'hero_buffs', None)
    if b is None:
        b = session.hero_buffs = {}        # spell id -> (expiry, [Effect])
    return b


def add(session, spell, effects, duration_ms):
    """A buff landed on the hero: keep its attribute effects until it ends, then restat."""
    effects = stat_effects(effects)
    if not effects or duration_ms <= 0 or session.selected_guid is None:
        return False
    expiry = time.monotonic() + duration_ms / 1000
    buffs(session)[spell.id] = (expiry, effects)
    loop = getattr(session.server, 'loop', None)
    if loop is not None:
        loop.call_later(duration_ms / 1000, expire, session, spell.id, expiry)
    restat(session)
    return True


def expire(session, spell_id, expiry):
    b = buffs(session)
    if spell_id in b and b[spell_id][0] == expiry and not getattr(session, 'closed', False):
        del b[spell_id]
        restat(session)


def restat(session):
    if session.world_ready and session.selected_guid is not None and not getattr(session, 'closed', False):
        session.refresh_hero_stats()


def talent_effects(session):
    """The learned talents' rank spells' attribute effects (passives, as bot_talents does)."""
    game = getattr(session, 'gameplay', None)
    talents = getattr(game, 'talents', None) if game is not None else None
    if talents is None or not talents.learned:
        return []
    out = []
    for talent, rank in talents.learned.items():
        t = talents.book.talents.get(talent)
        ranks = t['ranks'] if t else ()
        spell = talents.book.get(ranks[min(rank, len(ranks)) - 1]) if ranks else None
        if spell is not None:
            out.extend(stat_effects(spell.effects))
    return out


def active(session):
    now = time.monotonic()
    out = []
    for expiry, effects in list(buffs(session).values()):
        if expiry > now:
            out.extend(effects)
    return out + talent_effects(session)


def compute(klass, level, equipped, start, extra_stats, effects):
    """hero_stats.compute with `effects` applied; returns (stats, extras {kind: pct})."""
    pairs = [(stat, e.base) for e in effects if e.type == A_MOD_ATTR
             for stat in FLAT_ITEM_STATS.get(e.misc, ())]
    base = hs.compute(klass, level, equipped, start=start, extra_stats=list(extra_stats) + pairs)
    a = base['attributes']
    more = []
    for e in effects:
        if e.type == A_MOD_ATTR_PCT and e.misc in PCT_PRIMARY:
            slot, stat = PCT_PRIMARY[e.misc]
            more.append((stat, round(a[slot] * e.base / 100)))
        elif e.type == A_CONVERT and e.base in hs_slots() and e.misc in FLAT_ITEM_STATS:
            for stat in FLAT_ITEM_STATS[e.misc]:
                more.append((stat, round(a[hs_slots()[e.base]] * e.rand / 10000)))
    stats = hs.compute(klass, level, equipped, start=start, extra_stats=list(extra_stats) + pairs + more) \
        if more else base
    a = stats['attributes']
    extras = dict.fromkeys(EXTRAS, 0)
    for e in effects:
        if e.type == A_MOD_ATTR and e.misc in FLAT_CHANCES:
            for slot in FLAT_CHANCES[e.misc]:
                a[slot] = a[slot] + e.base / 100
        elif e.type == A_MOD_ATTR_PCT and e.misc in PCT_CHANCES:
            for slot in PCT_CHANCES[e.misc]:
                a[slot] = a[slot] + e.base / 100
        elif e.type == A_MOD_ATTR_PCT and e.misc == PCT_MAX_HP:
            stats['max_hp'] = max(1, round(stats['max_hp'] * (100 + e.base) / 100))
        elif e.type == A_MOD_ATTR_PCT and e.misc in PCT_EXTRA:
            extras[PCT_EXTRA[e.misc]] += e.base
    return stats, extras


def hs_slots():
    """Attribute codes a talent's ConvertAttToAtt (aura 30) reads from: armour and the primaries."""
    return {0: hs.ARMOR, 25: hs.STRENGTH, 26: hs.AGILITY, 27: hs.STAMINA, 28: hs.WISDOM}


def extra(session, kind):
    """Percent from the hero's buffs: 'damage_done', 'xp', 'damage_taken', 'healing_taken'."""
    return getattr(session, 'hero_extras', {}).get(kind, 0)


def scaled(session, kind, amount):
    pct = extra(session, kind)
    return max(0, round(amount * (100 + pct) / 100)) if pct else amount


def describe(session):
    now = time.monotonic()
    book = getattr(getattr(session, 'gameplay', None), 'book', None)
    out = []
    for spell_id, (expiry, effects) in sorted(buffs(session).items()):
        if expiry > now:
            name = (book.get(spell_id).name if book is not None and book.get(spell_id) else str(spell_id))
            codes = ', '.join(f'{e.type}/{e.misc} {e.base:+d}' for e in effects)
            out.append(f'{name} ({int(expiry - now)} s): {codes}')
    return out


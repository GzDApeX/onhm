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
Item sets [C data: data/catalog/item_sets.json from item_set, game_data.build_item_sets; items col
105 = the set]: a hero or bot wearing enough pieces of a set has its bonus spells as passives:
their attribute auras (4) change stats here, their spell modifiers (8/9: "+45 Fireball damage",
"-20 s Prayer of Pure Faith cooldown") join the talents' (spellcast.modifiers, bots); their procs
(aura 15, 41 of the 129: "Fireball triggers Flame and Frost") cast their spell (procs.py), whose
stat auras land here, once per stack.
Policy [I]: buffs end with their aura (0x02b8), not on death (most of these say "will not
disappear upon dying"); the same spell recast refreshes its timer. They are kept over logouts and
server restarts (table character_buffs, wall-clock end time: the timer runs while offline) and
their icons are sent again on every world entry, which recreates the hero object.
"""
import dataclasses
import json
import time
from collections import Counter
from pathlib import Path

from . import hero_stats as hs
from . import spells as sp

ITEM_SETS = Path(__file__).resolve().parents[1] / 'data' / 'catalog' / 'item_sets.json'
SET_COL = '105'
_sets = None


def item_sets():
    """set id -> [(pieces needed, bonus spell id)]."""
    global _sets
    if _sets is None:
        try:
            _sets = {s['id']: [tuple(b) for b in s['bonuses']] for s in json.loads(ITEM_SETS.read_text())}
        except (OSError, ValueError):
            _sets = {}
    return _sets


def set_bonus_spells(book, raws):
    """The bonus Spells earned by the worn item prototypes `raws` (pieces counted per set id)."""
    if book is None:
        return []
    worn = Counter(int(r.get(SET_COL, 0) or 0) for r in raws if r)
    out = []
    for set_id, count in worn.items():
        for needed, spell_id in item_sets().get(set_id, ()):
            spell = book.get(spell_id) if count >= needed else None
            if spell is not None:
                out.append(spell)
    return out


GEAR_TRIGGERS = (1, 2)        # items col 59: 1 on equip, 2 chance on hit [C data, WoW's item spell triggers]


def gear_spells(book, raws):
    """The spells worn gear carries itself (items col 58 with col 59 = 1 / 2 on weapons and armour,
    col 1 = 2 / 4): the Scanner and Lava weapons' flame procs ("Fire Wing", "Ice Crown"...), the
    dungeon bosses' trinkets (Ultanjin's Wisdom: Entropy), on-equip stat auras."""
    if book is None:
        return []
    out = []
    for r in raws:
        r = r or {}
        if int(r.get('1') or 0) in (2, 4) and int(r.get('59') or 0) in GEAR_TRIGGERS:
            spell = book.get(int(r.get('58') or 0))
            if spell is not None:
                out.append(spell)
    return out


def worn_passives(book, raws):
    """Every always-on spell of the worn gear: set bonuses and the items' own spells. Their stat
    auras go into the stats, their modifiers join the talents', their procs fire (procs.py)."""
    raws = list(raws)
    return set_bonus_spells(book, raws) + gear_spells(book, raws)


def set_modifiers(spells):
    """The set bonuses' spell modifiers. [C data, sign read from the texts] a flat value modifier
    (op 11) always adds: "Increase your Fireball and Frost Bolt spells damage by 45 points" is
    stored as -45, Rapid Healing's "+101 points" as 101 (8 of the 10 are negative; no talent uses
    a flat op 11, so this only touches sets)."""
    out = []
    for s in spells:
        for m in sp.modifiers_of(s):
            if m.op == sp.OP_VALUE and not m.pct:
                m = dataclasses.replace(m, value=abs(m.value))
            out.append(m)
    return out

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


def remove(session, spell_id):
    """Dispelled or used up before its time (procs.py: Flame and Frost on a spell crit)."""
    if buffs(session).pop(spell_id, None) is not None and not getattr(session, 'closed', False):
        restat(session)


def expire(session, spell_id, expiry):
    b = buffs(session)
    if spell_id in b and b[spell_id][0] == expiry and not getattr(session, 'closed', False):
        del b[spell_id]
        restat(session)


def restat(session):
    if session.world_ready and session.selected_guid is not None and not getattr(session, 'closed', False):
        session.refresh_hero_stats()


def talent_effects(session):
    """The learned talents' passive rank spells' attribute effects (bot_talents.passive_spells:
    stances and shouts are cast, not always on)."""
    game = getattr(session, 'gameplay', None)
    talents = getattr(game, 'talents', None) if game is not None else None
    if talents is None or not talents.learned:
        return []
    from .bot_talents import passive_spells
    return [e for s in passive_spells(talents.book, talents.learned) for e in stat_effects(s.effects)]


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


# -- persistence and icons -----------------------------------------------------------------
SCHEMA = """
CREATE TABLE IF NOT EXISTS character_buffs (
    character_guid INTEGER NOT NULL REFERENCES characters(guid),
    spell INTEGER NOT NULL,
    ends REAL NOT NULL,
    PRIMARY KEY (character_guid, spell)
);
"""


def _table(db):
    if not getattr(db, '_buffs_ready', False):
        with db._lock:
            db.conn.executescript(SCHEMA)
            db.conn.commit()
        db._buffs_ready = True


def save(session):
    """Logout / disconnect: keep the running buffs with their wall-clock end."""
    if session.selected_guid is None or getattr(session, '_buffs_loaded', None) != session.selected_guid:
        return
    db = session.db
    _table(db)
    now, wall = time.monotonic(), time.time()
    rows = [(session.selected_guid, spell_id, wall + expiry - now)
            for spell_id, (expiry, _effects) in buffs(session).items() if expiry > now]
    with db._lock:
        db.conn.execute("DELETE FROM character_buffs WHERE character_guid = ?", (session.selected_guid,))
        db.conn.executemany("INSERT INTO character_buffs VALUES (?, ?, ?)", rows)
        db.conn.commit()


def load(session, book):
    """First world entry of a character: its saved buffs that have not ended yet."""
    if getattr(session, '_buffs_loaded', None) == session.selected_guid:
        return
    session._buffs_loaded = session.selected_guid
    session.hero_buffs = {}
    if book is None:
        return
    db = session.db
    _table(db)
    with db._lock:
        rows = db.conn.execute("SELECT spell, ends FROM character_buffs WHERE character_guid = ?",
                               (session.selected_guid,)).fetchall()
    wall, now = time.time(), time.monotonic()
    loop = getattr(session.server, 'loop', None)
    for spell_id, ends in rows:
        spell = book.get(spell_id)
        effects = stat_effects(spell.effects) if spell is not None else []
        if ends > wall and effects:
            expiry = now + ends - wall
            session.hero_buffs[spell_id] = (expiry, effects)
            if loop is not None:
                loop.call_later(ends - wall, expire, session, spell_id, expiry)


def entered(session):
    """World entry: load saved buffs (first entry), restat if any, and show their icons again."""
    game = getattr(session, 'gameplay', None)
    book = getattr(game, 'book', None) if game is not None else None
    first = getattr(session, '_buffs_loaded', None) != session.selected_guid
    load(session, book)
    if first and buffs(session):
        restat(session)
    loop = getattr(session.server, 'loop', None)
    if loop is not None and buffs(session):
        loop.call_later(0.5, icons, session, book)


def icons(session, book):
    if not session.world_ready or getattr(session, 'closed', False) or session.selected_guid is None:
        return
    from .protocol import character as ch, spell as wire
    hero = ch.wire_guid(session.selected_guid)
    now = time.monotonic()
    for spell_id, (expiry, _effects) in buffs(session).items():
        spell = book.get(spell_id) if book is not None else None
        left = int((expiry - now) * 1000)
        if spell is not None and left > 0:
            session.send(0x02b6, wire.build_aura_add(hero, hero, spell_id, spell.visual, left, left, False))


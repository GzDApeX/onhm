"""Party bot know-how: level for the place, gear for the class and level, and a spellbook sorted
into what each spell is for, so bots.py can pick the right one. All of it is [I] policy over
[C data] tables; nothing here is from the original server.

Level: outside a dungeon a bot is its master's level. In a dungeon it is the dungeon's level:
the 75th-percentile max level (creature_proto col 5) of the dungeon map's creature spawns,
capped at 70 (Knahswahs Jail 20, Eristar Temple 40, Sailen: The Lower City 50, Pirate Island 12),
and never below the master's level.

Gear (items.tbl via the item catalog): for every equipment slot, the best item the class can
wear at that level:
  col 1 item class (2 weapon, 4 armour), col 11 inventory type -> slot (protocol/item.py),
  col 13 class mask (bit 1 << class, 0 = all; as quests.tbl col 8), col 2 subclass (armour: 1 cloth,
  2 leather, 4 plate, 5 shield, 0 jewellery/misc, 6 off-hand books), col 15 item level (ranking,
  then col 5 quality; endgame gear is 130..154), col 16 required level (Deep Night Hood 15 / 15),
  which is 0 on most items: then the item level, capped at 70, stands in for it. Warrior: plate and shields; ranger: leather;
  mage and monk: cloth. Items over quality 4 and the iOS rebuild's additions (ids >= 400000) are
  left out so bots look like ordinary players.

Spells (spells.SpellBook, the hero's own book): the kit for class and level, each sorted by its
effects into single-target damage, area damage, single heal and group heal. Strength is the
average immediate value of the spell's damage/heal effects per second of cast (+1 s), the same
numbers the hero's spells use.
"""
import statistics

from . import spells as sp
from .protocol import item as it

ARMOUR = {1: {4, 5, 0}, 2: {1, 6, 0}, 3: {2, 0}, 4: {1, 6, 0}}
SHIELD = 5                         # armour subclass of shields (items col 2) [C data]
MAX_QUALITY = 5                    # up to Epic (catalog.RARITIES); Legendary stays for players
REBUILD_IDS = 400000
LEVEL_CAP = 70
# Ring of Healing: affect 11 party, 20 m. Rapid Healing's 9 (chain friend) heals one target.
GROUP_HEAL_AFFECTS = {sp.AFFECT_AREA_FRIEND, sp.AFFECT_PARTY, sp.AFFECT_POS_FRIEND, sp.AFFECT_POS_PARTY}
AREA_AFFECTS = sp.ENEMY_AREAS | sp.TARGET_AREAS | {sp.AFFECT_CHAIN}
DAMAGE_TYPES = {sp.E_DAMAGE, sp.E_AP_DAMAGE, sp.E_ETHEREAL_AOE} | sp.WEAPON_EFFECTS
E_REVIVE, E_THREAT, E_INTERRUPT = 25, 35, 43   # [C data] effect labels Revive / Threat / Spell Interrupt
CONTROL_MIN_MS = 4000              # [I] a stun / sleep this long is worth spending on an extra add


def dungeon_level(server, map_id):
    cache = getattr(server, 'dungeon_levels', None)
    if cache is None:
        cache = server.dungeon_levels = {}
    if map_id not in cache:
        data = getattr(server, 'gameplay_data', None) or {}
        templates = {c['id']: c for c in data.get('creatures', ())}
        levels = sorted(int((templates[s['entry']].get('raw') or {}).get('5', 1) or 1)
                        for s in data.get('spawns', ()) if s.get('map') == map_id and s['entry'] in templates)
        cache[map_id] = min(LEVEL_CAP, levels[3 * len(levels) // 4]) if levels else 0
    return cache[map_id]


def place_level(session):
    """The level a bot should have where its master stands."""
    from .protocol import character as ch
    master = session.hero_fields.get(ch.F_LEVEL, session.selected_row['level'])
    inst = getattr(session, 'instance', None)
    if inst is None:
        return master
    # Inside a dungeon the bots are its level (the legend level in legend mode), even under a
    # higher master: a level-70 group one-shots a level-20 dungeon and nobody needs healing.
    level = dungeon_level(session.server, inst.dungeon.map_id)
    if getattr(inst, 'legend', False):
        from .dungeon_mode import legend_levels
        level = legend_levels().get(inst.dungeon.map_id, level)
    return level or master


def wearable(raw, klass, level):
    if int(raw.get('1', 0) or 0) not in (2, 4) or not raw.get('11'):
        return False
    required = int(raw.get('16', 0) or 0) or min(LEVEL_CAP, int(raw.get('15', 0) or 0))
    if required > level or int(raw.get('5', 0) or 0) > MAX_QUALITY:
        return False
    mask = int(raw.get('13', 0) or 0)
    if mask and not mask >> klass & 1:
        return False
    if int(raw.get('1')) == 4 and int(raw.get('2', 0) or 0) not in ARMOUR.get(klass, {0}):
        return False
    return it.INV_TYPE_TO_SLOT.get(int(raw['11'])) is not None


# [I] what each class wants from item stats (hero_stats IT_* types, value per point): tank
# warriors stamina/strength/defence, mages spell power/wisdom, rangers agility/attack power,
# healer monks healing/wisdom/mana regen; everyone a little stamina and armour.
def stat_weights(klass):
    from . import hero_stats as hs
    common = {hs.IT_STA: 0.5, hs.IT_HEALTH: 0.05, hs.IT_ARMOR: 0.02}
    by_class = {
        1: {hs.IT_STA: 1.5, hs.IT_STR: 1.2, hs.IT_DEFENSE: 1.0, hs.IT_BLOCK: 0.8, hs.IT_BLOCK_VALUE: 0.4,
            hs.IT_DODGE: 0.8, hs.IT_PARRY: 0.8, hs.IT_AP: 0.4, hs.IT_HIT: 0.5, hs.IT_ARMOR: 0.08},
        2: {hs.IT_SPELL_POWER: 1.2, hs.IT_WIS: 1.0, hs.IT_SPELL_CRIT: 0.8, hs.IT_SPELL_HIT: 0.8,
            hs.IT_SPELL_HASTE: 0.8, hs.IT_MANA: 0.05, hs.IT_MANA_REGEN: 0.5},
        3: {hs.IT_AGI: 1.2, hs.IT_AP: 0.5, hs.IT_RANGED_AP: 0.6, hs.IT_CRIT: 0.8, hs.IT_HIT: 0.8,
            hs.IT_HASTE: 0.7},
        4: {hs.IT_HEALING: 1.2, hs.IT_WIS: 1.0, hs.IT_SPELL_POWER: 0.8, hs.IT_MANA_REGEN: 1.0,
            hs.IT_SPELL_CRIT: 0.5, hs.IT_SPELL_HASTE: 0.6, hs.IT_MANA: 0.05},
    }
    weights = dict(common)
    weights.update(by_class.get(klass, {}))
    for school in hs.IT_SCHOOL_SPELL_POWER if klass in (2, 4) else ():
        weights.setdefault(school, 0.6)
    return weights


def gear_score(raw, klass):
    """How good an item is for a bot of `klass` [I]: its stats by stat_weights, weapon DPS for
    the physical classes, a little item level to break ties."""
    from . import hero_stats as hs
    weights = stat_weights(klass)
    score = 0.0
    for type_col, value_col in hs.ITEM_STAT_COLUMNS:
        kind, value = int(raw.get(str(type_col), 0) or 0), int(raw.get(str(value_col), 0) or 0)
        if kind and value > 0:
            score += weights.get(kind, 0.0) * value
    score += weights.get(hs.IT_ARMOR, 0.0) * max(0, int(raw.get(hs.COL_ARMOR, 0) or 0))
    if int(raw.get(hs.COL_CLASS, 0) or 0) == 2 and klass in (1, 3):
        speed = int(raw.get(hs.COL_SPEED, 0) or 0)
        if speed:
            dps = (float(raw.get(hs.COL_DMG_MIN, 0) or 0) + float(raw.get(hs.COL_DMG_MAX, 0) or 0)) / 2 * 1000 / speed
            score += 1.5 * dps
    return score + 0.1 * int(raw.get('15', 0) or 0)


def best_gear(catalog, klass, level):
    """slot -> (entry, raw): for every slot the wearable item (up to epic, the bot's level) that
    scores best for the class (gear_score)."""
    pool = sorted(((gear_score(r, klass), int(r.get('5', 0) or 0), e, r)
                   for e, rec in catalog.items() if e < REBUILD_IDS and (rec or {}).get('name')
                   and 'test' not in rec['name'].lower()
                   for r in [rec.get('raw') or {}] if wearable(r, klass, level)), reverse=True)
    worn = {}
    two_hand = next(((s, q, e, r) for s, q, e, r in pool if it.is_two_handed(r)), None)
    if klass == 1 or two_hand is None:              # tanks: one-hand + shield [I]
        pool = [x for x in pool if not it.is_two_handed(x[3])]
        if klass == 1:                              # the tank's off hand is a shield (class 4, subclass 5)
            pool = [x for x in pool if it.INV_TYPE_TO_SLOT.get(int(x[3].get('11', 0) or 0)) != it.OFF_HAND_SLOT
                    or (int(x[3].get('1', 0) or 0) == 4 and int(x[3].get('2', 0) or 0) == SHIELD)]
    else:                                           # others: a two-hander, or main + off hand
        main = next((x for x in pool if not it.is_two_handed(x[3])
                     and it.INV_TYPE_TO_SLOT.get(int(x[3].get('11', 0) or 0)) == it.MAIN_HAND_SLOT), None)
        off = next((x for x in pool if it.INV_TYPE_TO_SLOT.get(int(x[3].get('11', 0) or 0)) == it.OFF_HAND_SLOT), None)
        pair = (main[0] if main else 0) + (off[0] if off else 0)
        if two_hand[0] >= pair:
            pool = [x for x in pool if it.INV_TYPE_TO_SLOT.get(int(x[3].get('11', 0) or 0)) != it.OFF_HAND_SLOT
                    and (it.is_two_handed(x[3]) or it.INV_TYPE_TO_SLOT.get(int(x[3].get('11', 0) or 0)) != it.MAIN_HAND_SLOT)]
        else:
            pool = [x for x in pool if not it.is_two_handed(x[3])]
    for _score, _quality, entry, raw in pool:
        slot = it.equip_slot_for(raw, set(worn))
        if slot is not None and slot not in worn:
            worn[slot] = (entry, raw)
    return worn


def is_heal(e):
    return (e.aura == 0 and e.type == sp.E_HEAL) or (e.aura == 1 and e.type == sp.A_PERIODIC_HEAL)


def strength(spell):
    values = [(e.base + e.rand / 2) for e in spell.effects
              if (e.aura == 0 and e.type in DAMAGE_TYPES) or is_heal(e)]
    weapon = any(e.type in sp.WEAPON_EFFECTS for e in spell.effects)
    total = sum(values) + (20 if weapon else 0)
    return total / (spell.cast / 1000 + 1.0)


def with_triggers(book, spell):
    """The spell's effects plus those of spells it always triggers (one deep; col 9 = chance,
    0 or 100 = always), e.g. Shield Slap -> Threat, Shadow Strike -> Stun."""
    effects = list(spell.effects)
    for e in spell.effects:
        if e.aura == 0 and e.type == sp.E_TRIGGER and (e.base or 100) >= 100 and book.get(e.misc):
            effects += [(x, book.get(e.misc)) for x in book.get(e.misc).effects]
    return [x if isinstance(x, tuple) else (x, spell) for x in effects]


def is_taunt(book, spell):
    """A Threat effect (type 35, 'Threat: <base: time ...>' [C data label]) on an enemy."""
    return spell.needs_enemy and any(e.aura == 0 and e.type == E_THREAT and e.affect not in sp.FRIEND_AFFECTS
                                     for e, _ in with_triggers(book, spell))


def control_ms(book, spell):
    """How long a single-target stun / sleep on an enemy holds (the aura's own duration), 0
    when the spell is no such crowd control. Area and self effects don't count."""
    if any(e.affect in AREA_AFFECTS for e in spell.effects):
        return 0
    return max((owner.aura_ms for e, owner in with_triggers(book, spell)
                if e.aura and e.type in (sp.A_STUN, sp.A_SLEEP) and e.affect == sp.AFFECT_ENEMY), default=0)


def is_resurrect(spell):
    return any(e.aura == 0 and e.type == E_REVIVE for e in spell.effects)


def sort_spells(book, klass, level):
    """{'single', 'area', 'heal', 'group_heal'} strongest first, plus 'taunt' (threat spells),
    'control' (single-target stuns/sleeps of at least CONTROL_MIN_MS, longest first) and
    'resurrect' (the monk's Resurrect)."""
    out = {'single': [], 'area': [], 'heal': [], 'group_heal': [], 'taunt': [], 'control': [], 'resurrect': []}
    if not book:
        return out
    # [I] a bot knows every talent-taught line of its class (a full spec), still gated by level
    talents = {line['talent'] for line in book.classes.get(klass, {}).get('lines', ()) if line['talent']}
    for spell_id in book.kit(klass, level, talents):
        spell = book.get(spell_id)
        if spell is None or not spell.effects:
            continue
        if is_taunt(book, spell):
            out['taunt'].append(spell)
        if control_ms(book, spell) >= CONTROL_MIN_MS:
            out['control'].append(spell)
        if is_resurrect(spell):
            out['resurrect'].append(spell)
        heals =[e for e in spell.effects if is_heal(e)]
        hits = [e for e in spell.effects if e.aura == 0 and e.type in DAMAGE_TYPES]
        if heals:
            group = any(e.affect in GROUP_HEAL_AFFECTS for e in heals)
            out['group_heal' if group else 'heal'].append(spell)
        elif hits and (spell.needs_enemy or any(e.affect in sp.ENEMY_AREAS for e in hits)) and strength(spell) > 0:
            area = any(e.affect in AREA_AFFECTS for e in hits)
            out['area' if area else 'single'].append(spell)
    for kind, spells in out.items():
        spells.sort(key=(lambda s: control_ms(book, s)) if kind == 'control' else strength, reverse=True)
    return out


def area_radius(spell):
    return max((e.radius for e in spell.effects if e.affect in AREA_AFFECTS | GROUP_HEAL_AFFECTS), default=0) or 6.0


def best_potion(book, catalog, level, effect_type):
    """The strongest potion spell (healing: sp.E_HEAL, mana: sp.E_POWER) a bot of `level` may
    drink: consumables whose use spell has that immediate effect, required level (col 16) at most
    `level` [I: bots carry an endless supply]."""
    best = None
    for entry, spell_id in getattr(book, 'item_spells', {}).items() if book is not None else ():
        item = catalog.get(entry) or {}
        raw = item.get('raw') or {}
        need = int(raw.get('16', 0) or 0)
        if need > level or str(item.get('name', '')).startswith('Arena '):   # arena-only potions
            continue
        spell = book.get(spell_id)
        effect = next((e for e in spell.effects if not e.aura and e.type == effect_type), None) if spell else None
        if effect is not None and (best is None or effect.base > best[1].base):
            best = (spell, effect)
    return best

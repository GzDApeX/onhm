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
MAX_QUALITY = 4
REBUILD_IDS = 400000
LEVEL_CAP = 70
# Ring of Healing: affect 11 party, 20 m. Rapid Healing's 9 (chain friend) heals one target.
GROUP_HEAL_AFFECTS = {sp.AFFECT_AREA_FRIEND, sp.AFFECT_PARTY, sp.AFFECT_POS_FRIEND, sp.AFFECT_POS_PARTY}
AREA_AFFECTS = sp.ENEMY_AREAS | sp.TARGET_AREAS | {sp.AFFECT_CHAIN}
DAMAGE_TYPES = {sp.E_DAMAGE, sp.E_AP_DAMAGE, sp.E_ETHEREAL_AOE} | sp.WEAPON_EFFECTS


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
        level = max(level, legend_levels().get(inst.dungeon.map_id, level))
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


def best_gear(catalog, klass, level):
    """slot -> (entry, raw): the highest item-level wearable item for every slot."""
    pool = sorted(((int(r.get('15', 0) or 0), int(r.get('5', 0) or 0), e, r)
                   for e, rec in catalog.items() if e < REBUILD_IDS and (rec or {}).get('name')
                   and 'test' not in rec['name'].lower()
                   for r in [rec.get('raw') or {}] if wearable(r, klass, level)), reverse=True)
    worn = {}
    for _ilvl, _quality, entry, raw in pool:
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


def sort_spells(book, klass, level):
    """{'single': [...], 'area': [...], 'heal': [...], 'group_heal': [...]}, strongest first."""
    out = {'single': [], 'area': [], 'heal': [], 'group_heal': []}
    if not book:
        return out
    # [I] a bot knows every talent-taught line of its class (a full spec), still gated by level
    talents = {line['talent'] for line in book.classes.get(klass, {}).get('lines', ()) if line['talent']}
    for spell_id in book.kit(klass, level, talents):
        spell = book.get(spell_id)
        if spell is None or not spell.effects:
            continue
        heals = [e for e in spell.effects if is_heal(e)]
        hits = [e for e in spell.effects if e.aura == 0 and e.type in DAMAGE_TYPES]
        if heals:
            group = any(e.affect in GROUP_HEAL_AFFECTS for e in heals)
            out['group_heal' if group else 'heal'].append(spell)
        elif hits and (spell.needs_enemy or any(e.affect in sp.ENEMY_AREAS for e in hits)) and strength(spell) > 0:
            area = any(e.affect in AREA_AFFECTS for e in hits)
            out['area' if area else 'single'].append(spell)
    for spells in out.values():
        spells.sort(key=strength, reverse=True)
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

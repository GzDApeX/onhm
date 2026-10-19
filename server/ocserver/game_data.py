"""Extract gameplay tables read-only; explicit server policies are not packet facts."""
import argparse
import json
from pathlib import Path

from .assets import parse_ftable, read_gbmp_zip_entry


def build_game_data(assets):
    root = Path(assets)
    def table(name):
        return parse_ftable(read_gbmp_zip_entry(root / 'tables.bin', 'tables/' + name + '.tbl'))[1]
    names = {r['id']: r['1'] for r in table('String_Creature_en')}
    appearances = {r['id']: r for r in table('creature_appearance')}
    displays = {r['id']: r for r in table('creaturedisplayinfo')}
    models = {r['id']: r['2'] for r in table('creaturemodeldata')}
    spell_names = {r['id']: r['1'] for r in table('String_Spell_en')}
    visuals = {r['id'] for r in table('c_spellvisual')}
    creatures = []
    for row in table('creature_proto'):
        appearance = appearances.get(row['id'])
        if appearance is None:
            continue
        # [I data linkage] name keys and display alternatives in CreatureAppearance.
        # Only send references that actually exist in the corresponding client table.
        display = next((appearance[k] for k in ('5', '6') if appearance[k] in displays), 0)
        if not display:
            continue
        name_id = appearance['1'] if appearance['1'] in names else 0
        creature = dict(id=row['id'], name=names.get(name_id, ''), name_id=name_id,
                        display_id=display, raw=row)
        # [I data] creaturedisplayinfo col 1 -> creaturemodeldata col 2 model path. 50 templates use
        # dungeon/empty_model01 (an empty model): script helpers such as "#play sound", "lava_fog",
        # "lighter#1" and the "Flower Watcher" triggers, never meant to be seen or fought.
        if 'empty_model' in models.get(displays[display]['1'], ''):
            creature['invisible'] = True
        creatures.append(creature)
    spells = [dict(id=r['id'], name=spell_names.get(r['5'], r['3']),
                   visual_id=r['26'] if r['26'] in visuals else 0, raw=r)
              for r in table('spell_new')]
    # [I data semantics] col1 entry, col2 map, col3..5 xyz, col6 facing:
    # row IDs join creature_proto; map IDs and coordinates match map assets.
    # [I data] col7 movement type: 1 on 9207 rows, all of them wildlife (Forest Boar, Prairie
    # Wolf, Surly Chicken), 0 on guards, vendors and sleeping/scripted NPCs; col27 (f32, 4.0 on
    # 97% of rows, 6 for big boars, 2 for chickens) the wander radius. The client never reads
    # this table ([C] DatabaseMgr::GetTable<CreatureSpawn> @0x100b2e968 has no callers), so neither
    # column is confirmed in code.
    spawns = [dict(id=r['id'], entry=r['1'], map=r['2'], x=r['3'], y=r['4'], z=r['5'], facing=r['6'],
                   move=r['7'], wander=r['27'])
              for r in table('creature_spawns')]
    # The client ships no level -> required-XP table: field 58 (ChrBasePage::UpdateProperty
    # @0x10019f268, m_values+0xe8) is server-supplied, so progression.py's curve is [I].
    # [I data semantics] quests col4 min level / col5 quest level (col4 <= col5 in every row):
    # quest content tops out at level 70, as do item required levels ([C] col16,
    # _GetReqLevelString @0x100342b50; 908 items need 70, one outlier needs 100).
    level_cap = max(r['5'] for r in table('quests'))
    # [I data semantics] map_graveyard col1..3 xyz, col6 map: graveyard 2 is exactly the
    # High Forest start point (-298.67, 8.01, 24.21) and map-9 rows sit beside map-9 spawns.
    graveyards = [dict(id=r['id'], map=r['6'], x=r['1'], y=r['2'], z=r['3'])
                  for r in table('map_graveyard')]
    return dict(spells=spells, creatures=creatures, spawns=spawns, level_cap=level_cap,
                graveyards=graveyards,
                class_skillsets={str(r['id']): [r['3'], r['4'], r['5']] for r in table('character_class')})


def build_npc_data(assets):
    """Server-side NPC data (npcs.json, beside gameplay.json): the client never reads these
    quest/merchant tables itself (their DatabaseMgr::GetTable getters have no callers)."""
    root = Path(assets)
    def table(name):
        return parse_ftable(read_gbmp_zip_entry(root / 'tables.bin', 'tables/' + name + '.tbl'))[1]
    quest_npcs = {r['0'] for name in ('creature_quest_starter', 'creature_quest_finisher')
                  for r in table(name)}
    programs = {}
    for r in table('creature_machant_sell_program_item'):
        # [I data] col 1 program id (joins creature_machant_sell_program), col 2 item entry.
        programs.setdefault(str(r['1']), []).append(r['2'])
    # [C] HandleGossip -> DlgNPCChat::SetChat(uint) looks texts up in String_Menu.
    menus = sorted(r['id'] for r in table('String_Menu_en'))
    return dict(quest_npcs=sorted(quest_npcs), gossip_menus=menus, sell_programs=programs)


def _pairs(row, ids, counts):
    """[(id, count)] for objective/reward column groups, keeping the group index (None = empty)."""
    out = []
    for i, c in zip(ids, counts):
        entry, count = int(row[str(i)] or 0), int(row[str(c)] or 0)
        out.append([entry, max(1, count)] if entry else None)
    while out and out[-1] is None:
        out.pop()
    return out


def quest_from_row(r):
    """One quests.tbl row as server quest data. The client never reads QuestPrototype itself
    (DatabaseMgr::GetTable<QuestPrototype> @0x100b2ea70 has no callers), so every column meaning
    here is [I data], cross-checked on the starter chain (quests 5..8, String_Quest_en texts):
      col 4 min level, col 5 quest level, col 16 next quest, col 122 previous quest
      col 24..29 String_Quest ids: title, details (offer), objectives, log text, completion,
                 incomplete; col 31..34 per-objective names ("Prairie Wolves")
      col 35..38 / 39..42 items to collect + counts (quest 7: 6 Bone Necklaces)
      col 43..46 / 63..66 creatures to kill + counts (quest 6: 5 x Prairie Wolf 756)
      col 47..62 other objective ids/counts (unsupported here)
      col 75..78 / 81..84 reward items + counts, col 87..90 / 91..94 choice items + counts
      col 108 XP, col 109 money."""
    kills = _pairs(r, range(43, 47), range(63, 67))
    return dict(
        id=r['id'], min_level=int(r['4'] or 0), level=int(r['5'] or 0),
        next=int(r['16'] or 0), prev=int(r['122'] or 0),
        title=r['24'], details=r['25'], objectives=r['26'], log=r['27'],
        complete=r['28'], incomplete=r['29'], objective_text=[r[str(c)] for c in range(31, 35)],
        kills=kills, collect=_pairs(r, range(35, 39), range(39, 43)),
        rewards=_pairs(r, range(75, 79), range(81, 85)),
        choices=_pairs(r, range(87, 91), range(91, 95)),
        xp=min(int(r['108'] or 0), 10_000_000), money=min(int(r['109'] or 0), 10_000_000),
        other=any(int(r[str(c)] or 0) for c in range(47, 63)))


def build_quest_data(assets):
    """Server-side quest data (quests.json, beside gameplay.json): quests.tbl rows plus the
    creature_quest_starter / creature_quest_finisher links ([I data] col 0 creature, col 1 quest:
    Alex 732 starts quest 5, Sheriff Edgar 745 finishes it and starts 6 and 7)."""
    root = Path(assets)
    def table(name):
        return parse_ftable(read_gbmp_zip_entry(root / 'tables.bin', 'tables/' + name + '.tbl'))[1]
    quests = {str(r['id']): quest_from_row(r) for r in table('quests')}
    # Reward items that teach spells when used ("Handbook: Primary Foundry"): items col 58 is the
    # use spell [I data]; its effects are spell_new col 33..38 [I data] (the six effect ids
    # BusinessSkillLearnState @0x1001e59c8 walks), and a spell_effect row with col 6 == 0 and
    # col 7 == 10 learns the spell in col 11 [C] (same function; col 22 reads "Learn Spell").
    items = {r['id']: r for r in table('items')}
    spells = {r['id']: r for r in table('spell_new')}
    effects = {r['id']: r for r in table('spell_effect')}
    learn, professions = {}, {}
    rewarded = {pair[0] for q in quests.values() for pair in q['rewards'] + q['choices'] if pair}
    for entry in sorted(rewarded):
        use = spells.get(int((items.get(entry) or {}).get('58') or 0))
        if use is None:
            continue
        rows = [effects.get(use[str(c)]) for c in range(33, 39)]
        taught = [e['11'] for e in rows if e and e['6'] == 0 and e['7'] == 10 and e['11'] in spells]
        if taught:
            learn[str(entry)] = taught
            for spell in taught:
                # [C] profession spells have SpellPrototype type (+4, col 1) 0x17..0x19.
                if 0x17 <= spells[spell]['1'] <= 0x19:
                    professions[str(spell)] = spells[spell]['1']
    # Every handbook (not only quest rewards): items whose use spell learns spells. Learned from
    # the bag with C2S 0x031B (crafting.py). [I data] col 19 is the profession spell the handbook
    # requires, col 111 the required profession skill (Bronze Boots 5590: 1394, 200).
    handbooks = {}
    for r in items.values():
        use = spells.get(int(r.get('58') or 0))
        if use is None:
            continue
        rows = [effects.get(use[str(c)]) for c in range(33, 39)]
        taught = [e['11'] for e in rows if e and e['6'] == 0 and e['7'] == 10 and e['11'] in spells]
        if taught:
            handbooks[str(r['id'])] = dict(spells=taught, requires=int(r.get('19') or 0),
                                           skill=int(r.get('111') or 0))
    # Recipes: spell_creation rows. [C] BusinessSkillData::addItem @0x1001e0990 reads the
    # SpellPrototype's creation record (+0x110): six (reagent entry, count) pairs at +4 (cols 1..12)
    # and the product entry at +0x5c (col 23); ProductsGroup::_updateMakeDetailText @0x1001de958
    # reads the handbook entry at +0xac (col 43). [I data] col 24 product count; cast time is
    # spell_new col 16 and the visual col 26 (as for combat spells).
    recipes = {}
    for r in table('spell_creation'):
        spell = spells.get(r['id'])
        product = int(r.get('23') or 0)
        if spell is None or product not in items:
            continue
        reagents = [[r[str(c)], r[str(c + 1)]] for c in range(1, 13, 2) if r[str(c)] and r[str(c + 1)]]
        book = int(r.get('43') or 0)
        recipes[str(r['id'])] = dict(
            reagents=reagents, product=product, count=max(1, int(r.get('24') or 1)), handbook=book,
            skill=int((items.get(book) or {}).get('111') or 0), duration=min(int(spell.get('16') or 0), 10_000),
            visual=int(spell.get('26') or 0))
    # [I data] items col 75 names the quest the item starts (Letter of Introduction (Tailor) 5784
    # -> quest 683 "A Letter to Maythies", which has no creature starter).
    item_starts = {str(r['75']): r['id'] for r in items.values()
                   if isinstance(r.get('75'), int) and str(r['75']) in quests}
    links = {}
    for name in ('creature_quest_starter', 'creature_quest_finisher'):
        group = links.setdefault(name.rsplit('_', 1)[1] + 's', {})
        for r in table(name):
            if str(r['1']) in quests:
                group.setdefault(str(r['0']), []).append(r['1'])
    return dict(quests=quests, starters=links['starters'], finishers=links['finishers'],
                learn=learn, professions=professions, item_starts=item_starts,
                handbooks=handbooks, recipes=recipes)


def write_json(out, data):
    out.parent.mkdir(parents=True, exist_ok=True)
    temporary = out.with_suffix('.tmp')
    temporary.write_text(json.dumps(data, allow_nan=False))
    temporary.replace(out)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--assets', required=True)
    parser.add_argument('--out', required=True)
    args = parser.parse_args()
    data = build_game_data(args.assets)
    out = Path(args.out)
    write_json(out, data)
    write_json(out.with_name('npcs.json'), build_npc_data(args.assets))
    write_json(out.with_name('quests.json'), build_quest_data(args.assets))
    print(f"Gameplay data: {len(data['spells'])} spells, {len(data['creatures'])} creature templates, {len(data['spawns'])} spawn points")


if __name__ == '__main__':
    main()

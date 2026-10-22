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
    # [I data] col26 the creature's patrol route: the first way_points id of the route (APK
    # tables, server_tables.json). 922 of the 926 routed spawns stand within 60 units of their
    # route's first point, and all of them have col7 = 0 (no random wandering).
    # [I data] col7 movement type: 1 on 9207 rows, all of them wildlife (Forest Boar, Prairie
    # Wolf, Surly Chicken), 0 on guards, vendors and sleeping/scripted NPCs; col27 (f32, 4.0 on
    # 97% of rows, 6 for big boars, 2 for chickens) the wander radius. The client never reads
    # this table ([C] DatabaseMgr::GetTable<CreatureSpawn> @0x100b2e968 has no callers), so neither
    # column is confirmed in code.
    spawns = [dict(id=r['id'], entry=r['1'], map=r['2'], x=r['3'], y=r['4'], z=r['5'], facing=r['6'],
                   move=r['7'], wander=r['27'], route=r['26'], leader=r['34'])   # col 34: pack leader spawn [C data]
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
      col 108 XP, col 109 money; col 7 race mask, col 8 class mask (bit 1 << id: Warrior
      Trainer 650 = 2, Mage Trainer 651 = 4, Ranger 652 = 8, Monk 653 = 16), col 14 flags (2 on
      the "(Daily)" quests, 4 on the "(Repeatable)" ones)."""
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
        other=any(int(r[str(c)] or 0) for c in range(47, 63)),
        races=int(r['7'] or 0), classes=int(r['8'] or 0), flags=int(r['14'] or 0))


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


LOOT_OWNERS = {1: 'creature', 2: 'item', 3: 'object'}   # [I data] loot col 2
ORE_POINT = 52      # [C data] staticobject_proto 52 "Ore_Point": the gather node markers


def build_server_tables(apk_tables, assets):
    """Server-only tables from the Android 2.5.1 APK's tables.bin (server_tables.json, beside
    gameplay.json). The iOS client does not ship them; they are the original server's own data.
    Ids join the iOS tables (the shared tables have the same ids: all 3890 creature_proto rows
    are identical, 8006 of 8007 item names and all 1353 quest titles match), and only rows whose
    items, creatures and spells exist in the iOS tables are kept. No client code reads these
    tables, so every column meaning is [I data], worked out from the rows (docs/APK_2.5.1.md)."""
    def apk(name):
        return parse_ftable(read_gbmp_zip_entry(Path(apk_tables), 'tables/' + name + '.tbl'))[1]

    def ios(name):
        return parse_ftable(read_gbmp_zip_entry(Path(assets) / 'tables.bin', 'tables/' + name + '.tbl'))[1]
    items = {r['id'] for r in ios('items')}
    creatures = {r['id'] for r in ios('creature_proto')}
    spells = {r['id'] for r in ios('spell_new')}

    # loot: col1 owner entry, col2 owner kind (1 creature_proto, 2 items: containers such as
    # Christmas Stocking 6678, 3 static objects / chests), col3 loot_feature id.
    # loot_feature: col1 loot_display_filter id (a label: "1~2", "Leather", "Beast_1", "Wolf"),
    # col2/col3 the creature level range the feature applies to (Timber Wolf 757, level 2..3, has
    # the "1~2" and "3~4" gear features; Small Brown Bear 795, level 6..7, has Leather 3..6 with
    # 1..2 Poor Fur and Leather 7..12 with 1..3; 0..0 = any level), col4/col5 money (one row),
    # col6/col7 the fewest / most items the feature drops (the Forgotten Grimoire features list n
    # items at 100% with n/n; "Beast_1" 1/2 over a 23% and a 5% item; 0/0 = no limit).
    # loot_feature_items: col1 feature, col2 item, col3 chance in percent, col4/col5 count range.
    filters = {r['id']: r['1'] for r in apk('loot_display_filter')}
    entries = {}
    for r in apk('loot_feature_items'):
        if r['2'] in items and r['3'] > 0:
            entries.setdefault(r['1'], []).append(
                [r['2'], round(r['3'], 4), max(1, r['4']), max(1, r['4'], r['5'])])
    features = {}
    for r in apk('loot_feature'):
        if r['id'] in entries or r['4'] or r['5']:
            features[str(r['id'])] = dict(
                name=filters.get(r['1'], ''), levels=[r['2'], r['3']], drops=[r['6'], r['7']],
                money=[r['4'], max(r['4'], r['5'])], items=entries.get(r['id'], []))
    loot = {kind: {} for kind in LOOT_OWNERS.values()}
    for r in sorted(apk('loot'), key=lambda r: r['id']):
        kind = LOOT_OWNERS.get(r['2'])
        if kind and str(r['3']) in features and (kind != 'creature' or r['1'] in creatures):
            loot[kind].setdefault(str(r['1']), []).append(r['3'])

    # playercreateinfo: col1 race, col3 class, col4 map, col6..8 x/height/z, col9 facing,
    # col11..14 level-1 Str/Agi/Sta/Wis (Warrior 20/15/20/10, Mage 10/15/15/25, Ranger 10/25/15/15;
    # races shift them: Orc Warrior 23/12/23/7). Humans and Elves start on map 1 at the trainers
    # beside the Dummy (1.8, 7.0, 56.75), Orcs/Undead on map 7 West Land, Mendel on map 6.
    # col2 faction (0/1), col5 zone, col10 and col15..20 (1, 10, 0, 100, 1, 1 on every row) [U].
    # _items: col0 playercreateinfo id, col1 item, col2 its slot (13 weapon, 14 shield, 4 chest ..,
    # 17/18 potions and bread), col3 count (0 = 1). _spells: col0 id, col1 spell. _bars: col0 id,
    # col1 action-bar slot, col2 spell (0 = Auto Attack 5, 1 = the class's first spell).
    # _skills (col1 skill 1, value 1 of 300 on 16 ids) has no meaning here yet and is left out.
    create = {}
    by_id = {}
    for r in apk('playercreateinfo'):
        entry = dict(race=r['1'], klass=r['3'], map=r['4'], pos=[r['6'], r['7'], r['8']], facing=r['9'],
                     stats=[r['11'], r['12'], r['13'], r['14']], items=[], spells=[], bars=[])
        by_id[r['id']] = entry
        create[f"{r['1']}/{r['3']}"] = entry
    for r in apk('playercreateinfo_items'):
        if r['0'] in by_id and r['1'] in items:
            by_id[r['0']]['items'].append([r['1'], max(1, r['3'])])
    for r in apk('playercreateinfo_spells'):
        if r['0'] in by_id and r['1'] in spells:
            by_id[r['0']]['spells'].append(r['1'])
    for r in apk('playercreateinfo_bars'):
        if r['0'] in by_id and r['2'] in spells:
            by_id[r['0']]['bars'].append([r['1'], r['2']])
    for entry in create.values():
        del entry['race'], entry['klass']

    # way_points: col2 route id (= the id of its first point, which creature_spawns col 26 names),
    # col3/col4 previous/next point, col5 map, col6..8 x/height/z, col9 pause there in ms (0, 6000,
    # 60000 for a creature that walks to a spot and stays), col10 (emote-like 98/138/140) and col11
    # [U]. 931 routes close into a loop (the last point's next is the first), 567 do not.
    # way_tracks and map_hook_script are empty tables in this build (row count 0).
    points = {r['id']: r for r in apk('way_points')}
    used = {r['26'] for r in ios('creature_spawns') if r['26']}
    routes = {}
    for start in sorted(used & set(points)):
        path, seen, cur = [], set(), start
        while cur in points and cur not in seen:
            seen.add(cur)
            p = points[cur]
            path.append([round(p['6'], 3), round(p['7'], 3), round(p['8'], 3), p['9']])
            cur = p['4']
        routes[str(start)] = dict(map=points[start]['5'], loop=cur == start and len(path) > 1, points=path)

    # creature_visibleifquest: row id = creature entry; col1 = shown once that quest is turned in,
    # col2 = shown until that quest is turned in (0 = no condition). The chains agree: Malin
    # Daragon 3273 finishes 833 (col2 833), 3158 starts 834 (col1 833, col2 843), 3251 has col1 843.
    visible = {str(r['id']): [r['1'], r['2']] for r in apk('creature_visibleifquest') if r['id'] in creatures}

    # creature_subname: row id = a title id (2..697, not creature entries: only 1 of 668 ids is
    # one), col1 = its String_Creature id ("Bard", "Sheriff"). The iOS client already has each
    # creature's title as creature_appearance col 2 (Sheriff Edgar 745 -> 531 "Sheriff"), so this
    # is kept for reference only.
    names = {r['id']: r['1'] for r in ios('String_Creature_en')}
    subnames = {str(r['id']): names[r['1']] for r in apk('creature_subname') if r['1'] in names}

    # zone_creature: row id = creature_spawns id (80 of 81; 0x80000000 is a placeholder), col1 its
    # zones id, col2 its chance in percent to be there [I data]: the rows are each zone's rare
    # mounts and pets (White Horse 60, Black Destrier 5, Avalanche Maker Lion King 5, the "of the
    # Dawn" bosses 5); Greengrass Deer 23072 has 266 (read as always).
    spawn_ids = {r['id'] for r in ios('creature_spawns')}
    rare = {str(r['id']): min(100.0, round(r['2'], 2)) for r in apk('zone_creature') if r['id'] in spawn_ids}

    # Random prefixes. item_prefix: col0 item entry, col1 prefix id (4295 of 4304 entries and all
    # prefix ids exist on iOS; 400 items, 378 of them in loot tables). prefixes (iOS) [C]:
    # TextParserImpl::HandlerTag_itemid @0x1003adaf4 reads a Prefix row and formats its +4 field
    # (col1) as a String_Item text with the item name spliced in at "\x12N\x13" ("<N> of the Earth");
    # Item::GetNameWithPrefix @0x10011ca74 does the same with the item's create-packet prefix field.
    # [I data] col2 the number of stats, col3/5/7.. their stat types (the items.tbl stat codes:
    # 11 Str .. 14 Wis, 15 attack power, 18 crit, 60 haste) and col4/6/8.. their values, which are
    # 0 on every row (the server chose the amounts). prefixes_filter: prefix id -> tier
    # (Excellence on quality-3 items, Polish on quality 4, Epically on quality 4..5) and kind
    # (Weapon / Armor).
    tiers = {r['id']: [r['1'], r['2']] for r in apk('prefixes_filter')}
    prefixes = {}
    for r in ios('prefixes'):
        stats = [r[str(c)] for c in range(3, 3 + 2 * r['2'], 2) if r[str(c)]]
        if stats and r['id'] in tiers:
            prefixes[str(r['id'])] = dict(name=r['1'], stats=stats, tier=tiers[r['id']][0], kind=tiers[r['id']][1])
    item_prefixes = {}
    for r in apk('item_prefix'):
        if r['0'] in items and str(r['1']) in prefixes:
            item_prefixes.setdefault(str(r['0']), []).append(r['1'])

    # spell_group: id -> name and a class/tree label ("Fire Spells" Mage_Fire_Main). Group g is bit
    # (g-1) % 32 of spell_new col 44 / 45 / 46 / 47 for g in 1..32 / 33..64 / 65..96 / 97..128
    # [I data]: group 1 marks Fireball/Shock Wave/Flame Storm, 3 Frost Bolt/Frost Blast, 18 Rapid
    # Healing, 45 Courage/Vigor, 100 Ring of Healing. So the four columns are one 128-bit
    # family mask (spells.py compares all four). Kept here for reference.
    groups = {str(r['id']): [r['1'], r['2']] for r in apk('spell_group')}
    return dict(source='Android 2.5.1 tables.bin', loot=loot, loot_features=features,
                player_create=create, routes=routes, visible_if_quest=visible, subnames=subnames,
                rare_spawns=rare, prefixes=prefixes,
                item_prefixes=item_prefixes, spell_groups=groups,
                gather=build_gather(apk('zone_object'), ios, loot['object']))


def build_gather(zone_object, ios, object_loot):
    """Gather nodes (gathering.py). staticobject_spawns places 1411 "Ore_Point" markers (proto 52,
    col1 proto, col2 map, col3..5 x/height/z, col7 facing) on maps 1, 4, 6, 9, 19, 20, 23; nothing
    else in the spawn table is an ore or herb. The APK's zone_object says what grows on them per
    zone: row id = zones id, col1..6 static-object protos, col7..12 their weights, col13 how many
    are up at once (always fewer than the zone's points: Tear Coast 71 has 220 points and 80,
    21 Bronze Metal 132 : 49 Marcasite 167). zones col3 map, col4/col6/col8/col10 the box
    x-min/z-min/x-max/z-max (that reading puts every Ore_Point in a pooled zone; the others leave
    hundreds out). A point in two pooled zones goes to the smaller. [I data] throughout."""
    protos = {r['id']: r for r in ios('staticobject_proto')}
    names = {r['id']: r['1'] for r in ios('String_StaticObject_en')}
    zones = {r['id']: r for r in ios('zones')}
    pools = {}
    for r in zone_object:
        pool = [[r[str(c)], r[str(c + 6)]] for c in range(1, 7)
                if r[str(c)] in protos and r[str(c + 6)] > 0 and str(r[str(c)]) in object_loot]
        zone = zones.get(r['id'])
        if pool and zone and r['13'] > 0:
            box = [zone['4'], zone['6'], zone['8'], zone['10']]
            pools[r['id']] = dict(map=zone['3'], box=box, max=r['13'], pool=pool)

    def area(zid):
        x0, z0, x1, z1 = pools[zid]['box']
        return abs(x1 - x0) * abs(z1 - z0)
    points = []
    for r in ios('staticobject_spawns'):
        if r['1'] != ORE_POINT:
            continue
        inside = [zid for zid, z in pools.items() if z['map'] == r['2']
                  and min(z['box'][0], z['box'][2]) <= r['3'] <= max(z['box'][0], z['box'][2])
                  and min(z['box'][1], z['box'][3]) <= r['5'] <= max(z['box'][1], z['box'][3])]
        if inside:
            points.append([r['id'], r['2'], min(inside, key=area),
                           round(r['3'], 3), round(r['4'], 3), round(r['5'], 3), round(r['7'], 4)])
    used = {p for z in pools.values() for p, _ in z['pool']}
    # staticobject_proto: col1 type (1 cast, 5 cast if known), col3 display, col4 name string,
    # col12 gather spell (2 Gather Mine, 1 Gather Normal), col16 respawn seconds, col17 range cm.
    kinds = {str(p): dict(name=names.get(protos[p]['4'], ''), type=protos[p]['1'], display=protos[p]['3'],
                          spell=protos[p]['12'] or 1, respawn=protos[p]['16'] or 120, range_cm=protos[p]['17'])
             for p in sorted(used)}
    zones_out = {str(zid): dict(map=z['map'], max=z['max'], pool=z['pool']) for zid, z in pools.items()}
    return dict(kinds=kinds, zones=zones_out, points=points)


# Area triggers (staticobject_proto type 102) that move the hero, and the teleport_spot each one
# sends you to. [I data] pairing: a trigger is named after its destination spot ("caligula_
# skygarden_to_king" -> spot 65 of that name) or forms a map/dungeon pair with it
# ("knahswahs_map_to_dungeon" -> 46 Dungeon_knahswahs), and every destination lies outside the
# radius of the trigger that leads back. The original scripts (APK `scripts` table, col 1 the
# graphml file named by proto col 8) are not shipped, so this table stands in for them.
TRIGGER_SPOTS = {
    181: 35, 180: 36,                   # to main city (map 1 -> 13) / to highforest (13 -> 1)
    206: 43, 205: 44,                   # Swamp Eye: map -> dungeon 15, dungeon -> map 1
    209: 46, 208: 45,                   # Knahswahs Jail 14
    220: 48, 219: 49,                   # Eristar Temple 17
    284: 53, 285: 54,                   # Sailen: The Lower City 18
    307: 60, 306: 61,                   # Sailen: The Palace 19
    309: 63, 308: 62,                   # the Palace's well path <-> well (inside 19)
    332: 65, 331: 64,                   # Caligula Skygarden: to / leave the king (map 20)
    336: 74, 337: 72, 338: 75,          # Eidolon's Horizon 22: scene 2 -> scene 1 right/left, -> boss 3
    364: 71, 365: 73,                   # Eidolon's Horizon: scene 2 back left/right -> scene 2 start
    350: 77,                            # Eidolon's Horizon -> map 4
    406: 99, 407: 100,                  # Under Realm (6) <-> Eternal Frostlund (23)
    414: 101, 415: 102,                 # Frostlund: moor <-> temple
    435: 114, 434: 115, 439: 115,       # Mechanical Pyramid 25 (in, out, out after the boss)
    437: 117, 436: 116, 444: 118, 445: 116,   # Mechanical Dungeon 26 (in, out, to the boss, boss out)
    465: 120, 477: 121,                 # The Insane In Arcadian Forest 29
    498: 123, 499: 124,                 # Field trials 31 (from / to Frostlund 23)
    522: 126, 523: 125,                 # Crazy of Sky-Summit 32 (from / to map 13)
    524: 127, 525: 128,                 # Flame: Fate of Collapse 33
    543: 132, 544: 133, 559: 133,       # Flame: Khalin's Rebirth 34 (in, out, boss out)
    541: 122, 545: 131,                 # Amusement Park 30 (from / to High Forest)
    500347: 505001,                     # Pirate Island 100 -> map 1
}
TRIGGER_TYPE, STONE_TYPE = 102, 105     # [C] Hero::StartInteractive: type 105 (0x69) opens DlgSummon
SUMMON_EFFECT = 37                      # spell_effect col 7 "Summon Team Member"
MAP_IDS = frozenset(range(1, 37)) | {100}   # protocol/world.MAP_IDS


def build_travel(ios, scripts=None):
    """travel.json (travel.py): teleport spots, the bus network, area triggers and summoning stones.

    [C data] teleport_spot: col1 name, col2 map, col3..5 x/y/z, col6 facing, col7 1 = not a bus
    stop. DlgAreaMap::Init @0x1001b5db4 maps every zone to the spot with col 7 == 0 inside it;
    that is the "bus" stop the area map offers when a teleporter NPC (creature flag 0x2000000)
    is tapped (Hero::StartInteractive -> DlgAreaMap::ShowMapTeleport()). t_bus_route: col1/col2
    two stops, col3 the price in copper [I: per leg, summed over the cheapest path], col4 item
    7559 "One-Month Teleport Pass" ("All teleports within 30 days are paid" [I: free with it]).
    staticobject_spawns: col1 proto, col2 map, col3..5 x/y/z, col7 facing, col15 trigger radius
    [I data: 1.5..300 on triggers, 0 on decor]. staticobject_proto: col1 type, col3 display,
    col8 script id (the APK's `scripts` table names it), col12 the spell a stone casts, col17 its
    range in cm. A stone's spell (its first effect: spell_new col 33) is effect 37 "Summon Team
    Member", whose col 11 is the lowest level that can be summoned [I data: Swamp Eye 20,
    Knahswahs Jail 10, Pirate Island 8, matching map_info col 4]."""
    spots = {}
    for r in ios('teleport_spot'):
        if r['2'] in MAP_IDS and r['1']:
            spots[str(r['id'])] = dict(name=r['1'], map=r['2'], pos=[round(r[k], 3) for k in '345'],
                                       facing=round(r['6'], 4), bus=r['7'] == 0)
    routes = [[r['1'], r['2'], r['3']] for r in ios('t_bus_route')
              if str(r['1']) in spots and str(r['2']) in spots]
    passes = sorted({r['4'] for r in ios('t_bus_route') if r['4']})
    protos = {r['id']: r for r in ios('staticobject_proto')}
    names = {r['id']: r['1'] for r in ios('String_StaticObject_en')}
    summon = {r['id']: r['11'] for r in ios('spell_effect') if r['7'] == SUMMON_EFFECT}
    effects = {r['id']: summon[r['33']] for r in ios('spell_new') if r['33'] in summon}
    levels = {r['id']: r['4'] for r in ios('map_info')}
    triggers, stones = [], []
    for r in ios('staticobject_spawns'):
        p = protos.get(r['1'])
        if p is None or r['2'] not in MAP_IDS:
            continue
        pos = [round(r[k], 3) for k in '345']
        if p['1'] == TRIGGER_TYPE and r['1'] in TRIGGER_SPOTS and r['15'] > 0:
            spot = TRIGGER_SPOTS[r['1']]
            triggers.append(dict(id=r['id'], proto=r['1'], name=names.get(p['4'], ''), map=r['2'], pos=pos,
                                 radius=round(r['15'], 3), spot=spot,
                                 script=(scripts or {}).get(p['8'], '')))
        elif p['1'] == STONE_TYPE and p['12'] in effects:
            stones.append(dict(id=r['id'], proto=r['1'], name=names.get(p['4'], ''), map=r['2'], pos=pos,
                               facing=round(r['7'], 4), display=p['3'], spell=p['12'],
                               range_cm=p['17'], level=effects[p['12']]))
    return dict(spots=spots, routes=routes, pass_items=passes, triggers=triggers, stones=stones,
                dungeon_levels={str(k): v for k, v in levels.items() if v})


def build_storage_upgrades(assets):
    """storage_upgrade.json (storage.py): [C data] storage_upgrade col1 type (0 bag, 1 bank),
    col2 kind (0 items, 1 gems), col7 size before, col3 after, col4 currency (5 gems), col5 price."""
    rows = parse_ftable(read_gbmp_zip_entry(Path(assets) / 'tables.bin', 'tables/storage_upgrade.tbl'))[1]
    return [dict(id=r['id'], type=r['1'], kind=r['2'], to=r['3'], currency=r['4'], price=r['5'], **{'from': r['7']})
            for r in sorted(rows, key=lambda r: r['id'])]


def build_dungeon_rewards(assets):
    """dungeon_rewards.json (dungeon_mode.py): [C data] dungeon_reward col1 map, col2 1 = legend,
    col3 reward item (the finder's box), col4 copper, col5 XP. The finder panel shows col4/col5."""
    rows = parse_ftable(read_gbmp_zip_entry(Path(assets) / 'tables.bin', 'tables/dungeon_reward.tbl'))[1]
    return [dict(map=r['1'], legend=r['2'], item=r['3'], copper=r['4'], xp=r['5'])
            for r in sorted(rows, key=lambda r: r['id'])]


def write_json(out, data):
    out.parent.mkdir(parents=True, exist_ok=True)
    temporary = out.with_suffix('.tmp')
    temporary.write_text(json.dumps(data, allow_nan=False))
    temporary.replace(out)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--assets', required=True)
    parser.add_argument('--out', required=True)
    parser.add_argument('--apk-tables', help="the Android 2.5.1 APK's assets/ocdata/tables.bin: "
                        'also writes server_tables.json')
    args = parser.parse_args()
    data = build_game_data(args.assets)
    out = Path(args.out)
    write_json(out, data)
    write_json(out.with_name('npcs.json'), build_npc_data(args.assets))
    write_json(out.with_name('quests.json'), build_quest_data(args.assets))
    write_json(out.with_name('storage_upgrade.json'), build_storage_upgrades(args.assets))
    write_json(out.with_name('dungeon_rewards.json'), build_dungeon_rewards(args.assets))
    def ios(name):
        return parse_ftable(read_gbmp_zip_entry(Path(args.assets) / 'tables.bin', 'tables/' + name + '.tbl'))[1]
    from .services import build_daily_bonus
    write_json(out.with_name('daily_bonus.json'), build_daily_bonus(ios('daily_bonus')))
    scripts = {}
    if args.apk_tables:
        scripts = {r['id']: r['1'] for r in parse_ftable(read_gbmp_zip_entry(
            Path(args.apk_tables), 'tables/scripts.tbl'))[1]}
    travel = build_travel(ios, scripts)
    write_json(out.with_name('travel.json'), travel)
    print(f"Travel: {len(travel['spots'])} teleport spots, {len(travel['triggers'])} area triggers, "
          f"{len(travel['stones'])} summoning stones")
    if args.apk_tables:
        tables = build_server_tables(args.apk_tables, args.assets)
        write_json(out.with_name('server_tables.json'), tables)
        print(f"Server tables: loot for {len(tables['loot']['creature'])} creatures, "
              f"{len(tables['routes'])} patrol routes, {len(tables['player_create'])} start kits")
    print(f"Gameplay data: {len(data['spells'])} spells, {len(data['creatures'])} creature templates, {len(data['spawns'])} spawn points")


if __name__ == '__main__':
    main()

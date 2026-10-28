"""Quest content beyond kills and bag items: objective decoding (game_data.quest_from_row), quest
objects (quest_objects.py: use objectives, collect-from objects, quest-giver objects), cast
objectives with a source item, quest spawns, and gossip chat menus / scripts (npcs.py,
gossip_scripts.py)."""
import json
from pathlib import Path
import struct
import unittest

from ocserver import game_data
from ocserver.protocol import quest, staticobject as so
from ocserver.protocol import loot as loot_proto
from ocserver.quest_objects import GUID_BASE
from test_quests import EDGAR, GIVER, QuestFlowTests, fixture, quest_row

DATA = Path(__file__).resolve().parents[1] / 'data/catalog'
FIRE, STONES, BOARD = 194, 3, 73        # quest objects: use / collect-from / quest giver (type 7)
STONE, TOOLKIT, LASSO = 1124, 6707, 6036
FIRE_SPELL, LASSO_SPELL = 2226, 2121
NOTE, NAME_LIST, NOTE_SPELL = 3020, 3019, 219     # "Question the Traitor" 105: the note makes the list
CHAMELEON = 1500


def raw_row(qid, cols):
    row = {'id': qid, **{str(c): 0 for c in range(0, 167)}}
    row.update({str(k): v for k, v in cols.items()})
    return row


class DecodingTests(unittest.TestCase):
    def test_kill_blocks_objects_casts_and_sources(self):
        # 54 "Recapture the Castle": one creature per objective in cols 43/47/51, counts 63..65
        q = game_data.quest_from_row(raw_row(54, {43: 868, 47: 865, 51: 2044, 63: 4, 64: 4, 65: 1}))
        self.assertEqual((q['kills'], q['kill_also'], q['other']), ([[868, 4], [865, 4], [2044, 1]], {}, False))
        # 219: two templates of one creature per objective
        q = game_data.quest_from_row(raw_row(219, {43: 1133, 44: 1306, 63: 3}))
        self.assertEqual((q['kills'], q['kill_also']), ([[1133, 3]], {'0': [1306]}))
        # 8: stones from object 3; 578: put out fires 194/195 (use objectives)
        q = game_data.quest_from_row(raw_row(8, {35: 1124, 39: 6, 59: 3}))
        self.assertEqual((q['collect'], q['collect_from'], q['triggers']), ([[1124, 6]], {'0': 3}, []))
        q = game_data.quest_from_row(raw_row(578, {59: 194, 60: 195, 63: 1, 64: 1}))
        self.assertEqual(q['triggers'], [[194, 1], [195, 1]])
        # 760: objects tapped with the source item's spell
        q = game_data.quest_from_row(raw_row(760, {17: 6707, 18: 1, 59: 271, 63: 1, 67: 6027}))
        self.assertEqual((q['triggers'], q['object_spells'], q['source']), ([[271, 1]], {'0': 6027}, [6707, 1]))
        # 20: cast Swift Strike once; 831: hand back the 5 meads the quest gave
        self.assertEqual(game_data.quest_from_row(raw_row(20, {63: 1, 67: 10258}))['casts'], [[10258, 1]])
        q = game_data.quest_from_row(raw_row(831, {17: 7577, 18: 5, 39: 5}))
        self.assertEqual(q['collect'], [[7577, 5]])
        # 848: a kill and an item on index 0 -> the item moves to the next free index
        q = game_data.quest_from_row(raw_row(848, {43: 3192, 63: 1, 35: 7589, 39: 1}))
        self.assertEqual((q['kills'], q['collect']), ([[3192, 1]], [None, [7589, 1]]))
        # 400001: a count with nothing to count stays unsupported
        self.assertTrue(game_data.quest_from_row(raw_row(400001, {63: 4}))['other'])

    def test_gossip_script_names(self):
        spots = {'1': dict(name='HF-Silent town'), '25': dict(name='OrcNewbie'), '30': dict(name='TC-Crystal Camp'),
                 '66': dict(name='caligula_skygarden_to_sandcliff')}
        self.assertEqual(game_data.gossip_script('hf_silent_town', spots)['teleport'], 1)
        self.assertEqual(game_data.gossip_script('hf_orc_newbie', spots)['teleport'], 25)
        self.assertEqual(game_data.gossip_script('tc_cryatal_camp', spots)['teleport'], 30)
        self.assertEqual(game_data.gossip_script('caligula_skygarden_to_sandcliff', spots)['teleport'], 66)
        self.assertEqual(game_data.gossip_script('Quest_221_Itemgiver_01', spots, {221}),
                         dict(name='Quest_221_Itemgiver_01', quests=[221], kind='give', index=1))
        self.assertEqual(game_data.gossip_script('97_Nancys_Quest_startfight', spots)['kind'], 'hostile')
        self.assertEqual(game_data.gossip_script('03_Quest_193_Escort_01_Start', spots)['quests'], [193])
        self.assertEqual(game_data.gossip_script('quest_942_summon_devil', spots)['kind'], 'summon')
        self.assertNotIn('kind', game_data.gossip_script('answer_begin', spots))

    def test_committed_data(self):
        quests = json.loads((DATA / 'quests.json').read_text())
        self.assertFalse(quests['quests']['578']['other'])                        # was left out
        self.assertEqual(quests['quests']['578']['triggers'], [[194, 1], [195, 1], [196, 1], [197, 1]])
        self.assertTrue(quests['objects']['194']['spawns'])                      # placed at its zone
        self.assertIn(117, quests['starters']['-102'])                           # "Letter in cave"
        self.assertTrue(quests['quests']['144']['unused'])                       # "(deleted)"
        self.assertEqual(quests['quests']['244']['cut'], 'givers and turn-in NPCs placed nowhere')
        self.assertEqual(quests['quests']['1269']['provided'], [10313, 1])         # Lu Gong's Spell (Empty)
        self.assertEqual(quests['creates']['219'], dict(item=3020, makes=[[3019, 1]]))
        lamiyt = [r for r in quests['spawns'] if r['entry'] == 3623]             # one for A Sultan's Lament x7
        self.assertEqual((len(lamiyt), lamiyt[0]['quest'], len(lamiyt[0]['also'])), (1, 955, 6))
        self.assertIn(1386, {r['entry'] for r in quests['spawns'] if r['quest'] == 229})   # escort ambush
        npcs = json.loads((DATA / 'npcs.json').read_text())
        self.assertEqual(npcs['chat_menus']['527'][0], 8266)                     # Malin -> Hanging Gardens
        self.assertEqual(npcs['gossip_scripts']['1087']['teleport'], 66)


def object_data():
    data = dict(quests={'20': quest_row(20, triggers=[[FIRE, 2]], kills=[], collect=[]),
                        '21': quest_row(21, collect=[[STONE, 2]], collect_from={'0': STONES}),
                        '22': quest_row(22, casts=[[LASSO_SPELL, 1]], source=[LASSO, 1]),
                        '23': quest_row(23, title=400),
                        '24': quest_row(24, kills=[[EDGAR, 1]]),
                        '25': quest_row(25, collect=[[NAME_LIST, 1]], provided=[NOTE, 1])},
                starters={str(EDGAR): [20, 21, 22, 24, 25], str(-BOARD): [23]},
                finishers={str(EDGAR): [20, 21, 22, 24, 25], str(-BOARD): [23]},
                creates={str(NOTE_SPELL): dict(item=NOTE, makes=[[NAME_LIST, 1]])},
                objects={str(FIRE): dict(name='Fire', type=6, display=5, spell=FIRE_SPELL, respawn=30, range_cm=200,
                                         spawns=[[11, 1, 0.0, 0.0, 0.0, 0.0]]),
                         str(STONES): dict(name='Stones', type=6, display=6, spell=1, respawn=30, range_cm=200,
                                           spawns=[[12, 1, 0.0, 0.0, 0.0, 0.0]]),
                         str(BOARD): dict(name='Board', type=7, display=7, spell=0, respawn=30, range_cm=0,
                                          spawns=[[13, 1, 0.0, 0.0, 0.0, 0.0]])},
                spawns=[dict(id=900001, entry=EDGAR, map=1, x=0.0, y=0.0, z=0.0, facing=0.0, move=0, wander=0.0,
                             route=0, leader=0, quest=24, objective=0, hostile=True)])
    return data


def object_world():
    data = fixture()
    data['creatures'].append(dict(id=CHAMELEON, name='Chameleon', name_id=CHAMELEON, display_id=1, raw={'4': 1, '7': 30}))
    data['spells'] += [dict(id=FIRE_SPELL, name='Quest_578_OBJ 1', visual_id=0, raw={'16': 0}),
                       dict(id=1, name='Gather Normal(P)', visual_id=13, raw={'16': 0}),
                       dict(id=LASSO_SPELL, name='Lasso', visual_id=0, raw={'16': 0}),
                       dict(id=NOTE_SPELL, name='quest105_item', visual_id=0, raw={'16': 0})]
    return data


class QuestObjectTests(QuestFlowTests):
    test_offer_accept_kill_turn_in = None                 # the inherited flows use other data
    test_low_level_list_and_relog_restores_log = None
    items = [STONE, TOOLKIT, LASSO, NOTE, NAME_LIST]
    quest_data = staticmethod(object_data)
    world_data = staticmethod(object_world)

    async def asyncSetUp(self):
        await super().asyncSetUp()
        self.server.item_catalog[LASSO]['raw']['58'] = LASSO_SPELL
        self.server.item_catalog[NOTE]['raw']['58'] = NOTE_SPELL
        self.server.quest_item_spells = None
        tables = self.server.server_tables = dict(self.server.server_tables or {})
        tables['loot'] = dict(object={str(STONES): [1]}, creature={})
        tables['loot_features'] = {'1': dict(name='stones', levels=[0, 0], drops=[1, 1], money=[0, 0],
                                             items=[[STONE, 100.0, 1, 1]])}
        objects = self.game.quests.objects
        x, y, z = self.session.hero_pos
        for spawn in objects.spawns:
            spawn.update(map=self.session.map_id, pos=(x + 1, y, z))

    def objects_shown(self):
        self.game.quests.objects.refresh()

    async def accept(self, qid):
        self.send(0x446, struct.pack('<QI', GIVER, qid))
        return await self.frames()

    async def test_use_objective_counts_with_the_taught_spell(self):
        await self.spawn_giver()
        frames = await self.accept(20)
        ops = [op for op, _ in frames]
        self.assertIn((0x450, quest.build_objective(FIRE, quest.OBJECT_STATIC)), frames)
        self.assertIn((0x257, quest.build_spell_learn(FIRE_SPELL)), frames)    # tap spell taught
        self.assertLess(ops.index(0x456), ops.index(0x450))
        self.objects_shown()
        fire = so.static_guid(GUID_BASE + 11)
        shown = [struct.unpack_from('<Q', body)[0] for op, body in await self.frames() if op == 0x94]
        self.assertIn(fire, shown)
        self.send(0x247, struct.pack('<IQ', FIRE_SPELL, fire))
        frames = await self.frames()
        self.assertIn((0x44e, quest.build_quest_update_trigger(20, 0, 1)), frames)
        self.assertIn((0x9f, so.build_so_update_state(fire, so.STATE_OPENED)), frames)
        self.send(0x247, struct.pack('<IQ', FIRE_SPELL, fire))                # used: closed for now
        self.assertEqual([op for op, _ in await self.frames()], [0x251])
        self.game.quests.objects.used_until.clear()
        self.send(0x247, struct.pack('<IQ', FIRE_SPELL, fire))
        frames = await self.frames()
        self.assertIn((0x44e, quest.build_quest_update_trigger(20, 0, 2)), frames)
        self.assertIn((0x44f, quest.build_quest_can_finish(20)), frames)
        self.assertIn((0x451, quest.build_objective(FIRE, quest.OBJECT_STATIC)), frames)
        self.send(0x447, struct.pack('<QIi', GIVER, 20, -1))
        frames = await self.frames()
        self.assertEqual(frames[0], (0x458, quest.build_quest_complete(20, GIVER)))
        self.assertIn((0x258, struct.pack('<I', FIRE_SPELL)), frames)          # forgotten again

    async def test_collect_from_object_loot(self):
        await self.spawn_giver()
        await self.accept(21)
        self.objects_shown()
        await self.frames()
        stones = so.static_guid(GUID_BASE + 12)
        self.send(0x247, struct.pack('<IQ', 1, stones))
        prizes = dict(await self.frames())[loot_proto.LOOT_PRIZES]
        self.assertEqual(struct.unpack_from('<Q', prizes)[0], stones)
        self.send(loot_proto.PICKUP_ITEM, struct.pack('<Qi', stones, 0))
        frames = await self.frames()
        self.assertIn(0x94, [op for op, _ in frames])
        self.assertIn((0x44d, quest.build_quest_update_item(21, 0, 1, False)), frames)
        hero = self.guid & 0xffffffff
        self.assertEqual([(r['entry_id'], r['count']) for r in self.db.list_items(hero)], [(STONE, 1)])

    async def test_source_item_cast_objective(self):
        await self.spawn_giver()
        frames = await self.accept(22)
        hero = self.guid & 0xffffffff
        lasso = next(r for r in self.db.list_items(hero) if r['entry_id'] == LASSO)    # handed over
        mob = self.game.add_creature(CHAMELEON)
        await self.frames()
        self.send(0x31b, struct.pack('<iQIQfff', lasso['slot'], lasso['guid'], 2, mob, 0, 0, 0))
        frames = await self.frames()
        self.assertIn((0x44c, quest.build_quest_update_kill(22, 0, 1)), frames)
        self.assertIn((0x44f, quest.build_quest_can_finish(22)), frames)
        self.send(0x447, struct.pack('<QIi', GIVER, 22, -1))
        await self.frames()
        self.assertEqual(self.db.list_items(hero), [])                          # taken back

    async def test_provided_item_makes_the_quest_item(self):
        await self.spawn_giver()
        await self.accept(25)
        hero = self.guid & 0xffffffff
        note = next(r for r in self.db.list_items(hero) if r['entry_id'] == NOTE)     # handed over
        self.send(0x31b, struct.pack('<iQIQfff', note['slot'], note['guid'], 2, 0, 0, 0, 0))
        frames = await self.frames()
        self.assertIn(0x24b, [op for op, _ in frames])
        self.assertIn((0x44d, quest.build_quest_update_item(25, 0, 1, True)), frames)
        self.send(0x31b, struct.pack('<iQIQfff', note['slot'], note['guid'], 2, 0, 0, 0, 0))
        self.assertNotIn(0x24b, [op for op, _ in await self.frames()])                # not wanted now
        self.send(0x447, struct.pack('<QIi', GIVER, 25, -1))
        await self.frames()
        self.assertEqual([r['entry_id'] for r in self.db.list_items(hero)], [NOTE])  # kept, list taken

    async def test_quest_giver_object(self):
        self.objects_shown()
        await self.frames()
        board = so.static_guid(GUID_BASE + 13)
        self.send(0x443, struct.pack('<Q', board))
        self.assertEqual(struct.unpack('<BQI', (await self.frames())[-1][1])[2], quest.STATUS_AVAILABLE)
        self.send(0x442, struct.pack('<QI', board, 0))
        details = dict(await self.frames())[0x455]
        self.assertEqual(struct.unpack_from('<QI', details), (board, 23))
        self.send(0x446, struct.pack('<QI', board, 23))
        self.assertIn(0x456, [op for op, _ in await self.frames()])
        self.send(0x447, struct.pack('<QIi', board, 23, -1))
        self.assertEqual((await self.frames())[0], (0x458, quest.build_quest_complete(23, board)))

    async def test_legend_twin_kill_counts(self):
        await self.spawn_giver()
        await self.accept(24)                          # kill EDGAR; a legend run's CHAMELEON is his twin
        self.game.quests.on_kill(dict(entry=CHAMELEON))
        self.assertEqual(self.game.quests.active[24]['kills'][0], 0)
        self.game.quests.on_kill(dict(entry=CHAMELEON, twin=EDGAR))
        frames = await self.frames()
        self.assertIn((0x44c, quest.build_quest_update_kill(24, 0, 1)), frames)
        self.assertIn((0x451, quest.build_objective(EDGAR)), frames)

    async def test_legend_twin_drops_its_quest_items(self):
        await self.spawn_giver()
        await self.accept(21)                          # wants STONE; EDGAR's rows drop it
        tables = self.server.server_tables
        tables['loot']['creature'] = {str(EDGAR): [1]}
        corpse = self.game.corpses.on_kill(0x40a00000077, dict(entry=CHAMELEON, twin=EDGAR, level=1,
                                                                pos=self.session.hero_pos))
        self.assertIn(STONE, corpse['loot']['items'])
        corpse = self.game.corpses.on_kill(0x40a00000078, dict(entry=CHAMELEON, level=1, pos=self.session.hero_pos))
        self.assertNotIn(STONE, corpse['loot']['items'])

    async def test_festival_refilter_keeps_quest_spawns(self):
        from ocserver import festivals
        self.game.festivals = None                    # force the re-filter login runs
        festivals.apply(self.session)
        self.assertIn(900001, [r['id'] for r in self.game.spawns])
        self.assertNotIn(900001, [r['id'] for r in self.game.npcs.spawns])   # a hostile copy

    async def test_hostile_quest_spawn_only_while_the_objective_is_open(self):
        from ocserver.npcs import Npcs
        game = self.game
        npcs = Npcs(self.session, dict(self.world_data(), spawns=object_data()['spawns']))
        self.assertEqual(npcs.spawns, [])                                         # wildlife, not an NPC
        row = dict(object_data()['spawns'][0])
        x, y, z = self.session.hero_pos
        row.update(map=self.session.map_id, x=x + 2, y=y, z=z)
        game.spawns = [row]
        guid = (0x40a << 32) | 900001
        game.refresh(); game.refresh_timer.cancel()
        self.assertNotIn(guid, game.creatures)
        await self.spawn_giver()
        await self.accept(24)
        game.refresh(); game.refresh_timer.cancel()
        self.assertIn(guid, game.creatures)


class GossipTests(QuestFlowTests):
    test_offer_accept_kill_turn_in = None
    test_low_level_list_and_relog_restores_log = None
    items = [STONE]
    npc_extra = dict(chat_menus={'338': [8266, [1087, 545, 0, 0, 0, 0], [339, 0, 0, 0, 0, 0]],
                                 '339': [88, [0] * 6, [0] * 6]},
                     gossip_scripts={'1087': dict(name='caligula_skygarden_to_sandcliff', teleport=66),
                                     '545': dict(name='Quest_21_Itemgiver_01', quests=[21], kind='give', index=1)})
    quest_data = staticmethod(lambda: dict(quests={'21': quest_row(21, collect=[[STONE, 1]])},
                                           starters={str(EDGAR): [21]}, finishers={str(EDGAR): [21]}))

    async def test_chat_menu_texts_links_and_scripts(self):
        npcs = self.game.npcs
        npcs.menus = frozenset({8266, 88})
        await self.spawn_giver()
        self.send(0x516, struct.pack('<Q', GIVER))                     # hello: chat 338's text
        self.assertEqual(dict(await self.frames())[0x517], struct.pack('<QI', GIVER, 8266))
        self.send(0x518, struct.pack('<QIII', GIVER, 1, 1, 8266))      # link_menu=1 -> chat 339
        self.assertEqual(dict(await self.frames())[0x517], struct.pack('<QI', GIVER, 88))
        self.send(0x516, struct.pack('<Q', GIVER))
        await self.frames()
        gone = []
        self.session.travel.go_spot = lambda spot: gone.append(spot) or True
        self.send(0x518, struct.pack('<QIII', GIVER, 1, 2, 0))         # script=1 -> 1087 teleport
        await self.frames()
        self.assertEqual(gone, [66])
        # script=2 gives the quest's item while it is in the log
        self.send(0x518, struct.pack('<QIII', GIVER, 2, 2, 0))
        await self.frames()
        hero = self.guid & 0xffffffff
        self.assertEqual(self.db.list_items(hero), [])
        self.send(0x446, struct.pack('<QI', GIVER, 21))
        await self.frames()
        self.send(0x518, struct.pack('<QIII', GIVER, 2, 2, 0))
        frames = await self.frames()
        self.assertEqual([r['entry_id'] for r in self.db.list_items(hero)], [STONE])
        self.assertIn((0x44d, quest.build_quest_update_item(21, 0, 1, True)), frames)


if __name__ == '__main__':
    unittest.main()

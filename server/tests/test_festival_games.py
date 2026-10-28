"""Festival mini-games (festival_games.py, festival_data.py): the timed race, the quiz, exchanges,
festival boxes, event drops, the Boss Rush waves and the GM command."""
import datetime
import json
import struct
import unittest
from pathlib import Path

from ocserver import festival_data, festival_games as fg, festivals, server_tables
from ocserver.protocol import quest
from ocserver.protocol.packet import PacketReader

import test_quests as tq

DATA = Path(__file__).resolve().parents[1] / 'data/catalog'
FRANKY, EMILY, DOOM = 512874, fg.SMART_EMILY, 512900
BRAUND, DEBRINIA, JACK = fg.RACE_STOPS
GIVERS = [FRANKY, BRAUND, DEBRINIA, JACK, EMILY, DOOM]
GUID = {entry: tq.GIVER + i for i, entry in enumerate(GIVERS)}


def quest_data():
    race = tq.quest_row(fg.RACE_QUEST, min_level=1, title=5023998, objective_text=[5024005, 5024006, 5024007, 0],
                        choices=[[fg.WISDOM_CARD, 1]], flags=10)
    return dict(quests={str(fg.RACE_QUEST): race}, starters={str(FRANKY): [fg.RACE_QUEST]},
                finishers={str(FRANKY): [fg.RACE_QUEST]})


def fixture():
    data = tq.fixture()
    def creature(entry, name, **raw):
        return dict(id=entry, name=name, name_id=entry, display_id=entry, raw={'4': 1, '7': 30, '11': 1, **raw})
    data['creatures'] += [creature(FRANKY, 'Franky'), creature(BRAUND, 'Braund'), creature(DEBRINIA, 'Debrinia'),
                          creature(JACK, 'Flying Jack'), creature(EMILY, 'Smart Emily', **{'56': 500025}),
                          creature(DOOM, 'Doom', **{'56': 500047}),
                          creature(fg.RUSH_BOSSES[0], 'Gold Burning Horn', **{'3': 4, '11': 0, '64': fg.BOSS_RUSH})]
    return data


# the quiz chain of the client's chat menus (String_Menu ids 1..5 here)
CHATS = {'500025': [1, [fg.ANSWER_BEGIN, 0, 0, 0, 0, 0], [500030, 0, 0, 0, 0, 0]],
         '500030': [2, [0, fg.ANSWER_CLOSE, 0, 0, 0, 0], [500029, 500031, 0, 0, 0, 0]],
         '500029': [3, [0, 501185, 0, 0, 0, 0], [500028, 500032, 0, 0, 0, 0]],
         '500028': [4, [501187, 501186, 0, 0, 0, 0], [500027, 500033, 0, 0, 0, 0]],
         '500027': [5, [0] * 6, [0] * 6],
         '500047': [6, [501211, 0, 0, 0, 0, 0], [0] * 6]}
PUMPKIN, BLACK_CAT, CARD = fg.PUMPKIN_SMALL, 517020, 516921


class PureTests(unittest.TestCase):
    def test_trade_parser(self):
        index = {"pumpkin(small)": 1, 'black cat': 2, 'lucky candy': 3, 'treasure bag': 4, 'anniversary medal': 5,
                 'small cake': 6, 'hathraad card': 7, 'kermode card': 8, "relic's key certificate": 9,
                 "last:moon cake 'hun": 10, "last:moon cake 'dun": 11}
        parse = festival_data.parse_trade
        self.assertEqual(parse('200 small pumpkins = 1 Pet: black cat', index), ([[517015, 200]], [[517020, 1]]))
        self.assertEqual(parse('5 Lucky Candies = 1 Treasure Bag', index), ([[3, 5]], [[4, 1]]))
        self.assertEqual(parse('Get 1 Small Cake for 1 Anniversary Medal.', index), ([[5, 1]], [[6, 1]]))
        self.assertEqual(parse("1 Hathraad Card+1 Kermode Card= 1 Relic's Key Certificate", index),
                         ([[7, 1], [8, 1]], [[9, 1]]))
        self.assertEqual(parse("Collect mooncake 'hun, dun' = 1 Treasure Bag", index), ([[10, 1], [11, 1]], [[4, 1]]))
        self.assertIsNone(parse('Any kind of Certificate=1 Treasure Bag', index))

    def test_committed_data(self):
        data = json.loads((DATA / 'festival_games.json').read_text())
        doom = data['exchanges']['501212']                        # 100 small pumpkins = Strong Defender suit
        self.assertEqual((doom['costs'], doom['gives']), ([[PUMPKIN, 100]], [[516910, 1]]))
        self.assertEqual(data['exchanges']['501225']['gives'], [[517048, 1]])   # lucky candy -> treasure bag
        self.assertEqual(data['timed'], {str(fg.RACE_QUEST): 120})
        self.assertIn(PUMPKIN, data['drops']['501098']['items'])
        self.assertTrue({fg.HORSEWHIP, fg.HALTER, fg.SADDLE} <= set(data['drops']['501083']['items']))
        self.assertFalse(any('cosume' in e['name'] or 'charge' in e['name'] for e in data['exchanges'].values()))

    def test_names_and_calendar(self):
        self.assertEqual(fg.festival_id('race'), fg.RUN_QUICKLY)
        self.assertEqual(fg.festival_id('Boss Rush'), fg.BOSS_RUSH)
        self.assertEqual(fg.festival_id('Post-Halloween'), festivals.POST_HALLOWEEN)
        self.assertEqual(fg.festival_id('509'), festivals.HALLOWEEN)
        with self.assertRaises(ValueError):
            fg.festival_id('nope')
        summer = festivals.calendar(datetime.date(2027, 8, 15))
        self.assertTrue({fg.RUN_QUICKLY, fg.WISDOM, fg.BOSS_RUSH} <= summer)
        self.assertNotIn(fg.BOSS_RUSH, festivals.calendar(datetime.date(2026, 10, 28)))

    def test_timer_and_failed_packets(self):
        body = quest.build_quest_log(1, 2, 3, False, [], timer=(120, 5))
        r = PacketReader(body)
        self.assertEqual((r.u32(), r.u32(), r.u8(), r.u32(), r.u32()), (0, 0, 0, 120, 5))
        self.assertEqual(quest.build_quest_failed(3), struct.pack('<II', 3, 0))


class GameFlowTests(tq.QuestFlowTests):
    givers = GIVERS
    items = [tq.BREAD, fg.WISDOM_CARD, fg.KNOWLEDGE_BOX, PUMPKIN, BLACK_CAT, CARD]
    npc_extra = dict(chat_menus=CHATS)
    quest_data = staticmethod(quest_data)
    world_data = staticmethod(fixture)
    test_offer_accept_kill_turn_in = None
    test_low_level_list_and_relog_restores_log = None

    async def asyncSetUp(self):
        await super().asyncSetUp()
        self.hero = self.guid & 0xffffffff
        self.game.npcs.menus = frozenset(range(1, 7))
        data = self.server.festival_games_data
        data['timed'][str(fg.RACE_QUEST)] = 120
        data['exchanges']['501211'] = dict(name='pumpkins', text='', costs=[[PUMPKIN, 2]], gives=[[BLACK_CAT, 1]])
        await self.spawn_giver()

    def hello(self, entry):
        self.send(0x516, struct.pack('<Q', GUID[entry]))

    def choose(self, entry, link, kind, menu=0):
        self.send(0x518, struct.pack('<QIII', GUID[entry], link, kind, menu))

    def count(self, entry):
        return sum(r['count'] for r in self.db.list_items(self.hero) if r['entry_id'] == entry)

    async def test_race_checkpoints_then_turn_in(self):
        self.send(0x446, struct.pack('<QI', GUID[FRANKY], fg.RACE_QUEST))
        frames = await self.frames()
        accept = next(b for op, b in frames if op == 0x456)
        self.assertEqual(struct.unpack_from('<II', accept, 8 + 9), (120, 1))       # the log's timer
        markers = [b for op, b in frames if op == 0x450]
        self.assertEqual(markers, [quest.build_objective(e) for e in fg.RACE_STOPS])   # creatures, not objects
        for i, entry in enumerate(fg.RACE_STOPS):
            self.hello(entry)
            frames = await self.frames()
            self.assertIn((0x44e, quest.build_quest_update_trigger(fg.RACE_QUEST, i, 1)), frames)
        self.assertIn((0x44f, quest.build_quest_can_finish(fg.RACE_QUEST)), frames)
        self.hello(BRAUND)                                                  # counted once
        self.assertNotIn(0x44e, [op for op, _ in await self.frames()])
        self.send(0x447, struct.pack('<QIi', GUID[FRANKY], fg.RACE_QUEST, 0))
        self.assertIn(0x458, [op for op, _ in await self.frames()])
        self.assertEqual(self.count(fg.WISDOM_CARD), 1)
        self.assertIsNone(fg.state(self.session)['race'])

    async def test_race_times_out(self):
        self.send(0x446, struct.pack('<QI', GUID[FRANKY], fg.RACE_QUEST))
        await self.frames()
        self.hello(BRAUND)
        await self.frames()
        race = fg.state(self.session)['race']
        fg.race_timeout(self.session, fg.RACE_QUEST, race['start'] - 1)   # a stale timer does nothing
        self.assertIn(fg.RACE_QUEST, self.game.quests.active)
        fg.race_timeout(self.session, fg.RACE_QUEST, race['start'])
        frames = await self.frames()
        ops = [op for op, _ in frames]
        self.assertIn((0x459, quest.build_quest_failed(0)), frames)
        self.assertLess(ops.index(0x459), ops.index(0x44b))
        self.assertNotIn(fg.RACE_QUEST, self.game.quests.active)
        self.send(0x446, struct.pack('<QI', GUID[FRANKY], fg.RACE_QUEST))  # can be taken again
        self.assertIn(0x456, [op for op, _ in await self.frames()])

    async def quiz(self, answers):
        """Hello, "I'm ready", then the answer links as the client sends them."""
        self.hello(EMILY)
        await self.frames()
        self.choose(EMILY, 1, 2)
        self.choose(EMILY, 1, 1, 1)
        frames = await self.frames()
        for links in answers:
            for link, kind in links:
                self.choose(EMILY, link, kind)
            frames += await self.frames()
        return frames

    async def test_quiz_three_right_then_cooldown(self):
        frames = await self.quiz([[(1, 1)], [(1, 1)], [(1, 2), (1, 1)]])
        self.assertIn(0x2b6, [op for op, _ in frames])                     # Erudite's Sigil
        self.assertEqual((self.count(fg.WISDOM_CARD), self.count(fg.KNOWLEDGE_BOX)), (3, 1))
        self.assertGreater(fg.cooldown_left(self.session, fg.WISDOM), 3 * 3600 - 60)
        frames = await self.quiz([])
        self.assertIn((0x517, struct.pack('<QI', GUID[EMILY], 0)), frames)  # refused and closed
        self.assertEqual(self.count(fg.WISDOM_CARD), 3)
        self.session.gm.cmd_festival(['reset'], 3)
        self.assertEqual(fg.cooldown_left(self.session, fg.WISDOM), 0)

    async def test_quiz_one_right(self):
        await self.quiz([[(1, 1)], [(2, 2), (2, 1)]])                       # second answer wrong
        self.assertEqual((self.count(fg.WISDOM_CARD), self.count(fg.KNOWLEDGE_BOX)), (1, 1))

    async def test_quiz_first_wrong_pays_nothing(self):
        await self.quiz([[(2, 2), (2, 1)]])
        self.assertEqual(self.count(fg.WISDOM_CARD), 0)

    async def test_quiz_result_without_begin_pays_nothing(self):
        self.hello(EMILY)
        await self.frames()
        self.game.npcs.visible[GUID[EMILY]]['chat'] = 500028
        self.choose(EMILY, 1, 2)                                            # a forged "3 right"
        await self.frames()
        self.assertEqual(self.count(fg.WISDOM_CARD), 0)

    async def test_exchange(self):
        self.db.add_item(self.hero, PUMPKIN, 3)
        self.hello(DOOM)
        await self.frames()
        self.choose(DOOM, 1, 2)
        await self.frames()
        self.assertEqual((self.count(PUMPKIN), self.count(BLACK_CAT)), (1, 1))
        self.choose(DOOM, 1, 2)                                             # one pumpkin short
        await self.frames()
        self.assertEqual((self.count(PUMPKIN), self.count(BLACK_CAT)), (1, 1))

    async def test_box_opens_into_the_bag(self):
        tables = dict(server_tables.EMPTY, loot={'item': {str(fg.KNOWLEDGE_BOX): [1]}},
                      loot_features={'1': dict(items=[[CARD, 100.0, 1, 1]], drops=[1, 1], money=[0, 0], levels=[0, 0])})
        self.server.server_tables = tables
        self.db.add_item(self.hero, fg.KNOWLEDGE_BOX, 1)
        row = next(r for r in self.db.list_items(self.hero) if r['entry_id'] == fg.KNOWLEDGE_BOX)
        self.send(0x31b, struct.pack('<iQIQfff', row['slot'], row['guid'], 1, self.guid, 0, 0, 0))
        await self.frames()
        self.assertEqual((self.count(fg.KNOWLEDGE_BOX), self.count(CARD)), (0, 1))

    async def test_any_loot_box_opens_but_not_charge_boxes(self):
        HEART_BOX, CHARGE = 10722, 517007
        for entry, name in ((HEART_BOX, 'Mysterious Heart Box'), (CHARGE, 'First Charge Gift Box')):
            self.server.item_catalog[entry] = dict(id=entry, name=name, raw={'1': fg.BOX_CLASS, '5': 4})
        tables = dict(server_tables.EMPTY, loot={'item': {str(HEART_BOX): [1], str(CHARGE): [1]}},
                      loot_features={'1': dict(items=[[CARD, 100.0, 1, 1]], drops=[1, 1], money=[0, 0], levels=[0, 0])})
        self.server.server_tables = tables
        self.assertTrue(fg.is_box(self.session, HEART_BOX))
        self.assertFalse(fg.is_box(self.session, CHARGE))                   # paid boxes stay closed
        self.assertFalse(fg.is_box(self.session, tq.BREAD))
        self.db.add_item(self.hero, HEART_BOX, 1)
        row = next(r for r in self.db.list_items(self.hero) if r['entry_id'] == HEART_BOX)
        self.send(0x31b, struct.pack('<iQIQfff', row['slot'], row['guid'], 1, self.guid, 0, 0, 0))
        await self.frames()
        self.assertEqual((self.count(HEART_BOX), self.count(CARD)), (0, 1))

    async def test_zongzi_drop_during_dragon_boat(self):
        self.server.festival_games_data['drops'] = {}
        class Always:
            def random(self):
                return 0.0
        on = festivals.overrides(self.server)
        on[festivals.DRAGON_BOAT] = False
        self.assertEqual(fg.event_drops(self.session, dict(entry=tq.WOLF, level=30), Always()), [])
        on[festivals.DRAGON_BOAT] = True
        self.assertEqual({e for e, _ in fg.event_drops(self.session, dict(entry=tq.WOLF, level=30), Always())},
                         {10987, 10988, 10989})
        self.assertEqual(fg.event_drops(self.session, dict(entry=tq.WOLF, level=5), Always()), [])

    async def test_event_drops_follow_the_calendar(self):
        self.server.festival_games_data['drops'] = {'501098': dict(items=[PUMPKIN], levels=[0, 70],
                                                                   creatures=[tq.WOLF], _set=frozenset({tq.WOLF}))}
        class Always:
            def random(self):
                return 0.0
        mob = dict(entry=tq.WOLF, level=5)
        festivals.overrides(self.server).update({festivals.HALLOWEEN: False, festivals.POST_HALLOWEEN: False})
        self.assertEqual(fg.event_drops(self.session, mob, Always()), [])
        festivals.overrides(self.server)[festivals.HALLOWEEN] = True
        self.assertEqual(fg.event_drops(self.session, mob, Always()), [(PUMPKIN, 1)])
        self.assertEqual(fg.event_drops(self.session, dict(mob, entry=tq.EDGAR), Always()), [])

    async def test_boss_rush_waves(self):
        x, y, z = self.session.hero_pos
        spots = [dict(id=900 + i, entry=e, map=self.session.map_id, x=x + 10 * i, y=y, z=z, facing=0)
                 for i, e in enumerate(fg.RUSH_BOSSES[:1])]
        self.server.gameplay_data['spawns'] += spots
        self.server.festival_rush = None
        self.session.gm.cmd_festival(['start', 'rush'], 3)
        rush = fg.Rush.of(self.server)
        self.assertEqual((rush.wave, len(rush.spots)), (0, 1))
        self.assertNotIn(fg.RUSH_BOSSES[0], {r['entry'] for r in self.game.spawns})   # held out of spawns
        rush._tick()
        guid, mob = next((g, m) for g, m in self.game.creatures.items() if m.get('rush') == 0)
        rush._tick()
        self.assertEqual(sum(1 for m in self.game.creatures.values() if m.get('rush') is not None), 1)
        self.game.corpses.on_kill(guid, mob)
        self.assertIsNone(rush.wave)                                        # one spot: the rush is over
        frames = await self.frames()
        texts = [b for op, b in frames if op == 0x421]
        self.assertTrue(any(b'Boss Rush is over' in t for t in texts))
        self.session.gm.cmd_festival(['stop', 'rush'], 3)
        self.assertNotIn(fg.BOSS_RUSH, festivals.active(self.server))


if __name__ == '__main__':
    unittest.main()

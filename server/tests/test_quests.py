"""Quests (quests.py, protocol/quest.py): exact bytes, the client quest data, and the world flow
of a giver offering a kill quest, kills counting, turning it in for rewards, and abandoning."""
import asyncio
import json
from pathlib import Path
import struct
import tempfile
import unittest

from ocserver.config import Config
from ocserver.db import Database
from ocserver.gameserver import WorldServer
from ocserver.protocol import quest, world
from ocserver.protocol.framing import C2SEncoder
from ocserver.protocol.npc import build_merchandise_item
from ocserver.protocol.packet import PacketReader, PacketWriter
from test_gameplay import read_frame
from test_protocol import sample_logon
import test_item_spawner as spawner

DATA = Path(__file__).resolve().parents[1] / 'data/catalog'
GIVER = 0x40a00000063
EDGAR, WOLF = 745, 756
BREAD = 3000


def quest_row(qid, **kw):
    row = dict(id=qid, min_level=1, level=2, next=0, prev=0, title=166, details=167, objectives=168,
               log=169, complete=170, incomplete=171, objective_text=[173, 174, 175, 176], kills=[],
               collect=[], rewards=[], choices=[], xp=0, money=0, other=False)
    row.update(kw)
    return row


def quest_data():
    return dict(quests={'6': quest_row(6, kills=[[WOLF, 2]], rewards=[[BREAD, 1]], xp=74, money=240),
                        '7': quest_row(7, collect=[[1035, 6]]),            # item objective: not offered
                        '9': quest_row(9, prev=6, title=200),               # needs quest 6 turned in
                        '12': quest_row(12, min_level=10, title=300)},      # level gated
                starters={str(EDGAR): [6, 7, 9, 12]}, finishers={str(EDGAR): [6, 9]})


def fixture():
    def creature(entry, name, **raw):
        return dict(id=entry, name=name, name_id=entry, display_id=entry, raw={'4': 1, '7': 30, **raw})
    return dict(spells=[dict(id=k, name=f'Spell {k}', visual_id=3, raw={'16': 0}) for k in (5, 5233, 5235, 5238)],
                creatures=[creature(EDGAR, 'Edgar', **{'11': 1, '56': 338}), creature(WOLF, 'Prairie Wolf')],
                spawns=[], class_skillsets={})


class BuilderTests(unittest.TestCase):
    def test_parsers(self):
        self.assertEqual(quest.parse_get_quests(struct.pack('<QI', GIVER, 6)), (GIVER, 6))
        self.assertEqual(quest.parse_accept(struct.pack('<QI', GIVER, 6)), (GIVER, 6))
        self.assertEqual(quest.parse_finish(struct.pack('<QIi', GIVER, 6, -1)), (GIVER, 6, -1))
        self.assertEqual(quest.parse_destroy(struct.pack('<II', 3, 6)), (3, 6))
        self.assertEqual(quest.parse_guid(struct.pack('<Q', GIVER)), GIVER)
        with self.assertRaises(EOFError):
            quest.parse_finish(struct.pack('<QI', GIVER, 6))

    def test_small_packets_exact_bytes(self):
        self.assertEqual(quest.build_quest_status([(GIVER, 4), (5, 6)]),
                         struct.pack('<BQIQI', 2, GIVER, 4, 5, 6))
        self.assertEqual(quest.build_quest_list([(4, 6, 2, 166), (6, 5, 1, 155)]),
                         struct.pack('<B5I5I', 2, 4, 6, 0, 2, 166, 6, 5, 0, 1, 155))
        self.assertEqual(quest.build_quest_update_kill(6, 0, 3), struct.pack('<III', 6, 0, 3))
        self.assertEqual(quest.build_quest_can_finish(6), struct.pack('<I', 6))
        self.assertEqual(quest.build_quest_complete(6, GIVER), struct.pack('<IIQ', 6, 0, GIVER))
        self.assertEqual(quest.build_quest_destroyed(2, 6), struct.pack('<II', 2, 6))
        self.assertEqual(quest.build_objective(WOLF), struct.pack('<II', 0x40a, WOLF))
        with self.assertRaises(ValueError):
            quest.build_quest_list([(4, 6, 2, 166)] * 8)
        with self.assertRaises(ValueError):
            quest.build_quest_update_kill(6, 4, 1)

    def test_details_offer_layout(self):
        raw = {'3': 900, '5': 2}
        rewards, choices = quest.reward_items([[BREAD, 1]], [[BREAD, 2]], {BREAD: dict(raw=raw)})
        self.assertEqual((rewards[0][0], choices[0][0]), (1, 5))     # [C] slot groups
        body = quest.build_quest_details(GIVER, 6, quest.STATUS_AVAILABLE, (166, 168, 167), 240,
                                         rewards, choices)
        expected = (struct.pack('<QIIII', GIVER, 6, 0, 0, 4) + struct.pack('<3I', 166, 168, 167)
                    + bytes(4 * 24) + struct.pack('<iI', 240, 1) + build_merchandise_item(1, BREAD, raw, 1)
                    + struct.pack('<I', 1) + build_merchandise_item(5, BREAD, raw, 2) + bytes(8))
        self.assertEqual(body, expected)
        # Unfinished: four texts and an animation id; complete: two texts and an animation id.
        body = quest.build_quest_details(GIVER, 6, quest.STATUS_INCOMPLETE, (1, 2, 3, 4))
        self.assertEqual(body[24:44], struct.pack('<5I', 1, 2, 3, 4, 0))
        self.assertEqual(len(body), 44 + 96 + 4 + 16)
        body = quest.build_quest_details(GIVER, 6, quest.STATUS_COMPLETE, (1, 2))
        self.assertEqual(body[24:36], struct.pack('<3I', 1, 2, 0))
        with self.assertRaises(ValueError):
            quest.build_quest_details(GIVER, 6, quest.STATUS_COMPLETE, (1, 2, 3))

    def test_quest_log_body_and_accept(self):
        body = quest.build_quest_log(166, 168, 169, False, [(WOLF, 1, 5, 173)])
        r = PacketReader(body)
        self.assertEqual((r.u32(), r.u32(), r.u8(), r.u32(), r.u32(), r.u8()), (0, 0, 0, 0, 0, 0))
        self.assertEqual([r.u32() for _ in range(3)], [166, 168, 169])
        self.assertEqual([r.u32() for _ in range(13)], [1, 0, 0, 0, 0, 0, WOLF, 0, 0, 0, 0, 5, 173])
        self.assertEqual([r.u32() for _ in range(13 * 3)], [0] * 39)
        self.assertEqual([r.u32() for _ in range(5)], [0] * 5)     # +0xc0, four item lists
        self.assertEqual(r.raw(r.remaining()), bytes(5))            # zone flags
        self.assertEqual(len(body), 263)
        self.assertEqual(quest.build_quest_log(1, 2, 3, True, [])[17], 1)   # can-be-finished
        accept = quest.build_quest_accept(6, 2, body, GIVER)
        self.assertEqual(accept, struct.pack('<II', 6, 2) + body + struct.pack('<IQ', 0, GIVER))
        with self.assertRaises(ValueError):
            quest.build_quest_accept(6, 20, body, GIVER)

    def test_hero_create_carries_the_quest_log(self):
        log = quest.build_quest_log(166, 168, 169, False, [(WOLF, 1, 5, 173)])
        plain = world.build_hero_object_create(0x20a00000001, 1, 0., 0., 0., 'Hero', {})
        with_log = world.build_hero_object_create(0x20a00000001, 1, 0., 0., 0., 'Hero', {},
                                                  quests=[(6, 0, log)])
        tail = 4 + 8                                     # u32 +0x89e0, 8 u8 flags
        self.assertEqual(plain[-tail - 4:-tail], struct.pack('<I', 0))
        self.assertEqual(with_log[:len(plain) - tail - 4], plain[:-tail - 4])
        self.assertEqual(with_log[len(plain) - tail - 4:-tail],
                         struct.pack('<III', 1, 6, 0) + log)


class QuestDataTests(unittest.TestCase):
    def test_committed_quest_data(self):
        data = json.loads((DATA / 'quests.json').read_text())
        wolves = data['quests']['6']          # "Wolves!": kill 5 Prairie Wolves for Sheriff Edgar
        self.assertEqual((wolves['kills'], wolves['xp'], wolves['money']), ([[756, 5]], 74, 240))
        self.assertEqual((wolves['title'], wolves['objective_text'][0]), (166, 173))
        self.assertIn(6, data['starters']['745'])
        self.assertIn(6, data['finishers']['745'])
        self.assertEqual(data['quests']['7']['collect'], [[1035, 6]])
        self.assertEqual(data['quests']['7']['prev'], 6)
        self.assertEqual(data['starters']['732'], [5])      # Alex sends you to Edgar

    @unittest.skipUnless(spawner.ASSETS.exists(), 'game assets absent')
    def test_extraction_matches_committed_data(self):
        from ocserver.game_data import build_quest_data
        self.assertEqual(json.loads(json.dumps(build_quest_data(spawner.ASSETS))),
                         json.loads((DATA / 'quests.json').read_text()))


class QuestFlowTests(unittest.IsolatedAsyncioTestCase):
    async def asyncSetUp(self):
        self.temp = tempfile.TemporaryDirectory()
        root = Path(self.temp.name)
        (root / 'npcs.json').write_text(json.dumps(dict(quest_npcs=[EDGAR], gossip_menus=[], sell_programs={})))
        (root / 'quests.json').write_text(json.dumps(quest_data()))
        self.cfg = Config(gameplay_enabled=True, gameplay_data_path=str(root / 'gameplay.json'),
                          admin_catalog_dir=self.temp.name, capture_dir=str(root / 'captures'))
        self.db = Database(':memory:')
        self.server = WorldServer(self.cfg, self.db)
        self.server.gameplay_data = fixture()
        self.server.item_catalog = {BREAD: dict(id=BREAD, name='Dinner Bread', raw={'3': 900, '5': 2})}
        await self.server.start(port=0)
        self.reader, self.writer = await asyncio.open_connection('127.0.0.1', self.server.port)
        self.enc = C2SEncoder()
        self.send(4, sample_logon('quests').build())
        await read_frame(self.reader)
        self.send(0x47, PacketWriter().str16('Hero').u8(1).u8(0).u16(0).raw(bytes(5)).bytes())
        await read_frame(self.reader)
        _, body = await read_frame(self.reader)
        r = PacketReader(body); r.u32(); self.guid = r.u64()
        await self.enter_world()

    async def enter_world(self):
        self.send(0x43, PacketWriter().u64(self.guid).bytes())
        await read_frame(self.reader); await read_frame(self.reader)
        self.send(0x4e)
        self.hero_create = None
        while True:
            op, body = await read_frame(self.reader)
            if op == 0x94 and body[:8] == struct.pack('<Q', self.guid):
                self.hero_create = body
            if op == 0x56:
                break
        self.session = next(iter(self.server.sessions))
        self.game = self.session.gameplay
        if self.game.refresh_timer:
            self.game.refresh_timer.cancel()
        x, y, z = self.session.hero_pos
        self.game.npcs.spawns = [dict(id=0x63, entry=EDGAR, map=self.session.map_id, x=x + 3, y=y, z=z, facing=0)]
        self.game.spawns = []

    async def asyncTearDown(self):
        self.writer.close()
        await self.writer.wait_closed()
        await asyncio.sleep(0)
        await self.server.stop()
        self.db.close()
        self.temp.cleanup()

    def send(self, op, payload=b''):
        self.writer.write(self.enc.encode(op, payload))

    async def expect(self, op):
        got, body = await read_frame(self.reader)
        self.assertEqual(hex(got), hex(op))
        return body

    async def frames(self):
        """Every frame until the server goes quiet (answers a ping)."""
        self.send(0x15, struct.pack('<I', 77))
        out = []
        while True:
            op, body = await read_frame(self.reader)
            if op == 0x16:
                return out
            out.append((op, body))

    async def spawn_giver(self):
        self.game.npcs.refresh()
        self.assertEqual(struct.unpack_from('<Q', await self.expect(0x94))[0], GIVER)

    async def kill_wolf(self):
        guid = self.game.add_creature(WOLF)
        await self.expect(0x94)
        self.game.creatures[guid]['hp'] = 1
        self.game.ready_at = 0                                        # skip the global cooldown
        self.send(0x247, struct.pack('<IQ', 5233, guid))
        return await self.frames()

    async def status(self):
        self.send(0x443, struct.pack('<Q', GIVER))
        return struct.unpack('<BQI', await self.expect(0x454))[2]

    async def test_offer_accept_kill_turn_in(self):
        await self.spawn_giver()
        self.assertEqual(await self.status(), quest.STATUS_AVAILABLE)
        self.send(0x443, struct.pack('<Q', 0x40a00000999))          # not a giver: no icon
        self.assertEqual(struct.unpack('<BQI', await self.expect(0x454))[2], quest.STATUS_NONE)

        # Only quest 6 is offered (7 collects items, 9 needs 6, 12 needs level 10): one dialog.
        self.send(0x442, struct.pack('<QI', GIVER, 0))
        rewards, _ = quest.reward_items([[BREAD, 1]], [], self.server.item_catalog)
        self.assertEqual(await self.expect(0x455), quest.build_quest_details(
            GIVER, 6, quest.STATUS_AVAILABLE, (166, 168, 167), 240, rewards))

        self.send(0x446, struct.pack('<QI', GIVER, 6))
        accept = await self.expect(0x456)
        self.assertEqual(accept, quest.build_quest_accept(6, 0, quest.build_quest_log(
            166, 168, 169, False, [(WOLF, 0, 2, 173)], rewards), GIVER))
        self.assertEqual(await self.expect(0x450), quest.build_objective(WOLF))
        self.assertEqual(await self.expect(0x454), quest.build_quest_status([(GIVER, quest.STATUS_INCOMPLETE)]))
        self.send(0x446, struct.pack('<QI', GIVER, 6))               # already taken: ignored
        self.assertEqual(await self.frames(), [])

        # In progress: the giver shows the unfinished text.
        self.send(0x442, struct.pack('<QI', GIVER, 0))
        self.assertEqual(await self.expect(0x455), quest.build_quest_details(
            GIVER, 6, quest.STATUS_INCOMPLETE, (166, 168, 171, 168), 240, rewards))

        ops = dict(await self.kill_wolf())
        self.assertEqual(ops[0x44c], quest.build_quest_update_kill(6, 0, 1))
        self.assertNotIn(0x44f, ops)
        frames = await self.kill_wolf()
        order = [op for op, _ in frames if op in (0x44c, 0x44f, 0x454, 0x451)]
        self.assertEqual(order, [0x44c, 0x44f, 0x454, 0x451])
        ops = dict(frames)
        self.assertEqual(ops[0x44c], quest.build_quest_update_kill(6, 0, 2))
        self.assertEqual(ops[0x454], quest.build_quest_status([(GIVER, quest.STATUS_COMPLETE)]))
        self.assertEqual(ops[0x451], quest.build_objective(WOLF))
        hero = self.guid & 0xffffffff
        self.assertEqual([tuple(r)[:5] for r in self.db.character_quests(hero)], [(hero, 6, 0, 0, 2)])
        await self.kill_wolf()                                        # extra kills do not count
        self.assertEqual(self.db.character_quests(hero)[0]['kill0'], 2)

        self.send(0x442, struct.pack('<QI', GIVER, 0))
        self.assertEqual(await self.expect(0x455), quest.build_quest_details(
            GIVER, 6, quest.STATUS_COMPLETE, (166, 170), 240, rewards))
        self.send(0x447, struct.pack('<QIi', GIVER, 6, -1))
        frames = await self.frames()
        ops = [op for op, _ in frames]
        self.assertEqual(frames[0], (0x458, quest.build_quest_complete(6, GIVER)))
        self.assertIn(0xa1, ops)
        item = self.db.list_items(hero)[0]
        self.assertEqual((item['entry_id'], item['count']), (BREAD, 1))
        self.assertEqual(self.db.get_character(hero)['money'], 240)
        self.assertEqual(struct.unpack_from('<I', dict(frames)[0xa1])[0], 74)   # quest XP
        self.assertEqual(dict(frames)[0x454], quest.build_quest_status([(GIVER, quest.STATUS_AVAILABLE)]))
        self.assertEqual(self.db.character_quests(hero)[0]['rewarded'], 1)
        self.send(0x447, struct.pack('<QIi', GIVER, 6, -1))          # cannot turn in twice
        self.assertEqual(await self.frames(), [])

        # Quest 9 opens up (prev 6); abandoning it frees the slot and the giver offers it again.
        self.send(0x446, struct.pack('<QI', GIVER, 9))
        self.assertEqual(struct.unpack_from('<II', await self.expect(0x456)), (9, 0))
        frames = dict(await self.frames())
        self.assertEqual(frames[0x454], quest.build_quest_status([(GIVER, quest.STATUS_COMPLETE)]))  # no objectives
        self.send(0x448, struct.pack('<II', 0, 9))
        self.assertEqual(await self.expect(0x44b), quest.build_quest_destroyed(0, 9))
        self.assertEqual(await self.expect(0x454), quest.build_quest_status([(GIVER, quest.STATUS_AVAILABLE)]))
        self.assertEqual(len(self.db.character_quests(hero)), 1)

    async def test_low_level_list_and_relog_restores_log(self):
        game = self.game
        game.quests.quests[9]['prev'] = 0                             # two offers -> a list
        await self.spawn_giver()
        self.send(0x442, struct.pack('<QI', GIVER, 0))
        self.assertEqual(await self.expect(0x453), quest.build_quest_list([(4, 6, 2, 166), (4, 9, 2, 200)]))
        self.send(0x442, struct.pack('<QI', GIVER, 9))               # picked from the list
        self.assertEqual(struct.unpack_from('<QII', await self.expect(0x455), 0)[1], 9)
        self.send(0x446, struct.pack('<QI', GIVER, 6))
        await self.frames()
        await self.kill_wolf()

        # Back to character select and in again: the log rides in the hero ObjectCreate.
        self.send(0x45, struct.pack('<Q', self.guid))
        await self.expect(0x46)
        await self.enter_world()
        self.game.quests.quests[9]['prev'] = 0
        log = quest.build_quest_log(166, 168, 169, False, [(WOLF, 1, 2, 173)],
                                    quest.reward_items([[BREAD, 1]], [], self.server.item_catalog)[0])
        record = struct.pack('<III', 1, 6, 0) + log
        self.assertIn(record, self.hero_create)
        self.assertEqual(self.game.quests.active[6]['kills'][0], 1)

        # Only the level-gated quest left: low-level icon.
        self.game.quests.quests[9]['prev'] = 6
        self.game.quests.active.clear()
        self.game.quests.done.update({6})
        self.game.quests.quests[9]['min_level'] = 10
        await self.spawn_giver()
        self.assertEqual(await self.status(), quest.STATUS_LOW_LEVEL)


if __name__ == '__main__':
    unittest.main()

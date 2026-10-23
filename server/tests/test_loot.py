import asyncio
import struct
import unittest

import ocserver.loot as loot
from ocserver.protocol import character
from ocserver.protocol import loot as proto
from ocserver.protocol.npc import build_merchandise_item

import test_gameplay as flow


class FixedRng:
    """Deterministic stand-in for random: always an item, minimum money, first candidate."""
    def random(self):
        return 0.0

    def randint(self, a, b):
        return a

    def choice(self, seq):
        return seq[0]


class LootPacketTests(unittest.TestCase):
    def test_loot_prizes_and_item_remove_exact_bytes(self):
        raw = {'3': 900, '5': 2}
        body = proto.build_loot_prizes(0x40a00000007, 25, [(3000, raw, 1)])
        self.assertEqual(body, struct.pack('<QIB', 0x40a00000007, 25, 1)
                         + build_merchandise_item(0, 3000, raw, 1) + struct.pack('<I', 0))
        self.assertEqual(proto.build_loot_item_remove(0x40a00000007, 2, 5), struct.pack('<QIQ', 0x40a00000007, 2, 5))
        self.assertEqual(proto.build_loot_item_remove(7, proto.MONEY_SLOT), struct.pack('<QIQ', 7, 0xffffffff, 0))
        with self.assertRaises(ValueError):
            proto.build_loot_prizes(1, 0, [(3000, raw, 1)] * 10)      # client cap is 9

    def test_parse_requests(self):
        self.assertEqual(proto.parse_loot_body(struct.pack('<QB', 9, 1)), (9, True))
        self.assertEqual(proto.parse_loot_body(struct.pack('<QB', 9, 0)), (9, False))
        self.assertEqual(proto.parse_pickup(struct.pack('<Qi', 9, -1)), (9, -1))

    def test_roll_loot_uses_level_and_common_rarity(self):
        catalog = {10: dict(raw={'5': 2, '16': 4}), 11: dict(raw={'5': 5, '16': 4}),   # epic: no
                   12: dict(raw={'5': 2, '16': 30})}                                   # too high
        self.assertEqual(loot.roll_loot(6, catalog, FixedRng()), (18, [10]))
        beast = dict(raw={'14': 9, '15': 12})                       # no col 53/54: no coins
        self.assertEqual(loot.roll_loot(6, catalog, FixedRng(), beast)[0], 0)


class CorpseFlowTests(unittest.IsolatedAsyncioTestCase):
    # Reuse the gameplay flow fixture (logged-in hero in the world) without its tests.
    asyncSetUp = flow.GameplayFlowTests.asyncSetUp
    asyncTearDown = flow.GameplayFlowTests.asyncTearDown
    send = flow.GameplayFlowTests.send

    async def kill(self):
        game = self.session.gameplay
        game.corpses.rng = FixedRng()
        self.server.item_catalog[3]['raw'].update({'5': 2, '16': 1})
        game.templates[7].setdefault('raw', {}).update({'53': 3, '54': 5})     # money in copper
        guid = game.add_creature(7)
        await flow.read_frame(self.reader)
        game.creatures[guid]['hp'] = 1
        self.send(0x247, struct.pack('<IQ', 5233, guid))
        ops = []
        while not ops or ops[-1] != 0x507:
            ops.append((await flow.read_frame(self.reader))[0])
        self.assertNotIn(0x9c, ops)                      # the corpse stays in the world
        while True:                                      # drain the XP frames after the kill
            try:
                await asyncio.wait_for(flow.read_frame(self.reader), 0.2)
            except asyncio.TimeoutError:
                break
        return game, guid

    async def test_kill_leaves_corpse_with_loot_that_can_be_taken(self):
        game, guid = await self.kill()
        self.assertNotIn(guid, game.creatures)
        corpse = game.corpses.corpses[guid]
        self.assertEqual((corpse['loot']['money'], corpse['loot']['items']), (3, [3]))
        self.send(0x300, struct.pack('<QB', guid, 1))
        op, body = await flow.read_frame(self.reader)
        self.assertEqual((op, struct.unpack_from('<QIB', body)), (0x304, (guid, 3, 1)))
        self.send(0x301, struct.pack('<Qi', guid, 0))     # take the item
        op, body = await flow.read_frame(self.reader)
        self.assertEqual(op, 0x0ac8)                     # first item: inventory init
        self.assertEqual((await flow.read_frame(self.reader))[0], 0x94)
        op, body = await flow.read_frame(self.reader)
        hero = character.wire_guid(self.session.selected_guid)
        self.assertEqual((op, struct.unpack('<QIQ', body)), (0x302, (guid, 0, hero)))
        self.assertIn(3, [r['entry_id'] for r in self.db.list_items(self.session.selected_guid)])
        before = game.npcs.money()
        self.send(0x301, struct.pack('<Qi', guid, -1))    # take the money
        self.assertEqual((await flow.read_frame(self.reader))[0], 0x9e)
        op, body = await flow.read_frame(self.reader)     # clears the money in the open window
        self.assertEqual((op, struct.unpack('<QIQ', body)), (0x302, (guid, 0xffffffff, hero)))
        self.assertEqual(game.npcs.money(), before + 3)
        self.send(0x300, struct.pack('<QB', guid, 1))     # reopen: now empty
        op, body = await flow.read_frame(self.reader)
        self.assertEqual(struct.unpack_from('<QIB', body), (guid, 0, 0))

    async def test_corpse_despawns_after_its_timer(self):
        old, loot.CORPSE_SECONDS = loot.CORPSE_SECONDS, 0.8   # outlasts kill()'s frame drain
        try:
            game, guid = await self.kill()
        finally:
            loot.CORPSE_SECONDS = old
        self.assertIn(guid, game.corpses.corpses)
        op, body = await asyncio.wait_for(flow.read_frame(self.reader), 2)
        self.assertEqual((op, struct.unpack('<Q', body)[0]), (0x9c, guid))
        self.assertNotIn(guid, game.corpses.corpses)

    async def test_far_or_unknown_corpse_is_ignored(self):
        game, guid = await self.kill()
        x, y, z = self.session.hero_pos
        self.session.hero_pos = (x + 50, y, z)
        self.send(0x300, struct.pack('<QB', guid, 1))
        self.send(0x300, struct.pack('<QB', 0x40a0000dead, 1))
        with self.assertRaises(asyncio.TimeoutError):
            await asyncio.wait_for(flow.read_frame(self.reader), 0.3)



class LegendLootTests(unittest.TestCase):
    """Legend creatures (dungeon_mode.py) add the APK's legend rows (loot.legend_loot)."""
    TABLES = {'loot_features': {
        '1': dict(name='Level 60(legend)', levels=[60, 70], drops=[1, 1], money=[0, 0], items=[[9001, 100, 1, 1]]),
        '2': dict(name='Level 70(legend)', levels=[70, 70], drops=[1, 1], money=[0, 0], items=[[9002, 100, 1, 1]]),
        '3': dict(name='Boss all Legend', levels=[1, 100], drops=[1, 1], money=[0, 0], items=[[9003, 100, 1, 1]]),
        '4': dict(name='BOSS Archer Legend', levels=[1, 100], drops=[1, 1], money=[0, 0], items=[[9004, 100, 1, 1]])}}

    def session(self, klass):
        return type('S', (), {'selected_row': {'class': klass}})()

    def test_trash_gets_its_tier_and_bosses_the_boss_and_class_rows(self):
        from ocserver import loot
        self.assertEqual(loot.legend_loot(self.TABLES, {'legend': 60}, self.session(3), {}), [(9001, 1)])
        self.assertEqual(loot.legend_loot(self.TABLES, {'legend': 70}, self.session(3), {}), [(9002, 1)])
        boss = loot.legend_loot(self.TABLES, {'legend': 60, 'rank': 4}, self.session(3), {})
        self.assertEqual(sorted(boss), [(9003, 1), (9004, 1)])
        self.assertEqual(loot.legend_loot(self.TABLES, {'legend': 60, 'rank': 4}, self.session(2), {}), [(9003, 1)])

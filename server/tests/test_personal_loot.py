"""Personal loot (personal_loot.py, protocol/personal_loot.py): replies the client's parser takes,
the hello that switches the flow on, roll -> view -> claim on a world boss, and own rolls for group
members."""
import asyncio
import struct
import unittest
from unittest import mock

from ocserver import loot, personal_loot
from ocserver.protocol import personal_loot as proto

import test_gameplay as flow
from test_loot import CorpseFlowTests, FixedRng


def client_accepts(body, version=5):
    """The checks of FUN_100053110 @0x100053110 (protocol/personal_loot.py) on a 0x0B11 body."""
    if body[0] != version or not 4 <= body[0] <= 5:
        return False
    (_v, kind, status, eligible, state, _guid, _loot, view, b22, _req, _rev, pending, has_offer,
     _b33, _b34, _u35, money, n) = proto.HEADER.unpack_from(body)
    if kind >= 6 and (version != 5 or kind != 7):
        return False
    if eligible > 1 or b22 > 1 or has_offer > 1 or state > 2 or view > 2 or pending > 3 or n > 64:
        return False
    size = proto.HEADER.size + n * proto.ROW.size
    ids = set()
    for i in range(n):
        row_id, entry, count, _x, _f = proto.ROW.unpack_from(body, proto.HEADER.size + i * proto.ROW.size)
        if not (row_id and entry and count) or row_id in ids:
            return False
        ids.add(row_id)
    if version == 5:
        b50, bc9, bca, bcb, one, price, catalog = struct.unpack_from('<5BIB', body, size)
        if b50 > 1 or bc9 > 1 or bca > 5 or bcb > 2 or one != 1 or price != 30 or catalog or status > 15:
            return False
        size += 10
    if has_offer == 1 and state == 2 and (pending != 3 or n or money):
        return False
    return size == len(body)


def request(kind, guid=0, loot_id=0, req=7, revision=0, version=5):
    return struct.pack('<BBQQIIQHBB', version, kind, guid, loot_id, req, revision, 0, 0, 1, 0)


class PersonalLootPacketTests(unittest.TestCase):
    def test_replies_pass_the_client_parser(self):
        hello = proto.build(5, proto.HELLO, 9)
        self.assertTrue(client_accepts(hello))
        self.assertEqual(len(hello), 55)
        self.assertTrue(client_accepts(proto.build(4, proto.HELLO, 9, status=1), version=4))
        self.assertEqual(len(proto.build(4, proto.HELLO, 9)), 45)
        corpse = dict(loot=dict(money=2500, items=[100, None, 101], counts=[1, 1, 3]))
        body = personal_loot.build_record(5, proto.VIEW, 9, 0x40a00000007, corpse)
        self.assertTrue(client_accepts(body))
        self.assertEqual(struct.unpack_from('<IIIIB', body, 45), (1, 100, 1, 0, 0))
        self.assertEqual(struct.unpack_from('<IIIIB', body, 62), (2, 101, 3, 0, 0))
        self.assertEqual(body[45 + 2 * 17 + 1], 1)             # R+0xc9: the reroll button stays hidden
        corpse['loot'].update(money=0, items=[None, None, None])
        claimed = personal_loot.build_record(5, proto.CLAIM, 9, 7, corpse)
        self.assertTrue(client_accepts(claimed))
        self.assertEqual((claimed[4], claimed[31], claimed[32]), (proto.STATE_CLAIMED, 3, 1))

    def test_parse_request(self):
        req = proto.parse(request(proto.CLAIM, 5, 6, 7, 8))
        self.assertEqual(req, dict(version=5, kind=5, guid=5, loot_id=6, request=7, revision=8))
        self.assertEqual(len(request(0)), 38)
        self.assertEqual(sorted(proto.WORLD_BOSSES), [3832, 3835, 3843, 3844])


class PersonalLootFlowTests(unittest.IsolatedAsyncioTestCase):
    asyncSetUp = flow.GameplayFlowTests.asyncSetUp
    asyncTearDown = flow.GameplayFlowTests.asyncTearDown
    send = flow.GameplayFlowTests.send
    kill = CorpseFlowTests.kill

    async def reply(self):
        while True:
            op, body = await asyncio.wait_for(flow.read_frame(self.reader), 2)
            if op == proto.PERSONAL_LOOT_REPLY:
                return body

    async def test_hello_switches_the_flow_on(self):
        self.send(proto.PERSONAL_LOOT, request(proto.HELLO, req=3))
        body = await self.reply()
        self.assertTrue(client_accepts(body))
        self.assertEqual((body[1], body[2], struct.unpack_from('<I', body, 23)[0]), (0, proto.STATUS_OK, 3))

    async def test_world_boss_roll_view_and_claim(self):
        with mock.patch.object(proto, 'WORLD_BOSSES', frozenset({7})):
            game, guid = await self.kill()
        corpse = game.corpses.corpses[guid]
        self.assertTrue(corpse['personal'])
        self.send(proto.PERSONAL_LOOT, request(proto.ROLL, guid, req=4))
        body = await self.reply()
        self.assertTrue(client_accepts(body))
        loot_id, revision = struct.unpack_from('<QI', body, 13)[0], struct.unpack_from('<I', body, 27)[0]
        self.assertEqual((body[3], body[4], body[21]), (1, proto.STATE_OPEN, proto.VIEW_PERSONAL))
        self.assertEqual(struct.unpack_from('<IH', body, 39), (3, 1))          # money, one row
        self.assertEqual(struct.unpack_from('<II', body, 49), (3, 1))          # item 3 x1
        self.send(proto.PERSONAL_LOOT, request(proto.VIEW, guid, loot_id, req=5))
        self.assertEqual(struct.unpack_from('<Q', await self.reply(), 13)[0], loot_id)
        before = game.npcs.money()
        self.send(proto.PERSONAL_LOOT, request(proto.CLAIM, guid, loot_id, req=6, revision=revision))
        ops = []
        while True:
            op, body = await asyncio.wait_for(flow.read_frame(self.reader), 2)
            ops.append(op)
            if op == proto.PERSONAL_LOOT_REPLY:
                break
        self.assertIn(0x94, ops)                                                # item create
        self.assertTrue(client_accepts(body))
        self.assertEqual((body[4], body[31], struct.unpack_from('<IH', body, 39)), (proto.STATE_CLAIMED, 3, (0, 0)))
        self.assertGreater(struct.unpack_from('<I', body, 27)[0], revision)
        self.assertIn(3, [r['entry_id'] for r in self.db.list_items(self.session.selected_guid)])
        self.assertEqual(game.npcs.money(), before + 3)

    async def test_ordinary_corpse_is_refused(self):
        game, guid = await self.kill()
        self.assertFalse(game.corpses.corpses[guid]['personal'])
        self.send(proto.PERSONAL_LOOT, request(proto.ROLL, guid))
        body = await self.reply()
        self.assertTrue(client_accepts(body))
        self.assertEqual((body[2], body[3]), (proto.STATUS_REFUSED, 0))
        self.assertEqual(game.corpses.corpses[guid]['loot']['items'], [3])     # 0x0300 still has it


class GroupShareTests(unittest.TestCase):
    """Corpses.share: a group member's copy of a world boss rolls its own loot."""
    def corpses(self, rolled):
        loop = mock.Mock()
        session = mock.Mock(world_ready=True, server=mock.Mock(loop=loop))
        game = mock.Mock(closed=False, target=0, creatures={9: dict(pos=(1, 2, 3), entry=3832)}, dead_until={})
        game.s = session
        corpses = loot.Corpses(game, FixedRng())
        corpses.roll = mock.Mock(return_value=rolled)
        return corpses

    def test_personal_corpse_is_rolled_again_and_shared_one_is_not(self):
        killer = dict(pos=(1, 2, 3), lifetime=60, personal=True, loot=dict(money=5, items=[1], counts=[1]))
        mine = dict(money=7, items=[2], counts=[1])
        member = self.corpses(mine)
        member.share(9, killer)
        self.assertIs(member.corpses[9]['loot'], mine)
        other = self.corpses(mine)
        other.share(9, dict(killer, personal=False))
        self.assertIs(other.corpses[9]['loot'], killer['loot'])


if __name__ == '__main__':
    unittest.main()

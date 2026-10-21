"""Players see each other (visibility.py): two clients on one map get each other's create packet,
moves, HP and casts; leaving range, the map or the game removes the hero; two players can duel."""
import struct
import unittest
from unittest import mock

from ocserver import instances, pvp, visibility
from ocserver.protocol import character as ch, pvp as wire, world
from ocserver.protocol.packet import PacketReader

from test_groups import World


def move(guid, x, y, z):
    return struct.pack('<Qfff', guid, x, y, z) + bytes(16)       # play.py's MoveInfo


class Seeing(World):
    async def until_guid(self, client, opcode, guid):
        while True:
            body = await client.until(opcode)
            if struct.unpack_from('<Q', body)[0] == guid:
                return body

    async def test_both_see_each_other_on_entry(self):
        r = PacketReader(await self.until_guid(self.a, 0x94, self.b.guid))
        r.u64()
        self.assertEqual(r.u32(), self.session(self.b).map_id)
        body = await self.until_guid(self.b, 0x94, self.a.guid)
        self.assertIn(b'Ann', body)
        vis = visibility.Visibility.of(self.server)
        self.assertTrue(vis.sees(self.session(self.a), self.session(self.b)))
        self.assertTrue(vis.sees(self.session(self.b), self.session(self.a)))

    async def test_create_has_no_private_fields(self):
        sa = self.session(self.a)
        sa.hero_fields[ch.F_MONEY] = 12345
        visibility.Visibility.of(self.server).shown.clear()
        visibility.Visibility.of(self.server).refresh(sa)
        body = await self.until_guid(self.b, 0x94, self.a.guid)
        self.assertNotIn(struct.pack('<I', 12345), body)

    async def test_moves_are_relayed_with_the_same_opcode(self):
        await self.until_guid(self.b, 0x94, self.a.guid)
        x, y, z = self.session(self.a).hero_pos
        for op in (0x224, 0x229, 0x22a):
            payload = move(self.a.guid, x + 2, y, z)
            self.a.send(op, payload)
            self.assertEqual(await self.b.until(op), payload)
        for got, want in zip(self.session(self.a).hero_pos, (x + 2, y, z)):
            self.assertAlmostEqual(got, want, places=3)          # f32 on the wire

    async def test_out_of_range_hides_and_back_shows(self):
        await self.until_guid(self.b, 0x94, self.a.guid)
        x, y, z = self.session(self.a).hero_pos
        self.a.send(0x224, move(self.a.guid, x + visibility.HIDE_RANGE + 5, y, z))
        self.assertEqual(struct.unpack('<Q', await self.b.until(0x9c))[0], self.a.guid)
        self.assertEqual(struct.unpack('<Q', await self.a.until(0x9c))[0], self.b.guid)
        # in between the two ranges nothing changes; moves are not sent to a player who can't see
        self.a.send(0x224, move(self.a.guid, x + visibility.VIEW_RANGE + 5, y, z))
        self.assertNotIn(0x224, await self.b.quiet())
        self.a.send(0x224, move(self.a.guid, x + 1, y, z))
        await self.until_guid(self.b, 0x94, self.a.guid)
        await self.until_guid(self.a, 0x94, self.b.guid)

    async def test_hp_and_casts_are_relayed_public_fields_only(self):
        await self.until_guid(self.b, 0x94, self.a.guid)
        sa = self.session(self.a)
        sa.gm.set_fields({ch.F_HP: 7, ch.F_MONEY: 99})
        body = await self.until_guid(self.b, 0x9e, self.a.guid)
        self.assertEqual(visibility.parse_value_update(body), (self.a.guid, {ch.F_HP: 7}))
        sa.gm.set_fields({ch.F_MONEY: 98})            # nothing public: not sent at all
        start = struct.pack('<QIII', self.a.guid, 10000, 1500, 3) + bytes(8)
        sa.send(0x24a, start)
        self.assertEqual(await self.b.until(0x24a, ), start)
        sa.send(0x24a, struct.pack('<QIII', 0x40a00000001, 1, 1, 1))   # someone else's cast: not relayed
        self.assertNotIn(0x9e, await self.b.quiet())

    async def test_value_update_round_trip(self):
        body = world.build_value_update(5, {3: 1, 7: 2, 59: 3})
        self.assertEqual(visibility.parse_value_update(body), (5, {3: 1, 7: 2, 59: 3}))

    async def test_logout_removes(self):
        await self.until_guid(self.b, 0x94, self.a.guid)
        self.a.send(0x06)
        self.assertEqual(struct.unpack('<Q', await self.b.until(0x9c))[0], self.a.guid)
        self.assertFalse(visibility.Visibility.of(self.server).watchers(self.session(self.b)))

    async def test_back_to_select_removes(self):
        await self.until_guid(self.b, 0x94, self.a.guid)
        self.a.send(0x45, struct.pack('<Q', self.a.guid))
        self.assertEqual(struct.unpack('<Q', await self.b.until(0x9c))[0], self.a.guid)

    async def test_disconnect_removes(self):
        await self.until_guid(self.b, 0x94, self.a.guid)
        await self.a.close()
        self.assertEqual(struct.unpack('<Q', await self.b.until(0x9c))[0], self.a.guid)

    async def test_map_change_removes_and_other_map_is_not_seen(self):
        await self.until_guid(self.b, 0x94, self.a.guid)
        sa = self.session(self.a)
        other = next(m for m in sorted(world.MAP_IDS) if m != sa.map_id)
        instances.Instances.of(self.server).transfer(sa, other, sa.hero_pos)
        self.assertEqual(struct.unpack('<Q', await self.b.until(0x9c))[0], self.a.guid)
        await self.a.until(0x4d)
        self.a.send(0x4e)
        await self.a.until(0x56)
        self.assertNotIn(0x94, await self.b.quiet())
        self.assertFalse(visibility.Visibility.of(self.server).sees(sa, self.session(self.b)))


class PlayerDuel(World):
    gameplay = True

    async def test_two_players_duel(self):
        await self.b.until(0x94)
        sa, sb = self.session(self.a), self.session(self.b)
        with mock.patch.object(wire, 'DUEL_SECONDS', 0):
            self.a.send(wire.C_DUEL_REQUEST, struct.pack('<Q', self.b.guid))
            self.assertEqual(struct.unpack('<Q', await self.b.until(wire.DUEL_REQUEST))[0], self.a.guid)
            self.b.send(wire.C_DUEL_ANSWER, struct.pack('<QBB', self.a.guid, 1, 1))
            await self.a.until(wire.DUEL_ACCEPTED)
            await self.b.until(wire.DUEL_ACCEPTED)
            self.assertEqual(struct.unpack('<Q', await self.a.until(wire.DUEL_START))[0], self.b.guid)
            self.assertEqual(struct.unpack('<Q', await self.b.until(wire.DUEL_START))[0], self.a.guid)
        self.assertIsInstance(sa.gameplay.creatures[self.b.guid], pvp.Proxy)
        self.assertIsInstance(sb.gameplay.creatures[self.a.guid], pvp.Proxy)
        sa.gameplay.hit(5, self.b.guid, 10 ** 6)                  # Ann's hit takes Bob to 1 HP
        self.assertEqual(sb.hero_fields[ch.F_HP], 1)
        body = await self.a.until(wire.DUEL_DEFEATED_NAMES)
        r = PacketReader(body)
        self.assertEqual((r.str16(), r.str16()), ('Ann', 'Bob'))
        self.assertNotIn(self.b.guid, sa.gameplay.creatures)

    async def test_refused_duel(self):
        await self.b.until(0x94)
        self.a.send(wire.C_DUEL_REQUEST, struct.pack('<Q', self.b.guid))
        await self.b.until(wire.DUEL_REQUEST)
        self.b.send(wire.C_DUEL_ANSWER, struct.pack('<QBB', self.a.guid, 0, 1))
        self.assertEqual(struct.unpack('<Q', await self.a.until(wire.DUEL_REFUSED))[0], self.b.guid)


if __name__ == '__main__':
    unittest.main()

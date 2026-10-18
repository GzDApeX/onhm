"""Logout / character switch (0x45 -> 0x46, 0x06 -> 0x07) and persisted hero position.

Reply shapes [C]: HandleCharacterLogoutResp @0x10001fc18 and HandleLogoutResp @0x10001fc6c read
nothing from the packet. The requests (SendLogoutCharacter @0x10001c9bc, SendLogout @0x10001c8d0)
carry one u64. The client-side flow after 0x46 (re-requesting 0x4B) is NOT verified on device."""
import asyncio
import tempfile
import unittest
from pathlib import Path

from ocserver.config import Config
from ocserver.db import Database
from ocserver.gameserver import WorldServer
from ocserver.protocol import character
from ocserver.protocol.framing import C2SEncoder
from ocserver.protocol.packet import PacketReader, PacketWriter

from test_protocol import sample_logon
from test_world_entry import read_frame

SPAWN = (10.0, 20.0, 30.0)


class LogoutBuilderTests(unittest.TestCase):
    def test_replies_are_empty(self):
        self.assertEqual(character.build_character_logout_resp(), b"")
        self.assertEqual(character.build_logout_resp(), b"")

    def test_request_is_u64_guid(self):
        payload = PacketWriter().u64(character.wire_guid(7)).bytes()
        self.assertEqual(len(payload), 8)
        self.assertEqual(character.parse_logout_request(payload), 7)


class LogoutFlowTests(unittest.IsolatedAsyncioTestCase):
    async def asyncSetUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.cfg = Config(bind_host="127.0.0.1", capture_dir=str(Path(self.tmp.name) / "cap"),
                          spawn_map_id=3, spawn_x=SPAWN[0], spawn_y=SPAWN[1], spawn_z=SPAWN[2])
        self.db = Database(":memory:")
        self.server = WorldServer(self.cfg, self.db)
        await self.server.start(port=0)
        await self.connect()
        self.frodo = await self.create("Frodo")
        self.sam = await self.create("Sam")

    async def asyncTearDown(self):
        self.writer.close()
        await self.writer.wait_closed()
        await self.server.stop()
        self.db.close()
        self.tmp.cleanup()

    async def connect(self):
        self.reader, self.writer = await asyncio.open_connection("127.0.0.1", self.server.port)
        self.enc = C2SEncoder()
        self.send(0x04, sample_logon("bob").build())
        await read_frame(self.reader)  # LoginResp

    def send(self, opcode, payload=b""):
        self.writer.write(self.enc.encode(opcode, payload))

    async def expect(self, opcode):
        """Read frames until `opcode`, skipping the others (hero create, items, spells...)."""
        for _ in range(64):
            op, body = await read_frame(self.reader)
            if op == opcode:
                return body
        self.fail(f"0x{opcode:04X} not received")

    async def create(self, name):
        req = PacketWriter().str16(name).u8(1).u8(1).u16(0).u8(0).u8(0).u8(0).u8(0).u8(0).bytes()
        self.send(0x47, req)
        body = await self.expect(0x4C)
        r = PacketReader(body)
        guids = []
        for _ in range(r.u32()):
            guids.append(r.u64())
            r.str16(); [r.u32() for _ in range(11)]; [r.f32() for _ in range(3)]
            [r.u32() for _ in range(28 + 6)]
        return guids[-1]

    async def select(self, guid):
        """Select, finish loading; returns (map, pos) from CharacterLoginResp."""
        self.send(0x43, PacketWriter().u64(guid).bytes())
        r = PacketReader(await self.expect(0x44))
        r.u32(); self.assertEqual(r.u64(), guid)
        map_id, pos = r.u16(), (r.f32(), r.f32(), r.f32())
        r = PacketReader(await self.expect(0x4D))
        r.u64(); self.assertEqual((r.u16(), (r.f32(), r.f32(), r.f32())), (map_id, pos))
        self.send(0x4E)
        r = PacketReader(await self.expect(0x4F))
        r.u64(); self.assertEqual((r.u32(), (r.f32(), r.f32(), r.f32())), (map_id, pos))
        await self.expect(0x56)
        return map_id, pos

    def move(self, guid, pos):
        # [C] MoveInfo prefix shared by 0x0223/0x0224/0x0229..0x022c: u64 guid, f32 x, y, z.
        self.send(0x0224, PacketWriter().u64(guid).f32(pos[0]).f32(pos[1]).f32(pos[2]).u32(0).bytes())

    def saved(self, guid):
        row = self.db.get_character(character.db_guid(guid))
        return row["map_id"], (row["x"], row["y"], row["z"])

    async def test_logout_character_then_select_another(self):
        self.assertEqual(await self.select(self.frodo), (3, SPAWN))
        self.move(self.frodo, (1.5, 2.5, 3.5))
        self.send(0x45, PacketWriter().u64(self.frodo).bytes())
        self.assertEqual(await self.expect(0x46), b"")
        self.assertEqual(self.saved(self.frodo), (3, (1.5, 2.5, 3.5)))
        self.send(0x4B)
        r = PacketReader(await self.expect(0x4C))
        self.assertEqual(r.u32(), 2)
        # Sam has nothing saved -> default spawn; Frodo comes back where he logged out.
        self.assertEqual(await self.select(self.sam), (3, SPAWN))
        self.move(self.sam, (7.0, 8.0, 9.0))
        self.send(0x45, PacketWriter().u64(self.sam).bytes())
        await self.expect(0x46)
        self.assertEqual(await self.select(self.frodo), (3, (1.5, 2.5, 3.5)))
        self.assertEqual(self.saved(self.sam), (3, (7.0, 8.0, 9.0)))

    async def test_moves_of_other_guids_are_ignored(self):
        await self.select(self.frodo)
        self.move(self.sam, (99.0, 99.0, 99.0))
        self.send(0x45, PacketWriter().u64(self.frodo).bytes())
        await self.expect(0x46)
        self.assertEqual(self.saved(self.frodo), (3, SPAWN))

    async def test_full_logout_saves_and_replies(self):
        await self.select(self.frodo)
        self.move(self.frodo, (4.0, 5.0, 6.0))
        self.send(0x06, PacketWriter().u64(self.frodo).bytes())
        self.assertEqual(await self.expect(0x07), b"")
        self.assertEqual(self.saved(self.frodo), (3, (4.0, 5.0, 6.0)))

    async def test_position_saved_on_disconnect_and_restored(self):
        await self.select(self.frodo)
        self.move(self.frodo, (-1.0, 2.0, -3.0))
        self.writer.close()
        await self.writer.wait_closed()
        for _ in range(100):
            if self.saved(self.frodo)[1] == (-1.0, 2.0, -3.0):
                break
            await asyncio.sleep(0.01)
        self.assertEqual(self.saved(self.frodo), (3, (-1.0, 2.0, -3.0)))
        await self.connect()
        self.assertEqual(await self.select(self.frodo), (3, (-1.0, 2.0, -3.0)))

    async def test_invalid_saved_map_falls_back_to_spawn(self):
        self.db.save_character_position(character.db_guid(self.frodo), 999, 1.0, 2.0, 3.0)
        self.assertEqual(await self.select(self.frodo), (3, SPAWN))


if __name__ == "__main__":
    unittest.main()

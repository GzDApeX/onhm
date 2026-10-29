"""World-entry sequence: select -> CharacterLoginResp + LoadMap; LoadMapFinish -> EnterMapResp + FirstPush.

Shapes are reversed from the client (PROTOCOL.md §4); these tests pin the server's wire output
to those shapes. They do NOT prove the real client accepts the sequence (see docs/history/ISSUES_2026-10-17.md)."""
import asyncio
import tempfile
import unittest
from pathlib import Path

from ocserver.config import Config
from ocserver.db import Database
from ocserver.gameserver import WorldServer
from ocserver.protocol import messages as msg, world
from ocserver.protocol.framing import HEADER, HEADER_SIZE, C2SEncoder
from ocserver.protocol.packet import PacketReader, PacketWriter

from test_protocol import sample_logon


async def read_frame(reader):
    header = await asyncio.wait_for(reader.readexactly(HEADER_SIZE), 2)
    total, opcode, _ = HEADER.unpack(header)
    return opcode, await reader.readexactly(total - HEADER_SIZE)


class WorldEntryTests(unittest.IsolatedAsyncioTestCase):
    async def asyncSetUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.cfg = Config(bind_host="127.0.0.1", capture_dir=str(Path(self.tmp.name) / "cap"),
                          spawn_map_id=3, spawn_x=10.0, spawn_y=20.0, spawn_z=30.0)
        self.db = Database(":memory:")
        self.server = WorldServer(self.cfg, self.db)
        await self.server.start(port=0)
        self.reader, self.writer = await asyncio.open_connection("127.0.0.1", self.server.port)
        self.enc = C2SEncoder()
        self.writer.write(self.enc.encode(0x04, sample_logon("bob").build()))
        await read_frame(self.reader)  # LoginResp
        # create + grab guid
        req = (PacketWriter().str16("Frodo").u8(1).u8(1).u16(0).u8(0).u8(0).u8(0).u8(0).u8(0).bytes())
        self.writer.write(self.enc.encode(0x47, req))
        await read_frame(self.reader)  # 0x48
        _, body = await read_frame(self.reader)  # 0x4C
        r = PacketReader(body); r.u32(); self.guid = r.u64()
        self.assertEqual(self.guid >> 32, 0x20A)          # player-typed guid

    async def asyncTearDown(self):
        self.writer.close()
        await self.writer.wait_closed()
        await self.server.stop()
        self.db.close()
        self.tmp.cleanup()

    def send(self, opcode, payload=b""):
        self.writer.write(self.enc.encode(opcode, payload))

    async def test_select_sends_login_resp_then_load_map(self):
        self.send(0x43, PacketWriter().u64(self.guid).bytes())
        op, body = await read_frame(self.reader)
        self.assertEqual(op, 0x44)
        r = PacketReader(body)
        r.u32(); self.assertEqual(r.u64(), self.guid)
        self.assertEqual(r.u16(), 3)
        self.assertEqual((r.f32(), r.f32(), r.f32()), (10.0, 20.0, 30.0))
        op, body = await read_frame(self.reader)
        self.assertEqual(op, 0x4D)
        # HandleCharacterLoadMap @0x10001f734: u64 (skipped), u16 map, f32 x, f32 y, f32 z
        self.assertEqual(len(body), 8 + 2 + 12)
        r = PacketReader(body)
        r.u64()
        self.assertEqual(r.u16(), 3)                      # spawn_map_id
        self.assertEqual((r.f32(), r.f32(), r.f32()), (10.0, 20.0, 30.0))

    async def test_load_map_finish_sends_enter_and_push(self):
        self.send(0x43, PacketWriter().u64(self.guid).bytes())
        await read_frame(self.reader)  # 0x44
        await read_frame(self.reader)  # 0x4D
        self.send(0x4E)                # LoadMapFinish
        op, body = await read_frame(self.reader)
        self.assertEqual(op, 0x4F)
        r = PacketReader(body)
        # HandleCharacterEnterMapResp @0x10001f21c: u64 guid, u32 map, f32 x, f32 y, f32 z
        self.assertEqual(r.u64(), self.guid)
        self.assertEqual(r.u32(), 3)
        self.assertEqual((r.f32(), r.f32(), r.f32()), (10.0, 20.0, 30.0))
        op, body = await read_frame(self.reader)
        self.assertEqual(op, 0x94)                        # hero ObjectCreate
        r = PacketReader(body)
        self.assertEqual(r.u64(), self.guid)              # == EnterGame guid -> reuses Hero
        self.assertEqual(r.u32(), 3)                      # LocatableObject map
        r.u64(); [r.f32() for _ in range(6)]; r.u32()
        unit = [r.u32() for _ in range(31)]               # fields 1..31
        import struct
        run = struct.unpack("<f", struct.pack("<I", unit[21 - 1]))[0]
        self.assertGreater(run, 0.0)                      # speed 0 = cannot move
        op, body = await read_frame(self.reader)
        self.assertEqual(op, 0x246)                       # SpellInit (tutorials done, bars)
        op, body = await read_frame(self.reader)
        self.assertEqual(op, 0x522)                       # friends list (social.py)
        op, body = await read_frame(self.reader)
        self.assertEqual(op, 0x56)
        self.assertEqual(PacketReader(body).u8(), 1)

    async def test_hero_object_emitted_when_enabled(self):
        self.cfg.send_hero_object = True
        self.send(0x43, PacketWriter().u64(self.guid).bytes())
        await read_frame(self.reader); await read_frame(self.reader)  # 0x44, 0x4D
        self.send(0x4E)
        ops = [ (await read_frame(self.reader))[0] for _ in range(5) ]
        self.assertEqual(ops, [0x4F, 0x94, 0x246, 0x522, 0x56])


class WorldBuildersTest(unittest.TestCase):
    def test_shapes(self):
        self.assertEqual(len(world.build_first_push_to_world(1)), 1)
        self.assertEqual(len(world.build_load_map(1, 1, 0, 0, 0)), 8 + 2 + 12)
        self.assertEqual(len(world.build_enter_map_resp(1, 1, 0, 0, 0)), 8 + 4 + 12)

    def test_hero_create_layout(self):
        from ocserver.protocol import character as ch
        body = world.build_hero_object_create(
            (0x20A << 32) | 1, 1, 1.0, 2.0, 3.0, name="SoReZ",
            fields={ch.F_LEVEL: 1, ch.F_GENDER: 0, ch.F_RACE: 0, ch.F_CLASS: 2,
                    ch.F_HP: 100, ch.F_MAX_HP: 100})
        r = PacketReader(body)
        self.assertEqual(r.u64() >> 32, 0x20A)
        self.assertEqual(r.u32(), 1); r.u64()                       # map, u64
        self.assertEqual((r.f32(), r.f32(), r.f32()), (1.0, 2.0, 3.0))
        r.f32(); r.f32(); r.f32(); r.u32()                           # facing, u32
        unit = [r.u32() for _ in range(31)]                          # fields 1..31
        self.assertEqual((unit[ch.F_LEVEL - 1], unit[ch.F_HP - 1], unit[ch.F_MAX_HP - 1]), (1, 100, 100))
        self.assertEqual((r.u8(), r.u8(), r.u8()), (0, 0, 0))        # dead flag must be 0
        r.u32(); self.assertEqual(r.u32(), 0)                        # aura count explicit 0
        self.assertEqual(r.str16(), "SoReZ"); r.str16(); r.u32()
        for _ in range(6): r.u32()                                   # VIP
        player = [r.u32() for _ in range(0x31)]                      # fields 0x20..0x50
        self.assertEqual(player[ch.F_CLASS - 0x20], 2)
        for _ in range(23 + 2 + 72): r.u32()                         # equip, stand, u32, attrs
        self.assertEqual(r.u32(), 0)                                 # quest count explicit 0
        r.u32()
        for _ in range(8): r.u8()
        self.assertEqual(r.remaining(), 0)

    def test_hero_native_display_matches_field_6(self):
        # Player::IsModelChanged is (native display != field 6); a mismatch makes the Character
        # panel fit its camera to the bounding box and draw the hero oversized.
        from ocserver.protocol import character as ch
        disp = ch.player_display_id(2, 0)
        body = world.build_hero_object_create(
            (0x20A << 32) | 1, 1, 0.0, 0.0, 0.0, name="SoReZ",
            fields={ch.F_RACE: 2, ch.F_GENDER: 0, ch.F_DISPLAY_ID: disp})
        r = PacketReader(body)
        r.u64(); r.u32(); r.u64()
        for _ in range(6): r.f32()
        r.u32()
        unit = [r.u32() for _ in range(31)]
        self.assertEqual(unit[ch.F_DISPLAY_ID - 1], disp)
        r.u8(); r.u8(); r.u8(); r.u32(); r.u32()
        r.str16(); r.str16(); r.u32()
        for _ in range(6 + 0x31 + 23 + 1): r.u32()                    # VIP, fields, equip, stand
        self.assertEqual(r.u32(), disp)                               # native display id

    def test_spell_init_layout(self):
        from ocserver.protocol import spell
        r = PacketReader(spell.build_spell_init())
        self.assertEqual(r.u16(), 0)                                   # spells
        for _ in range(6): r.u32()
        self.assertEqual(r.u32(), 0)                                   # talent count
        n = r.u32(); self.assertEqual([r.u32() for _ in range(n)], [0xFFFD, 0xFFFE, 0xFFFF])
        self.assertEqual((r.u32(), r.u32()), (0, 0))                   # UI flag counts
        for _ in range(6 + 36): r.u32(); r.u8(); r.u16()
        self.assertEqual(r.remaining(), 0)

    def test_default_spawn_is_a_real_map(self):
        # map_info.tbl ids are 1..36 and 100; map 0 made the device drop the session.
        self.assertNotEqual(Config().spawn_map_id, 0)


if __name__ == "__main__":
    unittest.main()

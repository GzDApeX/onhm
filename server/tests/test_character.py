import asyncio
import tempfile
import unittest
from pathlib import Path

from ocserver.config import Config
from ocserver.db import Database
from ocserver.gameserver import WorldServer
from ocserver.protocol import character, messages as msg
from ocserver.protocol.framing import HEADER, HEADER_SIZE, C2SEncoder
from ocserver.protocol.packet import PacketReader, PacketWriter

from test_protocol import sample_logon


class RecordShapeTests(unittest.TestCase):
    def test_list_record_roundtrips_shape(self):
        c = character.Character(guid=0x55667788, name="Hero", race=2, klass=3,
                                gender=1, level=7, map_id=5, appearance=bytes([2, 11, 5, 6, 1]))
        blob = character.build_character_list([c])
        r = PacketReader(blob)
        self.assertEqual(r.u32(), 1)                 # count
        self.assertEqual(r.u64(), (0x20A << 32) | c.guid)  # player guid (type 0x20a in hi)
        self.assertEqual(r.str16(), "Hero")          # name
        block1 = [r.u32() for _ in range(character.RECORD_U32_BLOCK1)]
        # fields 4 (gender), 3 (level), 5 (race), 33 (class) ... then object map id
        self.assertEqual(block1[:4], [1, 7, 2, 3])
        self.assertEqual(block1[5:10], [2, 11, 5, 6, 1])  # appearance -> fields 34..37, 79
        self.assertEqual(block1[10], 5)
        self.assertEqual([r.f32() for _ in range(3)], [0.0, 0.0, 0.0])  # position x, y, z
        for _ in range(len(character.RECORD_DISPLAY_FIELDS) + character.RECORD_VIP_U32):
            r.u32()
        self.assertEqual(r.u32(), 0)                 # trailing rename flag
        self.assertEqual(r.remaining(), 0)           # consumed exactly

    def test_second_record_starts_where_client_reader_ends(self):
        # Client reader per record: u64 guid, str16 name, u32 x11, f32 x3, u32 x28, VIP u32 x6
        # (Player::LoadFromCharacterListPacket @0x100131f50). Walk two records that way.
        chars = [character.Character(guid=1, name="SoReZ", race=2, klass=2, level=70),
                 character.Character(guid=2, name="GM_Arch", race=1, klass=3, level=1)]
        r = PacketReader(character.build_character_list(chars))
        self.assertEqual(r.u32(), 2)
        for c in chars:
            self.assertEqual(r.u64(), (0x20A << 32) | c.guid)
            self.assertEqual(r.str16(), c.name)
            b1 = [r.u32() for _ in range(character.RECORD_U32_BLOCK1)]
            self.assertEqual(b1[:4], [c.gender, c.level, c.race, c.klass])
            for _ in range(3):
                r.f32()
            for _ in range(len(character.RECORD_DISPLAY_FIELDS) + character.RECORD_VIP_U32):
                r.u32()
        self.assertEqual(r.u32(), 0)
        self.assertEqual(r.remaining(), 0)

    def test_record_is_34_u32_after_position(self):
        # 28 display u32 (22 stored, 6 discarded) + 6 VIP, per the client reader. A phone
        # select of a second character echoed "07 00 'GM_Arc'" as its guid when this was 26.
        self.assertEqual(len(character.RECORD_DISPLAY_FIELDS), 28)
        self.assertEqual(sum(f is None for f in character.RECORD_DISPLAY_FIELDS), 6)
        self.assertEqual(character.RECORD_DISPLAY_FIELDS[2:5], (0x98, None, 0x9C))
        self.assertIsNone(character.RECORD_DISPLAY_FIELDS[-1])
        c = character.Character(guid=1, name="A")
        self.assertEqual(len(character.serialize_list_record(c)), 8 + 2 + 1 + 4 * (11 + 3 + 28 + 6))

    def test_record_carries_equipped_display_fields(self):
        display = {0x98: 10338, 0xB0: 9183, 0xB8: 8367, 0x64: 2, 0xCC: 9680, 0xD4: 9684}
        c = character.Character(guid=1, name="SoReZ", display=display)
        r = PacketReader(character.serialize_list_record(c))
        r.u64(); r.str16()
        for _ in range(character.RECORD_U32_BLOCK1):
            r.u32()
        for _ in range(3):
            r.f32()
        got = {off: r.u32() for off in character.RECORD_DISPLAY_FIELDS}
        for off, value in display.items():
            self.assertEqual(got[off], value)
        self.assertEqual(got[0xEC], 0)  # bit 0 would clear the helmet field

    def test_record_sends_race_body_display_id(self):
        # Field 6 picks the body; 0 makes the client fall back to Human (ReloadPlayerModel).
        for race, gender, display in ((2, 0, 1686), (1, 0, 1688), (0, 1, 1685), (7, 1, 2619)):
            c = character.Character(guid=1, name="A", race=race, gender=gender)
            r = PacketReader(character.serialize_list_record(c))
            r.u64(); r.str16()
            b1 = [r.u32() for _ in range(character.RECORD_U32_BLOCK1)]
            self.assertEqual(b1[4], display)
        self.assertEqual(character.player_display_id(9, 0), 0)

    def test_parse_create_request(self):
        payload = (PacketWriter().str16("Zed").u8(4).u8(5).u16(9)
                   .u8(1).u8(2).u8(3).u8(4).u8(5).bytes())
        req = character.parse_create_request(payload)
        self.assertEqual(req["name"], "Zed")
        # u8 class, u8 gender, u16 race (DlgInputName::RequestCreate @0x100239af0)
        self.assertEqual((req["klass"], req["gender"], req["race"]), (4, 5, 9))
        self.assertEqual(req["appearance"], [1, 2, 3, 4, 5])

    def test_parse_select_request(self):
        self.assertEqual(character.parse_select_request(PacketWriter().u64(42).bytes()), 42)
        wire = (0x20A << 32) | 42
        self.assertEqual(character.parse_select_request(PacketWriter().u64(wire).bytes()), 42)


async def read_frame(reader):
    header = await asyncio.wait_for(reader.readexactly(HEADER_SIZE), 2)
    total, opcode, _ = HEADER.unpack(header)
    return opcode, await reader.readexactly(total - HEADER_SIZE)


class CharacterFlowTests(unittest.IsolatedAsyncioTestCase):
    async def asyncSetUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.cfg = Config(bind_host="127.0.0.1", capture_dir=str(Path(self.tmp.name) / "cap"))
        self.db = Database(":memory:")
        self.server = WorldServer(self.cfg, self.db)
        await self.server.start(port=0)
        self.reader, self.writer = await asyncio.open_connection("127.0.0.1", self.server.port)
        self.enc = C2SEncoder()
        self.writer.write(self.enc.encode(0x04, sample_logon("alice").build()))
        op, _ = await read_frame(self.reader)
        assert op == 0x05

    async def asyncTearDown(self):
        self.writer.close()
        await self.writer.wait_closed()
        await self.server.stop()
        self.db.close()
        self.tmp.cleanup()

    def send(self, opcode, payload=b""):
        self.writer.write(self.enc.encode(opcode, payload))

    async def test_create_then_list_then_select(self):
        # empty list first
        self.send(0x4B)
        op, body = await read_frame(self.reader)
        self.assertEqual((op, PacketReader(body).u32()), (0x4C, 0))

        # create
        req = (PacketWriter().str16("Gandalf").u8(1).u8(2).u16(0)
               .u8(0).u8(0).u8(0).u8(0).u8(0).bytes())
        self.send(0x47, req)
        op, body = await read_frame(self.reader)            # 0x48 create resp
        self.assertEqual(op, 0x48)
        self.assertEqual(PacketReader(body).u32(), msg.GERR_OK)
        op, body = await read_frame(self.reader)            # followed by refreshed list
        self.assertEqual(op, 0x4C)
        r = PacketReader(body)
        self.assertEqual(r.u32(), 1)
        guid = r.u64()
        self.assertEqual(r.str16(), "Gandalf")

        # select
        self.send(0x43, PacketWriter().u64(guid).bytes())
        op, body = await read_frame(self.reader)
        self.assertEqual(op, 0x44)
        r = PacketReader(body)
        self.assertEqual(r.u32(), msg.GERR_OK)
        self.assertEqual(r.u64(), guid)
        # HandleCharacterLoginResp @0x10001e728: u16, vec3, str16 name — and nothing after.
        r.u16(); r.f32(); r.f32(); r.f32()
        self.assertEqual(r.str16(), "Gandalf")
        self.assertEqual(r.remaining(), 0)

    async def test_duplicate_name_rejected(self):
        req = (PacketWriter().str16("Dup").u8(1).u8(1).u16(0).u8(0).u8(0).u8(0).u8(0).u8(0).bytes())
        self.send(0x47, req)
        await read_frame(self.reader); await read_frame(self.reader)  # 0x48 + list
        self.send(0x47, req)
        op, body = await read_frame(self.reader)
        self.assertEqual(op, 0x48)
        self.assertNotEqual(PacketReader(body).u32(), msg.GERR_OK)


if __name__ == "__main__":
    unittest.main()

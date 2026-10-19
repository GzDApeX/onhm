"""GM chat commands: wire encodings reversed from the client, and an end-to-end .level run."""
import asyncio
import tempfile
import unittest
from pathlib import Path

from ocserver.config import Config
from ocserver.db import Database
from ocserver.gameserver import WorldServer
from ocserver.protocol import chat, character, world
from ocserver.protocol.framing import HEADER, HEADER_SIZE, C2SEncoder
from ocserver.protocol.packet import PacketReader, PacketWriter

from test_protocol import sample_logon


async def read_frame(reader):
    header = await asyncio.wait_for(reader.readexactly(HEADER_SIZE), 2)
    total, opcode, _ = HEADER.unpack(header)
    return opcode, await reader.readexactly(total - HEADER_SIZE)


class EncodingTests(unittest.TestCase):
    def test_value_update_mask(self):
        body = world.build_value_update(0x20A00000001, {3: 10, 33: 2})
        r = PacketReader(body)
        self.assertEqual(r.u64(), 0x20A00000001)
        self.assertEqual(r.u32(), 34)                                  # bit count
        self.assertEqual((r.u32(), r.u32()), (1 << 3, 1 << 1))         # words: bit 3, bit 33
        self.assertEqual((r.u32(), r.u32()), (10, 2))                  # ascending index order
        self.assertEqual(r.remaining(), 0)

    def test_chat_roundtrip(self):
        c2s = PacketWriter().u32(3).u64(0).str16(".level 5").str16("").bytes()
        m = chat.parse_chat(c2s)
        self.assertEqual((m.type, m.text), (3, ".level 5"))
        r = PacketReader(chat.build_chat_message(0x20A00000001, "GM", 3, "hi"))
        self.assertEqual(r.u64(), 0x20A00000001)
        self.assertEqual(r.str16(), "GM")                              # player guid -> name
        self.assertEqual(r.u64(), 0)                                   # to: none, no name
        self.assertEqual((r.u32(), r.str16()), (3, "hi"))


class GMEndToEnd(unittest.IsolatedAsyncioTestCase):
    async def asyncSetUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.cfg = Config(bind_host="127.0.0.1", capture_dir=str(Path(self.tmp.name) / "cap"))
        self.db = Database(":memory:")
        self.server = WorldServer(self.cfg, self.db)
        await self.server.start(port=0)
        self.reader, self.writer = await asyncio.open_connection("127.0.0.1", self.server.port)
        self.enc = C2SEncoder()
        self.send(0x04, sample_logon("gm").build())
        await read_frame(self.reader)
        req = PacketWriter().str16("Tester").u8(2).u8(0).u16(0).u8(1).u8(2).u8(3).u8(4).u8(5).bytes()
        self.send(0x47, req)
        await read_frame(self.reader)
        _, body = await read_frame(self.reader)
        r = PacketReader(body); r.u32(); self.guid = r.u64()
        self.send(0x43, PacketWriter().u64(self.guid).bytes())
        await read_frame(self.reader); await read_frame(self.reader)       # 0x44, 0x4D
        self.send(0x4E)
        while (await read_frame(self.reader))[0] != 0x56:                  # drain world entry
            pass

    async def asyncTearDown(self):
        self.writer.close()
        await self.writer.wait_closed()
        await self.server.stop()
        self.db.close()
        self.tmp.cleanup()

    def send(self, opcode, payload=b""):
        self.writer.write(self.enc.encode(opcode, payload))

    def say(self, text, t=3):
        self.send(0x420, PacketWriter().u32(t).u64(0).str16(text).str16("").bytes())

    async def test_level_command(self):
        self.say(".level 5")
        op, body = await read_frame(self.reader)
        self.assertEqual(op, 0x9E)
        r = PacketReader(body)
        self.assertEqual(r.u64(), self.guid)
        nbits = r.u32(); [r.u32() for _ in range((nbits + 31) // 32)]
        self.assertEqual(r.u32(), 5)                                       # field 3 = level
        op, body = await read_frame(self.reader)
        self.assertEqual(op, 0xA1)                                         # level-up effect
        self.assertEqual(PacketReader(body).u32(), 0)
        op, body = await read_frame(self.reader)
        self.assertEqual(op, 0x9E)                                         # new max HP/resource
        op, body = await read_frame(self.reader)
        self.assertEqual((op, len(body)), (0x99, 4 * 72))                  # attributes
        op, body = await read_frame(self.reader)
        self.assertEqual(op, 0x421)
        self.assertEqual(self.db.get_character(character.db_guid(self.guid))["level"], 5)

    async def test_bad_usage_replies_not_crashes(self):
        self.say(".level banana")
        op, body = await read_frame(self.reader)
        self.assertEqual(op, 0x421)
        r = PacketReader(body); r.u64(); r.str16(); r.u64(); r.u32()
        self.assertIn("Usage", r.str16())

    async def test_admin_menu_uses_existing_chat_packet(self):
        self.say('.admin')
        lines = []
        for _ in range(2):
            op, body = await read_frame(self.reader)
            self.assertEqual(op, 0x421)
            r = PacketReader(body); r.u64(); r.str16(); r.u64(); r.u32()
            lines.append(r.str16())
        self.assertIn('ADMIN MENU', lines[0])
        self.assertIn('.admin character', lines[0])

    async def test_spawn_from_chat_persists_and_creates_one_item(self):
        self.server.item_catalog = {3: {'id': 3, 'name': 'Militia Mail', 'raw': {'3': 3, '5': 3}}}
        self.say('.spawn 3 2')
        packets = []
        while True:
            op, body = await read_frame(self.reader)
            packets.append((op, body))
            if op == 0x421:
                break
        self.assertEqual([op for op, _ in packets], [0xac8, 0x94, 0x421])
        r = PacketReader(packets[1][1])
        self.assertEqual(r.u64() >> 32, 4)
        self.assertEqual(len(self.db.list_items(character.db_guid(self.guid))), 1)
        self.assertEqual(self.db.list_items(character.db_guid(self.guid))[0]['count'], 2)

    async def test_unknown_item_and_invalid_count_do_not_write(self):
        self.say('.spawn 999999999')
        self.assertEqual((await read_frame(self.reader))[0], 0x421)
        self.say('.spawn 3 0')
        self.assertEqual((await read_frame(self.reader))[0], 0x421)
        self.assertEqual(self.db.list_items(character.db_guid(self.guid)), [])

    async def test_item_search_is_read_only(self):
        self.server.item_catalog = {123: {'id': 123, 'name': 'Frost Staff', 'raw': {'5': 5}}}
        self.say('.items frost')
        op, body = await read_frame(self.reader)
        self.assertEqual(op, 0x421)
        r = PacketReader(body); r.u64(); r.str16(); r.u64(); r.u32()
        self.assertIn('#123 Frost Staff [Epic]', r.str16())
        self.assertEqual((await read_frame(self.reader))[0], 0x421)
        self.assertEqual(self.db.list_items(character.db_guid(self.guid)), [])

    async def test_money_command_uses_confirmed_field_and_persists(self):
        self.say('.money 4500')
        op, body = await read_frame(self.reader)
        self.assertEqual(op, 0x9e)
        r = PacketReader(body)
        self.assertEqual(r.u64(), self.guid)
        self.assertEqual((r.u32(), r.u32(), r.u32(), r.u32()), (60, 0, 1 << 27, 4500))
        self.assertEqual((await read_frame(self.reader))[0], 0x421)
        self.assertEqual(self.db.get_character(character.db_guid(self.guid))['money'], 4500)

    async def test_refreshgear_resends_existing_appearance_packet(self):
        self.say('.refreshgear')
        op, body = await read_frame(self.reader)
        self.assertEqual(op, 0x315)
        self.assertEqual(len(body), 8 + 23 * 4 + 72 * 4)
        self.assertEqual((await read_frame(self.reader))[0], 0x421)

    async def test_character_summary_uses_chat_only(self):
        self.say('.character')
        for _ in range(3):
            self.assertEqual((await read_frame(self.reader))[0], 0x421)

    async def test_plain_chat_is_not_a_command(self):
        self.say("hello world", t=0)
        self.send(0x15, PacketWriter().u32(7).bytes())                     # ping
        op, body = await read_frame(self.reader)
        self.assertEqual(op, 0x421)                                        # Speak echo (social.py)
        r = PacketReader(body); r.u64(); r.str16(); r.u64(); r.u32()
        self.assertEqual(r.str16(), "hello world")                         # not a command reply
        op, _ = await read_frame(self.reader)
        self.assertEqual(op, 0x16)                                         # then the pong


if __name__ == "__main__":
    unittest.main()

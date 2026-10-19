"""Whispers, chat channels and the friends list: exact bytes and a two-client run."""
import asyncio
import tempfile
import unittest
from pathlib import Path

from ocserver.config import Config
from ocserver.db import Database
from ocserver.gameserver import WorldServer
from ocserver.protocol import chat, social as sp
from ocserver.protocol.framing import C2SEncoder
from ocserver.protocol.packet import PacketReader, PacketWriter

from test_gm import read_frame
from test_protocol import sample_logon

P = 0x20A00000000


class EncodingTests(unittest.TestCase):
    def test_whisper_carries_both_names(self):
        body = chat.build_chat_message(P | 1, "Ann", chat.WHISPER, "hi", P | 2, "Bob")
        self.assertEqual(body.hex(), (
            "01000000" "0a020000" "0300" "416e6e"        # from guid, name
            "02000000" "0a020000" "0300" "426f62"        # to guid, name
            "02000000" "0200" "6869" "00000000"))         # type 2, text, u32

    def test_parse_social_add_both_modes(self):
        by_guid = bytes.fromhex("01000000" "020000000a020000" "01")
        self.assertEqual(sp.parse_social_add(by_guid), sp.SocialAdd(True, guid=P | 2))
        by_name = bytes.fromhex("02000000" "0300" "426f62" "00")
        self.assertEqual(sp.parse_social_add(by_name), sp.SocialAdd(False, name="Bob"))
        self.assertEqual(sp.parse_social_del(bytes.fromhex("020000000a020000" "01")), (P | 2, True))

    def test_social_update_bytes(self):
        ext = sp.Extend(10, 2, 3, 1, 1.0, -2.0, 1)
        body = sp.build_social_update(1, "G", [sp.Entry(P | 2, "Bob", ext), sp.Entry(P | 3, "Cy")],
                                      [sp.Entry(P | 4, "Di")])
        self.assertEqual(body.hex(), (
            "01000000" "0100" "47" "02000000"
            "020000000a020000" "0300" "426f62" "01" "01000000" "0100" "47"
            "0a" "02" "03" "0100" "0000803f" "000000c0" "01"
            "030000000a020000" "0200" "4379" "00"
            "01000000" "040000000a020000" "0200" "4469"))

    def test_add_del_status_extend_bytes(self):
        off = sp.Entry(P | 2, "Bob")
        self.assertEqual(sp.build_social_add_resp(True, off, 1, "G").hex(),
                         "01" "01000000" "0100" "47" "020000000a020000" "0300" "426f62" "00")
        self.assertEqual(sp.build_social_add_resp(False, off, 1, "G").hex(),
                         "00" "020000000a020000" "0300" "426f62")
        self.assertEqual(sp.build_social_del_resp(True, P | 2).hex(), "01" "020000000a020000")
        on = sp.Entry(P | 2, "Bob", sp.Extend(5, 1, 1, 0, 0.0, 0.0, 0))
        self.assertEqual(sp.build_online_status(on, 1, "G").hex(),
                         "020000000a020000" "01" "0300" "426f62"
                         "01000000" "0100" "47" "01000000" "0100" "47"
                         "05" "01" "01" "0000" "00000000" "00000000" "00")
        self.assertEqual(sp.build_online_status(off, 1, "G").hex(),
                         "020000000a020000" "00" "0300" "426f62")
        self.assertEqual(sp.build_extend_update([on]).hex(),
                         "01000000" "020000000a020000" "05" "01" "01" "0000"
                         "00000000" "00000000" "00")
        self.assertEqual(sp.build_add_friend_msg("Ann").hex(), "00000000" "0300" "416e6e" "00000000")


class Client:
    def __init__(self, port, account):
        self.port, self.account, self.enc = port, account, C2SEncoder()

    async def login(self, name):
        self.reader, self.writer = await asyncio.open_connection("127.0.0.1", self.port)
        self.send(0x04, sample_logon(self.account).build())
        await read_frame(self.reader)
        self.send(0x47, PacketWriter().str16(name).u8(2).u8(0).u16(0)
                  .u8(1).u8(2).u8(3).u8(4).u8(5).bytes())
        await read_frame(self.reader)
        _, body = await read_frame(self.reader)
        r = PacketReader(body); r.u32(); self.guid = r.u64()
        await self.enter()

    async def enter(self):
        self.send(0x43, PacketWriter().u64(self.guid).bytes())
        await read_frame(self.reader); await read_frame(self.reader)       # 0x44, 0x4D
        self.send(0x4E)
        return await self.until(0x0522)

    def send(self, opcode, payload=b""):
        self.writer.write(self.enc.encode(opcode, payload))

    async def until(self, opcode):
        while True:
            op, body = await read_frame(self.reader)
            if op == opcode:
                return body

    def chat(self, t, text, target=0, name=""):
        self.send(0x420, PacketWriter().u32(t).u64(target).str16(text).str16(name).bytes())

    async def close(self):
        self.writer.close()
        await self.writer.wait_closed()


def chat_line(body):
    r = PacketReader(body)
    frm = r.u64(); fname = r.str16() if (frm >> 32) == 0x20A else ""
    to = r.u64(); tname = r.str16() if (to >> 32) == 0x20A else ""
    return frm, fname, to, tname, r.u32(), r.str16()


class TwoClients(unittest.IsolatedAsyncioTestCase):
    async def asyncSetUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        cfg = Config(bind_host="127.0.0.1", capture_dir=str(Path(self.tmp.name) / "cap"))
        self.db = Database(":memory:")
        self.server = WorldServer(cfg, self.db)
        await self.server.start(port=0)
        self.a, self.b = Client(self.server.port, "aa"), Client(self.server.port, "bb")
        await self.a.login("Ann")
        await self.b.login("Bob")

    async def asyncTearDown(self):
        for c in (self.a, self.b):
            if not c.writer.is_closing():
                await c.close()
        await self.server.stop()
        self.db.close()
        self.tmp.cleanup()

    async def test_whisper_by_name_reaches_target_and_echoes(self):
        self.a.chat(chat.WHISPER, "psst", 0, "bob")
        mine = chat_line(await self.a.until(0x421))
        theirs = chat_line(await self.b.until(0x421))
        self.assertEqual(mine, theirs)
        self.assertEqual(theirs, (self.a.guid, "Ann", self.b.guid, "Bob", 2, "psst"))

    async def test_whisper_offline_and_unknown(self):
        await self.b.close()
        self.a.chat(chat.WHISPER, "hi", self.b.guid, "Bob")
        self.assertEqual(chat_line(await self.a.until(0x421))[5], "Player [Bob] is offline.")
        self.a.chat(chat.WHISPER, "hi", 0, "Nobody")
        self.assertEqual(chat_line(await self.a.until(0x421))[5], "Player [Nobody] does not exist.")

    async def test_say_reaches_same_map_and_self(self):
        self.a.chat(chat.SPEAK, "hello")
        self.assertEqual(chat_line(await self.a.until(0x421))[4:], (0, "hello"))
        self.assertEqual(chat_line(await self.b.until(0x421))[:2], (self.a.guid, "Ann"))

    async def test_friend_add_online_status_and_persist(self):
        self.a.send(0x051F, PacketWriter().u32(2).str16("Bob").u8(1).bytes())
        r = PacketReader(await self.a.until(0x0523))
        self.assertEqual((r.u8(), r.u32(), r.str16(), r.u64(), r.str16(), r.u8()),
                         (1, 1, "ONHM", self.b.guid, "Bob", 1))          # online, extend follows
        r.u32(); r.str16()
        self.assertEqual(r.u8(), 1)                                      # level 1
        r = PacketReader(await self.b.until(0x0A77)); r.u32()
        self.assertEqual(r.str16(), "Ann")                               # "Ann has added you"
        # Bob leaves: Ann gets the offline status; on Ann's re-entry the list is restored.
        await self.b.close()
        r = PacketReader(await self.a.until(0x051A))
        self.assertEqual((r.u64(), r.u8(), r.str16()), (self.b.guid, 0, "Bob"))
        self.a.send(0x45, PacketWriter().u64(self.a.guid).bytes())
        await self.a.until(0x46)
        r = PacketReader(await self.a.enter())
        r.u32(); r.str16()
        self.assertEqual((r.u32(), r.u64(), r.str16(), r.u8(), r.u32()), (1, self.b.guid, "Bob", 0, 0))
        # Delete.
        self.a.send(0x0520, PacketWriter().u64(self.b.guid).u8(1).bytes())
        self.assertEqual(PacketReader(await self.a.until(0x0524)).u8(), 1)
        self.assertEqual(self.db.list_social(self.a.guid & 0xFFFFFFFF), [])

    async def test_ignore_blocks_whispers(self):
        self.b.send(0x051F, PacketWriter().u32(1).u64(self.a.guid).u8(0).bytes())
        self.assertEqual((await self.b.until(0x0523))[0], 0)
        self.a.chat(chat.WHISPER, "x", self.b.guid, "Bob")
        await self.a.until(0x421)                                        # own echo
        self.b.chat(chat.SPEAK, "marker")
        self.assertEqual(chat_line(await self.b.until(0x421))[5], "marker")  # no whisper before it


if __name__ == "__main__":
    unittest.main()

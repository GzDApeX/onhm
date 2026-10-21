"""Empty menu/HUD replies (protocol/menus.py, menu_replies.py): exact bytes, and that the
world session answers each request with its reply."""
import asyncio
import struct
import tempfile
import unittest
from pathlib import Path

from ocserver.config import Config
from ocserver.db import Database
from ocserver.gameserver import WorldServer
from ocserver.protocol import menus
from ocserver.protocol.framing import C2SEncoder
from ocserver.protocol.packet import PacketReader, PacketWriter

from test_protocol import sample_logon
from test_world_entry import read_frame

HERO = 0x0000020A00000001


class BuilderTests(unittest.TestCase):
    def test_quest_status_none(self):
        self.assertEqual(menus.build_quest_status([0x0000040A80000001]),
                         bytes.fromhex("01" "010000800a040000" "00000000"))
        self.assertEqual(menus.build_quest_status([]), b"\x00")

    def test_gold_counts(self):
        self.assertEqual(menus.build_player_gold_count(HERO, 1234),
                         bytes.fromhex("010000000a020000" "d2040000"))
        self.assertEqual(menus.build_account_gold_count(), bytes(4))

    def test_zero_count_lists(self):
        self.assertEqual(menus.build_rune_price_list(), bytes(4))
        self.assertEqual(menus.build_guild_member_info(), bytes(4))
        self.assertEqual(menus.build_daily_dungeon(), bytes(4))
        self.assertEqual(menus.build_daily_event_list(), b"")
        self.assertEqual(menus.build_lotto_list(), bytes(5))
        self.assertEqual(menus.build_mail_list(), bytes(8))

    def test_join_local_channel(self):
        self.assertEqual(menus.build_join_local_channel(), bytes(3))   # u8 0 + empty str16

    def test_leaderboard_time_left(self):
        self.assertEqual(menus.build_leaderboard_time_left(0x0102), bytes.fromhex("0201" "00000000"))

    def test_hero_lists(self):
        hero = bytes.fromhex("010000000a020000")
        self.assertEqual(menus.build_player_titles(HERO), hero + bytes(4))
        self.assertEqual(menus.build_achievements(HERO), hero + bytes(4))
        self.assertEqual(menus.build_arena_player_data(HERO), hero + bytes(12))


class SessionReplyTests(unittest.IsolatedAsyncioTestCase):
    async def asyncSetUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.cfg = Config(bind_host="127.0.0.1", capture_dir=str(Path(self.tmp.name) / "cap"),
                          spawn_map_id=3, spawn_x=10.0, spawn_y=20.0, spawn_z=30.0)
        self.db = Database(":memory:")
        self.server = WorldServer(self.cfg, self.db)
        await self.server.start(port=0)
        self.reader, self.writer = await asyncio.open_connection("127.0.0.1", self.server.port)
        self.enc = C2SEncoder()
        self.send(0x04, sample_logon("bob").build())
        await read_frame(self.reader)  # LoginResp
        req = PacketWriter().str16("Frodo").u8(1).u8(1).u16(0).u8(0).u8(0).u8(0).u8(0).u8(0).bytes()
        self.send(0x47, req)
        await read_frame(self.reader)  # 0x48
        _, body = await read_frame(self.reader)  # 0x4C
        r = PacketReader(body); r.u32(); self.guid = r.u64()

    async def asyncTearDown(self):
        self.writer.close()
        await self.writer.wait_closed()
        await self.server.stop()
        self.db.close()
        self.tmp.cleanup()

    def send(self, opcode, payload=b""):
        self.writer.write(self.enc.encode(opcode, payload))

    async def expect(self, opcode):
        """Skip unrelated frames (world entry, gameplay) until `opcode` arrives."""
        while True:
            op, body = await read_frame(self.reader)
            if op == opcode:
                return body

    async def enter_world(self):
        self.send(0x43, PacketWriter().u64(self.guid).bytes())
        await self.expect(0x4D)
        self.send(0x4E)
        await self.expect(0x56)

    async def test_account_level_requests_get_replies(self):
        self.db.conn.execute("UPDATE characters SET money = 777 WHERE guid = ?", (self.guid & 0xFFFFFFFF,))
        cases = [
            (0x0443, bytes.fromhex("010000800a040000"), 0x0454,
             menus.build_quest_status([0x0000040A80000001])),
            (0x0027, PacketWriter().u64(self.guid).bytes(), 0x0028,
             menus.build_player_gold_count(self.guid, 777)),
            (0x0033, b"", 0x0034, menus.build_account_gold_count()),
            (0x002D, b"", 0x002E, menus.build_rune_price_list()),
            (0x0868, b"", 0x0869, menus.build_guild_member_info()),
            (0x0886, bytes(12), 0x0887, menus.build_join_local_channel()),
            (0x0AC0, b"", 0x0AC1, b""),
            (0x0AC4, b"", 0x0AC5, menus.build_daily_dungeon()),
            (0x088D, b"", 0x088E, menus.build_lotto_list()),
        ]
        for c2s, payload, s2c, expected in cases:
            with self.subTest(c2s=hex(c2s)):
                self.send(c2s, payload)
                op, body = await read_frame(self.reader)
                self.assertEqual((op, body), (s2c, expected))

    async def test_other_players_gold_is_not_disclosed(self):
        self.send(0x0027, PacketWriter().u64(0x0000020A0000BEEF).bytes())
        op, body = await read_frame(self.reader)
        self.assertEqual((op, body), (0x0028, menus.build_player_gold_count(0x0000020A0000BEEF, 0)))

    async def test_in_world_requests_get_replies(self):
        await self.enter_world()
        self.send(0x089A)
        self.assertEqual(await self.expect(0x089B), menus.build_player_titles(self.guid))
        self.send(0x0898)
        body = await self.expect(0x0899)                        # achievements.py: every row + progress
        self.assertEqual(struct.unpack_from('<Q', body)[0], self.guid)
        self.assertEqual(len(body), 12 + 45 * struct.unpack_from('<I', body, 8)[0])
        self.send(0x0816, PacketWriter().u64(self.guid).bytes())    # arena.py now (test_pvp)
        await self.expect(0x0817)
        # Captured get-list request: u32 sub-type 0, u8 1, u32 1.
        self.send(0x050E, bytes.fromhex("000000000101000000"))
        self.assertEqual(await self.expect(0x050F), menus.build_mail_list())

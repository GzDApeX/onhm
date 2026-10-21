"""Guilds, local channels, chat player info and titles: exact bytes and a two-client run."""
import tempfile
import unittest
from pathlib import Path

from ocserver import channels, guilds, titles
from ocserver.config import Config
from ocserver.db import Database
from ocserver.gameserver import WorldServer
from ocserver.protocol import chat, guild as gp, world
from ocserver.protocol.packet import PacketReader, PacketWriter

from test_social import Client, chat_line

P = 0x20A00000000


class EncodingTests(unittest.TestCase):
    def test_no_guild_is_one_zero(self):
        self.assertEqual(gp.build_guild_info(None, True).hex(), "00000000")

    def test_guild_info_with_member(self):
        g = gp.GuildInfo(7, "Ox", ["", "Elder", "", ""], "hi")
        g.members.append(gp.MemberInfo(5, "Ann", gp.MASTER, level=12, klass=2, gender=1, online=True,
                                       map_id=1, pos=(1.0, 2.0, -2.0), remark="r"))
        body = gp.build_guild_info(g, True)
        self.assertEqual(body.hex(), (
            "01000000" "07000000" "0200" "4f78" + "00000000" * 11 +
            "0000" "0000000000000000" "0500" "456c646572" "0000000000000000"
            "0000" "0000000000000000" "0000" "0000000000000000"
            "01000000" "0200" "6869"                              # member count, notice
            "01000000"                                            # 0x0869 member count
            "0100" "72" "00000000" "0300" "416e6e" "0c" "0100"    # remark, rank, name, level, map
            "0000803f" "00000040" "000000c0" "00" "00000000"      # x y z, u8, u32
            "01" "01" "05000000" "02"))                           # online, gender, guid, class
        # 0x0867 has the same guild block and no member list.
        self.assertEqual(gp.build_guild_info(g, False), body[:-43])

    def test_small_packets(self):
        self.assertEqual(gp.build_add_guild(-3).hex(), "fdffffff")
        self.assertEqual(gp.build_invite_result(1, "Bob").hex(), "01000000" "0300" "426f62")
        self.assertEqual(gp.build_invite_recv("Ann", "Ox", 5, 7).hex(),
                         "0300" "416e6e" "0200" "4f78" "05000000" "07000000")
        self.assertEqual(gp.build_guild_msg("Bob").hex(), "00000000" "0300" "426f62" "0000" "0000" "00000000")
        self.assertEqual(gp.build_player_change_guild(P | 5, "Ox").hex(), "050000000a020000" "0200" "4f78")
        self.assertEqual(gp.parse_add_guild(PacketWriter().str16("Ox").u64(99).u32(3).bytes()), ("Ox", 99))
        self.assertEqual(gp.parse_invite(PacketWriter().u32(1).str16("Bob").u32(7).bytes()), "Bob")
        self.assertEqual(gp.parse_invite_answer(bytes.fromhex("07000000" "05000000" "01")), (7, 5, True))

    def test_hero_create_carries_guild_name_and_title(self):
        plain = world.build_hero_object_create(P | 1, 1, 0, 0, 0, "Ann", {})
        tagged = world.build_hero_object_create(P | 1, 1, 0, 0, 0, "Ann", {}, guild_name="Ox", title=4)
        i = plain.index(bytes.fromhex("0300") + b"Ann") + 5
        self.assertEqual(plain[i:i + 6].hex(), "0000" "00000000")
        self.assertEqual(tagged[i:i + 8].hex(), "0200" "4f78" "04000000")

    def test_channel_and_info_packets(self):
        self.assertEqual(channels.build_channel("12").hex(), "00" "0200" "3132")
        self.assertEqual(channels.build_player_info("Bob", 1, 2, 30, "Ox").hex(),
                         "0300" "426f62" "01" "02" "1e" "0200" "4f78")
        cfg = PacketWriter().u32(15).raw(bytes(range(15))).u32(12).raw(bytes([1, 0] * 6)).bytes()
        tabs, flags = channels.parse_ui_config(cfg)
        self.assertEqual((tabs[14], flags[:3]), (14, [True, False, True]))

    def test_title_packets(self):
        self.assertEqual(titles.build_titles(P | 1, [4, 9]).hex(),
                         "010000000a020000" "02000000" "04000000" "09000000")
        self.assertEqual(titles.title_names()[4], "Start of the Legend")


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

    async def members(self, client):
        client.send(0x0868)
        r = PacketReader(await client.until(0x0869))
        if not r.u32():
            return None
        gid, name = r.u32(), r.str16()
        for _ in range(11):
            r.u32()
        for _ in range(4):
            r.str16(); r.u32(); r.u32()
        r.u32(); notice = r.str16()
        out = []
        for _ in range(r.u32()):
            remark, rank, mname = r.str16(), r.u32(), r.str16()
            r.u8(); r.u16(); r.f32(); r.f32(); r.f32(); r.u8(); r.u32()
            online = r.u8(); r.u8(); r.u32(); r.u8()
            out.append((mname, rank, online))
        return gid, name, notice, out

    async def test_create_needs_stone_then_invite_chat_kick(self):
        a, b = self.a, self.b
        a.send(0x0856, PacketWriter().str16("Oxen").u64(0).u32(0).bytes())
        self.assertEqual(PacketReader(await a.until(0x0857)).i32(), gp.CREATE_FAILED)   # no stone
        self.db.add_item(a.guid & 0xFFFFFFFF, guilds.GUILD_STONE, 1)
        a.send(0x0856, PacketWriter().str16("Oxen").u64(0).u32(0).bytes())
        gid = PacketReader(await a.until(0x0857)).i32()
        self.assertGreater(gid, 0)
        r = PacketReader(await a.until(0x0232))
        self.assertEqual((r.u64(), r.str16()), (a.guid, "Oxen"))
        self.assertEqual([i for i in self.db.list_items(a.guid & 0xFFFFFFFF)
                          if i["entry_id"] == guilds.GUILD_STONE], [])          # stone used up
        self.assertEqual((await self.members(a))[3], [("Ann", gp.MASTER, 1)])
        # Same name again (any case) is taken.
        sa = next(s for s in self.server.sessions if s.selected_row["name"] == "Ann")
        sb = next(s for s in self.server.sessions if s.selected_row["name"] == "Bob")
        self.assertEqual(guilds.of(sb).create("OXEN", need_stone=False), gp.CREATE_NAME_TAKEN)
        # Invite Bob; he accepts.
        a.send(0x085A, PacketWriter().u32(1).str16("bob").u32(gid).bytes())
        r = PacketReader(await a.until(0x085B))
        self.assertEqual((r.i32(), r.str16()), (gp.INVITE_SENT, "Bob"))
        r = PacketReader(await b.until(0x085D))
        self.assertEqual((r.str16(), r.str16()), ("Ann", "Oxen"))
        first, second = r.u32(), r.u32()
        b.send(0x085C, PacketWriter().u32(second).u32(first).u8(1).bytes())
        self.assertEqual(PacketReader(await b.until(0x085F)).u32(), 1)
        r = PacketReader(await a.until(0x085E))
        self.assertEqual((r.str16(), r.u32()), ("Bob", 1))
        r = PacketReader(await a.until(0x086E)); r.u32()
        self.assertEqual(r.str16(), "Bob")                                      # "Bob has joined"
        self.assertEqual(sorted((await self.members(b))[3]),
                         [("Ann", gp.MASTER, 1), ("Bob", gp.NEW_MEMBER, 1)])
        # Guild chat reaches both.
        b.chat(chat.GUILD, "hello guild")
        self.assertEqual(chat_line(await a.until(0x421))[4:], (chat.GUILD, "hello guild"))
        # Promote, then kick.
        a.send(0x0862, PacketWriter().u32(b.guid & 0xFFFFFFFF).u32(gp.MEMBER).u32(gid).bytes())
        await a.until(0x0863)
        self.assertEqual(self.db.conn.execute("SELECT rank FROM guild_members WHERE character_guid = ?",
                                              (b.guid & 0xFFFFFFFF,)).fetchone()[0], gp.MEMBER)
        a.send(0x0860, PacketWriter().u32(b.guid & 0xFFFFFFFF).u32(gid).bytes())
        self.assertEqual(PacketReader(await b.until(0x0861)).u32(), 1)
        self.assertIsNone(await self.members(b))
        # The master leaving alone disbands the guild.
        a.send(0x0858, PacketWriter().u32(a.guid & 0xFFFFFFFF).u32(gid).bytes())
        self.assertEqual(PacketReader(await a.until(0x0859)).i32(), 1)
        self.assertIsNone(self.db.conn.execute("SELECT * FROM guilds").fetchone())

    async def test_master_leaving_hands_over(self):
        sa = next(s for s in self.server.sessions if s.selected_row["name"] == "Ann")
        sb = next(s for s in self.server.sessions if s.selected_row["name"] == "Bob")
        gid = guilds.of(sa).create("Bears", need_stone=False)
        guilds.store(sa).add(gid, sb.selected_guid, gp.ADMIN)
        self.assertTrue(guilds.of(sa).leave())
        self.assertEqual(guilds.store(sb).membership(sb.selected_guid)["rank"], gp.MASTER)
        r = PacketReader(await self.b.until(0x086F)); r.u32()
        self.assertEqual(r.str16(), "Bob")

    async def test_local_channel_limits_local_chat(self):
        self.a.send(0x0886, PacketWriter().str16("101").bytes())
        r = PacketReader(await self.a.until(0x0887)); r.u8()
        self.assertEqual(r.str16(), "101")
        self.b.send(0x0886, PacketWriter().str16("202").bytes())
        await self.b.until(0x0887)
        self.a.chat(chat.LOCAL, "only zone 101")
        await self.a.until(0x421)
        self.b.chat(chat.SPEAK, "marker")
        self.assertEqual(chat_line(await self.b.until(0x421))[5], "marker")    # nothing before it
        self.b.send(0x0886, PacketWriter().str16("101").bytes())
        await self.b.until(0x0887)
        self.a.chat(chat.LOCAL, "now you hear me")
        self.assertEqual(chat_line(await self.b.until(0x421))[5], "now you hear me")

    async def test_player_info_and_titles(self):
        self.a.send(0x0425, PacketWriter().str16("bob").bytes())
        r = PacketReader(await self.a.until(0x0426))
        self.assertEqual((r.str16(), r.u8(), r.u8(), r.u8(), r.str16()), ("Bob", 0, 2, 1, ""))
        self.a.send(0x0423, PacketWriter().u32(15).raw(bytes(15)).u32(12).raw(bytes(12)).bytes())
        self.assertEqual(await self.a.until(0x0424), b"")
        sa = next(s for s in self.server.sessions if s.selected_row["name"] == "Ann")
        self.a.send(0x089C, PacketWriter().u64(self.a.guid).u32(4).bytes())   # not owned
        self.assertEqual(PacketReader(await self.a.until(0x089D)).raw(12)[8:], bytes(4))
        self.assertTrue(titles.of(sa).give(4))
        await self.a.until(0x089E)
        self.a.send(0x089C, PacketWriter().u64(self.a.guid).u32(4).bytes())
        body = await self.a.until(0x089D)
        self.assertEqual(body[8:12], bytes.fromhex("04000000"))
        self.a.send(0x089A, PacketWriter().u64(self.a.guid).bytes())
        r = PacketReader(await self.a.until(0x089B)); r.u64()
        self.assertEqual((r.u32(), r.u32()), (1, 4))
        self.assertEqual(titles.current(self.db, sa.selected_guid), 4)


if __name__ == "__main__":
    unittest.main()

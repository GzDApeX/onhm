"""Groups (teams) and dungeon instances: exact bytes, two-client party flow, shared kill XP and
corpses, instance entry/leave/reset."""
import asyncio
import struct
import tempfile
import unittest
from unittest import mock
from pathlib import Path

from ocserver import groups, instances, progression
from ocserver.config import Config
from ocserver.db import Database
from ocserver.gameserver import WorldServer
from ocserver.protocol import chat, team as tp
from ocserver.protocol.framing import C2SEncoder
from ocserver.protocol.packet import PacketReader, PacketWriter

from test_gameplay import fixture
from test_gm import read_frame
from test_protocol import sample_logon
from test_social import chat_line

P = 0x20A00000000
ANN = ("010000000a020000" "0300" "416e6e" "01" "02" "00" "00000000" "00000000"     # guid name race class gender u32 u32
       "0100" "0000000000000000" "05" "64" "32" "01" "00000000"                    # map instance lvl hp% power% online u32
       "0000803f" "00000040" "00004040")                                          # x y z


def ann():
    return tp.Member(P | 1, "Ann", race=1, klass=2, gender=0, level=5, hp_pct=100, power_pct=50,
                     map_id=1, x=1.0, y=2.0, z=3.0)


class EncodingTests(unittest.TestCase):
    def test_parse_requests(self):
        self.assertEqual(tp.parse_invite(bytes.fromhex("01000000" "020000000a020000")), tp.Invite(guid=P | 2))
        self.assertEqual(tp.parse_invite(bytes.fromhex("02000000" "0300" "426f62")), tp.Invite(name="Bob"))
        self.assertTrue(tp.parse_accept(b"\x01"))
        self.assertFalse(tp.parse_accept(b"\x00"))
        self.assertEqual(tp.parse_guid(bytes.fromhex("020000000a020000")), P | 2)

    def test_invite_and_create_bytes(self):
        self.assertEqual(tp.build_invite(P | 1, "Ann").hex(), "010000000a020000" "0300" "416e6e")
        self.assertEqual(tp.build_create(P | 1, 0, 3, [ann()]).hex(),
                         "010000000a020000" "00000000" "03000000" "0000" "01000000" + ANN)
        self.assertEqual(tp.build_member_add(ann()).hex(), ANN)

    def test_update_masks(self):
        self.assertEqual(tp.build_update(leader=P | 2).hex(), "01000000" "020000000a020000")
        self.assertEqual(tp.build_update(loot_method=1).hex(), "02000000" "01000000")
        self.assertEqual(tp.build_update(loot_quality=4).hex(), "04000000" "04000000")
        # bit 3: u32 n, then u64 guid, str16 name and the state (no race/class/gender/u32 pair).
        state = ANN[len("010000000a020000" "0300" "416e6e" "01" "02" "00" "00000000" "00000000"):]
        self.assertEqual(tp.build_update(members=[ann()]).hex(),
                         "08000000" "01000000" "010000000a020000" "0300" "416e6e" + state)

    def test_quit_and_disband(self):
        self.assertEqual(tp.build_member_quit(P | 2, True).hex(), "020000000a020000" "01")
        self.assertEqual(tp.build_member_quit(P | 2, False).hex(), "020000000a020000" "00")
        self.assertEqual(tp.build_disband(True).hex(), "01")
        self.assertEqual(tp.build_disband().hex(), "00")


class SplitTests(unittest.TestCase):
    def test_group_kill_xp_split(self):
        solo = progression.kill_xp(10, 10)
        self.assertEqual(progression.group_kill_xp(10, [10]), [solo])
        self.assertEqual(progression.group_kill_xp(10, [10, 10]), [round(solo * 0.55)] * 2)
        self.assertEqual(progression.group_kill_xp(10, [10, 10, 10, 10]), [round(solo * 1.3 / 4)] * 4)
        self.assertEqual(progression.group_kill_xp(1, [1, 40])[1], 0)     # grey for the level 40


def read_create(body):
    r = PacketReader(body)
    leader, method, quality, _, n = r.u64(), r.u32(), r.u32(), r.str16(), r.u32()
    members = []
    for _ in range(n):
        guid, name = r.u64(), r.str16()
        r.raw(3 + 8)
        state = (r.u16(), r.u64(), r.u8(), r.u8(), r.u8(), r.u8())
        r.raw(4 + 12)
        members.append((guid, name) + state)
    return leader, method, quality, members


class Client:
    def __init__(self, port, account):
        self.port, self.account, self.enc = port, account, C2SEncoder()

    async def login(self, name, klass=2):
        self.reader, self.writer = await asyncio.open_connection("127.0.0.1", self.port)
        self.send(0x04, sample_logon(self.account).build())
        await read_frame(self.reader)
        self.send(0x47, PacketWriter().str16(name).u8(klass).u8(0).u16(0).raw(bytes(5)).bytes())
        await read_frame(self.reader)
        _, body = await read_frame(self.reader)
        r = PacketReader(body); r.u32(); self.guid = r.u64()
        await self.enter()

    async def enter(self):
        self.send(0x43, PacketWriter().u64(self.guid).bytes())
        await self.until(0x4D)
        self.send(0x4E)
        return await self.until(0x56)

    def send(self, opcode, payload=b""):
        self.writer.write(self.enc.encode(opcode, payload))

    async def until(self, opcode, skip=()):
        while True:
            op, body = await read_frame(self.reader)
            if op == opcode:
                return body

    async def quiet(self, seconds=0.15):
        ops = []
        while True:
            try:
                ops.append((await asyncio.wait_for(read_frame(self.reader), seconds))[0])
            except asyncio.TimeoutError:
                return ops

    def invite(self, name):
        self.send(tp.C_INVITE, PacketWriter().u32(tp.BY_NAME).str16(name).bytes())

    def chat(self, text):
        self.send(0x420, PacketWriter().u32(3).u64(0).str16(text).str16("").bytes())

    async def close(self):
        self.writer.close()
        await self.writer.wait_closed()


class World(unittest.IsolatedAsyncioTestCase):
    gameplay = False

    async def asyncSetUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        cfg = Config(bind_host="127.0.0.1", bots_auto_fill=False, capture_dir=str(Path(self.tmp.name) / "cap"),
                     gameplay_enabled=self.gameplay, admin_catalog_dir=self.tmp.name,
                     gameplay_data_path=str(Path(self.tmp.name) / "absent"))
        self.db = Database(":memory:")
        self.server = WorldServer(cfg, self.db)
        if self.gameplay:
            self.server.gameplay_data = fixture()
            self.server.item_catalog = {3: dict(id=3, name='Mail', raw={'3': 3, '5': 2, '16': 1})}
        await self.server.start(port=0)
        self.a, self.b = Client(self.server.port, "aa"), Client(self.server.port, "bb")
        await self.a.login("Ann", 1)
        await self.b.login("Bob", 1)

    async def asyncTearDown(self):
        for c in (self.a, self.b):
            if not c.writer.is_closing():
                await c.close()
        await asyncio.sleep(0)
        await self.server.stop()
        self.db.close()
        self.tmp.cleanup()

    def session(self, client):
        return next(s for s in self.server.sessions if s.selected_guid == client.guid & 0xFFFFFFFF)

    async def group_up(self):
        self.a.invite("bob")
        await self.a.until(tp.INVITE_SENT)
        r = PacketReader(await self.b.until(tp.INVITE))
        self.assertEqual((r.u64(), r.str16()), (self.a.guid, "Ann"))
        self.b.send(tp.C_ACCEPT, b"\x01")
        return read_create(await self.a.until(tp.CREATE)), read_create(await self.b.until(tp.CREATE))


class PartyTests(World):
    async def test_invite_accept_lists_the_others_for_each(self):
        mine, theirs = await self.group_up()
        # Each list leaves out its receiver: the client draws every listed member in the party
        # frames, so its own hero must not be in it.
        self.assertEqual(mine[:3], theirs[:3])
        leader, method, quality, members = mine
        self.assertEqual((leader, method, quality), (self.a.guid, 0, 3))
        self.assertEqual([m[:2] for m in members], [(self.b.guid, "Bob")])
        self.assertEqual([m[:2] for m in theirs[3]], [(self.a.guid, "Ann")])
        self.assertEqual(theirs[3][0][2:], (self.session(self.a).map_id, 0, 1, 100, 20, 1))   # morale starts at 20

    async def test_decline_and_errors(self):
        self.a.invite("bob")
        await self.b.until(tp.INVITE)
        self.b.send(tp.C_ACCEPT, b"\x00")
        self.assertEqual(chat_line(await self.a.until(0x421))[5], "Bob declined your invitation.")
        self.a.invite("nobody")
        self.assertEqual(chat_line(await self.a.until(0x421))[5], "Player [nobody] does not exist.")
        self.a.invite("bob")
        await self.b.until(tp.INVITE)
        self.a.invite("bob")
        self.assertEqual(chat_line(await self.a.until(0x421))[5], "Player [Bob] has been invited already.")

    async def test_only_the_leader_invites_and_member_cannot_kick(self):
        await self.group_up()
        self.b.invite("ann")
        self.assertEqual(chat_line(await self.b.until(0x421))[5], "Not the team leader")
        self.b.send(tp.C_KICK, PacketWriter().u64(self.a.guid).bytes())
        self.assertEqual(chat_line(await self.b.until(0x421))[5], "Only a team leader can perform this action.")

    async def test_pass_lead_then_loot_settings(self):
        await self.group_up()
        self.a.send(tp.C_LEADER, PacketWriter().u64(self.b.guid).bytes())
        for c in (self.a, self.b):
            self.assertEqual(await c.until(tp.UPDATE), tp.build_update(leader=self.b.guid))
        self.b.send(tp.C_LOOT_QUALITY, struct.pack("<I", 5))
        self.assertEqual(await self.a.until(tp.UPDATE), tp.build_update(loot_quality=5))

    async def test_kick_disbands_a_pair(self):
        await self.group_up()
        self.a.send(tp.C_KICK, PacketWriter().u64(self.b.guid).bytes())
        self.assertEqual(await self.b.until(tp.DISBAND), b"\x01")                 # "You have been kicked"
        self.assertEqual(await self.a.until(tp.MEMBER_QUIT), tp.build_member_quit(self.b.guid, True))
        self.assertEqual(await self.a.until(tp.DISBAND), b"\x00")
        self.assertIsNone(groups.Groups.of(self.server).group_of(self.a.guid))

    async def test_quit(self):
        await self.group_up()
        self.b.send(tp.C_QUIT)
        self.assertEqual(await self.b.until(tp.DISBAND), b"\x00")
        self.assertEqual(await self.a.until(tp.MEMBER_QUIT), tp.build_member_quit(self.b.guid, False))

    async def test_logout_shows_offline_and_relogin_restores(self):
        await self.group_up()
        self.b.send(0x45, PacketWriter().u64(self.b.guid).bytes())       # back to character select
        r = PacketReader(await self.a.until(tp.UPDATE))
        self.assertEqual((r.u32(), r.u32(), r.u64(), r.str16()), (tp.U_MEMBERS, 1, self.b.guid, "Bob"))
        r.u16(); r.u64(); r.u8(); r.u8(); r.u8()
        self.assertEqual(r.u8(), 0)                                      # offline
        await self.b.until(0x46)
        self.b.send(0x43, PacketWriter().u64(self.b.guid).bytes())
        await self.b.until(0x4D)
        self.b.send(0x4E)
        _, _, _, members = read_create(await self.b.until(tp.CREATE))
        self.assertEqual([m[0] for m in members], [self.a.guid])         # Bob's list: the others
        self.assertEqual(members[0][-1], 1)                              # Ann online

    async def test_team_chat_reaches_the_group(self):
        self.b.send(0x420, PacketWriter().u32(chat.TEAM).u64(0).str16("x").str16("").bytes())
        self.assertEqual(chat_line(await self.b.until(0x421))[5], "You are not in a team.")
        await self.group_up()
        self.b.send(0x420, PacketWriter().u32(chat.TEAM).u64(0).str16("pull").str16("").bytes())
        self.assertEqual(chat_line(await self.a.until(0x421))[:2] + chat_line(await self.b.until(0x421))[4:],
                         (self.b.guid, "Bob", chat.TEAM, "pull"))

    async def test_frames_follow_hp(self):
        await self.group_up()
        s = self.session(self.b)
        s.hero_fields[7] = s.hero_fields[8] // 2                         # half HP
        Groups = groups.Groups.of(self.server)
        Groups.tick()
        r = PacketReader(await self.a.until(tp.UPDATE))
        self.assertEqual((r.u32(), r.u32(), r.u64()), (tp.U_MEMBERS, 1, self.b.guid))
        r.str16(); r.u16(); r.u64(); r.u8()
        self.assertEqual(r.u8(), 50)


class SharedKillTests(World):
    gameplay = True

    async def test_kill_xp_split_and_shared_corpse(self):
        await self.group_up()
        ga, gb = self.session(self.a).gameplay, self.session(self.b).gameplay
        self.session(self.b).hero_pos = self.session(self.a).hero_pos
        guid = (0x40a << 32) | 77                                        # the same spawn for both
        for g in (ga, gb):
            g.templates[7].setdefault('raw', {}).update({'53': 3, '54': 5})   # copper (col 53/54)
        ga.add_creature(7, guid=guid)
        gb.add_creature(7, guid=guid)
        await self.a.quiet(); await self.b.quiet()
        ga.creatures[guid]['hp'] = 1
        self.a.send(0x247, struct.pack('<IQ', 5233, guid))
        body = await self.b.until(0x507)                                 # Bob's copy dies too
        self.assertEqual(struct.unpack_from('<Q', body)[0], guid)
        share = progression.group_kill_xp(1, [1, 1])
        self.assertEqual(struct.unpack_from('<I', await self.a.until(0xA1))[0], share[0])
        self.assertEqual(struct.unpack_from('<I', await self.b.until(0xA1))[0], share[1])
        self.assertNotIn(guid, gb.creatures)
        self.assertIs(gb.corpses.corpses[guid]['loot'], ga.corpses.corpses[guid]['loot'])
        # Bob takes the money; Ann's window then shows none.
        money = ga.corpses.corpses[guid]['loot']['money']
        self.b.send(0x0301, struct.pack('<Qi', guid, -1))
        await self.b.quiet()
        self.assertEqual(ga.corpses.corpses[guid]['loot']['money'], 0)
        self.assertGreater(self.db.get_character(self.b.guid & 0xFFFFFFFF)['money'], 0)
        self.assertEqual(self.db.get_character(self.b.guid & 0xFFFFFFFF)['money'], money)


class InstanceTests(World):
    gameplay = True

    async def enter_map(self, client, map_id):
        body = await client.until(instances.LEAVE_MAP_RESP)
        self.assertEqual(struct.unpack("<QI", body)[0], client.guid)
        r = PacketReader(await client.until(0x4D))
        r.u64()
        self.assertEqual(r.u16(), map_id)
        pos = (r.f32(), r.f32(), r.f32())
        client.send(0x4E)
        create = None
        while True:
            op, body = await read_frame(client.reader)
            if op == 0x94 and struct.unpack_from("<Q", body)[0] == client.guid:
                create = body
            if op == 0x56:
                break
        r = PacketReader(create)
        r.u64()
        return r.u32(), r.u64(), pos                       # map, instance id, arrival

    async def test_group_shares_instance_dead_creatures_and_leave(self):
        self.enterContext(mock.patch.object(instances, "EMPTY_SECONDS", 0.05))
        await self.group_up()
        self.a.chat(".dungeon 14")
        map_id, inst_a, pos = await self.enter_map(self.a, 14)
        jail = instances.DUNGEONS[14]
        self.assertEqual((map_id, [round(v, 3) for v in pos]), (14, list(jail.inside)))
        self.assertGreater(inst_a, 0)
        self.b.chat(".dungeon jail")
        self.assertEqual((await self.enter_map(self.b, 14))[1], inst_a)   # same instance
        inst = self.session(self.a).instance
        self.assertEqual(inst.players, {self.session(self.a), self.session(self.b)})
        inst.dead.add((0x40a << 32) | 5)
        # Team frames now carry map 14 and the instance id.
        groups.Groups.of(self.server).push(groups.Groups.of(self.server).group_of(self.a.guid), force=True)
        r = PacketReader(await self.a.until(tp.UPDATE)); r.u32(); r.u32(); r.u64(); r.str16()
        self.assertEqual((r.u16(), r.u64()), (14, inst_a))
        # Leaving returns to the entrance on map 1; a logout inside saves the entrance too.
        self.a.chat(".dungeon leave")
        map_id, inst_id, pos = await self.enter_map(self.a, 1)
        self.assertEqual((map_id, inst_id), (1, 0))
        self.assertEqual([round(v, 3) for v in pos], list(jail.outside))
        await self.b.close()
        await asyncio.sleep(0.1)
        row = self.db.get_character(self.b.guid & 0xFFFFFFFF)
        self.assertEqual((row["map_id"], round(row["x"])), (1, round(jail.outside[0])))
        # Nobody inside: the instance resets, and the next entry gets a new one.
        self.assertNotIn(inst.key, instances.Instances.of(self.server).live)
        self.a.chat(".dungeon 14")
        self.assertNotEqual((await self.enter_map(self.a, 14))[1], inst_a)

    async def test_trigger_enters_and_level_gate(self):
        # Knahswahs Jail: the real map_to_dungeon trigger (spawn 2820, radius 6) and its exit.
        s = self.session(self.a)
        jail = instances.DUNGEONS[14]
        travel = s.travel
        door = next(tr for tr in travel.data.triggers[1] if tr['id'] == 2820)
        away = (door['pos'][0] + 30, door['pos'][1], door['pos'][2])
        s.map_id, s.hero_pos = 1, away
        travel.arrived()
        s.hero_pos = tuple(door['pos'])
        travel.moved()                                               # level 1 < 10
        self.assertEqual(chat_line(await self.a.until(0x421))[5],
                         "You must be level 10 to enter Knahswahs Jail.")
        s.hero_fields[3] = 10
        travel.moved()                                               # still inside: no refire
        self.assertIsNone(s.instance)
        s.hero_pos = away
        travel.moved()
        s.hero_pos = tuple(door['pos'])
        travel.moved()
        self.assertEqual((await self.enter_map(self.a, 14))[0], 14)
        self.assertEqual(s.instance.dungeon, jail)
        # Arriving does not fire the exit; walking into the exit trigger (2821) leaves to spot 45.
        exit_ = next(tr for tr in travel.data.triggers[14] if tr['id'] == 2821)
        travel.moved()
        self.assertIsNotNone(s.instance)
        s.hero_pos = tuple(exit_['pos'])
        travel.moved()
        map_id, inst_id, pos = await self.enter_map(self.a, 1)
        self.assertEqual((map_id, inst_id, [round(v) for v in pos]), (1, 0, [-2678, 40, -582]))
        self.assertIsNone(s.instance)

    async def test_reset_request(self):
        self.a.chat(".dungeon 14")
        await self.enter_map(self.a, 14)
        self.a.send(instances.C_RESET_INSTANCE)
        self.assertIn("in the dungeon", chat_line(await self.a.until(0x421))[5])
        self.a.chat(".dungeon leave")
        await self.enter_map(self.a, 1)
        self.a.send(instances.C_RESET_INSTANCE)
        self.assertEqual(await self.a.until(instances.RESET_RESP), bytes.fromhex("00000000" "01"))
        self.assertEqual(instances.Instances.of(self.server).live, {})


if __name__ == "__main__":
    unittest.main()

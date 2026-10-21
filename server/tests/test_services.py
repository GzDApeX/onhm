"""Character services and daily systems (services.py, protocol/services.py): exact bytes, daily and
repeatable quests, rename, appearance change paid in Hero Emblems, the daily login bonus,
exchange codes, quest sharing between two players, sitting, SOS, reports, inspect, tab-target."""
import asyncio
import json
from pathlib import Path
import struct
import unittest
from unittest import mock

from ocserver import groups, services
from ocserver.protocol import character as ch, quest, services as wire
from ocserver.protocol.packet import PacketReader, PacketWriter
from test_gameplay import read_frame
from test_protocol import sample_logon
import test_quests as tq

DATA = Path(__file__).resolve().parents[1] / 'data/catalog'
EMBLEM = services.HERO_EMBLEM


class WireTests(unittest.TestCase):
    def test_exact_bytes(self):
        self.assertEqual(wire.build_daily_bonus(2, [11, 12, 13, 14, 15, 16, 17]), struct.pack('<4I', 2, 11, 12, 17))
        self.assertEqual(wire.build_daily_bonus(7, list(range(1, 8))), struct.pack('<8I', 7, *range(1, 8)))
        self.assertEqual(wire.build_outward_info(20, 5, 10), struct.pack('<4I', 20, 5, 0x3150574F, 10))
        self.assertEqual(wire.build_share_msg(wire.SHARE_SENT), struct.pack('<I', 1))
        self.assertEqual(wire.build_share_msg(wire.SHARE_INCOMING, 'Ann'), struct.pack('<IH', 2, 3) + b'Ann')
        self.assertEqual(wire.build_share_msg(wire.SHARE_LEVEL), struct.pack('<IB', 9, 1))
        self.assertEqual(wire.build_share_msg(wire.SHARE_ACCEPTED, 'Bo'), struct.pack('<IBH', 3, 0, 2) + b'Bo')
        self.assertEqual(wire.build_quest_shared(7, 6, 2, 'Ann', 166),
                         struct.pack('<QIIH', 7, 6, 2, 3) + b'Ann' + struct.pack('<I', 166))
        self.assertEqual(wire.build_stand_state(5, 1), struct.pack('<QI', 5, 1))
        self.assertEqual(wire.build_target_detail(5, [b'ab'], b'xyz'), struct.pack('<QI', 5, 1) + b'abxyz')
        self.assertEqual(wire.build_vip_quests(5), struct.pack('<QIB', 5, 0, 1))
        self.assertEqual(wire.build_vip_quest_reward(5, 0, 0, 1000, 2), struct.pack('<Q4I', 5, 0, 0, 1000, 2))
        self.assertEqual(wire.parse_accept_share(struct.pack('<QIB', 9, 6, 1)), (9, 6, True))

    def test_daily_bonus_data(self):
        rows = services.build_daily_bonus([{'3': 1, '4': 1, '5': 5, '6': 19, '7': '5204,2', '8': '0', '9': '5199,3'}])
        self.assertEqual(rows, [dict(days=[1, 1], levels=[5, 19], pool=[[5204, 2], [5199, 3]])])
        pick = services.bonus_pick(rows, {}, 1, 10, 'seed')
        self.assertIn(pick, [(5204, 2), (5199, 3)])
        self.assertEqual(services.bonus_pick(rows, {}, 1, 10, 'seed'), pick)      # same seed, same item
        self.assertIsNone(services.bonus_pick(rows, {}, 1, 20, 'seed'))           # outside the levels
        committed = json.loads((DATA / 'daily_bonus.json').read_text())
        self.assertEqual(len(committed), 43)                                     # 6 days x 7 brackets + day 7
        self.assertEqual(committed[-1]['days'], [7, 7])

    def test_names(self):
        self.assertTrue(services.valid_name('Brannoc'))
        self.assertFalse(services.valid_name('A'))
        self.assertFalse(services.valid_name('Two Words'))
        self.assertFalse(services.valid_name('x' * 17))


def special_quests():
    data = tq.quest_data()
    data['quests']['6']['flags'] = 2                         # daily
    data['quests']['9']['prev'] = 0
    data['quests']['9']['flags'] = 4                         # repeatable, talk-to quest
    return data


class ServicesFlowBase(unittest.IsolatedAsyncioTestCase):
    givers = tq.QuestFlowTests.givers
    items = tq.QuestFlowTests.items + [EMBLEM, 3712]
    quest_data = staticmethod(special_quests)
    world_data = staticmethod(tq.fixture)
    asyncSetUp = tq.QuestFlowTests.asyncSetUp
    enter_world = tq.QuestFlowTests.enter_world
    asyncTearDown = tq.QuestFlowTests.asyncTearDown
    send = tq.QuestFlowTests.send
    expect = tq.QuestFlowTests.expect
    frames = tq.QuestFlowTests.frames
    spawn_giver = tq.QuestFlowTests.spawn_giver
    kill_wolf = tq.QuestFlowTests.kill_wolf
    status = tq.QuestFlowTests.status

    def ops(self, frames):
        return [op for op, _ in frames]

    def body(self, frames, op):
        return next(b for o, b in frames if o == op)

    def emblems(self, count):
        self.db.add_item(self.session.selected_guid, EMBLEM, count)

    def row(self):
        return self.db.get_character(self.session.selected_guid)


class DailyQuestTests(ServicesFlowBase):
    async def turn_in_6(self):
        self.send(0x446, struct.pack('<QI', tq.GIVER, 6))
        await self.frames()
        await self.kill_wolf()
        await self.kill_wolf()
        self.send(0x447, struct.pack('<QIi', tq.GIVER, 6, -1))
        return await self.frames()

    async def test_daily_resets_next_day(self):
        await self.spawn_giver()
        frames = await self.turn_in_6()
        self.assertIn(0x458, self.ops(frames))
        self.assertEqual(self.game.quests.availability(6), None)                     # done for today
        tomorrow = services.today() + 1
        with mock.patch.object(services, 'today', return_value=tomorrow):
            self.assertEqual(self.game.quests.availability(6), 'ok')
            self.game.quests.reset()                                                 # a relog tomorrow
            self.assertEqual(self.game.quests.availability(6), 'ok')
            self.send(0x446, struct.pack('<QI', tq.GIVER, 6))                        # re-taken (row replaced)
            self.assertIn(0x456, self.ops(await self.frames()))
        self.game.quests.reset()                                                     # relog the same day
        self.game.quests.load()
        self.assertIn(6, self.game.quests.active)

    async def test_repeatable_is_offered_again_at_once(self):
        await self.spawn_giver()
        self.send(0x446, struct.pack('<QI', tq.GIVER, 9))
        await self.frames()
        self.send(0x447, struct.pack('<QIi', tq.GIVER, 9, -1))
        self.assertIn(0x458, self.ops(await self.frames()))
        self.assertEqual(self.game.quests.availability(9), 'ok')
        self.game.quests.reset()
        self.assertEqual(self.game.quests.availability(9), 'ok')


class CharacterServiceTests(ServicesFlowBase):
    async def test_rename_from_character_select_is_free(self):
        self.db.create_character(self.session.account['id'], 'Taken', 1, 1)
        self.send(0x41, PacketWriter().u64(self.guid).str16('Taken').bytes())
        self.assertEqual(await self.expect(0x42), struct.pack('<I', 1))
        self.send(0x41, PacketWriter().u64(self.guid).str16(' Newname ').bytes())
        self.assertEqual(await self.expect(0x42), struct.pack('<I', 0))
        self.assertEqual(self.row()['name'], 'Newname')
        self.send(0x41, PacketWriter().u64(ch.wire_guid(999)).str16('Other').bytes())   # not theirs
        self.assertEqual(await self.expect(0x42), struct.pack('<I', 1))

    async def test_paid_rename_takes_hero_emblems(self):
        self.send(0x57, PacketWriter().u64(self.guid).str16('Richname').bytes())
        frames = await self.frames()
        self.assertEqual(self.body(frames, 0x42), struct.pack('<I', 1))
        self.assertIn(0x421, self.ops(frames))                          # "costs 10 Hero Emblems"
        self.emblems(4)
        self.emblems(8)
        self.send(0x57, PacketWriter().u64(self.guid).str16('Richname').bytes())
        frames = await self.frames()
        self.assertEqual(self.body(frames, 0x42), struct.pack('<I', 0))
        self.assertEqual(self.row()['name'], 'Richname')
        self.assertEqual(self.session.services.emblems(), 2)

    async def test_appearance_change(self):
        self.send(0xA02)
        self.assertEqual(await self.expect(0xA03), wire.build_outward_info(
            services.RACE_PRICE, services.LOOK_PRICE, services.GENDER_PRICE))
        change = struct.pack('<8I', 0, 1, 2, 3, 4, 5, 6, 0)               # same race, other gender
        self.send(0xA04, change)
        self.assertEqual(self.body(await self.frames(), 0xA05), struct.pack('<I', wire.OW_PRICE_ERROR))
        self.emblems(services.GENDER_PRICE)
        self.send(0xA04, change)
        self.assertEqual(self.body(await self.frames(), 0xA05), struct.pack('<I', wire.OW_OK))
        row = self.row()
        self.assertEqual((row['gender'], bytes(row['appearance'])), (1, bytes([2, 3, 4, 5, 6])))
        self.assertEqual(self.session.services.emblems(), 0)
        self.send(0xA04, struct.pack('<8I', 99, 1, 2, 3, 4, 5, 6, 0))      # no such race
        self.assertEqual(self.body(await self.frames(), 0xA05), struct.pack('<I', wire.OW_SERVER_ERROR))


class DailySystemTests(ServicesFlowBase):
    async def test_daily_bonus_streak(self):
        root = Path(self.temp.name)
        (root / 'daily_bonus.json').write_text(json.dumps(
            [dict(days=[d, d], levels=[5, 70], pool=[[3712, d]]) for d in range(1, 8)]))
        svc = self.session.services
        svc.daily_bonus()                                                # level 1: none
        self.session.hero_fields[ch.F_LEVEL] = 10
        svc.daily_bonus()
        frames = await self.frames()
        self.assertEqual(self.body(frames, 0xA01), struct.pack('<3I', 1, 3712, 3712))
        self.assertEqual([(r['entry_id'], r['count']) for r in self.db.list_items(self.session.selected_guid)
                          if r['entry_id'] == 3712], [(3712, 1)])
        svc.daily_bonus()                                                # same day: nothing more
        self.assertNotIn(0xA01, self.ops(await self.frames()))
        with mock.patch.object(services, 'today', return_value=services.today() + 1):
            svc.daily_bonus()
        self.assertEqual(self.body(await self.frames(), 0xA01)[:4], struct.pack('<I', 2))
        with mock.patch.object(services, 'today', return_value=services.today() + 5):   # missed days
            svc.daily_bonus()
        self.assertEqual(self.body(await self.frames(), 0xA01)[:4], struct.pack('<I', 1))

    async def test_exchange_codes(self):
        root = Path(self.temp.name)
        (root / 'exchange_codes.json').write_text(json.dumps(
            {'WELCOME': dict(items=[[3712, 5]], money=100), 'OLD': dict(ends='2000-01-01'),
             'SOON': dict(starts='2999-01-01')}))
        code = lambda text: PacketWriter().u64(self.guid).str16(text).bytes()
        for text, result in (('nope', 0), ('welcome', 6000), ('WELCOME', 3), ('OLD', 1), ('SOON', 2)):
            self.send(0xA5B, code(text))
            self.assertEqual(self.body(await self.frames(), 0xA5C), struct.pack('<I', result), text)
        mail = self.db.list_mail(self.session.selected_guid)
        self.assertEqual(len(mail), 1)
        self.assertEqual(json.loads(self.db.get_mail(self.session.selected_guid, mail[0]['id'])['items']), [[3712, 5]])

    async def test_vip_and_quiet_requests(self):
        self.send(0xACC, struct.pack('<QB', self.guid, 1))
        self.assertEqual(await self.expect(0xACD), wire.build_vip_quests(self.guid))
        self.send(0xACE, struct.pack('<QI', self.guid, 0))
        self.assertEqual(await self.expect(0xACF), wire.build_vip_quest_reward(self.guid, 0, 0, 1000, 0))
        for op in (0xAB0, 0xAB2, 0xA06):
            self.send(op)
        self.send(0x50C, struct.pack('<IB', 3, 1))
        self.send(0x525, struct.pack('<IB', 2, 0))
        self.send(0x11, struct.pack('<II', 1, 2) + PacketWriter().str16('a').str16('b').bytes())
        self.assertEqual(await self.frames(), [])
        self.assertEqual(services.get_flag(self.db, self.session.selected_guid, 'tutorial:3'), '1')
        self.assertEqual(services.get_flag(self.db, self.session.selected_guid, 'option:2'), '0')


class WorldActionTests(ServicesFlowBase):
    async def test_sit_sos_report_inspect_switch(self):
        self.send(0x500, struct.pack('<I', 1))
        self.assertEqual(await self.expect(0x503), struct.pack('<QI', self.guid, 1))

        x, y, z = self.session.hero_pos
        self.game.graveyards = [dict(id=1, map=self.session.map_id, x=x + 50, y=y, z=z),
                                dict(id=2, map=self.session.map_id, x=x + 500, y=y, z=z)]
        self.send(0x513)
        frames = await self.frames()
        self.assertEqual(self.ops(frames), [0x502, 0x514])
        self.assertEqual(self.session.hero_pos, (x + 50, y, z))
        self.send(0x513)
        cooldown = struct.unpack('<I', self.body(await self.frames(), 0x514))[0]
        self.assertTrue(0 < cooldown <= services.SOS_COOLDOWN)

        report = lambda name: PacketWriter().str16(name).str16('rude').bytes()
        self.send(0x51D, report('Nobody'))
        self.assertEqual(self.body(await self.frames(), 0x51E), struct.pack('<I', 2))
        self.send(0x51D, report('Hero'))
        self.assertEqual(self.body(await self.frames(), 0x51E), struct.pack('<I', 0))

        self.send(0x508, struct.pack('<Q', self.guid))
        detail = PacketReader(self.body(await self.frames(), 0x509))
        self.assertEqual(detail.u64(), self.guid)
        self.assertEqual(detail.remaining() % 4, 0)

        here = self.session.hero_pos
        near = self.game.add_creature(tq.WOLF, pos=(here[0] + 2, here[1], here[2]))
        far = self.game.add_creature(tq.WOLF, pos=(here[0] + 5, here[1], here[2]))
        await self.frames()
        self.send(0x139, struct.pack('<I', 0))
        self.assertEqual(self.body(await self.frames(), 0x144), struct.pack('<Q', near))
        self.send(0x139, struct.pack('<I', 0))
        self.assertEqual(self.body(await self.frames(), 0x144), struct.pack('<Q', far))

    async def test_aura_cancel_drops_a_buff(self):
        self.game.caster.buffs[5233] = (1e12, [])
        self.send(0x2B5, struct.pack('<I', 5233))
        body = await self.expect(0x2B8)
        self.assertEqual(struct.unpack_from('<QQI', body), (self.guid, self.guid, 5233))
        self.assertNotIn(5233, self.game.caster.buffs)


class QuestShareTests(ServicesFlowBase):
    async def test_share_with_a_group_member(self):
        # A second player, Bob, in a group with Hero.
        reader, writer = await asyncio.open_connection('127.0.0.1', self.server.port)
        from ocserver.protocol.framing import C2SEncoder
        enc = C2SEncoder()
        bob_send = lambda op, p=b'': writer.write(enc.encode(op, p))
        bob_send(4, sample_logon('bob').build())
        await read_frame(reader)
        bob_send(0x47, PacketWriter().str16('Bob').u8(1).u8(0).u16(0).raw(bytes(5)).bytes())
        await read_frame(reader)
        _, body = await read_frame(reader)
        r = PacketReader(body); r.u32(); bob_guid = r.u64()
        bob_send(0x43, PacketWriter().u64(bob_guid).bytes())
        bob_send(0x4e)
        while (await read_frame(reader))[0] != 0x56:
            pass
        bob = next(s for s in self.server.sessions if s is not self.session)
        if bob.gameplay.refresh_timer:
            bob.gameplay.refresh_timer.cancel()

        async def bob_frames():
            bob_send(0x15, struct.pack('<I', 5))
            out = []
            while True:
                op, b = await read_frame(reader)
                if op == 0x16:
                    return out
                out.append((op, b))

        reg = groups.Groups.of(self.server)
        leader = groups.PlayerMember(self.session)
        group = groups.Group(leader)
        reg.by_member[leader.guid] = group
        self.session.party.member = leader
        bob.party.member = groups.PlayerMember(bob)
        reg.add(group, bob.party.member)
        await self.frames(); await bob_frames()

        await self.spawn_giver()
        self.send(0x446, struct.pack('<QI', tq.GIVER, 6))
        await self.frames()
        slot = self.game.quests.active[6]['slot']
        self.send(0x449, struct.pack('<II', 6, slot))
        self.assertEqual(self.body(await self.frames(), 0x452), wire.build_share_msg(wire.SHARE_SENT))
        got = await bob_frames()
        self.assertEqual(self.body(got, 0x45A), wire.build_quest_shared(self.guid, 6, 2, 'Hero', 166))

        bob_send(0x44A, struct.pack('<QIB', self.guid, 6, 1))
        got = await bob_frames()
        self.assertIn(0x456, [op for op, _ in got])                 # Bob has quest 6 now
        self.assertIn(6, bob.gameplay.quests.active)
        self.assertEqual(self.body(await self.frames(), 0x452), wire.build_share_msg(wire.SHARE_ACCEPTED, 'Bob'))

        self.send(0x449, struct.pack('<II', 6, slot))                # again: Bob already has it
        frames = await self.frames()
        self.assertIn(wire.build_share_msg(wire.SHARE_HAS_IT, 'Bob'), [b for op, b in frames if op == 0x452])
        bob_send(0x44A, struct.pack('<QIB', self.guid, 6, 1))        # not offered: ignored
        self.assertEqual(await bob_frames(), [])
        writer.close()
        await writer.wait_closed()


if __name__ == '__main__':
    unittest.main()

"""Festivals, mounts, achievements, talent presets and air autorun (festivals.py, mounts.py,
achievements.py, talent_presets.py, airborne.py)."""
import datetime
import struct
import unittest

from ocserver import achievements as ach, festivals, mounts, talent_presets as tp
from ocserver.protocol import character as ch
from ocserver.protocol.packet import PacketWriter
import test_quests as tq
import test_spells as ts

PERMIT, MANUAL, BOND = 7518, 7461, 7485                  # Riding Permit for Humans, Riding Skill I, Brown Horse
PERMISSION, SKILL_I, ANY_I, HORSE = 6995, 6952, 6953, 6978


class FestivalTests(unittest.TestCase):
    def test_calendar(self):
        on = festivals.calendar
        self.assertIn(festivals.HALLOWEEN, on(datetime.date(2026, 10, 21)))
        self.assertIn(festivals.POST_HALLOWEEN, on(datetime.date(2026, 11, 5)))
        self.assertTrue({festivals.WINTER_SOLSTICE, festivals.CHRISTMAS_BOSS} <= on(datetime.date(2026, 12, 24)))
        self.assertIn(festivals.WINTER_SOLSTICE, on(datetime.date(2027, 1, 3)))       # wraps the year
        self.assertIn(festivals.VALENTINE, on(datetime.date(2027, 2, 14)))
        self.assertIn(festivals.SPRING, on(datetime.date(2027, 2, 10)))
        self.assertEqual(festivals.easter(2027), datetime.date(2027, 3, 28))
        self.assertIn(festivals.EASTER, on(datetime.date(2027, 3, 25)))
        self.assertIn(festivals.MID_AUTUMN, on(datetime.date(2026, 9, 25)))
        self.assertNotIn(festivals.MID_AUTUMN, on(datetime.date(2026, 10, 21)))
        self.assertEqual(on(datetime.date(2026, 4, 20)), set())


class AirborneTests(unittest.TestCase):
    def test_parse(self):
        from ocserver.airborne import parse_autorun
        run = parse_autorun(struct.pack('<11i', 4, 3, 250, 1000, 0, -2000, 5500, 1, 10500, 20000, -3000))
        self.assertEqual(run['seq'], 4)
        self.assertEqual(run['pos'], (10.5, 20.0, -3.0))
        self.assertEqual(run['speed'], 5.5)
        self.assertIsNone(parse_autorun(bytes(40)))


def client_accepts(b):
    """Python port of the client's 0x0B21 check FUN_10006c1e0 (talent_presets.py)."""
    n = len(b)
    if not 40 <= n <= 328 or b[0] != 1:
        return False
    op, seq, key, guid, _srv, page, status, a, bb, result, x, mask, pop, cnt = struct.unpack_from(
        '<BIQIIBBBBIIIBB', b, 1)
    if op > 4 or guid == 0 or page > 8 or status not in (1, 2) or a > 2 or bb > 3 or cnt > 8 or mask >> 20:
        return False
    if bin(mask).count('1') != pop or x not in (0, 2001) or (x == 0 and pop):
        return False
    if key == 0 and (status != 2 or result < 1000 or (op != 0 and result != 0x4c0)):
        return False
    if not ((op > 1 or page == 0) and (op < 2 or page != 0)):
        return False
    pos, seen, entries = 0x28, 0, []
    for _ in range(cnt):
        if pos + 4 > n:
            return False
        idx, kind, flag, ln = b[pos:pos + 4]
        name = b[pos + 4:pos + 4 + ln]
        pos += 4 + ln
        if not 1 <= idx <= 8 or kind != (1 if idx <= 4 else 2) or flag > 1 or seen >> idx & 1:
            return False
        if (flag == 0 and ln) or (flag and not tp.valid_name(name.decode('utf-8'))):
            return False
        seen |= 1 << idx
        entries.append((idx, flag))
    if pos != n:
        return False
    if status == 1:
        if result != 4 or cnt or x or a > 1 or bb != a or (a == 1 and op != 3):
            return False
    elif result < 1000:
        if result != (7, 5, 2, 0, 1)[op] or a != (op == 3) or bb != (2 if op in (2, 3) else 0):
            return False
        if op == 2 and not (cnt == 1 and entries[0] == (page, 1)):
            return False
        if op == 1 and not (cnt == 8 and seen == 0x1fe):
            return False
        if op not in (1, 2) and cnt:
            return False
    else:
        if cnt or x or a == 1 or (a == 0 and bb != 0) or (a == 2 and (op != 3 or bb != 3)):
            return False
    return seq != 0 or (status == 2 and op == 0 and result == 7)


class PresetWireTests(unittest.TestCase):
    def test_replies_pass_the_client_check(self):
        self.assertTrue(client_accepts(tp.build_reply(0, 0, 99, 5, 0)))                    # hello
        self.assertTrue(client_accepts(tp.build_reply(0, 1, 99, 5, 1)))
        self.assertTrue(client_accepts(tp.build_reply(1, 2, 99, 5, 2, entries=[(p, 'Tank' if p == 3 else '')
                                                                               for p in range(1, 9)])))
        self.assertTrue(client_accepts(tp.build_reply(2, 3, 99, 5, 3, page=3, b=2, entries=[(3, 'Tank')])))
        self.assertTrue(client_accepts(tp.build_reply(3, 4, 99, 5, 4, page=3, a=1, b=2)))
        self.assertTrue(client_accepts(tp.build_reply(4, 5, 99, 5, 5, page=3)))
        self.assertTrue(client_accepts(tp.build_reply(3, 6, 99, 5, 6, page=3, result=tp.ERROR)))
        self.assertFalse(client_accepts(tp.build_reply(3, 6, 99, 5, 6, page=3, b=1, result=tp.ERROR)))
        self.assertFalse(client_accepts(tp.build_reply(1, 2, 99, 5, 2)))                    # list needs 8

    def test_request_and_names(self):
        body = struct.pack('<BBIQBB', 1, 2, 7, 99, 3, 4) + b'Tank'
        self.assertEqual(tp.parse_request(body), (2, 7, 99, 3, 'Tank'))
        self.assertEqual(tp.parse_request(struct.pack('<H', len(body)) + body), (2, 7, 99, 3, 'Tank'))
        self.assertTrue(tp.valid_name('Healér'))
        self.assertFalse(tp.valid_name('two words'))
        self.assertFalse(tp.valid_name('ninechars'))
        self.assertFalse(tp.valid_name(''))


class PresetFlowTests(ts.SpellFlowTests):
    async def request(self, op, page=0, name='', key=None):
        p = tp.of(self.session)
        p.req_seq = getattr(p, 'req_seq', 0) + 1
        raw = name.encode()
        self.send(tp.REQUEST, struct.pack('<BBIQBB', 1, op, p.req_seq, p.key if key is None else key, page, len(raw)) + raw)
        frames = await self.frames()
        replies = [body for op_, body in frames if op_ == tp.REPLY]
        self.assertEqual(len(replies), 1)
        self.assertTrue(client_accepts(replies[0]), replies[0].hex())
        return replies[0], frames

    async def test_save_list_apply(self):
        self.gm('.level 11')
        await self.frames()
        tp.of(self.session).hello()
        hello = (await self.frames())[-1][1]
        self.assertTrue(client_accepts(hello))
        await self.request(tp.OP_OPEN, key=0)
        self.send(0x293, struct.pack('<II', 1, 1))
        self.send(0x293, struct.pack('<II', 2, 1))
        await self.frames()
        self.assertEqual(self.game.talents.learned, {1: 1, 2: 1})
        reply, _ = await self.request(tp.OP_SAVE, 2, 'Cleave')
        self.assertEqual(reply[0x28:], bytes([2, 1, 1, 6]) + b'Cleave')
        listing, _ = await self.request(tp.OP_LIST)
        self.assertIn(b'Cleave', listing)
        self.gm('.talentreset')
        await self.frames()
        self.assertEqual(self.game.talents.learned, {})
        _, frames = await self.request(tp.OP_APPLY, 2)
        self.assertEqual(self.game.talents.learned, {1: 1, 2: 1})
        self.assertIn(0x0296, [op for op, _ in frames])                    # full talent block
        self.assertEqual(self.db.character_talents(self.guid & 0xffffffff), {1: 1, 2: 1})
        error, _ = await self.request(tp.OP_APPLY, 5)                       # empty page
        self.assertEqual(struct.unpack_from('<I', error, 0x1a)[0], tp.ERROR)
        await self.request(tp.OP_CLEAR, 2)
        self.assertEqual(tp.presets(self.db, self.guid & 0xffffffff), {})


class ContentFlowTests(tq.QuestFlowTests):
    givers = []
    items = [PERMIT, MANUAL, BOND, 9673]
    test_offer_accept_kill_turn_in = None
    test_low_level_list_and_relog_restores_log = None

    async def asyncSetUp(self):
        await super().asyncSetUp()
        self.hero = self.guid & 0xffffffff
        self.server.mount_data['mounts'][HORSE] = dict(self.server.mount_data['mounts'][HORSE], cast=0)

    async def use(self, entry):
        row = next(r for r in self.db.list_items(self.hero) if r['entry_id'] == entry)
        self.send(0x31b, struct.pack('<iQIQfff', row['slot'], row['guid'], 1, self.guid, 0, 0, 0))
        return await self.frames()

    def has(self, entry):
        return any(r['entry_id'] == entry for r in self.db.list_items(self.hero))

    async def test_riding_chain_mount_and_dismount(self):
        for entry in (PERMIT, MANUAL, BOND):
            self.db.add_item(self.hero, entry, 1)
        await self.use(BOND)                                                # needs Riding Skill I
        self.assertTrue(self.has(BOND))
        await self.use(MANUAL)                                              # needs the permit
        self.assertTrue(self.has(MANUAL))
        frames = await self.use(PERMIT)
        self.assertIn((0x0257, struct.pack('<I', PERMISSION)), frames)
        await self.use(MANUAL)
        await self.use(BOND)
        self.assertFalse(any(self.has(e) for e in (PERMIT, MANUAL, BOND)))
        self.assertTrue({PERMISSION, SKILL_I, ANY_I, HORSE} <= self.game.known)
        speed = self.session.hero_fields.get(ch.F_RUN_MOD, 0)
        self.send(0x247, struct.pack('<IQ', HORSE, 0))
        frames = await self.frames()
        ops = [op for op, _ in frames]
        self.assertLess(ops.index(0x024a), ops.index(0x0900))
        ride = next(body for op, body in frames if op == 0x0900)
        self.assertEqual(struct.unpack('<QIIIII', ride)[:2], (self.guid, 3060))
        self.assertAlmostEqual(mounts.f32(self.session.hero_fields[ch.F_RUN_MOD]), 0.2, places=5)
        self.send(0x903)                                                    # the dismount button
        frames = await self.frames()
        self.assertIn((0x0901, struct.pack('<Q', self.guid)), frames)
        self.assertEqual(self.session.hero_fields[ch.F_RUN_MOD], speed)
        # the mount spell stays in the spell book after a relog
        self.assertIn(HORSE, self.game.kit())

    async def test_mount_refused_in_combat(self):
        self.db.learn_spell(self.hero, HORSE)
        wolf = self.game.add_creature(tq.WOLF)
        self.game.combat.aggro(wolf)
        await self.frames()
        self.send(0x247, struct.pack('<IQ', HORSE, 0))
        ops = [op for op, _ in await self.frames()]
        self.assertIn(0x0251, ops)
        self.assertNotIn(0x0900, ops)

    async def test_achievement_list_kill_counter_and_level_reward(self):
        a = ach.of(self.session)
        await self.kill_wolf()
        self.assertEqual(ach.counters(self.db, self.hero)[ach.KILL_CREATURE], {str(tq.WOLF): 1})
        self.send(ach.GET, PacketWriter().u64(self.guid).bytes())
        body = next(b for op, b in await self.frames() if op == ach.LIST)
        guid, count = struct.unpack_from('<QI', body)
        self.assertEqual((guid, count), (self.guid, len(a.data)))
        level10 = next(i for i, row in enumerate(sorted(a.data)) if row == 10)
        aid, done, *progress = struct.unpack_from('<IB10I', body, 12 + 45 * level10)
        self.assertEqual((aid, done, progress[0]), (10, 0, 1))              # level 1 of 10
        money = self.session.hero_fields.get(ch.F_MONEY, 0)
        self.session.gm.set_fields({ch.F_LEVEL: 10})
        self.assertIn(10, a.check())
        frames = await self.frames()
        self.assertIn((ach.EARNED, struct.pack('<QI', self.guid, 10)), frames)
        self.assertIn(0x089E, [op for op, _ in frames])                     # title 1 "Hello World"
        self.assertEqual(self.session.hero_fields[ch.F_MONEY], money + a.data[10]['money'])
        self.assertIn(10, ach.completed(self.db, self.hero))
        self.assertEqual(a.check(), [])                                     # once only

    def test_criteria(self):
        state = ach.State.__new__(ach.State)
        state.done, state.level, state.equipped, state.owned = {1}, 20, {6330}, {6274: 2}
        state.spells, state.quests = {1394}, 3
        state.counters = {ach.KILL_CREATURE: {'941': 2, '5': 1},
                          ach.KILL_PLAYER: {ach.person_key(0, 1, 0): 3, ach.person_key(1, 2, 1): 1}}
        p = state.progress
        self.assertEqual(p(dict(type=ach.KILL_CREATURE, targets=[941, 0, 0], count=1)), 1)
        self.assertEqual(p(dict(type=ach.KILL_CREATURE, targets=[0, 0, 0], count=10)), 3)
        self.assertEqual(p(dict(type=ach.KILL_PLAYER, targets=[0, 0, 0], count=50)), 4)
        self.assertEqual(p(dict(type=ach.KILL_PLAYER, targets=[1, 1, 1], count=50)), 3)   # human warrior male
        self.assertEqual(p(dict(type=ach.ACHIEVEMENT, targets=[1, 0, 0], count=1)), 1)
        self.assertEqual(p(dict(type=ach.EQUIP, targets=[6330, 0, 0], count=1)), 1)
        self.assertEqual(p(dict(type=ach.OWN, targets=[6274, 0, 0], count=1)), 1)
        self.assertEqual(p(dict(type=ach.SKILL, targets=[1394, 0, 0], count=1)), 1)
        self.assertEqual(p(dict(type=ach.QUESTS, targets=[0, 0, 0], count=50)), 3)
        self.assertEqual(p(dict(type=ach.LEVEL, targets=[0, 0, 0], count=30)), 20)

    async def test_festival_override_filters_spawns(self):
        data = self.server.gameplay_data
        data['creatures'].append(dict(id=99001, name='Pumpkin Head (Boss)', name_id=1, display_id=1,
                                      raw={'4': 1, '7': 30, '64': festivals.HALLOWEEN}))
        data['spawns'].append(dict(id=77, entry=99001, map=self.session.map_id, x=0, y=0, z=0, facing=0))
        festivals.overrides(self.server)[festivals.HALLOWEEN] = False
        festivals.apply(self.session)
        self.assertNotIn(99001, {r['entry'] for r in self.game.spawns})
        self.session.gm.cmd_festival(['on', str(festivals.HALLOWEEN)], 3)
        self.assertIn(99001, {r['entry'] for r in self.game.spawns})
        self.assertIn(festivals.HALLOWEEN, festivals.active(self.server))


if __name__ == '__main__':
    unittest.main()

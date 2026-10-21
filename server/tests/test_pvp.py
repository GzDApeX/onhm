"""PvP (pvp.py, arena.py, leaderboard.py, protocol/pvp.py): packet layouts, duels against a party
bot, an arena match against a bot team with ratings and top lists, and the weekly boards."""
import asyncio
import struct
import unittest
import unittest.mock

from ocserver import arena, bots, leaderboard, pvp
from ocserver.protocol import character as ch, pvp as wire
from ocserver.protocol.packet import PacketReader, PacketWriter
import test_quests as tq


class PacketTests(unittest.TestCase):
    def test_record_round_trip(self):
        rec = wire.Record(0x20a00000007, 'Ann', 2, 0, 3, 20, 1516, 4, 1, 2)
        w = wire.Record.write(rec, PacketWriter())
        self.assertEqual(len(w.bytes()), 8 + 2 + 3 + 1 + 1 + 4 + 2 + 4 + 2 * 4)
        self.assertEqual(wire.read_record(PacketReader(w.bytes())), rec)

    def test_requests(self):
        self.assertEqual(wire.parse_duel_answer(struct.pack('<QBB', 9, 1, 1)), (9, True, True))
        self.assertEqual(wire.parse_ready(struct.pack('<IBQ', 2, 1, 77)), (2, True, 77))
        self.assertEqual(wire.parse_top_list(struct.pack('<III', 0, 0, 20)), (0, 0, 20))
        self.assertEqual(wire.parse_search(PacketWriter().str16('Ann').u8(1).bytes()), ('Ann', True))
        self.assertEqual(wire.parse_pvp_zone(struct.pack('<BI', 1, 12)), (True, 12))

    def test_small_replies(self):
        self.assertEqual(wire.build_duel_accepted(5, (1.0, 2.0, 3.0)), struct.pack('<Qff', 5, 1.0, 3.0))
        self.assertEqual(wire.build_join(0, 0), struct.pack('<Ii', 0, 0))
        self.assertEqual(wire.build_enter_confirm(2, 9, 30), struct.pack('<IQI', 2, 9, 30))
        self.assertEqual(wire.build_countdown(5), struct.pack('<Bi', 1, 5))
        self.assertEqual(wire.build_change_faction(5, 5), struct.pack('<QI', 5, 5))
        self.assertEqual(wire.build_time_left(8, 60), struct.pack('<HI', 8, 60))

    def test_player_data_layout(self):
        body = wire.build_player_data(7, wire.MODE_QUEUED, 2, 12, [wire.Record(7, 'A')], 30, 1500)
        r = PacketReader(body)
        self.assertEqual((r.u64(), r.u32(), r.u32(), r.i32(), r.u16(), r.u8()), (7, 1, 2, 12, 30, 1))
        self.assertEqual(wire.read_record(r).name, 'A')
        self.assertEqual((r.u16(), r.remaining()), (1500, 0))

    def test_result_and_board_layouts(self):
        body = wire.build_result([wire.Result(1, points=15, rating_change=16), wire.Result(2, rating_change=-16)])
        r = PacketReader(body)
        self.assertEqual((r.u32(), r.u32(), r.u8()), (0, 0, 2))
        self.assertEqual(len(body), 9 + 2 * (8 + 2 + 8 + 6 + 8))
        board = wire.build_board(8, 100, [wire.Entry(1, 5, 'A')], [wire.Entry(2, 1, 'B', rank=30)])
        r = PacketReader(board)
        self.assertEqual(r.u16(), 8)
        r.raw(2 + 48 + 80 + 3)
        self.assertEqual((r.u32(), r.u16(), r.u16(), r.u64(), r.u32(), r.str16()), (100, 1, 1, 1, 5, 'A'))


class RatingTests(unittest.TestCase):
    def test_even_match_is_worth_16(self):
        self.assertEqual(arena.elo(1500, 1500, 1.0), 16)
        self.assertEqual(arena.elo(1500, 1500, 0.0), -16)
        self.assertLess(arena.elo(1800, 1500, 1.0), 16)

    def test_weeks_start_on_monday(self):
        monday = 1792800000 - (1792800000 - leaderboard.MONDAY) % leaderboard.WEEK   # some Monday 00:00
        self.assertEqual(leaderboard.week(monday), leaderboard.week(monday + leaderboard.WEEK - 1))
        self.assertEqual(leaderboard.week(monday) + 1, leaderboard.week(monday + leaderboard.WEEK))
        self.assertEqual(leaderboard.seconds_left(monday + 10), leaderboard.WEEK - 10)


class PvpFlowTests(tq.QuestFlowTests):
    givers = []
    test_offer_accept_kill_turn_in = None
    test_low_level_list_and_relog_restores_log = None

    async def chat(self, text):
        self.send(0x420, PacketWriter().u32(3).u64(0).str16(text).str16('').bytes())
        return await self.frames()

    async def settle(self, seconds=0.05):
        await asyncio.sleep(seconds)
        return await self.frames()

    # -- duels ------------------------------------------------------------------------------------
    async def duel_bot(self):
        await self.chat('.bot add warrior Grim')
        bot = bots.Bots.of(self.server).mine(self.session)[0]
        with unittest.mock.patch.object(pvp, 'BOT_ANSWER', 0.0), unittest.mock.patch.object(wire, 'DUEL_SECONDS', 0):
            self.send(wire.C_DUEL_REQUEST, struct.pack('<Q', bot.guid))
            frames = await self.settle(0.1)
        return bot, frames

    async def test_duel_with_a_party_bot(self):
        bot, frames = await self.duel_bot()
        ops = [op for op, _ in frames]
        accepted = next(b for op, b in frames if op == wire.DUEL_ACCEPTED)
        self.assertEqual(struct.unpack_from('<Q', accepted)[0], bot.guid)     # "%s has accepted"
        self.assertEqual(struct.unpack('<Q', next(b for op, b in frames if op == wire.DUEL_START))[0], bot.guid)
        self.assertIn(struct.pack('<QI', bot.guid, pvp.HOSTILE_TEAM), [b for op, b in frames if op == 0x9b])
        self.assertLess(ops.index(wire.DUEL_ACCEPTED), ops.index(wire.DUEL_START))
        proxy = self.game.creatures[bot.guid]
        self.assertIsInstance(proxy, pvp.Proxy)
        self.assertEqual(proxy['ai'], 'duel')
        self.assertEqual(proxy['hp'], bot.hp)
        # the hero's hits land on the bot; nobody dies in a duel
        self.game.hit(5, bot.guid, 10 ** 6)
        frames = await self.frames()
        ops = [op for op, _ in frames]
        self.assertEqual(bot.hp, 1)
        self.assertTrue(bot.alive)
        self.assertIn(wire.DUEL_END, ops)
        names = next(b for op, b in frames if op == wire.DUEL_DEFEATED_NAMES)
        r = PacketReader(names)
        self.assertEqual((r.str16(), r.str16()), ('Hero', 'Grim'))
        self.assertIn(struct.pack('<QI', bot.guid, 0), [b for op, b in frames if op == 0x9b])
        self.assertNotIn(bot.guid, self.game.creatures)
        self.assertIsNone(bot.pvp)

    async def test_bot_fights_back_in_a_duel(self):
        bot, _ = await self.duel_bot()
        duel = pvp.Duels.of(self.server).by_guid[bot.guid]
        hero_hp = self.session.hero_fields[ch.F_HP]
        bot.pos = self.session.hero_pos
        bot.ready_at = 0
        bot.tick()                          # warrior: Swift Strike, no cast time
        await self.settle()
        self.assertLess(self.session.hero_fields[ch.F_HP], hero_hp)
        self.assertGreater(duel.find(bot.guid).damage, 0)

    async def test_leaving_the_duel_area_loses(self):
        bot, _ = await self.duel_bot()
        self.send(wire.C_DUEL_OUT_OF_RANGE)
        frames = await self.frames()
        r = PacketReader(next(b for op, b in frames if op == wire.DUEL_DEFEATED_NAMES))
        self.assertEqual((r.str16(), r.str16()), ('Grim', 'Hero'))

    async def test_duel_with_nobody_is_refused(self):
        self.send(wire.C_DUEL_REQUEST, struct.pack('<Q', 0x20a00000999))
        self.assertEqual(await self.expect(wire.DUEL_REFUSED), struct.pack('<Q', 0x20a00000999))

    async def test_pvp_zone_flag(self):
        self.send(wire.C_PVP_ZONE, struct.pack('<BI', 1, 12))
        await self.frames()
        self.assertEqual(self.session.pvp_zone, 12)

    # -- arena --------------------------------------------------------------------------------------
    async def arrive(self, frames):
        """Answer a map change (0x004D) like the client and wait for the world."""
        self.assertIn(0x4d, [op for op, _ in frames])
        self.send(0x4e)
        while (await tq.read_frame(self.reader))[0] != 0x56:
            pass
        self.game.refresh_timer and self.game.refresh_timer.cancel()
        self.game.spawns = []

    async def enter_arena(self, arena_type=0):
        home = self.session.map_id
        with unittest.mock.patch.object(arena, 'QUEUE_SECONDS', 0.0):
            self.send(wire.C_ARENA_JOIN, struct.pack('<I', arena_type))
            frames = await self.settle()
        self.assertEqual(next(b for op, b in frames if op == wire.ARENA_JOIN), struct.pack('<Ii', arena_type, 0))
        _, match_id, seconds = struct.unpack('<IQI', next(b for op, b in frames if op == wire.ARENA_ENTER_CONFIRM))
        self.assertEqual(seconds, arena.CONFIRM_SECONDS)
        self.send(wire.C_ARENA_READY, struct.pack('<IBQ', arena_type, 1, match_id))
        await self.arrive(await self.frames())
        self.assertIn(self.session.map_id, arena.ARENA_MAPS)
        with unittest.mock.patch.object(arena, 'COUNTDOWN', 0):
            frames = await self.settle(0.7)
        return home, arena.Arenas.of(self.server).match_of(self.session), frames

    async def test_arena_match_against_bots(self):
        home, match, frames = await self.enter_arena(0)
        info = PacketReader(next(b for op, b in frames if op == wire.ARENA_INFO))
        self.assertEqual(info.u32(), wire.MODE_FIGHTING)
        teams = []
        for _ in range(2):
            members = []
            for _ in range(info.u32()):
                members.append((info.u64(), info.str16(), info.u8(), info.u32()))
            teams.append(members)
        self.assertEqual(teams[0][0][:2], (self.guid, 'Hero'))
        self.assertEqual(len(teams[1]), 2)
        self.assertEqual(match.state, 'fight')
        self.assertEqual(len([f for f in match.fighters if f.team == 1]), 2)     # hero + a temporary bot
        self.assertEqual(len(match.enemies), 2)
        self.assertIn(struct.pack('<Bi', 1, 0), [b for op, b in frames if op == wire.ARENA_COUNTDOWN])
        for enemy in match.enemies:
            self.assertIsInstance(self.game.creatures[enemy.guid], pvp.Proxy)
            self.assertEqual(self.game.creatures[enemy.guid]['ai'], 'chase')
        # the hero beats both
        for enemy in match.enemies:
            self.game.hit(5, enemy.guid, 10 ** 6)
        await self.settle(0.7)
        frames = await self.frames()
        self.assertEqual(match.state, 'done')
        st = arena.standing(self.db, self.session.selected_guid, 0)
        self.assertEqual((st['rating'], st['wins']), (1516, 1))
        self.assertEqual(arena.points(self.db, self.session.selected_guid), arena.POINTS_WIN)
        self.assertEqual(leaderboard.score(self.db, leaderboard.ARENA, self.session.selected_guid), 2)
        # leave: back home, the temporary bot is gone
        self.send(wire.C_ARENA_ABORT)
        frames = await self.frames()
        self.assertIn(wire.ARENA_ABORT, [op for op, _ in frames])
        await self.arrive(frames)
        self.assertEqual(self.session.map_id, home)
        self.assertEqual(bots.Bots.of(self.server).mine(self.session), [])
        self.assertIsNone(arena.Arenas.of(self.server).match_of(self.session))

    async def test_arena_result_lists_winners_first(self):
        _, match, _ = await self.enter_arena(0)
        match.damage(match.enemies[0].guid, match.fighters[0], 5, 10 ** 6)
        frames = await self.settle(0.7)
        result = PacketReader(next(b for op, b in frames if op == wire.ARENA_RESULT))
        result.u32(), result.u32()
        self.assertEqual(result.u8(), 4)
        self.assertEqual(result.u64(), match.enemies[0].guid)       # the bots won
        st = arena.standing(self.db, self.session.selected_guid, 0)
        self.assertEqual((st['rating'], st['losses']), (1484, 1))

    async def test_enemy_bots_attack(self):
        _, match, _ = await self.enter_arena(0)
        enemy = match.enemies[0]
        hero_hp = self.session.hero_fields[ch.F_HP]
        for f in match.fighters:
            if isinstance(f, pvp.BotFighter) and f.team == 1:
                f.bot.pos = (0, 0, 1000)                             # out of the way
        enemy.bot.pos = self.session.hero_pos
        enemy.bot.ready_at = 0
        enemy.bot.klass = 1
        pvp.step(match, enemy)
        await self.settle()
        self.assertLess(self.session.hero_fields[ch.F_HP], hero_hp)

    async def test_queue_quit_and_player_data(self):
        with unittest.mock.patch.object(arena, 'QUEUE_SECONDS', 60.0):
            self.send(wire.C_ARENA_JOIN, struct.pack('<I', 2))
            await self.frames()
            self.send(wire.C_ARENA_PLAYER_DATA, struct.pack('<Q', self.guid))
            r = PacketReader(await self.expect(wire.ARENA_PLAYER_DATA))
            self.assertEqual((r.u64(), r.u32(), r.u32()), (self.guid, wire.MODE_QUEUED, 2))
            self.send(wire.C_ARENA_JOIN, struct.pack('<I', 2))           # already queued
            self.assertEqual(await self.expect(wire.ARENA_JOIN), struct.pack('<Ii', 2, wire.ERR_JOIN))
            self.send(wire.C_ARENA_QUIT, struct.pack('<I', 2))
            self.assertEqual(await self.expect(wire.ARENA_QUIT), struct.pack('<Ii', 2, 0))
            self.send(wire.C_ARENA_QUIT, struct.pack('<I', 2))
            self.assertEqual(await self.expect(wire.ARENA_QUIT), struct.pack('<Ii', 2, wire.ERR_QUIT))

    async def test_top_list_and_search(self):
        arena.record(self.db, self.session.selected_guid, 0, 30, 'wins')
        self.send(wire.C_ARENA_TOP_LIST, struct.pack('<III', 0, 0, 20))
        r = PacketReader(await self.expect(wire.ARENA_TOP_LIST))
        self.assertEqual((r.u32(), r.u32(), r.u32(), r.i32()), (0, 1, 0, 1))
        rec = wire.read_record(r)
        self.assertEqual((rec.guid, rec.name, rec.rating, rec.wins, rec.rank), (self.guid, 'Hero', 1530, 1, 0))
        self.send(wire.C_ARENA_SEARCH, PacketWriter().str16('Hero').u8(1).bytes())
        r = PacketReader(await self.expect(wire.ARENA_SEARCH))
        self.assertEqual((r.u8(), r.u8()), (1, 2))
        self.assertEqual(wire.read_record(r).rating, 1530)

    # -- leaderboards -------------------------------------------------------------------------------
    async def test_weekly_board(self):
        leaderboard.add(self.db, leaderboard.ARENA, self.session.selected_guid, 3)
        self.send(wire.C_LB_DATA, struct.pack('<HB', 8, 0))
        r = PacketReader(await self.expect(wire.LB_DATA))
        self.assertEqual(r.u16(), 8)
        r.raw(2 + 48 + 80 + 3)
        left, n, m = r.u32(), r.u16(), r.u16()
        self.assertGreater(left, 0)
        self.assertEqual((n, m), (1, 0))
        self.assertEqual((r.u64(), r.u32(), r.str16()), (self.guid, 3, 'Hero'))
        self.send(wire.C_LB_INFO, struct.pack('<H', 8))
        self.assertEqual(await self.expect(wire.LB_INFO), struct.pack('<HI', 8, 3))
        self.send(wire.C_LB_TIME_LEFT, struct.pack('<HB', 5, 0))
        board, seconds = struct.unpack('<HI', await self.expect(wire.LB_TIME_LEFT))
        self.assertEqual(board, 5)
        self.assertLessEqual(seconds, leaderboard.WEEK)


if __name__ == '__main__':
    unittest.main()

"""Items and economy (workstream 5): Hero Emblems, account shop, Nick's shop, VIP, gift bag,
bank and split, gem sockets, lucky chests, black market, group loot rolls
and player trade."""
import asyncio
import random
import struct
import unittest

from ocserver import bank, black_market, economy, gems, group_loot, groups as gr, lotto, trade
from ocserver.protocol import character as ch
from ocserver.protocol.item import (BAG_START, BANK_START, GEM_BAG_START, build_item_object_create,
                                    default_sockets, socket_fields, storage_slot)
from ocserver.protocol.packet import PacketReader, PacketWriter
from test_gameplay import read_frame
from test_protocol import sample_logon
import test_quests as tq

EMBLEM, CONE, PLIERS = economy.HERO_EMBLEM, gems.DRILLING_CONE, gems.REMOVAL_PLIERS
SWORD, BREAD = 1103, 3000
ZIRCON, ZIRCON2 = 9969, 9979
CATALOG = {
    EMBLEM: {'1': 0, '2': 11, '5': 2, '25': 999},
    CONE: {'5': 5, '25': 99}, PLIERS: {'5': 5, '25': 99},
    SWORD: {'1': 2, '2': 1, '5': 3, '11': 13, '15': 10, '16': 5, '25': 1},
    BREAD: {'1': 0, '5': 1, '25': 20},
    ZIRCON: {'1': 3, '5': 2, '114': 1, '115': 1, '116': ZIRCON2, '25': 20},
    ZIRCON2: {'1': 3, '5': 3, '114': 2, '115': 1, '25': 20},
}


class LayoutTests(unittest.TestCase):
    def test_slots_and_sockets(self):
        self.assertTrue(storage_slot(BANK_START) and storage_slot(GEM_BAG_START) and storage_slot(464))
        self.assertFalse(storage_slot(20) or storage_slot(141) or storage_slot(465))
        self.assertEqual(socket_fields(None), [0] * 7)
        self.assertEqual(socket_fields([(1, 2), (0, 3), (ZIRCON, 1)]), [0, 1, 2, 0, 3, ZIRCON, 1])
        self.assertEqual(default_sockets(SWORD, CATALOG[SWORD]), [(0, (SWORD + i) % 3 + 1) for i in range(3)])   # all open
        self.assertIsNone(default_sockets(BREAD, CATALOG[BREAD]))
        body = build_item_object_create((4 << 32) | 1, SWORD, 1, BAG_START, raw=CATALOG[SWORD])
        self.assertEqual(struct.unpack_from('<7I', body, len(body) - 28), tuple(socket_fields(default_sockets(SWORD, CATALOG[SWORD]))))

    def test_account_shop_reply(self):
        body = economy.build_account_shop(7, 2, 1, 0, 0, 42, 'x' * 32)
        r = PacketReader(body)
        self.assertEqual([r.u32() for _ in range(6)], [1, 7, 2, 1, 0, 0])
        self.assertEqual((r.i32(), r.u32(), r.u32()), (42, 5, 1))
        self.assertEqual(len(r.str16()), 32)
        self.assertEqual((r.u32(), r.remaining()), (0, 0))

    def test_nick_merchandise_quote_trailer(self):
        tabs = [[(CONE, CATALOG[CONE], 5)], [], [], [(ZIRCON, CATALOG[ZIRCON], 3)]]
        body = economy.build_nick_merchandise(tabs, 4)
        self.assertEqual(struct.unpack_from('<I', body)[0], 4)
        trailer = body[-(16 + 2 * 44):]
        self.assertEqual(struct.unpack_from('<IIIi', trailer), (economy.NKP1, 3, 2, 4))
        self.assertEqual(struct.unpack_from('<11I', trailer, 16), (0, 0, CONE, 5, 1, 5, 1, 0, 0, 0, 0))
        self.assertEqual(struct.unpack_from('<11I', trailer, 60), (3, 0, ZIRCON, 5, 1, 3, 1, 0, 0, 0, 0))

    def test_trade_and_loot_layouts(self):
        self.assertEqual(trade.build_status(5, trade.S_LOCK, True), struct.pack('<QIB', 5, 4, 1))
        self.assertEqual(trade.build_status(5, trade.S_FAILED), struct.pack('<QII', 5, 6, 0))
        self.assertEqual(trade.build_status(5, trade.S_DONE), struct.pack('<QI', 5, 7))
        self.assertEqual(trade.parse_update(struct.pack('<QI6iB', 9, 300, 21, -1, -1, -1, -1, -1, 0)),
                         (9, 300, [21, -1, -1, -1, -1, -1]))
        start = group_loot.build_roll_start(0x1234, 2, SWORD, CATALOG[SWORD], 1)
        self.assertEqual(struct.unpack_from('<QIQI', start), (0x1234, 2, 0, 2))      # body slot = loot slot
        self.assertEqual(group_loot.build_allot_list(1, 0, [(7, 'Bo')]), struct.pack('<QIBQH', 1, 0, 1, 7, 2) + b'Bo')

    def test_bank_packet(self):
        self.assertEqual(bank.build_bank([12, 12, 24, 30], [(5, b'abc')]), struct.pack('<IIIQ', 24, 30, 1, 5) + b'abc')

    def test_bot_wants_better_wearable_gear_only(self):
        class B:
            klass, level = 1, 10
            worn = {}
        raw = dict(CATALOG[SWORD], **{'13': 0})
        bot = B()
        from ocserver import bot_brain
        if not bot_brain.wearable(raw, 1, 10):
            self.skipTest('sword fixture not wearable by the warrior rule')
        self.assertTrue(group_loot.bot_wants(bot, raw))
        from ocserver.protocol.item import equip_slot_for
        bot.worn = {equip_slot_for(raw, set()): (1, dict(raw, **{'15': 20}))}
        self.assertFalse(group_loot.bot_wants(bot, raw))                            # worse than worn
        self.assertFalse(group_loot.bot_wants(bot, CATALOG[BREAD]))


class EconomyFlowTests(tq.QuestFlowTests):
    items = list(CATALOG)
    test_offer_accept_kill_turn_in = None
    test_low_level_list_and_relog_restores_log = None

    async def asyncSetUp(self):
        await super().asyncSetUp()
        self.server.item_catalog = {e: dict(id=e, name=f'Item {e}', raw=raw) for e, raw in CATALOG.items()}
        self.hero = self.guid & 0xffffffff
        for row in self.db.list_items(self.hero):
            self.db.delete_bag_item(self.hero, row['guid'], row['slot'], row['count']) if BAG_START <= row['slot'] < 141 else None
        await self.frames()

    def bag(self, entry=None):
        return [r for r in self.db.list_items(self.hero) if entry is None or r['entry_id'] == entry]

    async def test_emblems_give_stacks_and_spend(self):
        self.assertEqual(economy.give(self.session, EMBLEM, 1000), 0)
        self.assertEqual(sorted(r['count'] for r in self.bag(EMBLEM)), [1, 999])
        self.assertEqual(economy.emblems(self.session), 1000)
        self.assertTrue(economy.spend_emblems(self.session, 3))
        self.assertFalse(economy.spend_emblems(self.session, 5000))
        self.assertEqual(economy.emblems(self.session), 997)

    async def test_account_shop_reports_emblems(self):
        economy.give(self.session, EMBLEM, 12)
        await self.frames()
        self.send(0x0070, PacketWriter().u32(1).u32(3).u32(2).u32(1).u32(0).str16('').bytes())
        body = dict(await self.frames())[0x0071]
        r = PacketReader(body)
        self.assertEqual([r.u32() for _ in range(6)], [1, 3, 2, 1, 0, 0])
        self.assertEqual(r.i32(), 12)

    async def test_nick_shop_open_and_buy_with_emblems(self):
        economy.give(self.session, EMBLEM, 10)
        await self.frames()
        self.send(0x0A57, struct.pack('<II', economy.NKP1, 3))
        body = dict(await self.frames())[0x0329]
        self.assertEqual(struct.unpack_from('<I', body)[0], 4)
        quote = self.session._economy.quote_id
        buy = struct.pack('<Q10I', 0, 0, 0, CONE, 1, economy.NKP1, 3, 5, 1, 5, quote)
        self.send(0x0325, buy)
        frames = dict(await self.frames())
        self.assertEqual(struct.unpack_from('<I', frames[0x0326])[0], 0x6000)
        self.assertEqual(economy.emblems(self.session), 5)
        self.assertEqual(len(self.bag(CONE)), 1)
        self.send(0x0325, struct.pack('<Q10I', 0, 0, 0, CONE, 1, economy.NKP1, 3, 5, 1, 4, quote))  # wrong price
        self.assertEqual(struct.unpack_from('<I', dict(await self.frames())[0x0326])[0], 0x6001)

    async def test_bank_move_open_and_split(self):
        await self.spawn_giver()
        item = self.db.add_item(self.hero, BREAD, 10)
        self.send(0x0313, struct.pack('<ii', item['slot'], BANK_START))
        frames = dict(await self.frames())
        self.assertEqual(struct.unpack_from('<QIQI', frames[0x0314]), (item['guid'], item['slot'], 0, BANK_START))
        self.send(0x030D, struct.pack('<Q', tq.GIVER))
        frames = dict(await self.frames())
        self.assertEqual(struct.unpack_from('<IIIQ', frames[0x030E]), (24, 24, 1, item['guid']))
        self.assertEqual(frames[0x030F], b'\x01')
        self.send(0x0322, struct.pack('<iQIi', BANK_START, item['guid'], 4, BANK_START + 1))
        frames = dict(await self.frames())
        self.assertEqual(struct.unpack_from('<IQI', frames[0x031C]), (BANK_START, item['guid'], 6))
        self.assertEqual(sorted((r['slot'], r['count']) for r in self.bag(BREAD)), [(BANK_START, 6), (BANK_START + 1, 4)])
        self.send(0x0313, struct.pack('<ii', BANK_START, BANK_START + 30))        # beyond the 24-slot bank
        self.assertNotIn(0x0314, dict(await self.frames()))
        self.send(0x0313, struct.pack('<ii', BANK_START, GEM_BAG_START))          # bread is no gem
        self.assertNotIn(0x0314, dict(await self.frames()))

    async def test_gem_sockets_unlock_embed_remove(self):
        """Owner's rule: every socket open, inlay and removal free."""
        sword = self.db.add_item(self.hero, SWORD, 1)
        colour = default_sockets(SWORD, CATALOG[SWORD])
        socket = next(i for i, (_s, c) in enumerate(colour) if c == 1) + 1
        gems.save(self.db, sword['guid'], [(1, c) for _s, c in colour])           # saved locked earlier
        self.game.npcs.set_money(1000)
        economy.give(self.session, ZIRCON, 1)
        await self.frames()
        self.assertEqual(gems.sockets_for(self.session, sword)[socket - 1], (0, 1))  # reads as open
        self.send(0x0A79, struct.pack('<II', sword['slot'], socket))
        self.assertEqual(dict(await self.frames())[0x0A7D], struct.pack('<III', 1, sword['slot'], socket))
        self.assertEqual(self.game.npcs.money(), 1000)                             # free
        gem = self.bag(ZIRCON)[0]
        self.send(0x0A7A, struct.pack('<III', sword['slot'], socket, gem['slot']))
        self.assertEqual(dict(await self.frames())[0x0A7E], struct.pack('<4I', 4, sword['slot'], socket, ZIRCON))
        self.assertEqual(self.bag(ZIRCON), [])
        self.assertEqual(gems.stored(self.db, sword['guid'])[socket - 1], (ZIRCON, 1))
        self.send(0x0A7B, struct.pack('<II', sword['slot'], socket))               # no pliers needed
        self.assertEqual(dict(await self.frames())[0x0A7F], struct.pack('<III', 10, sword['slot'], socket))
        self.assertEqual(len(self.bag(ZIRCON)), 1)
        self.assertEqual(self.game.npcs.money(), 1000)

    async def test_embedded_gems_count_and_one_legendary(self):
        sword = self.db.add_item(self.hero, SWORD, 1)
        colour = default_sockets(SWORD, CATALOG[SWORD])
        socket = next(i for i, (_s, c) in enumerate(colour) if c == 1) + 1
        raw = self.server.item_catalog[ZIRCON]['raw']
        self.server.item_catalog[ZIRCON]['raw'] = dict(raw, **{'28': 13, '29': 50})   # +50 Stamina
        stats = [s for s in gems.gem_stats(self.session, sword)]
        self.assertEqual(stats, [])
        sockets = list(colour)
        sockets[socket - 1] = (ZIRCON, 1)
        gems.save(self.db, sword['guid'], sockets)
        self.assertEqual(gems.gem_stats(self.session, sword), [(13, 50)])
        self.assertFalse(gems.is_legendary(raw))
        self.assertTrue(gems.is_legendary({'5': 6}))
        legend = dict(raw, **{'5': 6})
        self.server.item_catalog[ZIRCON]['raw'] = legend
        self.assertTrue(gems.of(self.session).legendary_worn(sword))                # in this item already
        other = self.db.add_item(self.hero, SWORD, 1)
        self.assertFalse(gems.of(self.session).legendary_worn(other))               # the sword is not worn

    async def test_gem_combine_takes_three(self):
        economy.give(self.session, ZIRCON, 4)
        await self.frames()
        self.session._gems = gems.Gems(self.session, rng=random.Random(1))
        self.session._gems.rng.random = lambda: 0.0                                # always succeeds
        self.send(0x0A7C, struct.pack('<II', self.bag(ZIRCON)[0]['slot'], 0))
        self.assertEqual(dict(await self.frames())[0x0A80], struct.pack('<I', 0))
        self.assertEqual(sum(r['count'] for r in self.bag(ZIRCON)), 1)
        self.assertEqual(len(self.bag(ZIRCON2)), 1)

    async def test_lucky_chest_free_then_emblems(self):
        self.server.item_catalog[SWORD]['raw'] = dict(CATALOG[SWORD], **{'5': 2, '16': 1})
        self.send(0x088D)
        body = dict(await self.frames())[0x088E]
        self.assertEqual(struct.unpack_from('<BIBIII', body), (1, 3, 1, 0, 5, 5))
        self.send(0x088F, struct.pack('<III', 0, 5, 0))                             # the free open
        body = dict(await self.frames())[0x0890]
        code, prize, count = struct.unpack_from('<III', body)
        self.assertEqual((code, count), (0x6000, 1))
        self.assertIn(prize, (SWORD, ZIRCON))                                       # level 1, quality 2
        self.assertEqual(len(self.bag(prize)), 1)
        self.send(0x088F, struct.pack('<III', 0, 5, 0))                             # used today
        self.assertEqual(struct.unpack_from('<I', dict(await self.frames())[0x0890])[0], lotto.NOT_CONSISTENT)
        self.send(0x088F, struct.pack('<III', 0, 5, 5))                             # 5 emblems, none
        self.assertEqual(struct.unpack_from('<I', dict(await self.frames())[0x0890])[0], lotto.NOT_ENOUGH)

    async def test_black_market_bid_and_outbid_refund(self):
        self.server.item_catalog[SWORD]['raw'] = dict(CATALOG[SWORD], **{'5': 5})
        self.send(0x0AA2)
        body = dict(await self.frames())[0x0AA3]
        self.assertEqual(struct.unpack_from('<BIBBBI', body), (0, SWORD, 0, 0, 0, 0))
        other = self.db.create_character(self.db.get_account('quests')['id'], 'Rival', 1, 1)
        day = black_market.today()
        with self.db._lock, self.db.conn:
            self.db.conn.execute("UPDATE black_market SET bid = 10, bidder_guid = ?, bidder_name = 'Rival' "
                                 "WHERE day = ? AND id = 0", (other['guid'], day))
        economy.give(self.session, EMBLEM, 20)
        await self.frames()
        self.send(0x0AA0, struct.pack('<BBIB', 0, 0, 10, 0))                        # must beat 10
        self.assertEqual(dict(await self.frames())[0x0AA1][0], 0)
        self.send(0x0AA0, struct.pack('<BBIB', 0, 0, 11, 0))
        self.assertEqual(dict(await self.frames())[0x0AA1], struct.pack('<BBBIB', 1, 0, 0, 11, 0))
        self.assertEqual(economy.emblems(self.session), 9)
        refund = self.db.list_mail(other['guid'])[0]
        self.assertIn(str(EMBLEM), refund['items'])
        black_market.of(self.session).settle(day + 1)
        self.assertEqual(self.db.list_mail(self.hero)[0]['subject'], 'You won the auction')

    async def test_team_allotment_roll_with_a_bot(self):
        class Bot(gr.Member):
            def __init__(self, guid):
                self.guid, self.name, self.klass, self.level, self.worn, self.shown = guid, 'Brannoc', 1, 10, {}, False
                self.master = None

            def same_place(self, other):
                return True
        groups = gr.Groups.of(self.server)
        group = gr.Group(gr.PlayerMember(self.session))
        groups.by_member[group.leader] = group
        bot = Bot(0x20a7e000001)
        group.members[bot.guid] = bot
        groups.by_member[bot.guid] = group
        group.loot_method, group.loot_quality = group_loot.TEAM, 3
        corpse = dict(pos=self.session.hero_pos, loot=dict(money=0, items=[SWORD, BREAD], counts=[1, 1], prefixes=[0, 0]))
        guid = 0x00f0000000000077
        self.game.corpses.corpses[guid] = corpse
        await self.frames()
        self.send(0x0300, struct.pack('<QB', guid, 1))
        frames = await self.frames()
        ops = [op for op, _ in frames]
        self.assertIn(0x0309, ops)                                                  # the sword is rolled
        self.send(0x0301, struct.pack('<Qi', guid, 0))                              # can't take it yet
        self.assertNotIn(0x0094, [op for op, _ in await self.frames()])
        self.send(0x030A, struct.pack('<QiB', guid, 0, 1))                          # want
        frames = await self.frames()
        self.assertIn(0x030B, [op for op, _ in frames])
        winner = corpse['loot']['items'][0] is None
        self.assertTrue(winner)
        groups.by_member.clear()


class TradeFlowTests(tq.QuestFlowTests):
    items = list(CATALOG)
    test_offer_accept_kill_turn_in = None
    test_low_level_list_and_relog_restores_log = None

    async def asyncSetUp(self):
        await super().asyncSetUp()
        self.server.item_catalog = {e: dict(id=e, name=f'Item {e}', raw=raw) for e, raw in CATALOG.items()}
        self.r2, self.w2 = await asyncio.open_connection('127.0.0.1', self.server.port)
        from ocserver.protocol.framing import C2SEncoder
        self.enc2 = C2SEncoder()
        self.send2(4, sample_logon('trader2').build())
        await read_frame(self.r2)
        self.send2(0x47, PacketWriter().str16('Bea').u8(1).u8(0).u16(0).raw(bytes(5)).bytes())
        await read_frame(self.r2)
        _, body = await read_frame(self.r2)
        r = PacketReader(body); r.u32(); self.guid2 = r.u64()
        self.send2(0x43, PacketWriter().u64(self.guid2).bytes())
        await read_frame(self.r2); await read_frame(self.r2)
        self.send2(0x4e)
        while (await read_frame(self.r2))[0] != 0x56:
            pass
        self.s2 = next(s for s in self.server.sessions if s is not self.session)
        if self.s2.gameplay.refresh_timer:
            self.s2.gameplay.refresh_timer.cancel()
        self.s2.hero_pos = self.session.hero_pos
        self.s2.map_id = self.session.map_id

    async def asyncTearDown(self):
        self.w2.close()
        await self.w2.wait_closed()
        await super().asyncTearDown()

    def send2(self, op, payload=b''):
        self.w2.write(self.enc2.encode(op, payload))

    async def frames2(self):
        self.send2(0x15, struct.pack('<I', 77))
        out = []
        while True:
            op, body = await read_frame(self.r2)
            if op == 0x16:
                return out
            out.append((op, body))

    async def test_request_offer_lock_and_swap(self):
        await self.frames(); await self.frames2()
        a, b = self.guid, self.guid2
        bread = self.db.add_item(self.guid & 0xffffffff, BREAD, 3)
        self.session.gm.set_fields({ch.F_MONEY: 500})
        self.send(0x0687, struct.pack('<QI', b, 1))
        await self.frames()
        self.assertIn((0x0685, struct.pack('<QI', a, 1)), await self.frames2())
        self.send2(0x0687, struct.pack('<QI', a, 2))
        self.assertIn((0x0685, struct.pack('<QI', b, 2)), await self.frames())
        await self.frames2()
        self.send(0x0688, struct.pack('<QI6iB', b, 200, bread['slot'], -1, -1, -1, -1, -1, 0))
        await self.frames()
        offer = dict(await self.frames2())[0x0686]
        self.assertEqual(struct.unpack_from('<QIII', offer), (a, 200, 1, 0))
        self.send(0x0687, struct.pack('<QIB', b, 4, 1))
        await self.frames()
        self.assertIn((0x0685, struct.pack('<QIB', a, 4, 1)), await self.frames2())
        self.send2(0x0687, struct.pack('<QIB', a, 4, 1))
        self.assertIn((0x0685, struct.pack('<QI', b, 7)), await self.frames())
        self.assertIn((0x0685, struct.pack('<QI', a, 7)), await self.frames2())
        self.assertEqual([r['entry_id'] for r in self.db.list_items(self.guid2 & 0xffffffff) if r['entry_id'] == BREAD], [BREAD])
        self.assertEqual(self.session.hero_fields[ch.F_MONEY], 300)
        self.assertEqual(self.s2.hero_fields[ch.F_MONEY], 200)


if __name__ == '__main__':
    unittest.main()

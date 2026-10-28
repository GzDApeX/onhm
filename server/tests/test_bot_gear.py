"""Giving gear to party bots through the trade window (bot_gear.py): the window opens on Trade,
the bot locks for gear it can wear and refuses the rest, wears it (stats, look), hands back what it
replaces, keeps it over logins, and gives it all back on reset."""
import struct
import unittest

from ocserver import bot_gear, bot_menu, bots
from ocserver.protocol import chat, npc as proto
from ocserver.protocol import item as it
from ocserver.protocol.packet import PacketWriter
import test_quests as tq

STA = 13


def armour(sub, inv, sta, level=1):
    return {'1': 4, '2': sub, '11': inv, '15': level, '5': 3, '28': STA, '29': sta, '3': 900}


HELM, HELM2, PLATE, STAFF, ORB, HIGH, STRONG = 7001, 7002, 7003, 7004, 7005, 7006, 7007
RAWS = {
    HELM: armour(1, 1, 20),
    HELM2: armour(1, 1, 24),
    PLATE: armour(4, 1, 30),                                  # plate: not for a mage
    STAFF: {'1': 2, '2': 10, '11': it.INV_TWO_HAND, '15': 1, '5': 3, '28': STA, '29': 15, '3': 900},
    ORB: armour(0, 0x13, 12),                                 # an off-hand item
    HIGH: dict(armour(1, 3, 40), **{'16': 60}),               # needs level 60
}


class BotGear(tq.QuestFlowTests):
    givers = []
    test_offer_accept_kill_turn_in = None
    test_low_level_list_and_relog_restores_log = None

    async def asyncSetUp(self):
        await super().asyncSetUp()
        for e, raw in RAWS.items():
            self.server.item_catalog[e] = dict(id=e, name=f'Gear {e}', raw=dict(raw))

    async def chat(self, text):
        self.send(0x420, PacketWriter().u32(3).u64(0).str16(text).str16('').bytes())
        return await self.frames()

    async def add(self, klass, name=None):
        await self.chat(f'.bot add {klass}' + (f' {name}' if name else ''))
        return bots.Bots.of(self.server).mine(self.session)[-1]

    def bag(self, *entries):
        return [self.db.add_item(self.session.selected_guid, e) for e in entries]

    def rows(self):
        return {r['guid']: r for r in self.db.list_items(self.session.selected_guid)}

    async def offer(self, bot, *rows, money=0):
        self.send(0x0687, PacketWriter().u64(bot.guid).u32(1).bytes())
        opened = await self.frames()
        self.assertIn((0x0685, struct.pack('<QI', bot.guid, 2)), opened)
        slots = [r['slot'] for r in rows] + [-1] * (6 - len(rows))
        self.send(0x0688, struct.pack('<QI6iB', bot.guid, money, *slots, 0))
        return await self.frames()

    @staticmethod
    def locked(frames, bot):
        locks = [b[12] for op, b in frames if op == 0x0685 and b[:12] == struct.pack('<QI', bot.guid, 4)]
        return bool(locks and locks[-1])

    @staticmethod
    def said(frames, bot):
        return [b for op, b in frames if op == 0x0421 and b[:8] == struct.pack('<Q', bot.guid)]

    async def lock(self, bot):
        self.send(0x0687, PacketWriter().u64(bot.guid).u32(4).u8(1).bytes())
        return await self.frames()

    # ---------------------------------------------------------------------------------------
    async def test_trade_opens_window_and_closing_it_untouched_opens_orders(self):
        elo = await self.add('mage', 'Elowen')
        self.send(0x0687, PacketWriter().u64(elo.guid).u32(1).bytes())
        frames = await self.frames()
        self.assertIn((0x0685, struct.pack('<QI', elo.guid, 2)), frames)
        self.assertNotIn(0x0517, [op for op, _ in frames])
        self.send(0x0687, PacketWriter().u64(elo.guid).u32(5).bytes())
        self.assertIn((0x0517, proto.build_gossip(elo.guid, bot_menu.ORDERS)), await self.frames())
        self.send(0x0518, PacketWriter().u64(elo.guid).u32(4).u32(2).u32(0).bytes())     # heal my friend: stay
        await self.frames()
        self.assertIsNotNone(elo.hold)

    async def test_give_wear_stats_look_and_hand_back_replaced(self):
        elo = await self.add('mage', 'Elowen')
        hp = elo.max_hp
        (helm,) = self.bag(HELM)
        frames = await self.offer(elo, helm)
        self.assertTrue(self.locked(frames, elo))
        frames = await self.lock(elo)
        self.assertIn((0x0685, struct.pack('<QI', elo.guid, 7)), frames)           # Trade Successful
        self.assertIn((0x009C, it.build_object_remove(helm['guid'])), frames)
        self.assertNotIn(helm['guid'], self.rows())
        self.assertEqual(elo.worn[0][0], HELM)
        self.assertEqual(elo.max_hp, hp - 40)            # its own pick was HELM2 (24 stamina): 4 less
        self.assertIn((0x0315, it.build_equip_appearance(elo.guid, elo.equipment())), frames)
        self.assertTrue(self.said(frames, elo))
        # a better helm: the first one comes back to the bag with its own guid
        (helm2,) = self.bag(HELM2)
        frames = await self.offer(elo, helm2)
        self.assertTrue(self.locked(frames, elo))
        self.assertTrue(any(op == 0x0686 and b[:8] == struct.pack('<Q', elo.guid) and len(b) > 16
                            for op, b in frames))                                   # shows what comes back
        frames = await self.lock(elo)
        self.assertEqual(elo.worn[0][0], HELM2)
        self.assertEqual(elo.max_hp, hp)
        self.assertEqual(self.rows()[helm['guid']]['entry_id'], HELM)
        self.assertTrue(any(op == 0x0094 and b[:8] == struct.pack('<Q', helm['guid']) for op, b in frames))

    async def test_refuses_what_it_cannot_wear(self):
        elo = await self.add('mage', 'Elowen')
        plate, high = self.bag(PLATE, HIGH)
        for row, why in ((plate, b'armour'), (high, b'level 60')):
            frames = await self.offer(elo, row)
            self.assertFalse(self.locked(frames, elo))
            self.assertTrue(any(why in b for b in self.said(frames, elo)), why)
            self.send(0x0687, PacketWriter().u64(elo.guid).u32(4).u8(1).bytes())       # hero locks anyway
            self.assertNotIn(0x0315, [op for op, _ in await self.frames()])
            self.send(0x0687, PacketWriter().u64(elo.guid).u32(5).bytes())
            await self.frames()
        self.assertIn(plate['guid'], self.rows())
        frames = await self.offer(elo, *self.bag(HELM), money=100)
        self.assertFalse(self.locked(frames, elo))                                 # no money

    async def test_two_hander_returns_the_given_off_hand(self):
        elo = await self.add('mage', 'Elowen')
        (orb,) = self.bag(ORB)
        await self.offer(elo, orb)
        await self.lock(elo)
        self.assertEqual(elo.worn[it.OFF_HAND_SLOT][0], ORB)
        (staff,) = self.bag(STAFF)
        frames = await self.offer(elo, staff)
        self.assertTrue(self.locked(frames, elo))
        await self.lock(elo)
        self.assertEqual(elo.worn[it.MAIN_HAND_SLOT][0], STAFF)
        self.assertNotIn(it.OFF_HAND_SLOT, elo.worn)
        self.assertIn(orb['guid'], self.rows())
        # both in one trade: the off hand is refused next to a two-hander
        self.assertEqual([r for r, _ in bot_gear.plan(elo, [orb, self.bag(STAFF)[0]])[2]], [orb])

    async def test_gifts_stick_over_a_new_bot_and_reset_gives_them_back(self):
        elo = await self.add('mage', 'Elowen')
        (helm,) = self.bag(HELM)
        await self.offer(elo, helm)
        await self.lock(elo)
        await self.chat('.bot remove all')
        again = await self.add('mage')                     # no name: the bot with the gifts comes back
        self.assertEqual(again.name, 'Elowen')
        self.assertEqual((again.race, again.gender, again.looks), (elo.race, elo.gender, elo.looks))
        self.assertEqual(again.worn[0][0], HELM)
        again.setup(again.level)                           # a map change rebuilds it
        self.assertEqual(again.worn[0][0], HELM)
        frames = await self.chat('.bot gear')
        self.assertTrue(any(b'Gear 7001' in b for _, b in frames))
        await self.chat('.bot gear Elowen reset')
        self.assertIn(helm['guid'], self.rows())
        self.assertNotEqual(again.worn.get(0, (0,))[0], HELM)
        self.assertEqual(bot_gear.given(self.db, self.session.selected_guid, 'Elowen'), {})

    async def test_class_menu_own_class_takes_gear_back_and_full_bag_mails(self):
        elo = await self.add('mage', 'Elowen')
        (helm,) = self.bag(HELM)
        await self.offer(elo, helm)
        await self.lock(elo)
        size = self.session.storage.sizes()[0]
        while self.db.next_free_slot(self.session.selected_guid) is not None and len(self.rows()) < size + 40:
            self.db.add_item(self.session.selected_guid, tq.BREAD)
        self.send(0x0406, PacketWriter().u32(1).u64(elo.guid).bytes())
        await self.frames()
        self.send(0x0518, PacketWriter().u64(elo.guid).u32(3).u32(2).u32(0).bytes())     # arcane: its own class
        frames = await self.frames()
        self.assertTrue(any(b'mail' in b for op, b in frames if op == 0x0421))
        self.assertEqual(bot_gear.given(self.db, self.session.selected_guid, 'Elowen'), {})
        mail = self.db.conn.execute('SELECT items FROM character_mail').fetchall()
        self.assertIn(f'[[{HELM}, 1]]', [m['items'] for m in mail])

    async def test_auto_pick_clearly_better_refuses(self):
        self.server.item_catalog[STRONG] = dict(id=STRONG, name='Strong', raw=armour(1, 1, 90))
        elo = await self.add('mage', 'Elowen')
        frames = await self.offer(elo, *self.bag(HELM))
        self.assertFalse(self.locked(frames, elo))
        self.assertTrue(any(b'much better' in b for b in self.said(frames, elo)))


if __name__ == '__main__':
    unittest.main()

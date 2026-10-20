"""Bag/bank sizes from storage_upgrade, bag upgrades (0x0310 -> 0x0311) and the bag's auto-sort
(0x032A -> 0x0314 swaps + 0x032B), storage.py."""
import struct
import unittest

from ocserver import storage
from ocserver.protocol.item import BAG_START, build_inventory_init, build_item_swap_slot
from ocserver.protocol import character as ch
import test_quests as tq

UPGRADES = [dict(id=4, type=0, kind=0, to=18, currency=0, price=100, **{'from': 12}),
            dict(id=5, type=0, kind=0, to=24, currency=0, price=30000, **{'from': 18}),
            dict(id=12, type=0, kind=0, to=66, currency=5, price=29, **{'from': 60}),
            dict(id=17, type=0, kind=1, to=18, currency=0, price=1000000, **{'from': 12}),
            dict(id=1, type=1, kind=0, to=36, currency=0, price=100000, **{'from': 24}),
            dict(id=28, type=1, kind=1, to=30, currency=0, price=1000000, **{'from': 24})]
SWORD, BREAD, ORE = 1103, 3000, 5192


class SizeTests(unittest.TestCase):
    def test_start_sizes_are_the_smallest_upgrade_sources(self):
        self.assertEqual(storage.start_sizes(UPGRADES), [12, 12, 24, 24])
        self.assertEqual(storage.start_sizes([]), [12, 12, 24, 24])

    def test_header_carries_the_four_sizes(self):
        hero = 0x20a00000001
        self.assertEqual(build_inventory_init(hero, (12, 12, 24, 24)),
                         struct.pack('<Q5I', hero, 12, 12, 24, 24, 0))


class StorageFlowTests(tq.QuestFlowTests):
    givers = []
    items = [SWORD, BREAD, ORE]
    test_offer_accept_kill_turn_in = None
    test_low_level_list_and_relog_restores_log = None

    async def asyncSetUp(self):
        await super().asyncSetUp()
        self.server.storage_upgrades = UPGRADES
        self.hero = self.guid & 0xffffffff

    def fresh(self):
        with self.db._lock:
            self.db.conn.execute("DELETE FROM character_storage")
            self.db.conn.commit()

    async def test_existing_items_are_never_hidden(self):
        self.fresh()
        for _ in range(14):
            self.db.add_item(self.hero, BREAD, 1)
        self.assertEqual(self.session.storage.sizes()[0], 18)     # 12 + one 6-slot step covers 14
        self.assertEqual(self.session.storage.sizes(), [18, 12, 24, 24])  # stored from then on

    async def test_new_items_stay_inside_the_bag(self):
        self.fresh()
        self.assertEqual(self.session.storage.sizes()[0], 12)
        for _ in range(12 - len(self.db.list_items(self.hero))):
            self.db.add_item(self.hero, BREAD, 1)
        with self.assertRaises(Exception):
            self.db.add_item(self.hero, BREAD, 1)                # bag full at 12

    async def test_upgrade_charges_money_and_answers(self):
        self.fresh()
        self.session.storage.sizes()
        self.game.npcs.set_money(250)
        await self.frames()
        self.send(0x310, struct.pack('<III', 0, 0, 18))
        frames = dict(await self.frames())
        self.assertEqual(frames[0x311], storage.build_upgrade_resp(0, 0, 18))
        self.assertEqual(self.game.npcs.money(), 150)
        self.assertEqual(self.session.storage.sizes()[0], 18)

    async def test_upgrade_refuses_wrong_steps_gems_and_poverty(self):
        self.fresh()
        self.session.storage.sizes()
        self.game.npcs.set_money(50)
        await self.frames()
        for request in ((0, 0, 18),      # 100 money, only 50
                        (0, 0, 24),      # skips the 18 step
                        (1, 1, 99)):     # no such row
            self.send(0x310, struct.pack('<III', *request))
            self.assertNotIn(0x311, dict(await self.frames()))
        self.assertEqual(self.session.storage.sizes(), [12, 12, 24, 24])

    async def test_rune_steps_take_hero_emblems(self):
        self.fresh()
        with self.db._lock:
            self.db.conn.execute("INSERT INTO character_storage VALUES (?, 60, 12, 24, 24)", (self.hero,))
            self.db.conn.commit()
        self.server.item_catalog[storage.HERO_EMBLEM] = dict(raw={})
        self.send(0x310, struct.pack('<III', 0, 0, 66))          # 29 runes -> 29 emblems
        self.assertNotIn(0x311, dict(await self.frames()))      # none in the bag yet
        self.db.add_item(self.hero, storage.HERO_EMBLEM, 30)
        self.send(0x310, struct.pack('<III', 0, 0, 66))
        self.assertEqual(dict(await self.frames())[0x311], storage.build_upgrade_resp(0, 0, 66))
        left = sum(r['count'] for r in self.db.list_items(self.hero) if r['entry_id'] == storage.HERO_EMBLEM)
        self.assertEqual(left, 1)

    async def test_sort_packs_the_bag_in_order(self):
        for row in self.db.list_items(self.hero):
            if row['slot'] >= BAG_START:
                self.db.delete_bag_item(self.hero, row['guid'], row['slot'], row['count'])
        self.server.item_catalog = {SWORD: dict(raw={'1': 2, '2': 7}), BREAD: dict(raw={'1': 0}),
                                    ORE: dict(raw={'1': 7})}
        ore = self.db.add_item(self.hero, ORE, 3)
        bread = self.db.add_item(self.hero, BREAD, 5)
        sword = self.db.add_item(self.hero, SWORD, 1)
        self.db.move_item(self.hero, ore['guid'], BAG_START + 5)     # gaps and the wrong order
        self.db.move_item(self.hero, sword['guid'], BAG_START + 9)
        self.send(0x32a, b'\x01')
        frames = await self.frames()
        self.assertEqual(frames[-1], (0x32b, b'\x01'))
        slots = {r['entry_id']: r['slot'] for r in self.db.list_items(self.hero) if r['slot'] >= BAG_START}
        self.assertEqual(slots, {BREAD: BAG_START, SWORD: BAG_START + 1, ORE: BAG_START + 2})
        self.assertTrue(all(op == 0x314 for op, _ in frames[:-1]))
        # Replaying the swaps on the old layout gives the new one (what the client does).
        layout = {}
        for row in (bread, ore, sword):
            layout[{bread['guid']: bread['slot'], ore['guid']: BAG_START + 5, sword['guid']: BAG_START + 9}[row['guid']]] = row['guid']
        for _, body in frames[:-1]:
            a, sa, b, sb = struct.unpack('<QIQI', body)
            self.assertEqual(layout.get(sa), a)
            self.assertEqual(layout.get(sb, 0), b)
            layout[sb] = a
            if b:
                layout[sa] = b
            else:
                del layout[sa]
        self.assertEqual(layout, {BAG_START: bread['guid'], BAG_START + 1: sword['guid'], BAG_START + 2: ore['guid']})


if __name__ == '__main__':
    unittest.main()

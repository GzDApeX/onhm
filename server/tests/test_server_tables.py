"""The APK's server-side tables (server_tables.py, game_data.build_server_tables): loot, start
kits, patrol routes and quest phasing."""
import json
import math
import random
import struct
import unittest
from pathlib import Path

from ocserver import combat, hero_stats, loot, server_tables as st
from ocserver.protocol import character
from ocserver.protocol import item as it
import test_combat as tc
import test_gameplay as tg

CATALOG = Path(__file__).resolve().parents[1] / 'data/catalog'
APK = Path(__file__).resolve().parents[3] / 'apk-2.5.1/assets/ocdata/tables.bin'
IOS = next((p for p in (tg.spawner.ASSETS, Path(__file__).resolve().parents[3]
                        / 'playcover-apps/org.onhm.client.publicb.mobile.app/ONHMAssets')
            if (p / 'tables.bin').exists()), None)


class Rolls:
    """random stand-in: `random` returns the queued values in turn, randint the low end."""
    def __init__(self, *values):
        self.values = list(values)

    def random(self):
        return self.values.pop(0) if self.values else 0.99

    def randint(self, a, b):
        return a


def feature(items, drops=(0, 0), levels=(0, 0), money=(0, 0)):
    return dict(name='t', levels=list(levels), drops=list(drops), money=list(money), items=items)


class LootRollTests(unittest.TestCase):
    def test_each_item_rolls_its_own_percent_chance_and_count(self):
        f = feature([[10, 50.0, 2, 5], [11, 5.0, 1, 1]])
        self.assertEqual(st.roll_feature(f, Rolls(0.49, 0.06)), [(10, 2)])   # 49 < 50, 6 >= 5
        self.assertEqual(st.roll_feature(f, Rolls(0.5, 0.04)), [(11, 1)])

    def test_drop_limits_top_up_and_cap(self):
        f = feature([[10, 23.0, 1, 1], [11, 5.0, 1, 1]], drops=(1, 2))      # "Beast_1"
        self.assertEqual(st.roll_feature(f, Rolls(0.9, 0.9, 0.0)), [(10, 1)])   # topped up: weighted
        self.assertEqual(st.roll_feature(f, Rolls(0.9, 0.9, 0.9)), [(11, 1)])
        capped = feature([[10, 100.0, 1, 1], [11, 100.0, 1, 1], [12, 100.0, 1, 1]], drops=(0, 1))
        self.assertEqual(len(st.roll_feature(capped, Rolls(0, 0, 0, 0.0))), 1)

    def test_filtered_quest_items_never_drop(self):
        f = feature([[10, 100.0, 1, 1], [11, 100.0, 1, 1]], drops=(2, 2))
        self.assertEqual(st.roll_feature(f, Rolls(0, 0), allowed=lambda e: e != 11), [(10, 1)])

    def test_features_apply_inside_their_level_range(self):
        tables = dict(loot=dict(creature={'757': [1, 2, 3]}), loot_features={
            '1': feature([], levels=(1, 2)), '2': feature([], levels=(3, 4)), '3': feature([])})
        self.assertEqual(len(st.creature_features(tables, 757, 2)), 2)       # 1~2 and any-level
        self.assertEqual(len(st.creature_features(tables, 757, 3)), 2)       # 3~4 and any-level
        self.assertEqual(st.creature_features(tables, 999, 3), [])

    def test_table_loot_money_from_creature_proto_and_fallback(self):
        tables = dict(loot=dict(creature={'757': [1]}),
                      loot_features={'1': feature([[5199, 100.0, 1, 2], [404, 100.0, 1, 1]])})
        template = dict(id=757, raw={'14': 2, '15': 3})
        money, items = loot.roll_table_loot(tables, template, 2, {5199: {}}, Rolls(0, 0))
        self.assertEqual((money, items), (2, [(5199, 1)]))       # 404 is not in the client catalog
        self.assertIsNone(loot.roll_table_loot(tables, dict(id=1, raw={}), 2, {}, Rolls()))
        self.assertIsNone(loot.roll_money(dict(raw={'14': 0, '15': 0})))


class RuleTests(unittest.TestCase):
    def test_visible_if_quest_after_and_until(self):
        tables = dict(visible_if_quest={'3158': [833, 843], '3273': [0, 833]})
        self.assertFalse(st.visible(tables, 3158, set()))
        self.assertTrue(st.visible(tables, 3158, {833}))
        self.assertFalse(st.visible(tables, 3158, {833, 843}))
        self.assertTrue(st.visible(tables, 3273, set()))
        self.assertFalse(st.visible(tables, 3273, {833}))
        self.assertTrue(st.visible(tables, 1, {833}))

    def test_route_points_and_pause_seconds(self):
        tables = dict(routes={'25': dict(map=1, loop=True, points=[[1, 2, 3, 6000], [4, 5, 6, 0]])})
        self.assertEqual(st.route(tables, 25, 1), ([(1, 2, 3, 6.0), (4, 5, 6, 0.0)], True))
        self.assertIsNone(st.route(tables, 25, 2))          # other map
        self.assertIsNone(st.route(tables, 0, 1))

    def test_next_point_loops_or_turns_back(self):
        mob = dict(patrol_i=2)
        combat.CreatureAI._next_point(mob, 3, True)
        self.assertEqual(mob['patrol_i'], 0)
        mob = dict(patrol_i=2)
        combat.CreatureAI._next_point(mob, 3, False)
        self.assertEqual((mob['patrol_i'], mob['patrol_dir']), (1, -1))
        combat.CreatureAI._next_point(mob, 3, False)
        combat.CreatureAI._next_point(mob, 3, False)
        self.assertEqual((mob['patrol_i'], mob['patrol_dir']), (1, 1))

    def test_start_stats_replace_the_inferred_level_1_base(self):
        self.assertEqual(hero_stats.base_primary(1, 1, [20, 15, 20, 10]), [20, 15, 20, 10])
        self.assertEqual(hero_stats.base_primary(1, 2, [20, 15, 20, 10]), [23, 16, 22, 10])  # [I] gains
        self.assertEqual(hero_stats.base_primary(1, 1), [20, 14, 18, 8])


@unittest.skipUnless((CATALOG / 'server_tables.json').exists(), 'server_tables.json absent')
class ExtractedDataTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.t = json.loads((CATALOG / 'server_tables.json').read_text())

    def test_timber_wolf_loot_by_level(self):
        names = {f['name'] for f in st.creature_features(self.t, 757, 2)}
        self.assertTrue({'1~2', 'Beast_1', 'Wolf'} <= names)
        self.assertNotIn('3~4', names)
        self.assertIn('3~4', {f['name'] for f in st.creature_features(self.t, 757, 3)})
        bear = {f['name']: f for f in st.creature_features(self.t, 795, 6)}     # Small Brown Bear
        self.assertEqual(bear['Leather']['items'], [[5199, 30.0, 1, 2]])          # Poor Fur 30% x1..2

    def test_start_kit_human_warrior(self):
        kit = st.player_create(self.t, 0, 1)
        self.assertEqual((kit['map'], kit['stats']), (1, [20, 15, 20, 10]))
        self.assertAlmostEqual(kit['pos'][2], 56.75)
        self.assertIn([1103, 1], kit['items'])                    # Dull Blade
        self.assertIn([3000, 20], kit['items'])                   # 20 Dinner Bread
        self.assertEqual(kit['bars'], [[0, 5], [1, 10258]])        # Auto Attack, Swift Strike
        self.assertEqual(st.player_create(self.t, 2, 1)['map'], 7)    # Orcs start in West Land

    def test_routes_and_phasing(self):
        mercenary = self.t['routes']['288']               # Mercenary spawn 765, High Forest
        self.assertTrue(mercenary['loop'])
        self.assertEqual((mercenary['map'], len(mercenary['points'])), (1, 5))
        self.assertEqual(self.t['visible_if_quest']['3158'], [833, 843])
        self.assertEqual(self.t['subnames']['4'], 'Sheriff')

    @unittest.skipUnless(APK.exists() and IOS, 'APK or iOS tables absent')
    def test_extraction_reproduces_the_file(self):
        from ocserver.game_data import build_server_tables
        self.assertEqual(json.loads(json.dumps(build_server_tables(APK, IOS))), self.t)


class StartKitFlowTests(unittest.IsolatedAsyncioTestCase):
    """A character created with a playercreateinfo row gets its position, gear, spells and bars."""
    server_tables = dict(st.EMPTY, player_create={'0/1': dict(
        map=1, pos=[1.8, 7.0, 56.75], facing=3.13, stats=[20, 15, 20, 10],
        items=[[9, 1], [3, 5]], spells=[5235], bars=[[1, 5235]])})
    catalog = {3: dict(id=3, name='Potion', raw={'3': 3}),
               9: dict(id=9, name='Dull Blade', raw={'1': 2, '11': 0xB})}
    asyncSetUp = tg.GameplayFlowTests.asyncSetUp
    asyncTearDown = tg.GameplayFlowTests.asyncTearDown
    send = tg.GameplayFlowTests.send

    async def test_new_character_gets_the_start_kit(self):
        hero = self.guid & 0xffffffff
        row = self.db.get_character(hero)
        self.assertEqual((row['map_id'], round(row['x'], 2), row['z']), (1, 1.8, 56.75))
        self.assertEqual(self.session.hero_pos, (row['x'], row['y'], row['z']))
        items = {r['entry_id']: (r['slot'], r['count']) for r in self.db.list_items(hero)}
        self.assertEqual(items[9], (13, 1))                       # worn in the main hand
        self.assertTrue(it.BAG_START <= items[3][0] < it.BAG_END and items[3][1] == 5)
        self.assertIn(5235, self.db.character_spells(hero, 1))
        self.assertEqual(self.db.character_actions(hero)[1], (5235, 0, 0))
        stats = self.session._hero_stats()
        self.assertEqual(stats['attributes'][hero_stats.STAMINA], 20)


class PatrolAndPhaseTests(tc.CreatureCombatTests):
    """Reuses the combat fixture (logged-in hero, ticks driven by hand) without its tests."""

    async def spawn(self, route=25, offset=20):
        self.game = self.session.gameplay
        self.ai = self.game.combat
        self.ai.reset()
        x, y, z = self.session.hero_pos
        self.point = (x + offset, y, z)
        self.legs = [(x + offset + 5, y, z, 0.0), (x + offset + 5, y, z + 5, 2.0)]
        self.game.tables = dict(st.EMPTY, routes={'25': dict(
            map=self.session.map_id, loop=True, points=[list(p[:3]) + [p[3] * 1000] for p in self.legs])})
        self.game.spawns = [dict(id=12, entry=7, map=self.session.map_id, x=self.point[0], y=y, z=z,
                                 facing=0, move=0, wander=4.0, route=route)]
        if self.game.refresh_timer:
            self.game.refresh_timer.cancel()
        self.game.refresh()
        self.game.refresh_timer.cancel()
        await self.frames()
        return (0x40a << 32) | 12

    async def test_creature_walks_its_route_in_order(self):
        guid = await self.spawn()
        mob = self.game.creatures[guid]
        self.assertEqual(mob['patrol'][1], True)
        self.ai.tick()
        [(op, body)] = await self.frames()
        self.assertEqual(op, 0x96)
        self.assertEqual(struct.unpack_from('<3f', body, 39), tuple(map(lambda v: struct.unpack('<f', struct.pack('<f', v))[0], self.legs[0][:3])))
        for _ in range(5):
            self.ai.tick(0.5)                          # 5 units at 2.5/s: arrives, no pause at point 0
        self.assertEqual(mob['pos'], self.legs[0][:3])
        self.assertEqual(mob['patrol_i'], 1)
        await self.frames()
        self.ai.tick()
        [(op, body)] = await self.frames()
        self.assertAlmostEqual(struct.unpack_from('<3f', body, 39)[2], self.legs[1][2], places=4)
        for _ in range(5):
            self.ai.tick(0.5)
        self.assertEqual(mob['patrol_i'], 0)           # loops back to the first point...
        self.assertIsNone(mob['roam_to'])
        self.ai.tick()
        self.assertEqual(await self.frames(), [])      # ...after the 2 s pause at point 1

    async def test_pulled_patrol_leashes_from_where_it_was_pulled(self):
        guid = await self.spawn()
        mob = self.game.creatures[guid]
        mob['pos'] = self.legs[1][:3]
        self.game.hit(5233, guid, 5)
        self.assertEqual(mob['pulled_at'], self.legs[1][:3])
        self.assertEqual(mob['home'], self.point)
        await self.frames()

    async def test_spawn_without_route_data_stands_still(self):
        guid = await self.spawn(route=99)
        self.assertIsNone(self.game.creatures[guid]['patrol'])
        self.ai.tick()
        self.assertEqual(await self.frames(), [])

    async def test_quest_phased_creature_hides_once_its_quest_is_done(self):
        guid = await self.spawn(route=0)
        self.game.tables['visible_if_quest'] = {'7': [0, 99]}
        self.game.quests.load()
        self.game.refresh()
        self.game.refresh_timer.cancel()
        self.assertIn(guid, self.game.creatures)
        await self.frames()
        self.game.quests.done.add(99)
        self.game.refresh()
        self.game.refresh_timer.cancel()
        self.assertNotIn(guid, self.game.creatures)
        self.assertIn(0x9c, [op for op, _ in await self.frames()])
        self.game.tables['visible_if_quest'] = {'7': [99, 0]}
        self.game.refresh()
        self.game.refresh_timer.cancel()
        self.assertIn(guid, self.game.creatures)       # the after-quest copy shows
        await self.frames()


if __name__ == '__main__':
    unittest.main()

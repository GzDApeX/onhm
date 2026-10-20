"""Gather nodes (gathering.py, protocol/staticobject.py): exact bytes for the static object create
and state packets, the gather data built from the client and APK tables, the shared node field
(zone pools on the real Ore_Point positions) and the world flow of gathering a Bronze Metal node."""
import asyncio
import math
import random
import struct
import unittest
from unittest import mock

from ocserver import gathering
from ocserver.gathering import GATHER_MINE, GATHER_SPELLS, POINT_GUID_BASE, NodeField
from ocserver.protocol import loot, spell, staticobject as so, world
from ocserver.protocol.item import build_inventory_init, build_item_object_create, build_object_remove
from ocserver.protocol.packet import PacketWriter
import test_item_spawner as spawner
import test_quests as tq
from test_server_tables import CATALOG

FOUNDRY = 1394
BRONZE, MARCASITE = 5192, 5193
NODE = 0x0000001200000001
BRONZE_METAL, MARCASITE_ORE = 132, 167
KINDS = {BRONZE_METAL: dict(name='Bronze Metal', type=1, display=132, spell=GATHER_MINE, respawn=120, range_cm=300),
         MARCASITE_ORE: dict(name='Marcasite', type=1, display=167, spell=GATHER_MINE, respawn=120, range_cm=300)}
LOOT = dict(loot=dict(object={'132': [288], '167': [289]}),
            loot_features={'288': dict(name='qingtong', levels=[1, 60], drops=[1, 1], money=[0, 0],
                                       items=[[BRONZE, 100.0, 2, 4]]),
                           '289': dict(name='', levels=[1, 60], drops=[1, 1], money=[0, 0],
                                       items=[[MARCASITE, 100.0, 2, 3]])})


def tables(points, max_up=2, pool=((BRONZE_METAL, 1),)):
    """A one-zone gather table (zone 71 on map 1) over `points` [(id, x, y, z)]."""
    return dict(LOOT, gather=dict(
        kinds={str(k): v for k, v in KINDS.items()},
        zones={'71': dict(map=1, max=max_up, pool=[list(p) for p in pool])},
        points=[[pid, 1, 71, x, y, z, 0.0] for pid, x, y, z in points]))


class StaticObjectBytesTests(unittest.TestCase):
    def test_bronze_node_create(self):
        # [C] HandleObjectCreate @0x100024140 (u64 guid, high word 0x12), then
        # LocatableObject::LoadFromCreatePacket @0x100122cc4 and StaticObject::LoadFromCreatePacket
        # @0x100145c68 (field order in protocol/staticobject.py).
        body = so.build_static_object_create(NODE, 132, 132, 1, (1.0, 2.0, 3.0), so.TYPE_CAST, GATHER_MINE,
                                             range_cm=300)
        self.assertEqual(body.hex(), ''.join((
            '0100000012000000',                           # guid
            '01000000', '0000000000000000',               # map, u64 [U]
            '0000803f' '00000040' '00004040',             # x, y, z
            '00000000' '00000000' '0000803f',             # direction
            '00000000',                                   # unit state +0xb8
            '84000000', '84000000',                       # entry 132, display 132
            '01000000', '02000000', '01',                 # type 1, spell 2 Gather Mine, interactive
            '00000000', '2c010000', '00000000',           # +0x680 [U], range 300 cm, gossip menu
            '01000000', '00000000', '00',                 # model variant, state closed, no physics
            '0000803f' '0000803f' '0000803f')))           # scale
        self.assertEqual(len(body), 98)

    def test_rejects_non_static_guids(self):
        with self.assertRaises(ValueError):
            so.build_static_object_create(0x40a00000001, 132, 132, 1, (0, 0, 0), 1, 2)
        with self.assertRaises(ValueError):
            so.build_static_object_create(NODE, 132, 132, 1, (float('nan'), 0, 0), 1, 2)

    def test_so_update_state(self):
        # [C] HandleSOUpdateState @0x100024594: u64 guid, u32 state, u8 physics change, u8 register.
        self.assertEqual(so.build_so_update_state(NODE, so.STATE_OPENED).hex(),
                         '0100000012000000' '01000000' '00' '00')


@unittest.skipUnless((CATALOG / 'server_tables.json').exists(), 'server_tables.json absent')
class GatherDataTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        import json
        cls.t = json.loads((CATALOG / 'server_tables.json').read_text())
        cls.g = cls.t['gather']

    def test_every_ore_point_sits_in_a_pooled_zone(self):
        self.assertEqual(len(self.g['points']), 1411)
        self.assertTrue(all(str(p[2]) in self.g['zones'] for p in self.g['points']))
        tear_coast = self.g['zones']['71']
        self.assertEqual((tear_coast['map'], tear_coast['max'], tear_coast['pool']), (1, 80, [[132, 21], [167, 49]]))
        self.assertEqual(sum(1 for p in self.g['points'] if p[2] == 71), 215)

    def test_bronze_metal_yields_bronze_mineral_only(self):
        self.assertEqual(self.g['kinds']['132'], KINDS[BRONZE_METAL])
        for seed in range(20):
            loot_lines = gathering.roll_node_loot(self.t, BRONZE_METAL, random.Random(seed))
            self.assertEqual(len(loot_lines), 1)
            self.assertEqual(loot_lines[0][0], BRONZE)
            self.assertTrue(2 <= loot_lines[0][1] <= 4)

    def test_pooled_kinds_all_have_loot(self):
        for entry in self.g['kinds']:
            self.assertIn(entry, self.t['loot']['object'])


@unittest.skipUnless(spawner.ASSETS.exists(), 'game assets absent')
class GatherClientDataTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        from ocserver.assets import parse_ftable, read_gbmp_zip_entry
        def table(name):
            rows = parse_ftable(read_gbmp_zip_entry(spawner.ASSETS / 'tables.bin', f'tables/{name}.tbl'))[1]
            return {r['id']: r for r in rows}
        cls.proto, cls.display = table('staticobject_proto'), table('staticobject_displayinfo')
        cls.names, cls.spells, cls.effects = table('String_StaticObject_en'), table('spell_new'), table('spell_effect')

    def test_bronze_metal_matches_the_client_tables(self):
        info, row = KINDS[BRONZE_METAL], self.proto[BRONZE_METAL]
        self.assertEqual((row['1'], row['3'], row['12'], row['16'], row['17']),
                         (info['type'], info['display'], info['spell'], info['respawn'], info['range_cm']))
        self.assertEqual(self.names[row['4']]['1'], 'Bronze Metal')
        self.assertTrue(self.display[info['display']]['1'].endswith('ore_main01_d.bdae'))

    def test_gather_spells_open_static_objects(self):
        for entry, info in GATHER_SPELLS.items():
            row = self.spells[entry]
            self.assertEqual((row['16'], row['26']), (info['cast'], info['visual']))
            self.assertAlmostEqual(row['21'], info['range'], places=5)
            # [C] LootPrizeRouting::SpellRequested @0x10004b7d0 needs an immediate effect of type 5.
            effect = self.effects[row['33']]
            self.assertEqual((effect['6'], effect['7']), (0, so.EFFECT_OPEN_STATIC_OBJECT))


class NodeFieldTests(unittest.TestCase):
    def test_zone_keeps_its_count_up_on_its_own_points(self):
        field = NodeField(tables([(i, i * 10.0, 0.0, 0.0) for i in range(1, 6)], max_up=2), random.Random(1))
        self.assertEqual(len(field.active), 2)
        node = next(iter(field.active.values()))
        self.assertEqual(node['guid'], so.static_guid(POINT_GUID_BASE + node['point']))
        self.assertEqual(node['pos'], (node['point'] * 10.0, 0.0, 0.0))     # exactly on its point
        field.deplete(node, now=100)
        field.tick(100 + gathering.DEPLETED_SECONDS)
        self.assertEqual(len(field.active), 1)                            # gone, not yet regrown
        field.tick(100 + KINDS[BRONZE_METAL]['respawn'])
        self.assertEqual(len(field.active), 2)

    def test_pool_weights_pick_the_kind(self):
        field = NodeField(tables([(i, 0.0, 0.0, float(i)) for i in range(1, 2001)], max_up=1000,
                                 pool=((BRONZE_METAL, 21), (MARCASITE_ORE, 49))), random.Random(2))
        share = sum(n['entry'] == BRONZE_METAL for n in field.active.values()) / len(field.active)
        self.assertAlmostEqual(share, 0.3, delta=0.05)

    def test_never_more_than_the_points(self):
        field = NodeField(tables([(1, 0.0, 0.0, 0.0)], max_up=80), random.Random(3))
        self.assertEqual(len(field.active), 1)


class GatherFlowTests(tq.QuestFlowTests):
    givers = []
    items = [BRONZE, MARCASITE]
    test_offer_accept_kill_turn_in = None
    test_low_level_list_and_relog_restores_log = None

    def use_points(self, points, **kw):
        self.server.server_tables = tables(points, **kw)
        self.server.gather_field = NodeField(self.server.server_tables, random.Random(5))
        return self.server.gather_field

    async def chat(self, text):
        self.send(0x420, PacketWriter().u32(3).u64(0).str16(text).str16('').bytes())
        return await self.frames()

    async def gather(self, node):
        self.send(0x247, struct.pack('<IQ', GATHER_MINE, node))
        await asyncio.sleep(0.1)
        return await self.frames()

    async def test_heroes_see_the_point_nodes_near_them(self):
        x, y, z = self.session.hero_pos
        self.assertEqual(self.session.map_id, 1)
        self.use_points([(901, x + 5, y, z), (902, x + 5000, y, z)])
        self.game.gathering.refresh()
        guid = so.static_guid(POINT_GUID_BASE + 901)
        self.assertEqual(await self.frames(), [(0x94, so.build_static_object_create(
            guid, BRONZE_METAL, 132, 1, (x + 5, y, z), 1, GATHER_MINE, range_cm=300))])
        self.game.gathering.refresh()
        self.assertEqual(await self.frames(), [])                        # shown once, the far one never

    @mock.patch.dict(GATHER_SPELLS, {GATHER_MINE: dict(GATHER_SPELLS[GATHER_MINE], cast=10)})
    @mock.patch.object(gathering, 'DEPLETED_SECONDS', 0.25)
    async def test_hero_gathers_a_point_node_into_the_bag(self):
        hero = self.guid & 0xffffffff
        x, y, z = self.session.hero_pos
        field = self.use_points([(901, x + 2, y, z)])
        self.game.gathering.refresh()
        await self.frames()
        node = so.static_guid(POINT_GUID_BASE + 901)
        point = (x + 2, y, z)

        # No profession needed (every hero has Gathering); without one the skill stays.
        self.game.gathering.rng = random.Random(3)
        expected = gathering.roll_node_loot(self.server.server_tables, BRONZE_METAL, random.Random(3))
        frames = await self.gather(node)
        catalog = self.server.item_catalog
        self.assertEqual(frames, [
            (0x24a, spell.build_spell_start(self.guid, GATHER_MINE, 10, 12, node, point)),
            (0x24b, spell.build_spell_go(self.guid, GATHER_MINE, 12, node, point)),
            (0x304, loot.build_loot_prizes(node, 0, [(e, catalog[e]['raw'], n) for e, n in expected]))])
        self.assertEqual([e for e, _ in expected], [BRONZE])

        # Picking the stack: it lands in the bag (0x0094) and leaves the window (0x0302), and the
        # emptied node turns "opened" (0x009F state 1).
        self.send(0x301, struct.pack('<Qi', node, 0))
        frames = await self.frames()
        bronze = next(r for r in self.db.list_items(hero) if r['entry_id'] == BRONZE)
        self.assertEqual(bronze['count'], expected[0][1])
        self.assertEqual(frames, [(0xac8, build_inventory_init(self.guid, self.session.storage.sizes())),
                                  (0x94, build_item_object_create(bronze['guid'], BRONZE, expected[0][1], bronze['slot'],
                                                                  raw=catalog[BRONZE]['raw'])),
                                  (0x302, loot.build_loot_item_remove(node, 0, self.guid)),
                                  (0x9f, so.build_so_update_state(node, so.STATE_OPENED))])
        self.assertEqual(await self.gather(node), [(0x251, spell.build_spell_failed(self.guid, GATHER_MINE, 0x8002))])

        # It leaves after DEPLETED_SECONDS and the shared field frees the point.
        await asyncio.sleep(0.3)
        self.assertEqual(await self.frames(), [(0x9c, build_object_remove(node))])
        field.tick(self.server.loop.time())
        self.assertEqual(field.active, {})
        self.assertEqual(len(field.pending), 1)

    @mock.patch.dict(GATHER_SPELLS, {GATHER_MINE: dict(GATHER_SPELLS[GATHER_MINE], cast=10)})
    async def test_profession_skill_rises_with_a_profession(self):
        self.use_points([])
        self.db.learn_spell(self.guid & 0xffffffff, FOUNDRY)
        frames = await self.chat('.node ore')
        node = struct.unpack_from('<Q', next(body for op, body in frames if op == 0x94))[0]
        self.assertEqual(node, NODE)
        frames = await self.gather(node)
        self.assertIn((0x9e, world.build_value_update(self.guid, {77: 10})), frames)   # skill 0 -> 10 [I]

    async def test_out_of_range_and_wrong_spell(self):
        self.use_points([])
        x, y, z = self.session.hero_pos
        node = self.game.gathering.add_node(BRONZE_METAL, (x + 30, y, z))
        await self.frames()
        self.assertEqual(await self.gather(node), [(0x251, spell.build_spell_failed(self.guid, GATHER_MINE, 0x800a))])
        self.send(0x247, struct.pack('<IQ', 1, node))           # Gather Normal at an ore node
        self.assertEqual(await self.frames(), [(0x251, spell.build_spell_failed(self.guid, 1, 0x8002))])

    async def test_leatherworkers_get_poor_fur_from_beasts(self):
        from ocserver.loot import FUR
        rng = mock.Mock(randint=lambda a, b: a, random=lambda: 0.0, choice=lambda seq: seq[0])
        self.game.corpses.rng = rng
        await self.kill_wolf()
        self.assertNotIn(FUR, next(iter(self.game.corpses.corpses.values()))['loot']['items'])
        self.game.corpses.reset()
        self.db.learn_spell(self.guid & 0xffffffff, 1393)
        self.game.combat.hero_dead = False
        await self.kill_wolf()
        self.assertEqual(next(iter(self.game.corpses.corpses.values()))['loot']['items'], [FUR])


if __name__ == '__main__':
    unittest.main()

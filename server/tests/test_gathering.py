"""Gather nodes (gathering.py, protocol/staticobject.py): exact bytes for the static object create
and state packets, the client data behind the node kinds, and the world flow of a Primary Foundry
hero gathering a Bronze Metal node into the bag."""
import asyncio
import math
import random
import struct
import unittest
from unittest import mock

from ocserver import gathering
from ocserver.gathering import KINDS, GATHER_MINE, GATHER_SPELLS
from ocserver.protocol import loot, spell, staticobject as so, world
from ocserver.protocol.item import build_inventory_init, build_item_object_create, build_object_remove
from ocserver.protocol.packet import PacketWriter
import test_item_spawner as spawner
import test_quests as tq

FOUNDRY, GARMENT = 1394, 1392
BRONZE, FLUX, GRENADINE = 5192, 5426, 5204
NODE = 0x0000001200000001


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


@unittest.skipUnless(spawner.ASSETS.exists(), 'game assets absent')
class GatherDataTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        from ocserver.assets import parse_ftable, read_gbmp_zip_entry
        def table(name):
            rows = parse_ftable(read_gbmp_zip_entry(spawner.ASSETS / 'tables.bin', f'tables/{name}.tbl'))[1]
            return {r['id']: r for r in rows}
        cls.proto, cls.display = table('staticobject_proto'), table('staticobject_displayinfo')
        cls.names, cls.spells, cls.effects = table('String_StaticObject_en'), table('spell_new'), table('spell_effect')

    def test_node_kinds_match_the_client_tables(self):
        for kind, name, model in (('ore', 'Bronze Metal', 'ore_main01_d.bdae'), ('herb', 'Black Flower', 'Herb_Night.bdae')):
            info, row = KINDS[kind], self.proto[KINDS[kind]['entry']]
            self.assertEqual((row['1'], row['3'], row['12']), (info['type'], info['display'], info['spell']))
            self.assertEqual(self.names[row['4']]['1'], name)
            self.assertTrue(self.display[info['display']]['1'].endswith(model))
        self.assertEqual((self.proto[132]['16'], self.proto[132]['17']), (120, 300))

    def test_gather_spells_open_static_objects(self):
        for entry, info in GATHER_SPELLS.items():
            row = self.spells[entry]
            self.assertEqual((row['16'], row['26']), (info['cast'], info['visual']))
            self.assertAlmostEqual(row['21'], info['range'], places=5)
            # [C] LootPrizeRouting::SpellRequested @0x10004b7d0 needs an immediate effect of type 5.
            effect = self.effects[row['33']]
            self.assertEqual((effect['6'], effect['7']), (0, so.EFFECT_OPEN_STATIC_OBJECT))


class GatherFlowTests(tq.QuestFlowTests):
    givers = []
    items = [BRONZE, FLUX, GRENADINE]
    test_offer_accept_kill_turn_in = None
    test_low_level_list_and_relog_restores_log = None

    async def chat(self, text):
        self.send(0x420, PacketWriter().u32(3).u64(0).str16(text).str16('').bytes())
        return await self.frames()

    async def gather(self, node):
        self.send(0x247, struct.pack('<IQ', GATHER_MINE, node))
        await asyncio.sleep(0.1)
        return await self.frames()

    async def test_nodes_appear_only_for_known_professions(self):
        nodes = self.game.gathering
        nodes.rng = random.Random(7)
        nodes.refresh()
        self.assertEqual(await self.frames(), [])                # no profession, no nodes
        self.db.learn_spell(self.guid & 0xffffffff, FOUNDRY)
        expected_rng = random.Random(7)
        nodes.refresh()
        frames = await self.frames()
        x, y, z = self.session.hero_pos
        angle, distance = expected_rng.uniform(0, 6.283185307179586), expected_rng.uniform(8.0, 15.0)
        pos = (x + distance * math.cos(angle), y, z + distance * math.sin(angle))
        self.assertEqual(frames, [(0x94, so.build_static_object_create(NODE, 132, 132, self.session.map_id, pos,
                                                                        1, GATHER_MINE, range_cm=300))])
        nodes.refresh()
        self.assertEqual([op for op, _ in await self.frames()], [0x94])     # NODES_PER_KIND = 2
        nodes.refresh()
        self.assertEqual(await self.frames(), [])

    @mock.patch.dict(GATHER_SPELLS, {GATHER_MINE: dict(GATHER_SPELLS[GATHER_MINE], cast=10)})
    @mock.patch.object(gathering, 'DEPLETED_SECONDS', 0.25)
    async def test_foundry_hero_gathers_bronze_into_the_bag(self):
        hero = self.guid & 0xffffffff
        frames = await self.chat('.node ore')
        create = next(body for op, body in frames if op == 0x94)
        node = struct.unpack_from('<Q', create)[0]
        self.assertEqual(node, NODE)
        point = self.game.gathering.nodes[node]['pos']

        # Without Primary Foundry: SpellCastFailed 0x8010 (not learned) and nothing else.
        self.assertEqual(await self.gather(node), [(0x251, spell.build_spell_failed(self.guid, GATHER_MINE, 0x8010))])

        self.db.learn_spell(hero, FOUNDRY)
        self.game.gathering.rng = random.Random(3)
        expected = gathering.roll_node_loot('ore', random.Random(3))
        frames = await self.gather(node)
        catalog = self.server.item_catalog
        self.assertEqual(frames, [
            (0x24a, spell.build_spell_start(self.guid, GATHER_MINE, 10, 12, node, point)),
            (0x24b, spell.build_spell_go(self.guid, GATHER_MINE, 12, node, point)),
            (0x9e, world.build_value_update(self.guid, {77: 10})),               # skill 0 -> 10 [I]
            (0x304, loot.build_loot_prizes(node, 0, [(e, catalog[e]['raw'], n) for e, n in expected]))])
        self.assertEqual(expected[0][0], BRONZE)

        # Picking the stacks: each lands in the bag (0x0094) and leaves the window (0x0302).
        self.send(0x301, struct.pack('<Qi', node, 0))
        frames = await self.frames()
        bronze = next(r for r in self.db.list_items(hero) if r['entry_id'] == BRONZE)
        self.assertEqual(bronze['count'], expected[0][1])
        self.assertEqual(frames, [(0xac8, build_inventory_init(self.guid)),
                                  (0x94, build_item_object_create(bronze['guid'], BRONZE, expected[0][1], bronze['slot'],
                                                                  raw=catalog[BRONZE]['raw'])),
                                  (0x302, loot.build_loot_item_remove(node, 0, self.guid))])
        for slot in range(1, len(expected)):
            self.send(0x301, struct.pack('<Qi', node, slot))
            frames = await self.frames()
        # The emptied node turns "opened" (0x009F state 1) and can no longer be gathered.
        self.assertEqual(frames[-1], (0x9f, so.build_so_update_state(node, so.STATE_OPENED)))
        self.assertEqual(await self.gather(node), [(0x251, spell.build_spell_failed(self.guid, GATHER_MINE, 0x8002))])
        self.assertEqual(sorted(r['entry_id'] for r in self.db.list_items(hero)), sorted(e for e, _ in expected))

        # It leaves after DEPLETED_SECONDS.
        await asyncio.sleep(0.3)
        self.assertEqual(await self.frames(), [(0x9c, build_object_remove(node))])
        self.assertNotIn(node, self.game.gathering.nodes)

    async def test_out_of_range_and_wrong_spell(self):
        self.db.learn_spell(self.guid & 0xffffffff, FOUNDRY)
        x, y, z = self.session.hero_pos
        node = self.game.gathering.add_node('ore', (x + 30, y, z))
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

"""Confirmed-wire gameplay prototype: casts, creature creation, bar replay and deletion."""
import asyncio
import math
import json
from pathlib import Path
import struct
import tempfile
import unittest

from ocserver.config import Config
from ocserver.db import Database
from ocserver.gameplay import Gameplay
from ocserver.gameserver import WorldServer
from ocserver.protocol import character, spell, item
from ocserver.protocol.creature import build_creature_create
from ocserver.protocol.framing import HEADER, HEADER_SIZE, C2SEncoder
from ocserver.protocol.packet import PacketReader, PacketWriter
import test_item_spawner as spawner
from test_protocol import sample_logon


def fixture():
    return dict(spells=[dict(id=k, name=f'Spell {k}', visual_id=3, raw={'26': 3, '16': 0}) for k in (5, 5233, 5235, 5238)],
                creatures=[dict(id=7, name='Wolf', name_id=7, display_id=7, raw={'4': 1, '7': 30})], spawns=[],
                class_skillsets={'1': [114, 115, 116]})


async def read_frame(reader):
    header = await asyncio.wait_for(reader.readexactly(HEADER_SIZE), 2)
    total, opcode, _ = HEADER.unpack(header)
    return opcode, await reader.readexactly(total - HEADER_SIZE)


class GameplayWireTests(unittest.TestCase):
    @unittest.skipUnless(spawner.ASSETS.exists(), 'game assets absent')
    def test_real_game_data_starters_and_models(self):
        from ocserver.game_data import build_game_data
        from ocserver.gameplay import STARTERS
        data = build_game_data(spawner.ASSETS)
        spells = {r['id']: r for r in data['spells']}
        self.assertEqual(len(spells), 8274)
        for klass, entries in STARTERS.items():
            for entry in entries:
                self.assertIn(spells[entry]['raw']['1'], data['class_skillsets'][str(klass)])
                self.assertGreater(spells[entry]['visual_id'], 0)
        self.assertEqual(spells[5000]['visual_id'], 1)
        self.assertEqual(spells[5233]['visual_id'], 3)
        self.assertTrue(all(r['display_id'] > 0 for r in data['creatures']))
        self.assertEqual(len(data['spawns']), 17422)
        self.assertEqual(data['level_cap'], 70)  # highest quest level

    def test_extended_ftable_numeric_widths(self):
        from ocserver.assets import parse_ftable
        blob = bytearray(60)
        blob[:6] = b'FTABLE'
        struct.pack_into('<7I', blob, 12, 1, 4, 40, 44, 49, 11, 60)
        struct.pack_into('<I', blob, 40, 1)
        blob[44:49] = b'uich\0'
        struct.pack_into('<IiBH', blob, 49, 1, -1, 255, 65535)
        types, rows = parse_ftable(blob)
        self.assertEqual(types, 'uich')
        self.assertEqual(rows[0], {'id': 1, '0': 1, '1': -1, '2': 255, '3': 65535})

    def test_spell_and_action_reopen(self):
        with tempfile.TemporaryDirectory() as directory:
            path = str(Path(directory) / 'db.sqlite')
            db = Database(path)
            account = db.create_account('durable')
            hero = db.create_character(account['id'], 'Hero', 0, 1)
            db.learn_spell(hero['guid'], 5233, 1)
            db.set_character_action(hero['guid'], 6, 5233, 0, 0)
            db.close()
            db = Database(path)
            self.assertEqual(db.character_spells(hero['guid'], 1), [5233])
            self.assertEqual(db.character_spells(hero['guid'], 2), [])
            self.assertEqual(db.character_actions(hero['guid'])[6], (5233, 0, 0))
            db.close()

    def test_cast_start_go_failure_exact(self):
        # [C] HandleSpellStart @0x10006a214 / Go @0x10006a67c / Target @0x1000f9bd4.
        target = struct.pack('<IQfff', 1, 88, 1., 2., 3.)
        self.assertEqual(spell.build_spell_start(7, 13, 2000, 45, 88, (1., 2., 3.)),
                         struct.pack('<QIII', 7, 13, 2000, 45) + target)
        self.assertEqual(spell.build_spell_go(7, 13, 45, 88, (1., 2., 3.)),
                         struct.pack('<QIII', 7, 13, 45, 0) + target + b'\1' + struct.pack('<Q', 88) + b'\0')
        # Missile speed is the f32 after the visual (MissileEffect -> SetSpeed).
        self.assertEqual(spell.build_spell_go(7, 13, 45, 88, (1., 2., 3.), 20.0)[16:20], struct.pack('<f', 20.0))
        self.assertEqual(spell.build_spell_failed(7, 13, 0x800e), struct.pack('<QII', 7, 13, 0x800e))
        # [C] 0x0256: u64 attacker, u64 victim, u32 spell, i32 result, i32 amount, u64 source.
        self.assertEqual(spell.build_spell_damage_log(7, 88, 13, spell.DAMAGE_HIT, 150, 7),
                         struct.pack('<QQIiiQ', 7, 88, 13, 0x14, 150, 7))

    def test_creature_body_exact_offsets(self):
        # [C] Creature reader @0x1001046cc; 31 Unit + 20 Creature fields.
        guid = (0x40a << 32) | 7
        body = build_creature_create(guid, 7, 22, 1, (1., 2., 3.), 4, 50, display_id=8)
        self.assertEqual(len(body), 339)
        reader = PacketReader(body)
        self.assertEqual((reader.u64(), reader.u32(), reader.u64()), (guid, 1, 0))
        self.assertEqual([reader.f32() for _ in range(6)], [1., 2., 3., 0., 0., 1.])
        reader.u32()
        fields = [reader.u32() for _ in range(31)]
        self.assertEqual((fields[2], fields[5], fields[6], fields[7]), (4, 8, 50, 50))
        self.assertEqual([reader.u8() for _ in range(3)], [0, 0, 0])
        self.assertEqual((reader.u32(), reader.u32()), (1, 0))
        self.assertEqual([reader.u32() for _ in range(20)], [0] * 20)
        self.assertEqual([reader.u32() for _ in range(8)], [22, 0, 7, 0, 0, 0, 0, 1])
        self.assertEqual([reader.f32() for _ in range(3)], [1., 2., 3.])
        # Last byte is the visibility gate consumed by ObjectServer::Update.
        self.assertEqual(reader.raw(reader.remaining()), bytes(31) + b'\1')

    def test_vanity_display_and_facets(self):
        from ocserver.catalog import item_facets
        self.assertTrue(item_facets({'raw': {'1': 4, '11': 23}})['vanity'])
        self.assertFalse(item_facets({'raw': {'1': 4, '11': 5}})['vanity'])
        block = item.equip_block({16: (9678, {}), 17: (9680, {}), 18: (9683, {})})
        self.assertEqual([block[item.EQUIP_BLOCK_OFFSETS.index(k)] for k in (0xcc, 0xd0, 0xd4)], [9678, 9680, 9683])

    def test_bag_delete_exact_packet_bytes(self):
        # [C] SendDestoryItem @0x10004b418, ItemUpdateCount @0x10004e860, Remove @0x100024400.
        self.assertEqual(item.parse_destroy_item(struct.pack('<QiI', 123, 21, 2)), (123, 21, 2))
        self.assertEqual(item.build_item_count(21, 123, 3), struct.pack('<IQI', 21, 123, 3))
        self.assertEqual(item.build_object_remove(123), struct.pack('<Q', 123))
        with self.assertRaises(EOFError):
            item.parse_destroy_item(b'\0')


class BagApiTests(unittest.TestCase):
    setUp = spawner.AdminTests.setUp
    tearDown = spawner.AdminTests.tearDown
    request = spawner.AdminTests.request
    spawn = spawner.AdminTests.spawn

    def test_partial_full_delete_and_free_slot(self):
        status, spawned = self.spawn(count=5)
        guid = spawned['item_guid']
        def delete(count):
            return self.request('/admin/api/delete-item', json.dumps(dict(
                character=self.hero['guid'], item_guid=guid, slot=21, count=count)))
        self.assertEqual(delete(2)[0], 200)
        self.assertEqual(self.db.list_items(self.hero['guid'])[0]['count'], 3)
        self.assertEqual(self.sent[-1][0], 0x31c)
        status, body = self.request('/admin/api/inventory?character=' + str(self.hero['guid']))
        self.assertEqual(json.loads(body)['items'][0]['count'], 3)
        self.assertEqual(delete(3)[0], 200)
        self.assertEqual(self.sent[-1][0], 0x9c)
        self.assertEqual(self.db.list_items(self.hero['guid']), [])
        self.assertEqual(self.db.next_free_slot(self.hero['guid']), 21)
        self.assertEqual(delete(1)[0], 409)

    def test_delete_ownership_slot_and_count_validation(self):
        _, spawned = self.spawn(count=2)
        request = dict(character=self.hero['guid'], item_guid=spawned['item_guid'], slot=22, count=1)
        self.assertEqual(self.request('/admin/api/delete-item', json.dumps(request))[0], 409)
        request.update(slot=21, count=3)
        self.assertEqual(self.request('/admin/api/delete-item', json.dumps(request))[0], 409)
        request['count'] = 0
        self.assertEqual(self.request('/admin/api/delete-item', json.dumps(request))[0], 400)
        self.db.move_item(self.hero['guid'], spawned['item_guid'], 0)
        request.update(slot=0, count=1)
        self.assertEqual(self.request('/admin/api/delete-item', json.dumps(request))[0], 409)
        self.assertEqual(len(self.db.list_items(self.hero['guid'])), 1)

    def test_vanity_api_section(self):
        from ocserver.admin import AdminService
        self.world.item_catalog[9678] = dict(id=9678, name='Angelic Wing', icon=None, raw={'1': 4, '11': 23})
        service = AdminService(self.cfg, self.db, self.world)
        status, data = service.catalog({'section': ['vanity']})
        self.assertEqual(status, 200)
        self.assertEqual([r['id'] for r in data['items']], [9678])


class GameplayFlowTests(unittest.IsolatedAsyncioTestCase):
    async def asyncSetUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.cfg = Config(gameplay_enabled=True, gameplay_data_path=str(Path(self.temp.name) / 'absent'),
                          admin_catalog_dir=self.temp.name, capture_dir=str(Path(self.temp.name) / 'captures'),
                          creature_ai_enabled=getattr(self, 'creature_ai', False))
        self.db = Database(':memory:')
        self.server = WorldServer(self.cfg, self.db)
        self.server.gameplay_data = fixture()
        self.server.server_tables = getattr(self, 'server_tables', None)   # None: the (absent) file
        self.server.item_catalog = getattr(self, 'catalog', None) or {3: dict(id=3, name='Mail', raw={'3': 3})}
        await self.server.start(port=0)
        self.reader, self.writer = await asyncio.open_connection('127.0.0.1', self.server.port)
        self.enc = C2SEncoder()
        self.send(4, sample_logon('gameplay').build())
        await read_frame(self.reader)
        self.send(0x47, PacketWriter().str16('Hero').u8(1).u8(0).u16(0).raw(bytes(5)).bytes())
        await read_frame(self.reader)
        _, body = await read_frame(self.reader)
        r = PacketReader(body); r.u32(); self.guid = r.u64()
        self.send(0x43, PacketWriter().u64(self.guid).bytes())
        await read_frame(self.reader); await read_frame(self.reader)
        self.send(0x4e)
        while True:
            op, body = await read_frame(self.reader)
            if op == 0x246:
                self.init = body
            if op == 0x56:
                break
        self.session = next(iter(self.server.sessions))

    async def asyncTearDown(self):
        self.writer.close()
        await self.writer.wait_closed()
        await asyncio.sleep(0)
        await self.server.stop()
        self.db.close()
        self.temp.cleanup()

    def send(self, op, payload=b''):
        self.writer.write(self.enc.encode(op, payload))

    async def test_book_binding_persistence(self):
        reader = PacketReader(self.init)
        self.assertEqual([reader.u32() for _ in range(reader.u16())], [5, 5233, 5235, 5238])
        self.assertEqual([reader.u32() for _ in range(6)], [114, 0, 115, 0, 116, 0])
        bars = self.init[-42 * 7:]
        self.assertEqual(struct.unpack_from('<IBH', bars, 6 * 7), (5233, 0, 0))
        self.send(0x242, struct.pack('<IIII', 6, 5235, 0, 0))
        self.send(0x15, struct.pack('<I', 7))
        self.assertEqual((await read_frame(self.reader))[0], 0x16)
        self.assertEqual(self.db.character_actions(self.guid & 0xffffffff)[6], (5235, 0, 0))
        again = self.session.gameplay.prepare()
        self.assertEqual(struct.unpack_from('<IBH', again[-42 * 7:], 6 * 7), (5235, 0, 0))

    async def test_cast_damage_kill_and_validation(self):
        guid = self.session.gameplay.add_creature(7)
        self.assertEqual((await read_frame(self.reader))[0], 0x94)
        self.send(0x247, struct.pack('<IQ', 5233, guid))
        self.assertEqual([ (await read_frame(self.reader))[0] for _ in range(4)], [0x24a, 0x24b, 0x9e, 0x256])
        self.assertEqual(self.session.gameplay.creatures[guid]['hp'], 18)
        self.session.gameplay.ready_at = 0
        self.send(0x247, struct.pack('<IQ', 999999, guid))
        op, body = await read_frame(self.reader)
        self.assertEqual(op, 0x251)
        self.assertEqual(struct.unpack_from('<I', body, 12)[0], 0x8005)
        self.session.gameplay.creatures[guid]['hp'] = 1
        self.send(0x247, struct.pack('<IQ', 5233, guid))
        self.assertEqual([ (await read_frame(self.reader))[0] for _ in range(5)], [0x24a, 0x24b, 0x9e, 0x256, 0x507])
        self.assertNotIn(guid, self.session.gameplay.creatures)

    async def test_spell_hit_sends_floating_damage_number_from_hero(self):
        guid = self.session.gameplay.add_creature(7)
        await read_frame(self.reader)
        self.send(0x247, struct.pack('<IQ', 5233, guid))
        frames = [await read_frame(self.reader) for _ in range(4)]
        op, body = frames[3]
        self.assertEqual(op, 0x256)
        hero = character.wire_guid(self.session.selected_guid)
        self.assertEqual(struct.unpack('<QQIiiQ', body), (hero, guid, 5233, spell.DAMAGE_HIT, 12, hero))

    async def test_projectile_damage_lands_after_flight_time(self):
        game = self.session.gameplay
        x, y, z = self.session.hero_pos
        guid = game.add_creature(7, (x + 5, y, z))
        await read_frame(self.reader)
        game.spells[5233]['raw']['39'] = 20.0       # 5 units at speed 20 -> 0.25 s flight
        self.send(0x247, struct.pack('<IQ', 5233, guid))
        self.assertEqual([(await read_frame(self.reader))[0] for _ in range(2)], [0x24a, 0x24b])
        self.assertEqual(game.creatures[guid]['hp'], 30)   # not yet: the fireball is in flight
        self.assertEqual([(await read_frame(self.reader))[0] for _ in range(2)], [0x9e, 0x256])
        self.assertEqual(game.creatures[guid]['hp'], 18)

    async def test_cast_timer_busy_guard_and_healing(self):
        game = self.session.gameplay
        guid = game.add_creature(7)
        await read_frame(self.reader)
        game.spells[5233]['raw']['16'] = 100
        self.send(0x247, struct.pack('<IQ', 5233, guid))
        self.assertEqual((await read_frame(self.reader))[0], 0x24a)
        self.send(0x247, struct.pack('<IQ', 5235, guid))
        self.assertEqual((await read_frame(self.reader))[0], 0x251)
        self.assertEqual([ (await read_frame(self.reader))[0] for _ in range(3)], [0x24b, 0x9e, 0x256])
        game.ready_at = 0
        game.spells[5470] = dict(id=5470, name='Healing', visual_id=57, raw={'16': 0})
        game.known.add(5470)
        self.session.hero_fields[character.F_HP] = 10
        self.send(0x247, struct.pack('<IQ', 5470, 0))
        self.assertEqual([ (await read_frame(self.reader))[0] for _ in range(4)], [0x24a, 0x24b, 0x9e, 0x256])
        self.assertEqual(self.session.hero_fields[character.F_HP], 22)

    async def test_range_and_binding_validation(self):
        game = self.session.gameplay
        guid = game.add_creature(7, (10000., 8., 10000.))
        await read_frame(self.reader)
        self.send(0x247, struct.pack('<IQ', 5233, guid))
        op, payload = await read_frame(self.reader)
        self.assertEqual(op, 0x251)
        self.assertEqual(struct.unpack_from('<I', payload, 12)[0], 0x800a)
        self.assertFalse(game.set_action(6, 99999, 0, 0))
        self.assertFalse(game.set_action(99, 5233, 0, 0))
        self.assertFalse(game.set_action(6, 5233, 2, 0))
        self.assertEqual(self.db.character_actions(self.guid & 0xffffffff), {})

    async def test_native_bag_delete_survives_replay(self):
        self.send(0x420, PacketWriter().u32(3).u64(0).str16('.spawn 3 2').str16('').bytes())
        for _ in range(3):
            await read_frame(self.reader)
        row = self.db.list_items(self.guid & 0xffffffff)[0]
        self.send(0x318, struct.pack('<QiI', row['guid'], row['slot'], 1))
        self.assertEqual((await read_frame(self.reader))[0], 0x31c)
        self.send(0x318, struct.pack('<QiI', row['guid'], row['slot'], 1))
        self.assertEqual((await read_frame(self.reader))[0], 0x9c)
        self.assertEqual(self.db.list_items(self.guid & 0xffffffff), [])

    async def test_world_population_and_close_cancel_timer(self):
        game = self.session.gameplay
        x, y, z = self.session.hero_pos
        game.spawns = [dict(id=12, entry=7, map=self.session.map_id, x=x+4, y=y, z=z, facing=0)]
        if game.refresh_timer:
            game.refresh_timer.cancel()
        game.refresh()
        op, body = await read_frame(self.reader)
        self.assertEqual(op, 0x94)
        self.assertEqual(struct.unpack_from('<Q', body)[0] >> 32, 0x40a)
        handle = game.refresh_timer
        game.close()
        self.assertTrue(handle.cancelled())

    async def test_gm_spawn_replaces_farthest_when_population_is_full(self):
        game = self.session.gameplay
        self.cfg.gameplay_max_creatures = 2
        x, y, z = self.session.hero_pos
        near = game.add_creature(7, (x + 10, y, z))
        far = game.add_creature(7, (x + 50, y, z))
        await read_frame(self.reader)
        await read_frame(self.reader)
        self.send(0x420, PacketWriter().u32(3).u64(0).str16('.mob 7').str16('').bytes())
        op, body = await read_frame(self.reader)
        self.assertEqual((op, struct.unpack('<Q', body)[0]), (0x9c, far))
        op, body = await read_frame(self.reader)
        self.assertEqual(op, 0x94)
        self.assertEqual(body[-1], 1)  # Client AddUnit visibility gate.
        new_guid = struct.unpack_from('<Q', body)[0]
        self.assertEqual((await read_frame(self.reader))[0], 0x421)
        self.assertEqual(set(game.creatures), {near, new_guid})
        self.assertEqual(game.creatures[new_guid]['pos'], (x + 5, y, z))
        with self.assertRaisesRegex(ValueError, 'Unknown creature'):
            game.add_creature(99999, replace_farthest=True)
        self.assertEqual(set(game.creatures), {near, new_guid})
        game.refresh()  # Population refresh must not evict the manual spawn.
        self.assertIn(new_guid, game.creatures)

    def add_dummy_templates(self, game, entries=(784, 1040, 1041)):
        for entry in entries:
            game.templates[entry] = dict(id=entry, name=f'Dummy {entry}', name_id=entry,
                                         display_id=entry, raw={'4': 1, '7': 30})

    async def test_dummies_command_places_every_dummy_past_the_limit(self):
        game = self.session.gameplay
        self.cfg.gameplay_max_creatures = 2
        self.add_dummy_templates(game)
        wolf = game.add_creature(7)
        await read_frame(self.reader)
        self.send(0x420, PacketWriter().u32(3).u64(0).str16('.dummies').str16('').bytes())
        op, body = await read_frame(self.reader)
        self.assertEqual((op, struct.unpack('<Q', body)[0]), (0x9c, wolf))  # cleared first
        self.assertEqual([(await read_frame(self.reader))[0] for _ in range(3)], [0x94] * 3)
        op, body = await read_frame(self.reader)
        self.assertEqual(op, 0x421)
        self.assertIn(b'Placed 3 dummies', body)
        self.assertEqual(sorted(m['entry'] for m in game.creatures.values()), [784, 1040, 1041])
        x, y, z = self.session.hero_pos
        for mob in game.creatures.values():
            self.assertAlmostEqual(math.dist((x, y, z), mob['pos']), 8.0, places=3)

    async def test_dummy_bottoms_at_one_hp_then_refills_instead_of_dying(self):
        import ocserver.gameplay as gp
        game = self.session.gameplay
        self.add_dummy_templates(game, (784,))
        guid = game.add_creature(784)
        await read_frame(self.reader)
        game.creatures[guid]['hp'] = 1
        old, gp.DUMMY_REFILL_SECONDS = gp.DUMMY_REFILL_SECONDS, 0.05
        try:
            self.send(0x247, struct.pack('<IQ', 5233, guid))
            self.assertEqual([(await read_frame(self.reader))[0] for _ in range(4)], [0x24a, 0x24b, 0x9e, 0x256])
            self.assertEqual(game.creatures[guid]['hp'], 1)          # bar shows a sliver first
            op, body = await read_frame(self.reader)                 # then the refill
        finally:
            gp.DUMMY_REFILL_SECONDS = old
        self.assertEqual(op, 0x9e)
        self.assertEqual(struct.unpack_from('<I', body, len(body) - 4)[0], 30)
        self.assertEqual(game.creatures[guid]['hp'], game.creatures[guid]['max_hp'])

    async def test_creature_hp_keeps_large_template_values(self):
        game = self.session.gameplay
        game.templates[4275] = dict(id=4275, name='Dummy', name_id=1, display_id=1, raw={'4': 73, '7': 500000})
        guid = game.add_creature(4275)
        await read_frame(self.reader)
        self.assertEqual(game.creatures[guid]['max_hp'], 500000)

    async def test_natural_dummy_spawns_are_populated(self):
        game = self.session.gameplay
        self.add_dummy_templates(game, (1226,))
        x, y, z = self.session.hero_pos
        game.spawns = [dict(id=5229, entry=1226, map=self.session.map_id, x=x + 4, y=y, z=z, facing=0)]
        if game.refresh_timer:
            game.refresh_timer.cancel()
        game.refresh()
        op, body = await read_frame(self.reader)
        self.assertEqual(op, 0x94)
        self.assertEqual(struct.unpack_from('<Q', body)[0], (0x40a << 32) | 5229)

    async def test_gm_tele_moves_hero_by_coordinates_and_by_name(self):
        game = self.session.gameplay
        self.send(0x420, PacketWriter().u32(3).u64(0).str16('.tele 10 8 20').str16('').bytes())
        op, body = await read_frame(self.reader)
        self.assertEqual(op, 0x502)
        self.assertEqual(struct.unpack_from('<fff', body, 8), (10.0, 8.0, 20.0))
        self.assertEqual((await read_frame(self.reader))[0], 0x421)
        self.assertEqual(self.session.hero_pos, (10.0, 8.0, 20.0))
        game.spawns = [dict(id=12, entry=7, map=self.session.map_id, x=100, y=5, z=50, facing=0)]
        self.send(0x420, PacketWriter().u32(3).u64(0).str16('.tele wolf').str16('').bytes())
        op, body = await read_frame(self.reader)
        self.assertEqual((op, struct.unpack_from('<fff', body, 8)), (0x502, (102.0, 5.0, 50.0)))
        await read_frame(self.reader)                         # its chat reply
        self.send(0x420, PacketWriter().u32(3).u64(0).str16('.tele nobody').str16('').bytes())
        op, body = await read_frame(self.reader)
        self.assertEqual(op, 0x421)
        self.assertIn(b'no "nobody" spawn', body)              # the reason, not the usage line

    async def test_gm_unknown_creature_reports_reason(self):
        self.send(0x420, PacketWriter().u32(3).u64(0).str16('.mob 99999').str16('').bytes())
        op, body = await read_frame(self.reader)
        self.assertEqual(op, 0x421)
        self.assertIn(b'Unknown creature template', body)

    async def test_stats_inspection_reports_unknowns_without_spawning(self):
        before = dict(self.session.gameplay.creatures)
        self.send(0x420, PacketWriter().u32(3).u64(0).str16('.stats mob 7').str16('').bytes())
        replies = [await read_frame(self.reader) for _ in range(3)]
        self.assertEqual([op for op, body in replies], [0x421] * 3)
        self.assertIn(b'UNVERIFIED', replies[0][1])
        self.assertIn(b'does not spawn', replies[2][1])
        self.assertEqual(self.session.gameplay.creatures, before)
        self.send(0x420, PacketWriter().u32(3).u64(0).str16('.stats').str16('').bytes())
        replies = [await read_frame(self.reader) for _ in range(3)]
        self.assertEqual([op for op, body in replies], [0x421] * 3)
        self.assertIn(b'UNVERIFIED', replies[0][1])
        self.assertIn(b'Str ', replies[1][1])           # computed primary attributes
        self.assertIn(b'[I]', replies[2][1])

    async def test_movement_variants_keep_manual_spawn_near_hero(self):
        for opcode in (0x223, 0x224, 0x229, 0x22a, 0x22b, 0x22c):
            with self.subTest(opcode=opcode):
                point = (float(opcode), 12., 30.)
                self.send(opcode, struct.pack('<Qfff', self.guid, *point))
                self.send(0x15, struct.pack('<I', 7))
                self.assertEqual((await read_frame(self.reader))[0], 0x16)
                self.assertEqual(self.session.hero_pos, point)
        self.send(0x229, struct.pack('<Qfff', self.guid + 1, 0., 0., 0.))
        self.send(0x223, struct.pack('<Qfff', self.guid, float('nan'), 0., 0.))
        self.send(0x15, struct.pack('<I', 7))
        await read_frame(self.reader)
        self.assertEqual(self.session.hero_pos, point)
        guid = self.session.gameplay.add_creature(7)
        await read_frame(self.reader)
        self.assertEqual(self.session.gameplay.creatures[guid]['pos'], (point[0] + 5, point[1], point[2]))


class FestivalSpawnTests(unittest.TestCase):
    def test_event_creatures_only_spawn_while_their_festival_runs(self):
        from ocserver.gameplay import active_spawns
        data = dict(creatures=[dict(id=756, raw={'64': 0}), dict(id=4381, raw={'64': 1}),
                               dict(id=4703, raw={'64': 7})],
                    spawns=[dict(id=1, entry=756), dict(id=2, entry=4381), dict(id=3, entry=4703)])
        self.assertEqual([r['id'] for r in active_spawns(data, set())], [1])
        self.assertEqual([r['id'] for r in active_spawns(data, {7})], [1, 3])

    def test_script_and_test_templates_never_spawn(self):
        from ocserver.gameplay import active_spawns, is_script_template
        names = ['Prairie Wolf', 'Elf Test', 'cast_born_skill_npc', 'Create BOSS Judgement Jail',
                 '*Niger_triger', '#play sound', 'Dummy_Phy', 'Flower Watcher', 'Ghost ']
        creatures = [dict(id=i, name=n, raw={}) for i, n in enumerate(names, 1)]
        creatures[7]['invisible'] = True                    # empty model, no flags
        creatures[8].update(invisible=True, raw={'11': 0x800000})   # flagged: stays
        data = dict(creatures=creatures, spawns=[dict(id=i, entry=i) for i in range(1, 10)])
        self.assertEqual([r['id'] for r in active_spawns(data, set())], [1, 7, 9])

    def test_committed_data_marks_festival_creatures(self):
        from ocserver.gameplay import active_spawns, festival
        data = json.loads((Path(__file__).resolve().parents[1] / 'data/catalog/gameplay.json').read_text())
        templates = {t['id']: t for t in data['creatures']}
        self.assertEqual((festival(templates[4381]), festival(templates[756])), (1, 0))  # Winter Solstice / Prairie Wolf
        kept = active_spawns(data, set())
        # 1587 festival rows + 251 script/test rows, 54 of them both (docs/WORLD_AUDIT.md).
        self.assertEqual(len(data['spawns']) - len(kept), 1784)

    def test_committed_data_reactions_and_script_templates(self):
        from ocserver.gameplay import AGGRESSIVE, FRIENDLY, PASSIVE, is_script_template, reaction
        data = json.loads((Path(__file__).resolve().parents[1] / 'data/catalog/gameplay.json').read_text())
        t = {c['id']: c for c in data['creatures']}
        # High Forest around the start town: Black Wolf, Stone Hand Bandit, Goblin Archer attack;
        # rabbits, Goblin Miner and Prairie Wolf wait to be hit; guards and horses are friendly.
        self.assertEqual({reaction(t[e]) for e in (2006, 861, 2009, 807)}, {AGGRESSIVE})
        self.assertEqual({reaction(t[e]) for e in (788, 768, 756, 1585)}, {PASSIVE})
        self.assertEqual({reaction(t[e]) for e in (844, 976, 727)}, {FRIENDLY})
        scripted = {e for e, c in t.items() if is_script_template(c)}
        self.assertTrue({951, 3644, 4341, 4708, 4919, 3199} <= scripted)
        self.assertFalse({784, 1226, 2885, 2887, 756, 4566, 3957} & scripted)   # dummies, towers

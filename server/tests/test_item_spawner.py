"""Asset, packet, persistence and real HTTP -> asyncio delivery regression checks."""
import asyncio
from concurrent.futures import ThreadPoolExecutor
import http.client
import io
import json
from pathlib import Path
import sqlite3
import socket
import struct
import tempfile
import threading
from types import SimpleNamespace
import unittest
import zipfile

from ocserver.admin import AdminService, validate_admin_host
from ocserver.assets import build_item_catalog, parse_ftable, read_gbmp_zip_entry
from ocserver.authserver import AuthServer
from ocserver.config import Config
from ocserver.db import Database, SCHEMA
from ocserver.protocol.item import BAG_START, BAG_END, build_item_object_create, build_inventory_init
from ocserver.session import WorldSession

ASSETS = Path(__file__).resolve().parents[2] / 'build/ipa/Payload/ONHMClient.app/ONHMAssets'


def ftable():
    blob = bytearray(60)
    blob[:6] = b'FTABLE'
    struct.pack_into('<7I', blob, 12, 1, 2, 40, 44, 47, 10, 57)
    struct.pack_into('<I', blob, 40, 1)
    blob[44:47] = b'us\0'
    struct.pack_into('<IIH', blob, 47, 1, 57, 5)
    blob[57:] = b'Gold\0'
    return bytes(blob)


class AssetTests(unittest.TestCase):
    def test_ftable_string_reference(self):
        types, rows = parse_ftable(ftable())
        self.assertEqual(types, 'us')
        self.assertEqual(rows, [{'id': 1, '0': 1, '1': 'Gold'}])

    def test_bad_table_rejected(self):
        for blob in (b'', ftable()[:-1], b'INVALID' + ftable()[7:]):
            with self.assertRaises(ValueError):
                parse_ftable(blob)

    def test_bad_string_reference(self):
        blob = bytearray(ftable())
        struct.pack_into('<I', blob, 51, 1)
        with self.assertRaises(ValueError):
            parse_ftable(blob)

    def test_gbmp_stored_and_deflated(self):
        with tempfile.TemporaryDirectory() as directory:
            for compression in (0, 8):
                path = Path(directory) / 'sample.bin'
                with zipfile.ZipFile(path, 'w', compression=compression) as archive:
                    archive.writestr('tables/sample.tbl', ftable())
                blob = path.read_bytes()
                path.write_bytes(b'GBMP' + blob[4:])
                self.assertEqual(read_gbmp_zip_entry(path, 'tables/sample.tbl'), ftable())
                with self.assertRaises(KeyError):
                    read_gbmp_zip_entry(path, 'absent')

    @unittest.skipUnless(ASSETS.exists(), 'game assets absent')
    def test_known_names(self):
        _, rows = parse_ftable(read_gbmp_zip_entry(ASSETS / 'tables.bin', 'tables/String_Item_en.tbl'))
        self.assertEqual([r['1'] for r in rows[:5]],
                         ['Gold', 'Coarse Cloth Cape', 'Militia Mail', 'Militia Leg Mail', "Soldier's Shield"])
        self.assertEqual(rows[0]['id'], 1)

    @unittest.skipUnless(ASSETS.exists(), 'game assets absent')
    def test_real_catalog_join(self):
        catalog = build_item_catalog(ASSETS)
        self.assertEqual(len(catalog), 8098)
        item = next(r for r in catalog if r['id'] == 3)
        self.assertEqual(item['name'], 'Militia Mail')
        self.assertEqual(item['icon'], 'icon_armor_chest_0001.png')
        self.assertEqual(len(item['raw']), 118)
        self.assertEqual(sum(not r['icon'] for r in catalog), 638)
        self.assertEqual(sum(not r['name'] for r in catalog), 11)
        self.assertEqual(next(r for r in catalog if r['id'] == 1111)['name'], 'Chain Waistcoat')


class PacketTests(unittest.TestCase):
    def test_exact_layout(self):
        guid = (4 << 32) | 123
        packet = build_item_object_create(guid, 3, 7, 21)
        expected = struct.pack('<Q', guid) + struct.pack('<8I', 21, 3, 0, 3, 0, 0, 0, 0)
        expected += struct.pack('<I', 7) + bytes(52)
        self.assertEqual(packet, expected)
        self.assertEqual(len(packet), 96)

    def test_prototype_name_and_copied_fields(self):
        packet = build_item_object_create((4 << 32) | 1, 1111, 1, 21,
                                          raw={'3': 494, '1': 4, '2': 4, '5': 2})
        self.assertEqual(struct.unpack_from('<8I', packet, 8),
                         (21, 494, 0, 1111, 0, 4, 4, 2))

    def test_inventory_init_layout(self):
        hero = (0x20a << 32) | 5
        self.assertEqual(build_inventory_init(hero), struct.pack('<Q5I', hero, 120, 0, 0, 0, 0))

    def test_invalid_values(self):
        for args in ((1, 3, 1, 21), (4 << 32, 3, 1, 21), ((4 << 32) | 1, 3, 0, 21),
                     ((4 << 32) | 1, 3, 1, 20)):   # 20: neither equipment (0..19) nor bag
            with self.assertRaises(ValueError):
                build_item_object_create(*args)


class InventoryTests(unittest.TestCase):
    def setUp(self):
        self.db = Database(':memory:')
        account = self.db.create_account('test')
        self.hero = self.db.create_character(account['id'], 'Hero', 1, 1)

    def tearDown(self):
        self.db.close()

    def test_free_slot_and_full(self):
        self.assertEqual(self.db.next_free_slot(self.hero['guid']), BAG_START)
        for _ in range(BAG_END - BAG_START):
            self.db.add_item(self.hero['guid'], 3)
        self.assertIsNone(self.db.next_free_slot(self.hero['guid']))
        with self.assertRaises(OverflowError):
            self.db.add_item(self.hero['guid'], 3)
        self.assertEqual(len(self.db.list_items(self.hero['guid'])), 120)

    def test_concurrent_spawns_unique(self):
        with ThreadPoolExecutor(max_workers=8) as workers:
            rows = list(workers.map(lambda _: self.db.add_item(self.hero['guid'], 3), range(40)))
        self.assertEqual(len({r['slot'] for r in rows}), 40)
        self.assertEqual(len({r['guid'] for r in rows}), 40)
        self.assertTrue(all(r['guid'] >> 32 == 4 for r in rows))

    def test_v1_migration_and_reopen(self):
        with tempfile.TemporaryDirectory() as directory:
            path = str(Path(directory) / 'db.sqlite')
            old = sqlite3.connect(path)
            old.executescript(SCHEMA[0])
            old.execute('PRAGMA user_version = 1')
            old.execute("INSERT INTO accounts(id,name,created_at) VALUES(42,'existing',0)")
            old.commit()
            old.close()
            db = Database(path)
            self.assertEqual(db.get_account('existing')['id'], 42)
            hero = db.create_character(42, 'OldHero', 1, 1)
            item = db.add_item(hero['guid'], 3, 2)
            db.close()
            db = Database(path)
            self.assertEqual(db.list_items(hero['guid'])[0]['count'], 2)
            self.assertGreater(db.add_item(hero['guid'], 6)['guid'], item['guid'])
            db.close()


class AdminTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        root = Path(self.temp.name)
        (root / 'icons').mkdir()
        self.icon = 'icon_armor_chest_0001.png'
        (root / 'icons' / self.icon).write_bytes(b'png-fixture')
        (root / 'items.json').write_text(json.dumps([
            dict(id=3, name='Militia Mail', icon=self.icon, raw={'3': 494, '1': 4, '2': 4, '5': 2}),
            dict(id=6, name='Militia Leg Mail', icon=None, raw={})]))
        self.cfg = Config(auth_port=0, admin_port=0, admin_catalog_dir=str(root), capture_dir=str(root / 'captures'))
        self.db = Database(':memory:')
        account = self.db.create_account('test')
        self.hero = self.db.create_character(account['id'], 'Hero', 1, 1)
        self.loop = asyncio.new_event_loop()
        self.thread = threading.Thread(target=self.loop.run_forever)
        self.thread.start()
        self.world = SimpleNamespace(loop=self.loop, sessions=set(), cfg=self.cfg, db=self.db)
        self.sent = []
        self.session = SimpleNamespace(selected_guid=self.hero['guid'], selected_row=self.hero, world_ready=True)
        self.session.send = lambda op, body: self.sent.append((op, body, threading.get_ident()))
        # SimpleNamespace is unhashable; live collection supports the same iteration contract.
        self.world.sessions = [self.session]
        self.world.item_catalog = {r['id']: r for r in json.loads((root / 'items.json').read_text())}
        self.http = AuthServer(self.cfg, self.db, world=self.world).start_background()

    def tearDown(self):
        self.http.stop()
        self.loop.call_soon_threadsafe(self.loop.stop)
        self.thread.join()
        self.loop.close()
        self.db.close()
        self.temp.cleanup()

    def request(self, path, body=None, headers=None):
        connection = http.client.HTTPConnection(*self.http.address, timeout=5)
        try:
            request_headers = {'Content-Type': 'application/json'}
            request_headers.update(headers or {})
            connection.request('POST' if body is not None else 'GET', path, body=body, headers=request_headers)
            response = connection.getresponse()
            return response.status, response.read()
        finally:
            connection.close()

    def spawn(self, **overrides):
        req = dict(character=self.hero['guid'], item_id=3, count=2)
        req.update(overrides)
        status, body = self.request('/admin/api/spawn', json.dumps(req))
        return status, json.loads(body)

    def test_spawn_persists_and_delivers_on_loop_once(self):
        status, result = self.spawn()
        self.assertEqual(status, 200)
        self.assertTrue(result['ok'])
        self.assertEqual(result['slot'], 21)
        self.assertEqual([op for op, _, _ in self.sent], [0x0ac8, 0x94])
        creates = [p for p in self.sent if p[0] == 0x94]
        self.assertEqual(len(creates), 1)
        opcode, packet, thread = creates[0]
        self.assertEqual(opcode, 0x94)
        self.assertEqual(struct.unpack_from('<Q', packet)[0] >> 32, 4)
        self.assertEqual(thread, self.thread.ident)
        self.assertEqual(struct.unpack_from('<8I', packet, 8), (21, 494, 0, 3, 0, 4, 4, 2))
        self.assertEqual(self.db.list_items(self.hero['guid'])[0]['count'], 2)

    def test_spawn_by_name_and_offline(self):
        self.world.sessions = []
        status, result = self.spawn(character='hero')
        self.assertEqual(status, 200)
        self.assertFalse(result['delivered'])
        self.assertEqual(self.sent, [])

    def test_spawn_validation(self):
        for bad in (0, -1, True, '2', 1.5, 2**32):
            self.assertEqual(self.spawn(count=bad)[0], 400)
        self.assertEqual(self.spawn(item_id=999)[0], 404)
        self.assertEqual(self.spawn(character='missing')[0], 404)
        for body in ('not json', '[]', 'null'):
            self.assertEqual(self.request('/admin/api/spawn', body)[0], 400)
        self.assertEqual(len(self.db.list_items(self.hero['guid'])), 0)

    def test_full_bag_conflict(self):
        for _ in range(120):
            self.db.add_item(self.hero['guid'], 3)
        self.assertEqual(self.spawn()[0], 409)
        self.assertEqual(self.sent, [])

    def test_catalog_search_pagination_and_filters(self):
        status, body = self.request('/admin/api/items?q=militia&limit=1&offset=1')
        self.assertEqual(status, 200)
        result = json.loads(body)
        self.assertEqual(result['total'], 2)
        self.assertEqual(result['items'][0]['id'], 6)
        status, body = self.request('/admin/api/items?prefix=icon_armor_&min_id=3&max_id=3')
        self.assertEqual(json.loads(body)['total'], 1)
        for query in ('offset=-1', 'limit=999', 'min_id=x', 'max_id=-1'):
            self.assertEqual(self.request('/admin/api/items?' + query)[0], 400)

    def test_online_and_page(self):
        status, body = self.request('/admin/api/online')
        self.assertEqual(json.loads(body)['characters'][0]['name'], 'Hero')
        status, body = self.request('/admin/items')
        self.assertEqual(status, 200)
        self.assertIn(b'Item workshop', body)

    def test_icons_and_traversal(self):
        self.assertEqual(self.request('/admin/icons/' + self.icon), (200, b'png-fixture'))
        for name in ('../items.json', '%2e%2e%2fitems.json', 'unknown.png'):
            self.assertEqual(self.request('/admin/icons/' + name)[0], 404)

    def test_cross_origin_and_rebinding_rejected(self):
        body = json.dumps(dict(character='Hero', item_id=3, count=1))
        self.assertEqual(self.request('/admin/api/spawn', body, {'Origin': 'https://evil.test'})[0], 403)
        self.assertEqual(self.request('/admin/api/spawn', body, {'Content-Type': 'text/plain'})[0], 415)
        self.assertEqual(self.request('/admin/api/online', headers={'Host': 'evil.test'})[0], 403)

    def test_relog_replays_persisted_inventory_after_hero(self):
        self.spawn()
        session = WorldSession(self.world, io.BytesIO(), 'test:1')
        session.selected_guid, session.selected_row, session.map_id = self.hero['guid'], self.hero, 1
        packets = []
        session.send = lambda op, payload: packets.append((op, payload))
        try:
            session.on_load_map_finish(b'')
        finally:
            session.close()
        creates = [p for op, p in packets if op == 0x94]
        self.assertEqual(len(creates), 2)
        self.assertEqual(struct.unpack_from('<Q', creates[0])[0] >> 32, 0x20a)
        self.assertEqual(creates[1], self.sent[-1][1])
        self.assertTrue(session.world_ready)

    def test_disabled_admin(self):
        cfg = Config(auth_port=0, admin_enabled=False)
        server = AuthServer(cfg, self.db, world=self.world).start_background()
        connection = http.client.HTTPConnection(*server.address)
        try:
            connection.request('GET', '/admin/items')
            response = connection.getresponse()
            self.assertEqual(response.status, 404)
            response.read()
        finally:
            connection.close()
            server.stop()

    def test_separate_auth_listener_has_no_admin_routes(self):
        with socket.socket() as reservation:
            reservation.bind(('127.0.0.1', 0))
            admin_port = reservation.getsockname()[1]
        cfg = Config(auth_bind_host='127.0.0.1', auth_port=0, admin_port=admin_port,
                     admin_catalog_dir=self.temp.name)
        server = AuthServer(cfg, self.db, world=self.world).start_background()
        try:
            for address, expected in ((server.address, 404), (server.admin_httpd.server_address, 200)):
                connection = http.client.HTTPConnection(*address, timeout=5)
                try:
                    connection.request('GET', '/admin/items')
                    response = connection.getresponse()
                    self.assertEqual(response.status, expected)
                    response.read()
                finally:
                    connection.close()
        finally:
            server.stop()

    def test_bind_validation(self):
        for host in ('0.0.0.0', '8.8.8.8', '::', '224.0.0.1'):
            with self.assertRaises(ValueError):
                validate_admin_host(host)
        self.assertEqual(validate_admin_host('127.0.0.1'), '127.0.0.1')
        self.assertEqual(validate_admin_host('192.168.0.215'), '192.168.0.215')

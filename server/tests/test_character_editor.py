"""Character editor HTTP, persistence and client byte-layout regressions."""
import json
from pathlib import Path
import sqlite3
import struct
import tempfile
import unittest

from ocserver.assets import build_character_options
from ocserver.catalog import item_facets
from ocserver.db import Database, SCHEMA
from ocserver import hero_stats, progression
from ocserver.gm import MAX_LEVEL
from ocserver.protocol import character as ch
from ocserver.stats_audit import equipment_stats_audit
import test_item_spawner as spawner


class CharacterEditorTests(unittest.TestCase):
    setUp = spawner.AdminTests.setUp
    tearDown = spawner.AdminTests.tearDown
    request = spawner.AdminTests.request

    def prepare(self):
        self.session.hero_fields = {ch.F_LEVEL: 1, ch.F_HP: 100, ch.F_MAX_HP: 100,
                                    ch.F_WALK_SPEED: ch.f32_bits(2), ch.F_RUN_SPEED: ch.f32_bits(5),
                                    ch.F_MONEY: 0}
        self.session.db = self.db
        self.session.peer = 'fake'
        self.refreshes = []
        self.session.refresh_hero_stats = lambda refill=False: self.refreshes.append(refill)

    def edit(self, changes, guid=None):
        status, body = self.request('/admin/api/characters/' + str(guid or self.hero['guid']), json.dumps(changes))
        return status, json.loads(body)

    def test_list_and_detail(self):
        self.prepare()
        status, body = self.request('/admin/api/characters')
        data = json.loads(body)
        self.assertEqual(status, 200)
        self.assertEqual(data['characters'][0]['account'], 'test')
        self.assertTrue(data['characters'][0]['online'])
        self.assertNotIn('token', body.decode())
        status, body = self.request('/admin/api/characters/' + str(self.hero['guid']))
        self.assertEqual(json.loads(body)['live']['run_speed'], 5)

    def test_stat_audit_keeps_value_verification_separate_from_field_identity(self):
        self.prepare()
        self.session.hero_fields[ch.F_LEVEL] = 70
        status, body = self.request('/admin/api/characters/' + str(self.hero['guid']))
        audit = json.loads(body)['stats_audit']
        self.assertEqual(status, 200)
        self.assertFalse(audit['original_stats_verified'])
        self.assertFalse(audit['level']['consistent'])
        self.assertTrue(audit['health']['consistent'])
        self.assertFalse(audit['health']['original_value_verified'])
        self.assertEqual(audit['health']['maximum'], 100)
        self.assertEqual(audit['attributes']['status'], 'inferred')
        # Computed for the live level (70), not the saved one; inspection sends nothing.
        self.assertEqual(audit['health']['computed_maximum'],
                         hero_stats.compute(self.hero['class'], 70)['max_hp'])
        self.assertEqual(self.db.get_character(self.hero['guid'])['level'], 1)
        self.assertEqual(self.sent, [])  # Inspection must not repair by guessing values.

    def test_offline_audit_does_not_claim_current_health(self):
        self.world.sessions = []
        status, body = self.request('/admin/api/characters/' + str(self.hero['guid']))
        audit = json.loads(body)['stats_audit']
        self.assertEqual(status, 200)
        self.assertIsNone(audit['health']['current'])
        self.assertIsNone(audit['health']['consistent'])
        self.assertFalse(audit['original_stats_verified'])

    def test_equipment_audit_distinguishes_conflicts_unknowns_and_bag_items(self):
        row = {'level': 70, 'class': 2}
        catalog = {1: {'name': 'Mage robe', 'raw': {'13': 4, '16': 70}},
                   2: {'name': 'Warrior helmet', 'raw': {'13': 2, '16': 80}}}
        items = [{'slot': 4, 'entry_id': 1}, {'slot': 0, 'entry_id': 2},
                 {'slot': 13, 'entry_id': 999}, {'slot': 21, 'entry_id': 2}]
        audit = equipment_stats_audit(row, items, catalog)
        self.assertEqual((audit['checked'], audit['conflicts'], audit['unknown']), (3, 1, 1))
        self.assertTrue(audit['items'][0]['class_allowed'])
        self.assertFalse(audit['items'][1]['class_allowed'])
        self.assertFalse(audit['items'][1]['level_allowed'])
        self.assertIsNone(audit['items'][2]['class_allowed'])

    def test_online_level_exact_packets_and_persistence(self):
        """[C] 0x9E @0x100025fb0/CBitMask @0x1003d5ae8; 0xA1 @0x100025e74."""
        self.prepare()
        status, data = self.edit({'level': 12})
        self.assertEqual(status, 200)
        self.assertEqual(data['applied_live'], ['level'])
        self.assertEqual([op for op, _, _ in self.sent], [0x9e, 0xa1])
        # A level change restarts the XP bar: field 3 + fields 57/58 (0 / [I] requirement).
        self.assertEqual(self.sent[0][1], struct.pack('<QIIIIII', ch.wire_guid(self.hero['guid']), 59,
                                                      1 << 3, (1 << 25) | (1 << 26), 12, 0, progression.required_xp(12)))
        self.assertEqual(self.sent[1][1], b'\0\0\0\0\1')
        self.assertEqual(self.db.get_character(self.hero['guid'])['level'], 12)
        self.sent.clear()
        self.edit({'level': 2})
        self.assertEqual([op for op, _, _ in self.sent], [0x9e])
        self.assertEqual(self.refreshes, [True, False])   # level-up refills, level-down clamps

    def test_hp_speed_and_money(self):
        self.prepare()
        status, data = self.edit({'hp': 220, 'max_hp': 300, 'walk_speed': 3.5, 'run_speed': 9})
        self.assertEqual(status, 200)
        self.assertEqual(data['saved'], [])
        self.assertEqual(self.session.hero_fields[ch.F_HP], 220)
        self.assertEqual(self.session.hero_fields[ch.F_RUN_SPEED], ch.f32_bits(9))
        self.sent.clear()
        status, data = self.edit({'money': 123456})
        self.assertEqual(status, 200)
        # [C] HandleUpdateMoney @0x10002b184 / GetMoney(0) @0x100117268: field 59.
        self.assertEqual(self.sent[0][1], struct.pack('<QIIII', ch.wire_guid(self.hero['guid']), 60, 0, 1 << 27, 123456))
        self.assertEqual(self.db.get_character(self.hero['guid'])['money'], 123456)

    def test_offline_identity_level_and_money(self):
        self.world.sessions = []
        status, data = self.edit(dict(race=7, **{'class': 4}, gender=1,
                                      appearance=[1, 2, 3, 4, 5], level=35, money=999))
        self.assertEqual(status, 200)
        self.assertEqual(data['applied_live'], [])
        self.assertEqual(set(data['next_login']), {'race', 'class', 'gender', 'appearance', 'level', 'money'})
        row = self.db.get_character(self.hero['guid'])
        self.assertEqual((row['race'], row['class'], row['gender'], row['level'], row['money']), (7, 4, 1, 35, 999))
        self.assertEqual(bytes(row['appearance']), b'\1\2\3\4\5')
        self.assertEqual(self.sent, [])

    def test_validation_is_atomic(self):
        self.prepare()
        for changes in ({'level': 0}, {'level': MAX_LEVEL + 1}, {'level': True}, {'level': 1.1},
                        {'hp': -1}, {'max_hp': 0}, {'hp': 101}, {'run_speed': float('nan')},
                        {'speed': 100}, {'speed': True}, {'speed': 2, 'run_speed': 3},
                        {'money': -1}, {'money': 2**32}, {'class': 8}, {'race': 4}, {'gender': 3},
                        {'appearance': [0]}, {'appearance': [0, 0, 0, 0, 256]},
                        {'xp': 100}, {'professions': []}, {}, []):
            with self.subTest(changes=changes):
                self.assertEqual(self.edit(changes)[0], 400)
        self.assertEqual(self.edit({'level': 20, 'race': 2})[0], 409)
        self.assertEqual(self.db.get_character(self.hero['guid'])['level'], 1)
        self.assertEqual(self.sent, [])

    def test_offline_or_loading_guards(self):
        self.prepare()
        self.session.world_ready = False
        self.assertEqual(self.edit({'race': 2})[0], 409)
        self.assertEqual(self.edit({'hp': 30})[0], 409)
        self.world.sessions = []
        self.assertEqual(self.edit({'hp': 1})[0], 409)
        self.assertEqual(self.edit({'level': 5, 'speed': 2})[0], 409)
        self.assertEqual(self.db.get_character(self.hero['guid'])['level'], 1)

    def test_unknown_character_and_page(self):
        self.prepare()
        self.assertEqual(self.edit({'level': 5}, guid=999)[0], 404)
        self.assertEqual(self.request('/admin/api/characters/999')[0], 404)
        status, body = self.request('/admin/character')
        self.assertEqual(status, 200)
        self.assertIn(b'Identity & appearance', body)

    def test_item_filters(self):
        from ocserver.admin import AdminService
        self.world.item_catalog = {
            1: dict(id=1, name='A', icon=None, raw={'5': 5, '13': 2, '16': 60}),
            2: dict(id=2, name='B', icon=None, raw={'5': 4, '13': 0, '16': 30}),
            3: dict(id=3, name='C', icon=None, raw={'5': 5, '13': 4, '16': 70})}
        service = AdminService(self.cfg, self.db, self.world)
        code, data = service.catalog(dict(rarity=['5'], **{'class': ['1']}, min_level=['50']))
        self.assertEqual(code, 200)
        self.assertEqual([r['id'] for r in data['items']], [1])
        self.assertEqual(data['items'][0]['rarity_name'], 'Epic')
        self.assertFalse(data['filters']['tier_supported'])
        self.assertEqual(service.catalog({'class': ['2']})[1]['total'], 2)
        self.assertEqual(service.catalog({'class': ['0']})[1]['total'], 1)
        for query in ({'rarity': ['bad']}, {'class': ['5']}, {'min_level': ['-1']}, {'max_level': ['-1']}):
            self.assertEqual(service.catalog(query)[0], 400)


class CharacterDataTests(unittest.TestCase):
    @unittest.skipUnless(spawner.ASSETS.exists(), 'game assets absent')
    def test_client_race_and_class_names(self):
        options = build_character_options(spawner.ASSETS)
        self.assertEqual(options['races'], [dict(id=k, name=n) for k, n in
                         ((0, 'Human'), (1, 'Elf'), (2, 'Orc'), (3, 'Undead'), (7, 'Mendel'))])
        self.assertEqual([r['name'] for r in options['classes']], ['Warrior', 'Mage', 'Ranger', 'Monk'])

    def test_v2_migration_roundtrip(self):
        with tempfile.TemporaryDirectory() as directory:
            path = str(Path(directory) / 'db.sqlite')
            old = sqlite3.connect(path)
            old.executescript(''.join(SCHEMA[:2]))
            old.execute('PRAGMA user_version = 2')
            old.execute("INSERT INTO accounts(id,name,created_at) VALUES(1,'existing',0)")
            old.execute("INSERT INTO characters(guid,account_id,name,race,class,gender,created_at) VALUES(1,1,'Hero',0,1,0,0)")
            old.commit()
            old.close()
            db = Database(path)
            self.assertEqual(db.get_character(1)['money'], 0)
            db.update_character(1, {'money': 500, 'race': 7, 'appearance': b'\1\2\3\4\5', 'level': 50})
            db.close()
            db = Database(path)
            row = db.get_character(1)
            self.assertEqual((row['money'], row['race'], row['level']), (500, 7, 50))
            self.assertEqual(bytes(row['appearance']), b'\1\2\3\4\5')
            db.close()

    def test_unknown_facets_stay_unknown(self):
        row = item_facets(dict(id=1, name='Unknown', icon=None, raw={}))
        self.assertIsNone(row['rarity'])
        self.assertEqual(row['classes'], [])

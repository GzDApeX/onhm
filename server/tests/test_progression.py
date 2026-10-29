"""Hero XP: [I] curve, v5 migration, fields 57/58 at login, kill XP, level-up, relog."""
import asyncio
from pathlib import Path
import sqlite3
import struct
import tempfile
import unittest

from ocserver import progression as pg
from ocserver.config import Config
from ocserver.db import Database, SCHEMA
from ocserver.gameserver import WorldServer
from ocserver.protocol import character as ch, world
from ocserver.protocol.framing import C2SEncoder
from ocserver.protocol.packet import PacketReader, PacketWriter
from test_gameplay import fixture, read_frame
from test_protocol import sample_logon


def hero_fields(body, name):
    """Fields 1..31 and 0x20..0x50 from a 0x94 hero body (world.build_hero_object_create)."""
    r = PacketReader(body)
    r.raw(8 + 40)
    fields = {i: r.u32() for i in world.UNIT_FIELDS}
    r.raw(3 + 8)
    assert r.raw(2 + len(name)) == struct.pack('<H', len(name)) + name.encode()
    r.raw(2 + 4 + 4 * world.VIP_U32)
    fields.update({i: r.u32() for i in world.PLAYER_FIELDS})
    return fields


class CurveTests(unittest.TestCase):
    def test_required_xp_and_cap(self):
        # live readings (player_curves.json): 250 at 1, 7,000 at 10, 346,500 at 59; 60.. extended
        self.assertEqual([pg.required_xp(n) for n in (1, 10, 59)], [250, 7000, 346500])
        self.assertGreater(pg.required_xp(69), pg.required_xp(59))
        self.assertEqual(pg.required_xp(70), 0)
        self.assertEqual(pg.required_xp(80), 0)  # GM-set levels above the cap: full bar
        self.assertEqual(pg.level_cap({'level_cap': 70}), 70)
        self.assertEqual(pg.level_cap(None), pg.DEFAULT_LEVEL_CAP)

    def test_kill_xp_by_level_difference(self):
        # every live reading (hero level, creature level, XP shown)
        for hero, creature, shown in ((10, 10, 100), (10, 12, 110), (10, 15, 125), (10, 25, 150), (10, 9, 90),
                                      (10, 8, 80), (10, 7, 40), (10, 5, 0), (30, 30, 200), (30, 27, 100),
                                      (30, 25, 33), (30, 24, 0), (50, 50, 300), (50, 40, 0)):
            self.assertEqual(pg.kill_xp(creature, hero), shown, (hero, creature))
        self.assertEqual(pg.kill_xp(10, 10, rank=2), 2 * pg.kill_xp(10, 10))   # elites pay double

    def test_add_xp_multi_level_and_cap(self):
        r1, r2, r69 = pg.required_xp(1), pg.required_xp(2), pg.required_xp(69)
        self.assertEqual(pg.add_xp(1, r1 - 20, 50), (2, 30, 1))
        self.assertEqual(pg.add_xp(1, 0, r1 + r2 + 5), (3, 5, 2))
        self.assertEqual(pg.add_xp(69, r69 - 100, 500), (70, 0, 1))
        self.assertEqual(pg.add_xp(70, 0, 500), (70, 0, 0))
        self.assertEqual(pg.add_xp(80, 0, 500), (80, 0, 0))
        self.assertEqual(pg.clamp_xp(2, 99999), pg.required_xp(2) - 1)
        self.assertEqual(pg.clamp_xp(70, 9999), 0)


class MigrationTests(unittest.TestCase):
    def test_v5_keeps_existing_characters(self):
        with tempfile.TemporaryDirectory() as directory:
            path = str(Path(directory) / 'live.sqlite3')
            conn = sqlite3.connect(path)
            for i, script in enumerate(SCHEMA[:4], start=1):
                conn.executescript(script)
                conn.execute(f'PRAGMA user_version = {i}')
            conn.execute("INSERT INTO accounts (name, created_at) VALUES ('krys', 0)")
            conn.execute("INSERT INTO characters (account_id, name, race, class, gender, level, created_at, money)"
                         " VALUES (1, 'SoReZ', 1, 2, 0, 70, 0, 99)")
            conn.commit()
            conn.close()
            db = Database(path)
            row = db.find_character('SoReZ')
            self.assertEqual((row['level'], row['money'], row['xp']), (70, 99, 0))
            self.assertEqual(db.conn.execute('PRAGMA user_version').fetchone()[0], len(SCHEMA))
            db.set_character_progress(row['guid'], 71, 5)
            self.assertEqual(tuple(db.get_character(row['guid'])[k] for k in ('level', 'xp')), (71, 5))
            db.close()


class XpFlowTests(unittest.IsolatedAsyncioTestCase):
    async def asyncSetUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.cfg = Config(gameplay_enabled=True, gameplay_data_path=str(Path(self.temp.name) / 'absent'),
                          admin_catalog_dir=self.temp.name, capture_dir=str(Path(self.temp.name) / 'captures'))
        self.db = Database(':memory:')
        self.server = WorldServer(self.cfg, self.db)
        self.server.gameplay_data = dict(fixture(), level_cap=70)
        self.server.item_catalog = {}
        await self.server.start(port=0)
        self.connections = []
        reader, writer, enc = await self.connect()
        self.send(writer, enc, 0x47, PacketWriter().str16('Hero').u8(1).u8(0).u16(0).raw(bytes(5)).bytes())
        await read_frame(reader)
        _, body = await read_frame(reader)
        r = PacketReader(body); r.u32(); self.guid = r.u64()
        self.conn = (reader, writer, enc)

    async def asyncTearDown(self):
        for _, writer, _ in self.connections:
            writer.close()
            await writer.wait_closed()
        await asyncio.sleep(0)
        await self.server.stop()
        self.db.close()
        self.temp.cleanup()

    @staticmethod
    def send(writer, enc, op, payload=b''):
        writer.write(enc.encode(op, payload))

    async def connect(self):
        reader, writer = await asyncio.open_connection('127.0.0.1', self.server.port)
        enc = C2SEncoder()
        self.connections.append((reader, writer, enc))
        self.send(writer, enc, 4, sample_logon('xp').build())
        await read_frame(reader)
        return reader, writer, enc

    async def enter(self, conn):
        """Select + LoadMapFinish; returns (session, hero fields from the 0x94 hero create)."""
        reader, writer, enc = conn
        self.send(writer, enc, 0x43, PacketWriter().u64(self.guid).bytes())
        await read_frame(reader); await read_frame(reader)
        self.send(writer, enc, 0x4e)
        fields = None
        while True:
            op, body = await read_frame(reader)
            if op == 0x94 and fields is None:
                fields = hero_fields(body, 'Hero')
            if op == 0x56:
                break
        session = next(s for s in self.server.sessions if s.selected_guid == self.guid & 0xffffffff)
        return session, fields

    async def kill(self, conn, session, entry=7):
        reader, writer, enc = conn
        game = session.gameplay
        game.ready_at = 0
        guid = game.add_creature(entry)
        self.assertEqual((await read_frame(reader))[0], 0x94)
        game.creatures[guid]['hp'] = 1
        self.send(writer, enc, 0x247, struct.pack('<IQ', 5233, guid))
        self.assertEqual([(await read_frame(reader))[0] for _ in range(5)], [0x24a, 0x24b, 0x9e, 0x256, 0x507])

    async def test_login_sends_saved_xp_pair(self):
        self.db.set_character_progress(self.guid & 0xffffffff, 12, 1234)
        session, fields = await self.enter(self.conn)
        self.assertEqual((fields[ch.F_LEVEL], fields[ch.F_XP], fields[ch.F_REQUIRED_XP]), (12, 1234, pg.required_xp(12)))
        self.assertEqual(session.hero_fields[ch.F_XP], 1234)

    async def test_kill_grants_xp_levels_up_and_survives_relog(self):
        db_guid = self.guid & 0xffffffff
        r1, r2 = pg.required_xp(1), pg.required_xp(2)
        first = pg.kill_xp(1, 1)                       # the level-1 creature, hero level 1
        self.db.set_character_xp(db_guid, r1 - first + 30)
        session, fields = await self.enter(self.conn)
        self.assertEqual((fields[ch.F_XP], fields[ch.F_REQUIRED_XP]), (r1 - first + 30, r1))
        reader = self.conn[0]
        await self.kill(self.conn, session)
        op, body = await read_frame(reader)
        # [C] 0x9E: 59-bit mask, fields 3, 57, 58 ascending -> level 2, 30 / XP to level 3.
        self.assertEqual((op, body), (0x9e, struct.pack('<QIIIIII', self.guid, 59, 1 << 3,
                                                        (1 << 25) | (1 << 26), 2, 30, r2)))
        op, body = await read_frame(reader)
        self.assertEqual((op, body), (0xa1, struct.pack('<IB', first, 1)))  # [C] HandleGetExp
        # Level-up refreshes stats: 0x9E max HP/resource, then 0x99 attributes (hero_stats.py).
        self.assertEqual((await read_frame(reader))[0], 0x9e)
        self.assertEqual((await read_frame(reader))[0], 0x99)
        self.assertEqual(tuple(self.db.get_character(db_guid)[k] for k in ('level', 'xp')), (2, 30))
        # A plain kill: XP pair only, no level flag.
        second = pg.kill_xp(1, 2)                      # one level below: -10 %
        await self.kill(self.conn, session)
        op, body = await read_frame(reader)
        self.assertEqual((op, body), (0x9e, struct.pack('<QIIIII', self.guid, 59, 0,
                                                        (1 << 25) | (1 << 26), 30 + second, r2)))
        self.assertEqual(await read_frame(reader), (0xa1, struct.pack('<IB', second, 0)))
        # Relog on a fresh connection: the hero create carries the saved pair.
        self.conn[1].close()
        await asyncio.sleep(0.05)
        _, fields = await self.enter(await self.connect())
        self.assertEqual((fields[ch.F_LEVEL], fields[ch.F_XP], fields[ch.F_REQUIRED_XP]), (2, 30 + second, r2))

    async def test_cap_and_gm_level_reset(self):
        db_guid = self.guid & 0xffffffff
        self.db.set_character_progress(db_guid, 70, 0)
        session, fields = await self.enter(self.conn)
        self.assertEqual((fields[ch.F_XP], fields[ch.F_REQUIRED_XP]), (0, 0))  # full bar at the cap
        await self.kill(self.conn, session, entry=7)
        self.assertEqual(session.gameplay.award_kill(dict(name='Wolf', level=72)), 0)
        self.assertEqual(tuple(self.db.get_character(db_guid)[k] for k in ('level', 'xp')), (70, 0))
        reader, writer, enc = self.conn
        self.send(writer, enc, 0x420, PacketWriter().u32(3).u64(0).str16('.level 5').str16('').bytes())
        op, body = await read_frame(reader)   # first frame after the kill: nothing else was sent
        self.assertEqual((op, body), (0x9e, struct.pack('<QIIIIII', self.guid, 59, 1 << 3,
                                                        (1 << 25) | (1 << 26), 5, 0, pg.required_xp(5))))
        self.assertEqual(tuple(self.db.get_character(db_guid)[k] for k in ('level', 'xp')), (5, 0))

    async def test_dummies_pay_no_xp(self):
        session, _ = await self.enter(self.conn)
        game = session.gameplay
        game.templates[784] = dict(id=784, name='Dummy', name_id=784, display_id=784, raw={'4': 1, '7': 30})
        guid = game.add_creature(784)
        reader, writer, enc = self.conn
        await read_frame(reader)
        game.creatures[guid]['hp'] = 1
        self.send(writer, enc, 0x247, struct.pack('<IQ', 5233, guid))
        self.assertEqual([(await read_frame(reader))[0] for _ in range(3)], [0x24a, 0x24b, 0x256])   # a dummy: no HP change
        self.assertIn(guid, game.creatures)
        self.assertEqual(self.db.get_character(self.guid & 0xffffffff)['xp'], 0)
        self.assertEqual(session.hero_fields[ch.F_XP], 0)


if __name__ == '__main__':
    unittest.main()

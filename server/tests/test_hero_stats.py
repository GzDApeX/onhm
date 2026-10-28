"""Hero max HP/resource and the CharacterAttribute block (hero_stats.py).

Slot layout is [C] (CharacterAttribute::read @0x10010a1fc and the character pages, see
docs/GAMEPLAY.md); base numbers are [I] formulas, item bonuses come from items.tbl columns.
"""
import asyncio
import struct
import tempfile
import unittest
from pathlib import Path

from ocserver import hero_stats as hs
from ocserver.config import Config
from ocserver.db import Database
from ocserver.gameserver import WorldServer
from ocserver.protocol import character as ch
from ocserver.protocol.framing import C2SEncoder
from ocserver.protocol.packet import PacketReader, PacketWriter

from test_equip import read_frame
from test_progression import hero_fields
from test_protocol import sample_logon

# Shipped items.tbl rows (data/catalog/items.json raw, trimmed to the columns used).
MILITIA_MAIL = {'1': 4, '2': 4, '11': 5, '28': 11, '29': 4, '30': 12, '31': 4, '32': 18, '33': 5,
                '54': 99}                                   # +4 Str, +4 Agi, crit 5, 99 armour
STAFF_OF_THOUSAND_MOUNTS = {'1': 2, '2': 11, '11': 15, '28': 13, '29': 5, '30': 14, '31': 7,
                            '48': 39.0, '49': 69.0, '55': 3000}   # +5 Sta, +7 Wis, 39-69 dmg, 3.0 s


def f32(word):
    return struct.unpack('<f', struct.pack('<I', word))[0]


class LayoutTests(unittest.TestCase):
    def test_wire_order_matches_client_reader(self):
        # [C] CharacterAttribute::read stores the 72 words at these struct offsets, in this order;
        # +0x6c and +0x98 are client-derived DPS and never on the wire.
        offs = hs.ATTR_OFFSETS
        self.assertEqual(len(offs), 72)
        self.assertEqual(len(set(offs)), 72)
        self.assertNotIn(0x6c, offs)
        self.assertNotIn(0x98, offs)
        self.assertEqual(offs[:27], list(range(0, 0x6c, 4)))
        self.assertEqual(offs[32:37], [0x84, 0x8c, 0x88, 0x90, 0x94])
        self.assertEqual(offs[64:], [0x108, 0x114, 0x10c, 0x118, 0x110, 0x11c, 0x120, 0x124])

    def test_labelled_slots_land_on_client_offsets(self):
        offs = hs.ATTR_OFFSETS
        expect = {hs.STRENGTH: 0x08, hs.AGILITY: 0x0c, hs.STAMINA: 0x10, hs.WISDOM: 0x14,
                  hs.ARMOR: 0x18, hs.MH_MIN: 0x1c, hs.MH_SPEED: 0x24, hs.OH_SPEED: 0x3c,
                  hs.ATTACK_POWER: 0x4c, hs.CRIT_CHANCE: 0x60, hs.RANGED_SPEED: 0x78,
                  hs.RANGED_HIT_CHANCE: 0x88, hs.RANGED_AP: 0x90, hs.HEALING_POWER: 0xb4,
                  hs.MITIGATION: 0xd0, hs.BLOCK_VALUE: 0xe0, hs.RESILIENCE: 0x120,
                  hs.PVP_REDUCTION: 0x124}
        for slot, offset in expect.items():
            self.assertEqual(offs[slot], offset, slot)
        self.assertEqual([offs[s] for s in hs.SPELL_POWER], list(range(0x9c, 0xb4, 4)))
        self.assertEqual([offs[s] for s in hs.RESISTANCE], list(range(0xf0, 0x108, 4)))

    def test_pack_floats_and_highlight_bit(self):
        values = [0] * 72
        values[hs.STRENGTH] = 0xffffffff                 # bit 31 = client highlight flag: never set
        values[hs.CRIT_CHANCE] = 0.25
        words = struct.unpack('<72I', hs.pack_attributes(values))
        self.assertEqual(words[hs.STRENGTH], 0x7fffffff)
        self.assertEqual(f32(words[hs.CRIT_CHANCE]), 0.25)
        with self.assertRaises(ValueError):
            hs.pack_attributes([0] * 71)
        self.assertEqual(len(hs.build_player_attribute_respon(values)), 4 * 72)


class FormulaTests(unittest.TestCase):
    def test_resource_kind_by_class(self):
        # [C] ChrBasePage::UpdateProperty: class 1 Morale, 3 Vigor, otherwise MP.
        self.assertEqual([hs.resource_name(c) for c in (1, 2, 3, 4)], ['Morale', 'MP', 'Vigor', 'MP'])
        self.assertEqual(hs.compute(1, 30)['max_resource'], 100)
        self.assertEqual(hs.compute(3, 1)['max_resource'], 100)
        self.assertGreater(hs.compute(2, 30)['max_resource'], hs.compute(2, 1)['max_resource'])

    def test_growth_with_level(self):
        for klass in (1, 2, 3, 4):
            low, high = hs.compute(klass, 1), hs.compute(klass, 70)
            self.assertGreater(high['max_hp'], low['max_hp'])
            for slot in (hs.STRENGTH, hs.AGILITY, hs.STAMINA, hs.WISDOM):
                self.assertGreater(high['attributes'][slot], low['attributes'][slot])
            self.assertTrue(all(isinstance(v, float) for i, v in enumerate(low['attributes'])
                                if i in hs.FLOAT_SLOTS))

    def test_class_profiles_favour_their_main_stat(self):
        warrior, mage, ranger = (hs.compute(c, 40)['attributes'] for c in (1, 2, 3))
        self.assertGreater(warrior[hs.STRENGTH], mage[hs.STRENGTH])
        self.assertGreater(mage[hs.WISDOM], warrior[hs.WISDOM])
        self.assertGreater(ranger[hs.AGILITY], warrior[hs.AGILITY])

    def test_hp_and_mana_match_the_live_readings(self):
        # player_curves.json: max HP / mana shown with nothing worn (live readings)
        self.assertEqual(hs.compute(1, 60)['max_hp'], 4461)
        self.assertEqual(hs.compute(2, 60)['max_hp'], 2525)
        self.assertEqual(hs.compute(2, 60)['max_resource'], 5818)
        self.assertEqual(hs.compute(3, 52)['max_hp'], 2785)
        self.assertEqual(hs.compute(4, 60)['max_resource'], 5262)
        self.assertGreater(hs.compute(1, 70)['max_hp'], hs.compute(1, 60)['max_hp'])

    def test_attack_power_matches_the_live_readings(self):
        for klass, level, strength, agility, shown in ((1, 60, 121, 72, 402), (2, 60, 20, 28, 194),
                                                       (3, 60, 64, 124, 288), (4, 60, 85, 73, 270),
                                                       (1, 1, 21, 12, 25), (3, 20, 21, 46, 87)):
            self.assertEqual(hs.attack_power(klass, level, strength, agility), shown)

    def test_item_stat_pairs_armour_and_weapon(self):
        bare = hs.compute(2, 16)
        geared = hs.compute(2, 16, {4: MILITIA_MAIL, 13: STAFF_OF_THOUSAND_MOUNTS})
        a, b = geared['attributes'], bare['attributes']
        self.assertEqual(a[hs.STRENGTH] - b[hs.STRENGTH], 4)
        self.assertEqual(a[hs.AGILITY] - b[hs.AGILITY], 4)
        self.assertEqual(a[hs.STAMINA] - b[hs.STAMINA], 5)
        self.assertEqual(a[hs.WISDOM] - b[hs.WISDOM], 7)
        self.assertEqual(a[hs.CRIT], 5)
        self.assertGreater(a[hs.CRIT_CHANCE], b[hs.CRIT_CHANCE])
        self.assertEqual(a[hs.ARMOR] - b[hs.ARMOR], 99 + 2 * 4)        # col 54 + [I] 2 per Agility
        self.assertEqual((a[hs.MH_MIN], a[hs.MH_MAX], a[hs.MH_SPEED]), (39, 69, 3000))
        self.assertEqual((b[hs.MH_MIN], b[hs.MH_MAX], b[hs.MH_SPEED]), hs.UNARMED)
        self.assertEqual(geared['max_hp'] - bare['max_hp'], 10 * 5)       # 10 HP per Stamina past 20
        self.assertEqual(geared['max_resource'] - bare['max_resource'], 15 * 7)   # 15 MP per Wisdom

    def test_health_mana_and_resistance_types(self):
        ring = {'1': 4, '28': 1, '29': 30, '30': 2, '31': 40, '32': 3, '33': 6, '34': 9, '35': 2,
                '36': 15, '37': -5}
        bare, geared = hs.compute(4, 10), hs.compute(4, 10, {8: ring})
        self.assertEqual(geared['max_hp'] - bare['max_hp'], 30)
        self.assertEqual(geared['max_resource'] - bare['max_resource'], 40)
        resist = [geared['attributes'][s] for s in hs.RESISTANCE]
        self.assertEqual(resist, [8, 2, 2, 2, 2, 2])                    # fire 6 + all 2
        self.assertEqual(geared['attributes'][hs.ATTACK_POWER] - bare['attributes'][hs.ATTACK_POWER], 0)
        # Morale/Vigor pools ignore item Mana.
        self.assertEqual(hs.compute(1, 10, {8: ring})['max_resource'], 100)


class StatsEndToEnd(unittest.IsolatedAsyncioTestCase):
    async def asyncSetUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.cfg = Config(bind_host="127.0.0.1", capture_dir=str(Path(self.tmp.name) / "cap"))
        self.db = Database(":memory:")
        self.server = WorldServer(self.cfg, self.db)
        self.server.item_catalog = {4104: {'id': 4104, 'raw': STAFF_OF_THOUSAND_MOUNTS},
                                    3: {'id': 3, 'raw': MILITIA_MAIL}}
        await self.server.start(port=0)
        self.reader, self.writer = await asyncio.open_connection("127.0.0.1", self.server.port)
        self.enc = C2SEncoder()
        self.send(0x04, sample_logon("stats").build())
        await read_frame(self.reader)
        self.send(0x47, PacketWriter().str16("Hero").u8(2).u8(0).u16(0).u8(1).u8(2).u8(3).u8(4).u8(5).bytes())
        await read_frame(self.reader)
        _, body = await read_frame(self.reader)
        r = PacketReader(body); r.u32(); self.guid = r.u64()
        self.db_guid = self.guid & 0xffffffff
        self.row = self.db.get_character(self.db_guid)
        self.db.set_character_progress(self.db_guid, 16, 0)
        self.staff = self.db.add_item(self.db_guid, 4104)
        self.send(0x43, PacketWriter().u64(self.guid).bytes())
        await read_frame(self.reader); await read_frame(self.reader)
        self.send(0x4E)
        self.hero = None
        while True:
            op, body = await read_frame(self.reader)
            if op == 0x94 and self.hero is None:
                self.hero = body
            if op == 0x56:
                break
        self.session = next(iter(self.server.sessions))

    async def asyncTearDown(self):
        self.writer.close()
        await self.writer.wait_closed()
        await self.server.stop()
        self.db.close()
        self.tmp.cleanup()

    def send(self, opcode, payload=b""):
        self.writer.write(self.enc.encode(opcode, payload))

    async def test_login_sends_full_hp_resource_and_attributes(self):
        expected = hs.compute(self.row['class'], 16)
        fields = hero_fields(self.hero, 'Hero')
        self.assertEqual((fields[ch.F_HP], fields[ch.F_MAX_HP]), (expected['max_hp'],) * 2)
        self.assertEqual((fields[ch.F_RESOURCE], fields[ch.F_MAX_RESOURCE]), (expected['max_resource'],) * 2)
        # Hero tail: CharacterAttribute (72 u32), u32 quest count, u32, u8 x 8.
        block = self.hero[-16 - 288:-16]
        self.assertEqual(block, hs.pack_attributes(expected['attributes']))
        self.assertGreater(struct.unpack_from('<I', block, 4 * hs.STRENGTH)[0], 0)

    async def test_request_player_attribute(self):
        # [C] 0x0098 (u64 guid) -> 0x0099 = 72 u32, loaded into the hero.
        self.send(0x98, struct.pack('<Q', self.guid))
        op, body = await read_frame(self.reader)
        self.assertEqual(op, 0x99)
        self.assertEqual(body, hs.pack_attributes(hs.compute(self.row['class'], 16)['attributes']))
        self.send(0x98, struct.pack('<Q', self.guid + 1))     # someone else: no reply
        self.send(0x15, struct.pack('<I', 9))
        self.assertEqual((await read_frame(self.reader))[0], 0x16)

    async def test_equip_updates_hp_fields_and_attribute_blocks(self):
        before = hs.compute(self.row['class'], 16)
        after = hs.compute(self.row['class'], 16, {13: STAFF_OF_THOUSAND_MOUNTS})
        self.send(0x319, struct.pack('<iQBi', self.staff['slot'], self.staff['guid'], 1, -1))
        self.assertEqual((await read_frame(self.reader))[0], 0x314)
        op, body = await read_frame(self.reader)
        self.assertEqual(op, 0x9e)          # max HP/resource rose; full HP stays full
        self.assertEqual(self.session.hero_fields[ch.F_MAX_HP], after['max_hp'])
        self.assertEqual(self.session.hero_fields[ch.F_HP], after['max_hp'])
        self.assertGreater(after['max_hp'], before['max_hp'])
        packed = hs.pack_attributes(after['attributes'])
        op, body = await read_frame(self.reader)
        self.assertEqual((op, body[-288:]), (0x315, packed))
        op, body = await read_frame(self.reader)
        self.assertEqual((op, body), (0x31a, struct.pack('<I', 0x6000) + packed))

    async def test_damaged_hero_keeps_hp_when_gear_changes(self):
        self.session.hero_fields[ch.F_HP] = 50
        self.send(0x319, struct.pack('<iQBi', self.staff['slot'], self.staff['guid'], 1, -1))
        self.assertEqual([(await read_frame(self.reader))[0] for _ in range(4)], [0x314, 0x9e, 0x315, 0x31a])
        self.assertEqual(self.session.hero_fields[ch.F_HP], 50)
        self.send(0x319, struct.pack('<iQBi', 13, self.staff['guid'], 1, -1))   # unequip
        for _ in range(4):
            await read_frame(self.reader)
        self.assertEqual(self.session.hero_fields[ch.F_HP], 50)
        self.assertEqual(self.session.hero_fields[ch.F_MAX_HP], hs.compute(self.row['class'], 16)['max_hp'])

    async def test_level_command_refills_and_resends_attributes(self):
        self.session.hero_fields[ch.F_HP] = 1
        self.send(0x420, PacketWriter().u32(3).u64(0).str16('.level 30').str16('').bytes())
        ops = [(await read_frame(self.reader)) for _ in range(5)]
        self.assertEqual([op for op, _ in ops], [0x9e, 0xa1, 0x9e, 0x99, 0x421])
        expected = hs.compute(self.row['class'], 30, {})
        self.assertEqual(ops[3][1], hs.pack_attributes(expected['attributes']))
        self.assertEqual(self.session.hero_fields[ch.F_HP], expected['max_hp'])


if __name__ == "__main__":
    unittest.main()

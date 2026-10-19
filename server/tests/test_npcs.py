"""NPCs (npcs.py, protocol/npc.py): exact bytes, data classification, and the world flow of
spawning, talking, opening a vendor, buying and selling."""
import asyncio
import json
from pathlib import Path
import struct
import tempfile
import unittest

from ocserver.config import Config
from ocserver.db import Database
from ocserver.gameserver import WorldServer
from ocserver.npcs import is_interactive, is_npc
from ocserver.protocol import character, npc
from ocserver.protocol.creature import build_creature_create
from ocserver.protocol.framing import C2SEncoder
from ocserver.protocol.packet import PacketReader, PacketWriter
from test_gameplay import read_frame
from test_protocol import sample_logon

DATA = Path(__file__).resolve().parents[1] / 'data/catalog'
NPC = 0x40a00000063
GUARD, MERCHANT, WOLF = 727, 1272, 7
HORSE, BANDIT = 976, 861   # ambient friendly (col 6 = 1), aggressive without a wildlife name


def fixture():
    def creature(entry, name, **raw):
        return dict(id=entry, name=name, name_id=entry, display_id=entry, raw={'4': 5, '7': 30, **raw})
    return dict(spells=[dict(id=5, name='Attack', visual_id=0, raw={'16': 0})],
                creatures=[creature(GUARD, 'Guard', **{'11': 1, '56': 87}),
                           creature(MERCHANT, 'Merchant1-10', **{'11': 0x14}),
                           creature(WOLF, 'Wolf'),
                           creature(800, 'Old Huge Mountain Bear'),    # quest NPC, wildlife name
                           creature(HORSE, 'Horse', **{'6': 1}),
                           creature(BANDIT, 'Stone Hand Bandit', **{'6': 0})],
                spawns=[], class_skillsets={})


class BuilderTests(unittest.TestCase):
    def test_gossip_bytes(self):
        self.assertEqual(npc.build_gossip(NPC, 353), struct.pack('<QI', NPC, 353))
        self.assertEqual(npc.parse_gossip_choose(struct.pack('<QIII', NPC, 2, 1, 87)), (NPC, 2, 1, 87))
        self.assertEqual(npc.parse_guid(struct.pack('<Q', NPC)), NPC)

    def test_merchandise_bytes(self):
        # One empty gold tab: u32 tab count, u32 [U], u32 item count, u32 currency.
        self.assertEqual(npc.build_merchandise([]), struct.pack('<4I', 1, 0, 0, 0))
        raw = {'1': 0, '2': 0, '3': 900, '5': 2, '8': 8, '9': 2}
        body = npc.build_merchandise([[(3000, raw), (3001, {})]])
        self.assertEqual(body[:16], struct.pack('<4I', 1, 0, 2, 0))
        first = body[16:16 + 96]
        self.assertEqual(len(body), 16 + 2 * 96)   # [C] each record >= 0x60 bytes with 0 pairs
        self.assertEqual(struct.unpack_from('<Q9I', first),
                         (0, 0, 900, 0, 3000, 0, 0, 0, 2, 1))
        self.assertEqual(struct.unpack_from('<I', first, 0x40)[0], 0)   # pair count
        self.assertEqual(struct.unpack_from('<I', first, 0x44)[0], 0)   # <= 3 after the pairs
        self.assertEqual(struct.unpack_from('<I', body, 16 + 96 + 8)[0], 1)   # second slot
        with self.assertRaises(ValueError):
            npc.build_merchandise([[]] * 5)

    def test_buy_sell_bytes_and_prices(self):
        self.assertEqual(npc.parse_buy(struct.pack('<QIIII', NPC, 0, 3, 3000, 1)), (NPC, 0, 3, 3000, 1))
        self.assertEqual(npc.parse_sell(struct.pack('<QiQ', NPC, 21, 0x400000001)), (NPC, 21, 0x400000001))
        self.assertEqual(npc.build_buy_respon(), bytes.fromhex('00600000' '00'))
        self.assertEqual(npc.build_sell_respon(), bytes.fromhex('00600000'))
        self.assertEqual(npc.buy_price({'8': 8}, 3), 24)
        self.assertEqual(npc.sell_price({'9': 2}, 5), 10)
        self.assertEqual(npc.sell_price({'9': 2, '6': 1}, 5), 0)

    def test_creature_create_carries_flags_and_team(self):
        body = build_creature_create(NPC, GUARD, 1, 1, (1., 2., 3.), team=0, npc_flags=0x2000001)
        self.assertEqual(len(body), 339)
        self.assertEqual(struct.unpack_from('<I', body, len(body) - 12)[0], 0x2000001)   # +0x630
        self.assertEqual(struct.unpack_from('<I', body, len(body) - 48)[0], 0)          # +0x3b8
        self.assertEqual(body[-8:], bytes(7) + b'\x01')
        plain = build_creature_create(NPC, GUARD, 1, 1, (1., 2., 3.))
        self.assertEqual(struct.unpack_from('<I', plain, len(plain) - 12)[0], 0)

    def test_classification(self):
        creatures = {r['id']: r for r in fixture()['creatures']}
        self.assertTrue(is_npc(creatures[GUARD]))
        self.assertTrue(is_npc(creatures[MERCHANT]))
        self.assertFalse(is_npc(creatures[WOLF]))
        self.assertFalse(is_npc(creatures[800]))
        self.assertTrue(is_npc(creatures[800], {800}))
        self.assertTrue(is_npc(creatures[HORSE]))
        self.assertFalse(is_interactive(creatures[HORSE]))
        self.assertFalse(is_npc(creatures[BANDIT]))


@unittest.skipUnless((DATA / 'npcs.json').exists(), 'extracted data absent')
class ShippedDataTests(unittest.TestCase):
    def test_shipped_npcs(self):
        data = json.loads((DATA / 'gameplay.json').read_text())
        extra = json.loads((DATA / 'npcs.json').read_text())
        quest = set(extra['quest_npcs'])
        creatures = {r['id']: r for r in data['creatures']}
        npcs = {k for k, r in creatures.items() if is_npc(r, quest)}
        talk = {k for k, r in creatures.items() if is_interactive(r, quest)}
        self.assertEqual((len(talk), len(npcs)), (1414, 2097))   # + 683 friendly ambient templates
        self.assertEqual(sum(1 for s in data['spawns'] if s['entry'] in talk), 1836)
        self.assertEqual(sum(1 for s in data['spawns'] if s['entry'] in npcs), 2709)
        # [I data] col 6 = 1: town guards, horses and monks are friendly, "Tamed Wolf" too.
        self.assertTrue(all(is_npc(creatures[e], quest) for e in (844, 976, 835, 1322, 872)))
        self.assertEqual(creatures[GUARD]['raw']['11'], 1)
        self.assertIn(creatures[GUARD]['raw']['56'], extra['gossip_menus'])
        self.assertTrue(creatures[MERCHANT]['raw']['11'] & npc.FLAG_VENDOR)
        self.assertFalse(any(is_npc(r, quest) for r in creatures.values() if r['name'] == 'Prairie Wolf'))
        # [I] link_menu=N -> current + N: the guild Q&A menu's three answers exist.
        self.assertTrue({88, 89, 90} <= set(extra['gossip_menus']))
        self.assertIn(3000, extra['sell_programs']['4'])   # Human_Newpie_InnKeeper sells bread


class NpcFlowTests(unittest.IsolatedAsyncioTestCase):
    async def asyncSetUp(self):
        self.temp = tempfile.TemporaryDirectory()
        root = Path(self.temp.name)
        (root / 'npcs.json').write_text(json.dumps(dict(
            quest_npcs=[800], gossip_menus=[87, 88, 89, 90], sell_programs={'4': [3000, 999, 3000]})))
        self.cfg = Config(gameplay_enabled=True, gameplay_data_path=str(root / 'gameplay.json'),
                          admin_catalog_dir=self.temp.name, capture_dir=str(root / 'captures'),
                          gameplay_vendor_programs={str(MERCHANT): [4]})
        self.db = Database(':memory:')
        self.server = WorldServer(self.cfg, self.db)
        self.server.gameplay_data = fixture()
        self.server.item_catalog = {3000: dict(id=3000, name='Dinner Bread',
                                               raw={'3': 900, '5': 2, '8': 8, '9': 2})}
        await self.server.start(port=0)
        self.reader, self.writer = await asyncio.open_connection('127.0.0.1', self.server.port)
        self.enc = C2SEncoder()
        self.send(4, sample_logon('npcs').build())
        await read_frame(self.reader)
        self.send(0x47, PacketWriter().str16('Hero').u8(1).u8(0).u16(0).raw(bytes(5)).bytes())
        await read_frame(self.reader)
        _, body = await read_frame(self.reader)
        r = PacketReader(body); r.u32(); self.guid = r.u64()
        self.send(0x43, PacketWriter().u64(self.guid).bytes())
        await read_frame(self.reader); await read_frame(self.reader)
        self.send(0x4e)
        while (await read_frame(self.reader))[0] != 0x56:
            pass
        self.session = next(iter(self.server.sessions))
        self.game = self.session.gameplay
        if self.game.refresh_timer:
            self.game.refresh_timer.cancel()
        x, y, z = self.session.hero_pos
        spawns = [dict(id=0x63, entry=GUARD, map=self.session.map_id, x=x + 3, y=y, z=z, facing=0),
                  dict(id=0x64, entry=MERCHANT, map=self.session.map_id, x=x - 4, y=y, z=z, facing=0),
                  dict(id=0x65, entry=WOLF, map=self.session.map_id, x=x, y=y, z=z + 3, facing=0),
                  dict(id=0x66, entry=800, map=self.session.map_id, x=x, y=y, z=z + 900, facing=0)]
        self.game.spawns = spawns
        self.game.npcs.spawns = [s for s in spawns if s['entry'] in self.game.npcs.templates]

    async def asyncTearDown(self):
        self.writer.close()
        await self.writer.wait_closed()
        await asyncio.sleep(0)
        await self.server.stop()
        self.db.close()
        self.temp.cleanup()

    def send(self, op, payload=b''):
        self.writer.write(self.enc.encode(op, payload))

    async def expect(self, op):
        got, body = await read_frame(self.reader)
        self.assertEqual(hex(got), hex(op))
        return body

    async def spawn_all(self):
        self.game.refresh()
        created = {}
        for _ in range(3):
            body = await self.expect(0x94)
            created[struct.unpack_from('<Q', body)[0]] = body
        return created

    async def test_npcs_spawn_friendly_with_flags_beside_wildlife(self):
        created = await self.spawn_all()
        guard, merchant, wolf = (0x40a << 32) | 0x63, (0x40a << 32) | 0x64, (0x40a << 32) | 0x65
        self.assertEqual(set(created), {guard, merchant, wolf})
        flags = lambda body: struct.unpack_from('<I', body, len(body) - 12)[0]
        team = lambda body: struct.unpack_from('<I', body, len(body) - 48)[0]
        self.assertEqual((flags(created[guard]), team(created[guard])), (1, 0))
        self.assertEqual((flags(created[merchant]), team(created[merchant])), (0x14, 0))
        self.assertEqual((flags(created[wolf]), team(created[wolf])), (0, 1))
        self.assertNotIn(guard, self.game.creatures)          # not attackable / not a mob
        self.assertIn(wolf, self.game.creatures)
        self.assertEqual(set(self.game.npcs.visible), {guard, merchant})   # 800 is out of range
        self.session.cfg.gameplay_max_npcs = 1
        self.game.npcs.reset()
        self.game.refresh()
        await self.expect(0x94)
        self.assertEqual(set(self.game.npcs.visible), {guard})   # nearest first, within the limit

    async def test_ambient_npcs_and_unnamed_hostiles(self):
        x, y, z = self.session.hero_pos
        m = self.session.map_id
        horse, guard, bandit = ((0x40a << 32) | i for i in (0x70, 0x71, 0x72))
        spawns = [dict(id=0x70, entry=HORSE, map=m, x=x + 1, y=y, z=z, facing=0),
                  dict(id=0x71, entry=GUARD, map=m, x=x + 9, y=y, z=z, facing=0),
                  dict(id=0x72, entry=BANDIT, map=m, x=x - 9, y=y, z=z, facing=0)]
        self.game.spawns = spawns
        self.game.npcs.spawns = [s for s in spawns if s['entry'] in self.game.npcs.templates]
        self.game.refresh()
        created = {}
        for _ in range(3):
            body = await self.expect(0x94)
            created[struct.unpack_from('<Q', body)[0]] = body
        team = lambda body: struct.unpack_from('<I', body, len(body) - 48)[0]
        self.assertEqual({g: team(b) for g, b in created.items()}, {horse: 0, guard: 0, bandit: 1})
        self.assertIn(bandit, self.game.creatures)         # spawned by reaction, not by name
        self.assertEqual(set(self.game.npcs.visible), {horse, guard})
        # At the NPC limit an interactive NPC takes an ambient one's slot, never the reverse.
        self.session.cfg.gameplay_max_npcs = 1
        self.game.npcs.reset()
        self.game.npcs.visible[horse] = dict(entry=HORSE, pos=(x + 1, y, z), flags=0, menu=0)
        self.game.npcs.refresh()
        self.assertEqual(struct.unpack('<Q', await self.expect(0x9c))[0], horse)
        await self.expect(0x94)
        self.assertEqual(set(self.game.npcs.visible), {guard})
        self.game.npcs.refresh()
        self.send(0x15, struct.pack('<I', 9))
        await self.expect(0x16)                              # the horse does not push back in

    async def test_gossip_hello_links_back_and_unknown(self):
        await self.spawn_all()
        guard = (0x40a << 32) | 0x63
        self.send(0x516, struct.pack('<Q', guard))
        self.assertEqual(await self.expect(0x517), npc.build_gossip(guard, 87))
        self.send(0x518, struct.pack('<QIII', guard, 3, 1, 87))
        self.assertEqual(await self.expect(0x517), npc.build_gossip(guard, 90))
        self.send(0x519, struct.pack('<Q', guard))
        self.assertEqual(await self.expect(0x517), npc.build_gossip(guard, 87))
        self.send(0x518, struct.pack('<QIII', guard, 7, 2, 0))   # gossip script: not modelled
        self.assertEqual(await self.expect(0x517), npc.build_gossip(guard, 0))
        self.send(0x516, struct.pack('<Q', (0x40a << 32) | 0x65))   # the wolf is not an NPC
        self.send(0x15, struct.pack('<I', 9))
        await self.expect(0x16)

    async def test_vendor_programs_default_to_creature_proto_col_55(self):
        npcs = self.game.npcs
        npcs.templates[MERCHANT]['raw']['55'] = '46,138,'
        self.assertEqual(npcs.vendor_programs(MERCHANT), [4])           # config override wins
        self.cfg.gameplay_vendor_programs = {}
        self.assertEqual(npcs.vendor_programs(MERCHANT), [46, 138])     # client data otherwise
        npcs.templates[MERCHANT]['raw']['55'] = '0'
        self.assertEqual(npcs.vendor_programs(MERCHANT), [])

    async def test_vendor_list_buy_and_sell(self):
        await self.spawn_all()
        merchant = (0x40a << 32) | 0x64
        bread = self.server.item_catalog[3000]['raw']
        self.send(0x324, struct.pack('<Q', merchant))
        self.assertEqual(await self.expect(0x329), npc.build_merchandise([[(3000, bread)]]))
        self.send(0x325, struct.pack('<QIIII', merchant, 0, 0, 3000, 1))   # no money yet
        self.assertEqual(await self.expect(0x326), npc.build_buy_respon(npc.RESULT_FAILED))
        hero = self.guid & 0xffffffff
        self.db.update_character(hero, {'money': 10})
        self.session.hero_fields[character.F_MONEY] = 10
        self.send(0x325, struct.pack('<QIIII', merchant, 0, 0, 3000, 1))
        values = await self.expect(0x9e)
        self.assertIn(struct.pack('<I', 2), values)   # 10 - 8 copper
        await self.expect(0xac8)
        created = await self.expect(0x94)
        self.assertEqual(await self.expect(0x326), npc.build_buy_respon())
        [row] = self.db.list_items(hero)
        self.assertEqual((row['entry_id'], row['count']), (3000, 1))
        self.assertEqual(struct.unpack_from('<Q', created)[0], row['guid'])
        self.assertEqual(self.db.get_character(hero)['money'], 2)
        self.send(0x325, struct.pack('<QIIII', merchant, 0, 1, 3000, 1))   # stale slot
        self.assertEqual(await self.expect(0x326), npc.build_buy_respon(npc.RESULT_FAILED))
        self.send(0x327, struct.pack('<QiQ', merchant, row['slot'], row['guid']))
        await self.expect(0x9e)
        self.assertEqual(await self.expect(0x9c), struct.pack('<Q', row['guid']))
        self.assertEqual(await self.expect(0x328), npc.build_sell_respon())
        self.assertEqual(self.db.list_items(hero), [])
        self.assertEqual(self.db.get_character(hero)['money'], 4)
        self.send(0x327, struct.pack('<QiQ', merchant, row['slot'], row['guid']))   # already sold
        self.assertEqual(await self.expect(0x328), npc.build_sell_respon(npc.RESULT_FAILED))
        guard = (0x40a << 32) | 0x63
        self.send(0x324, struct.pack('<Q', guard))   # not a vendor: no list
        self.send(0x15, struct.pack('<I', 9))
        await self.expect(0x16)

    async def test_out_of_range_is_ignored(self):
        await self.spawn_all()
        x, y, z = self.session.hero_pos
        self.session.hero_pos = (x + 100, y, z)
        self.send(0x516, struct.pack('<Q', (0x40a << 32) | 0x63))
        self.send(0x15, struct.pack('<I', 9))
        await self.expect(0x16)


if __name__ == '__main__':
    unittest.main()

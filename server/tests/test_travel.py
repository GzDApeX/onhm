"""Travel (travel.py): the real trigger/spot/route data, teleporter (bus) packets, gossip teleport
scripts and summoning stones with two clients."""
import struct
import unittest

from ocserver import travel
from ocserver.protocol import character as ch
from ocserver.protocol.packet import PacketReader, PacketWriter

from test_groups import InstanceTests, World
from test_social import chat_line


class DataTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.data = travel.TravelData(__import__('json').loads(travel.DEFAULT_PATH.read_text()))

    def test_triggers_lead_to_their_spots(self):
        by_id = {t['id']: t for ts in self.data.triggers.values() for t in ts}
        city = by_id[2131]                     # "to main city" on High Forest, radius 20
        self.assertEqual((city['map'], city['radius'], city['spot']), (1, 20.0, 35))
        self.assertEqual(self.data.spots[35]['map'], 13)
        self.assertEqual(self.data.spots[by_id[2652]['spot']]['name'], 'out_main_city')
        # No destination lies inside a real trigger (no ping-pong; the made-up entrances of
        # Pirate Island and Eidolon's Horizon sit on the exit's arrival point, which is fine:
        # arriving inside a trigger does not fire it).
        for t in by_id.values():
            spot = self.data.spots.get(t['spot'])
            if spot is None:
                continue
            for back in self.data.triggers.get(spot['map'], ()):
                if back['id'] > 0:
                    self.assertFalse(travel.inside(back, spot['pos']), (t['name'], back['name']))

    def test_dungeons_without_trigger_get_an_entrance(self):
        made = [t for ts in self.data.triggers.values() for t in ts if t.get('dungeon')]
        self.assertEqual(sorted(t['dungeon'] for t in made), [22, 100])

    def test_bus_routes_and_stops(self):
        self.assertEqual(self.data.route_cost(1, 7), 45)          # Silent Town -> Cliffwatch
        self.assertEqual(self.data.route_cost(7, 1), 45)          # legs run both ways
        self.assertEqual(self.data.route_cost(1, 10), 45 + 38 + 210 + 200)   # via Windmill, Town Shore
        self.assertIsNotNone(self.data.route_cost(1, 90))         # Frostlund over the free ship legs
        self.assertTrue(self.data.spots[1]['bus'])
        self.assertFalse(self.data.spots[35]['bus'])
        self.assertEqual(self.data.passes, {7559})

    def test_stones(self):
        stones = {s['id']: s for ss in self.data.stones.values() for s in ss}
        self.assertEqual((stones[2819]['name'], stones[2819]['spell'], stones[2819]['level']),
                         ('jail_stone', 2721, 10))
        self.assertIn(507296, self.data.summon_spells)


class ArrivalFacingTests(unittest.TestCase):
    def setUp(self):
        self.t = travel.Travel.__new__(travel.Travel)
        data = travel.TravelData(__import__('json').loads(travel.DEFAULT_PATH.read_text()))
        self.t.s = type('S', (), {'server': type('Srv', (), {'travel_data': data})()})()

    def test_knahswahs_arrival_faces_away_from_the_exit(self):
        # Arrival 7.5 m from exit 2821 (radius 6) along +z, the hero's default facing: the
        # first step forward walked straight back out (seen in the client).
        dx, dy, dz = self.t.away_from_trigger(14, (-682.0, 10.0, -2098.0))
        self.assertLess(dz, -0.9)
        self.assertAlmostEqual(dx * dx + dz * dz, 1.0, places=6)

    def test_open_arrivals_keep_the_default(self):
        self.assertIsNone(self.t.away_from_trigger(13, (-285.0, 1.5, 345.0)))
        self.t.arrival_facing = None
        self.assertEqual(self.t.take_arrival_facing(), (0.0, 0.0, 1.0))


class TravelWorld(World):
    gameplay = True
    enter_map = InstanceTests.enter_map


class BusTests(TravelWorld):
    def teleporter_here(self, s, entry=1853, flags=0x2000001):
        s.gameplay.npcs.visible[(0x40a << 32) | 99] = dict(entry=entry, pos=s.hero_pos, flags=flags, menu=0)

    async def test_cost_confirm_and_money(self):
        s = self.session(self.a)
        s.map_id, s.hero_pos = 1, (-512.0, 5.0, 143.0)           # Silent Town teleporter
        self.a.send(travel.C_BUS_REQUEST, struct.pack('<II', 1, 7))
        await self.a.quiet()                                     # no teleporter in reach: no answer
        self.teleporter_here(s)
        self.a.send(travel.C_BUS_REQUEST, struct.pack('<II', 1, 7))
        self.assertEqual(await self.a.until(travel.S_BUS_COST), struct.pack('<III', 1, 7, 45))
        self.a.send(travel.C_BUS_CONFIRM, struct.pack('<II', 1, 7))
        self.assertEqual(chat_line(await self.a.until(0x421))[5], "Not enough money.")
        self.a.chat(".money 100")
        await self.a.quiet()
        self.a.send(travel.C_BUS_CONFIRM, struct.pack('<II', 1, 7))
        body = await self.a.until(0x0502)                        # same map: PlayerRevive position
        self.assertIn(struct.pack('<fff', -959.0, 36.0, -87.4), body)
        self.assertEqual(s.hero_fields[ch.F_MONEY], 55)
        self.assertEqual(self.db.get_character(s.selected_guid)['money'], 55)
        # Another map: Town Shore -> Vega Square (map 4) goes through a map change.
        self.teleporter_here(s)
        self.a.chat(".money 100000")
        await self.a.quiet()
        self.a.send(travel.C_BUS_CONFIRM, struct.pack('<II', 0xFFFFFFFF, 16))
        map_id, inst, pos = await self.enter_map(self.a, 4)
        self.assertEqual((map_id, inst, [round(v) for v in pos]), (4, 0, [2744, 40, -1229]))

    async def test_no_route_and_gossip_script(self):
        s = self.session(self.a)
        s.map_id = 1
        self.teleporter_here(s)
        self.a.send(travel.C_BUS_REQUEST, struct.pack('<II', 1, 35))      # 35 is not a stop
        self.assertEqual(chat_line(await self.a.until(0x421))[5], "You cannot teleport there from here.")
        # Orc Teleporter: script 2 "Swamp of Wyrms" -> DS-Shieldguard (map 1).
        guid = (0x40a << 32) | 77
        s.gameplay.npcs.visible[guid] = dict(entry=1879, pos=s.hero_pos, flags=0x2001, menu=52)
        self.a.send(0x0518, struct.pack('<QIII', guid, 2, 2, 0))
        body = await self.a.until(0x0502)                        # moved, then the dialog closes
        self.assertIn(struct.pack('<fff', -1260.0, 16.0, -1378.0), body)
        self.assertEqual(await self.a.until(0x0517), struct.pack('<QI', guid, 0))


class SummonTests(TravelWorld):
    async def test_stone_summons_a_member(self):
        await self.group_up()
        a, b = self.session(self.a), self.session(self.b)
        stone = next(st for st in a.travel.data.stones[1] if st['id'] == 2819)    # jail_stone
        a.map_id, a.hero_pos = 1, tuple(stone['pos'])
        a.travel.refresh()
        guid = travel.so.static_guid(travel.STONE_GUID_BASE + 2819)
        create = await self.a.until(0x0094)
        self.assertEqual(struct.unpack_from('<Q', create)[0], guid)
        # Bob is level 1: the summon fails on the level (0x068D 0xa017 to both).
        self.a.send(0x0247, struct.pack('<IQ', 2721, self.b.guid))
        r = PacketReader(await self.a.until(travel.S_SUMMON_RESULT))
        self.assertEqual((r.u64(), r.str16(), r.u64(), r.str16(), r.u32()),
                         (self.a.guid, 'Ann', self.b.guid, 'Bob', travel.SUMMON_LEVEL))
        await self.b.until(travel.S_SUMMON_RESULT)
        b.hero_fields[ch.F_LEVEL] = 10
        self.a.send(0x0247, struct.pack('<IQ', 2721, 0))                  # everyone
        r = PacketReader(await self.b.until(travel.S_SUMMON_REQUEST))
        self.assertEqual((r.str16(), r.u32()), ('Ann', 1))
        self.assertEqual([round(r.f32()) for _ in range(3)], [round(v) for v in stone['pos']])
        self.b.send(travel.C_SUMMON_ACCEPT, b'\x01')
        r = PacketReader(await self.a.until(travel.S_SUMMON_RESULT))
        r.u64(); r.str16(); r.u64(); r.str16()
        self.assertEqual(r.u32(), travel.SUMMON_OK)
        await self.b.until(0x0502)                                        # same map: moved
        self.assertLess(abs(b.hero_pos[0] - stone['pos'][0]), 2)
        # A second answer does nothing; casting far from the stone is out of range.
        self.b.send(travel.C_SUMMON_ACCEPT, b'\x01')
        a.hero_pos = (0.0, 0.0, 0.0)
        self.a.send(0x0247, struct.pack('<IQ', 2721, 0))
        self.assertEqual(struct.unpack_from('<I', await self.a.until(0x0251), 12)[0], 0x800a)

    async def test_refuse(self):
        await self.group_up()
        a, b = self.session(self.a), self.session(self.b)
        stone = next(st for st in a.travel.data.stones[1] if st['id'] == 504204)  # pirate_stone, level 8
        a.map_id, a.hero_pos = 1, tuple(stone['pos'])
        a.travel.refresh()
        b.hero_fields[ch.F_LEVEL] = 8
        self.a.send(0x0247, struct.pack('<IQ', 507296, self.b.guid))
        await self.b.until(travel.S_SUMMON_REQUEST)
        self.b.send(travel.C_SUMMON_ACCEPT, b'\x00')
        r = PacketReader(await self.a.until(travel.S_SUMMON_RESULT))
        r.u64(); r.str16(); r.u64(); r.str16()
        self.assertEqual(r.u32(), travel.SUMMON_REFUSED)


del World, InstanceTests, TravelWorld

if __name__ == '__main__':
    unittest.main()

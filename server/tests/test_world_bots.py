"""World bots (world_bots.py): zone data, population, who sees them, fair play with the heroes'
creatures, the GM command, and coasting while nobody is near."""
import json
import math
import random
import struct
import time
import unittest
from pathlib import Path

from ocserver import bots as bt, world_bots as wb
from ocserver.protocol import character as ch
import test_quests as tq

CATALOG = Path(__file__).resolve().parents[1] / 'data/catalog'


@unittest.skipUnless((CATALOG / 'world_zones.json').exists(), 'world_zones.json absent')
class ZoneDataTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.zones = {z['name']: z for z in wb.load_zones()}

    def test_every_open_world_map_has_zones(self):
        self.assertEqual({z['map'] for z in self.zones.values()}, {1, 4, 6, 7, 13, 20, 23})
        for z in self.zones.values():
            lo, hi = z['levels']
            self.assertTrue(1 <= lo <= hi <= 70, z['name'])
            self.assertTrue(z['hunts'], z['name'])
            for h in z['hunts']:
                self.assertEqual(len(h['pos']), 3)
                self.assertGreaterEqual(h['count'], 3)

    def test_levels_fit_the_places(self):
        for start in ('Camp of Awakening', 'Mendel Village', 'Tanned Land'):
            self.assertLessEqual(self.zones[start]['levels'][1], 6, start)
        self.assertEqual(self.zones['Tear Coast']['levels'], [10, 20])
        self.assertGreaterEqual(self.zones['Eternal Frostlund']['levels'][0], 60)
        self.assertGreaterEqual(self.zones['Under Realm']['levels'][0], 60)
        self.assertTrue(any(h['vendor'] for h in self.zones['Tear Coast']['hubs']))

    def test_population_follows_zone_size_and_starter_areas(self):
        sizes = {n: wb.zone_size(z, 4, 0.12) for n, z in self.zones.items()}
        self.assertEqual(min(sizes.values()), 4)
        self.assertGreater(sizes['The Great Desert'], 20)
        self.assertGreater(sizes['Arcadian Forest'], 20)            # the starter spots count 3x
        self.assertLess(sum(sizes.values()), 300)

    def test_bot_level_comes_from_a_hunting_spot_in_range(self):
        rng = random.Random(3)
        for z in self.zones.values():
            for _ in range(20):
                level, spot = wb.pick_level(z, rng)
                self.assertTrue(z['levels'][0] <= level <= z['levels'][1], z['name'])
                clamp = lambda v: max(z['levels'][0], min(z['levels'][1], v))
                self.assertTrue(clamp(spot['level'] - 2) <= level <= clamp(spot['level'] + 1), z['name'])


class NameTests(unittest.TestCase):
    def test_names_are_short_unique_and_fit_the_race(self):
        rng, taken = random.Random(1), set()
        for race in wb.RACES:
            for gender in (0, 1):
                for _ in range(10):
                    name = wb.make_name(rng, race, gender, taken)
                    self.assertLessEqual(len(name), 12)
                    self.assertNotIn(name.lower(), taken)
                    self.assertTrue(name[0].isupper())
                    taken.add(name.lower())


@unittest.skipUnless((CATALOG / 'skills.json').exists(), 'catalog absent')
class WorldBotFlowTests(tq.QuestFlowTests):
    givers = []
    test_offer_accept_kill_turn_in = None
    test_low_level_list_and_relog_restores_log = None

    async def asyncSetUp(self):
        await super().asyncSetUp()
        from ocserver.spells import SpellBook
        g = json.loads((CATALOG / 'gameplay.json').read_text())
        x, y, z = self.session.hero_pos
        self.spot = (x + 50, y, z)
        self.zone = {'id': 1, 'name': 'Test Vale', 'map': self.session.map_id, 'levels': [1, 3],
                     'hunts': [{'pos': list(self.spot), 'level': 1, 'count': 5}],
                     'hubs': [{'pos': [x - 40, y, z], 'quests': 3, 'vendor': True, 'level': 2}]}
        self.server.world_zones = [self.zone]
        self.manager = wb.WorldBots.of(self.server)
        self.manager._book = SpellBook.load(CATALOG / 'skills.json', {s['id']: s for s in g['spells']})
        self.manager.enabled = True
        self.manager.populate()
        for bot in self.manager.bots:
            bot.nav = lambda: None          # synthetic points: straight lines, whether or not the
                                            # map's navmesh finished loading in the background

    async def asyncTearDown(self):
        if self.manager.timer is not None:
            self.manager.timer.cancel()
        for bot in self.manager.bots:
            bot.stop_walk()
        await super().asyncTearDown()

    async def chat(self, text):
        self.send(0x420, tq.PacketWriter().u32(3).u64(0).str16(text).str16('').bytes())
        return await self.frames()

    def tick(self):
        self.manager.tick()
        self.manager.timer.cancel()
        self.manager.timer = None

    async def test_population_is_one_of_each_class_at_the_zones_level(self):
        bots = self.manager.bots
        self.assertEqual(len(bots), 4)
        self.assertEqual(sorted(b.klass for b in bots), [1, 2, 3, 4])
        for b in bots:
            self.assertTrue(1 <= b.level <= 3)
            self.assertTrue(bt.is_bot_guid(b.guid))
            self.assertEqual(b.map_id, self.session.map_id)
        self.assertEqual(len({b.name for b in bots}), 4)

    async def test_heroes_see_bots_near_them_and_lose_them_far_away(self):
        self.tick()
        frames = await self.frames()
        creates = {struct.unpack_from('<Q', b)[0] for op, b in frames if op == 0x94}
        self.assertEqual(creates, {b.guid for b in self.manager.bots})
        bot = self.manager.bots[0]
        self.assertIn(self.session, bot.viewers)
        bot.stop_walk()
        bot.pos = (bot.pos[0] + 500, bot.pos[1], bot.pos[2])
        self.tick()
        gone = [struct.unpack_from('<Q', b)[0] for op, b in await self.frames() if op == 0x9c]
        self.assertIn(bot.guid, gone)
        self.assertNotIn(self.session, bot.viewers)
        self.assertIsNone(self.server.groups.group_of(self.guid) if hasattr(self.server, 'groups') else None)

    async def test_bots_walk_with_player_moves(self):
        self.tick()
        await self.frames()
        bot = self.manager.bots[0]
        bot.stop_walk()
        bot.pos = self.spot                                      # its first think may have gone to the hub
        bot.travel(('hub', tuple(self.zone['hubs'][0]['pos'])))
        moves = [b for op, b in await self.frames() if op == 0x223]
        self.assertTrue(moves)
        self.assertEqual(struct.unpack_from('<Q', moves[0])[0], bot.guid)

    def wolf_near(self, bot, dx=3.0):
        guid = self.game.add_creature(tq.WOLF, (bot.pos[0] + dx, bot.pos[1], bot.pos[2]), spawn={'route': 0})
        return guid, self.game.creatures[guid]

    async def test_fair_play(self):
        self.tick()
        await self.frames()
        bot = self.manager.bots[0]
        guid, mob = self.wolf_near(bot)
        self.assertEqual(bot.prey(), guid)
        self.game.target = guid                                  # the hero has it targeted
        self.assertEqual(bot.prey(), 0)
        self.game.target = 0
        self.game.quests.wanted = lambda entry: entry == tq.WOLF     # a hero's kill objective
        self.assertEqual(bot.prey(), 0)
        del self.game.quests.wanted
        x, y, z = mob['pos']
        self.session.hero_pos = (x + 10, y, z)                   # too close to a hero
        self.assertEqual(bot.prey(), 0)

    async def test_a_bot_brings_in_a_free_spawn_near_itself(self):
        self.tick()
        await self.frames()
        bot = self.manager.bots[0]
        x, y, z = bot.pos
        row = dict(id=0x777, entry=tq.WOLF, map=self.session.map_id, x=x + 5, y=y, z=z, facing=0, route=0)
        self.game.spawns = [row]
        self.manager.spawn_cells = {}
        self.game.creatures.clear()
        orig, wb.BRING_CHANCE = wb.BRING_CHANCE, 1.0
        try:
            hero = self.session.hero_pos
            self.session.hero_pos = (x + 10, y, z)               # a hero right there: not taken
            self.assertEqual(bot.bring(), 0)
            self.session.hero_pos = hero
            guid = bot.bring()
        finally:
            wb.BRING_CHANCE = orig
        self.assertEqual(guid, (0x40a << 32) | 0x777)
        self.assertIn(guid, self.game.creatures)
        self.assertIn(guid, [struct.unpack_from('<Q', b)[0] for op, b in await self.frames() if op == 0x94])

    async def test_a_bot_kill_gives_the_hero_nothing(self):
        self.tick()
        await self.frames()
        bot = self.manager.bots[0]
        guid, mob = self.wolf_near(bot)
        await self.frames()
        xp = self.session.hero_fields.get(ch.F_XP, 0)
        bot.engage(guid, time.monotonic())
        self.assertEqual(mob['ai'], 'world')
        self.game.combat.tick()                                  # CreatureAI leaves it to the bot
        self.assertEqual(mob['ai'], 'world')
        bot.strike(guid, 10 ** 6)
        frames = await self.frames()
        self.assertNotIn(guid, self.game.creatures)
        self.assertGreater(self.game.dead_until[guid], time.monotonic())
        self.assertIn((0x507, struct.pack('<Q', guid)), [(op, b[:8]) for op, b in frames])
        self.assertNotIn(0xa1, [op for op, _ in frames])          # no XP
        self.assertEqual(self.session.hero_fields.get(ch.F_XP, 0), xp)
        self.assertNotIn(guid, self.game.corpses.corpses)         # nothing for the hero to loot
        self.assertEqual(bot.target, 0)
        self.assertEqual(bot.kills, 1)

    async def test_a_hero_who_hits_it_takes_it_over(self):
        self.tick()
        await self.frames()
        bot = self.manager.bots[0]
        guid, mob = self.wolf_near(bot)
        bot.engage(guid, time.monotonic())
        self.game.combat.aggro(guid)                             # the hero hits it
        bot.fight(time.monotonic())
        self.assertEqual(bot.target, 0)
        self.assertEqual(mob['ai'], 'chase')

    async def test_creature_fights_back_and_a_lost_fight_sends_it_home(self):
        self.tick()
        await self.frames()
        bot = self.manager.bots[0]
        guid, mob = self.wolf_near(bot, dx=1.0)
        bot.engage(guid, time.monotonic())
        bot.swing_at = 0
        bot.casting = True                                       # only the creature acts this tick
        bot.fight(time.monotonic())
        swings = [b for op, b in await self.frames() if op == 0x13e]
        self.assertTrue(swings)
        self.assertEqual(struct.unpack_from('<QQQ', swings[0])[2], bot.guid)
        bot.die(guid)
        self.assertFalse(bot.alive)
        self.assertEqual(mob['ai'], 'evade')
        bot.dead_since -= 100
        bot.think(time.monotonic())
        self.assertTrue(bot.alive)

    async def test_gm_command(self):
        frames = await self.chat('.worldbots count 2')
        self.assertEqual(len(self.manager.bots), 2)
        self.assertEqual(self.manager.per_zone, 2)
        self.assertTrue(any(op == 0x94 for op, _ in frames))
        reply = [b for op, b in await self.chat('.worldbots near') if op == 0x421]
        self.assertIn(self.manager.bots[0].name.encode(), b''.join(reply))
        frames = await self.chat('.worldbots off')
        self.assertEqual(self.manager.bots, [])
        self.assertTrue(any(op == 0x9c for op, _ in frames))
        await self.chat('.worldbots on')
        self.assertEqual(len(self.manager.bots), 2)

    async def test_bots_coast_while_nobody_is_near(self):
        bot = self.manager.bots[0]
        bot.goal = None
        bot.coast(time.monotonic())
        kind, goal = bot.goal
        self.assertIn(kind, ('hunt', 'hub', 'town'))
        self.assertIsNone(bot.walking)                           # no packets, no path search
        bot.coast(bot.arrive_at + 1)
        self.assertLessEqual(math.dist(bot.pos, goal), wb.SPREAD)
        self.assertTrue(bot.goal[0].startswith('at_'))


if __name__ == '__main__':
    unittest.main()

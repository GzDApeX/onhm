"""Creature respawns at the spawn point and idle roaming (gameplay.py, combat.py, loot.py)."""
import math
import random
import struct
import unittest

from ocserver import combat, gameplay, loot
from ocserver.protocol import character
from ocserver.protocol.creature import build_creature_create
import test_combat as tc
import test_item_spawner as spawner


class FixedRng:
    """uniform -> low end, random -> 1.0: roam legs go the full radius at angle 0 (+x)."""
    def uniform(self, low, high):
        return low

    def random(self):
        return 1.0


class SpawnDataTests(unittest.TestCase):
    def test_respawn_seconds_from_creature_proto_col_19(self):
        self.assertEqual(gameplay.respawn_seconds(dict(raw={'19': 90})), 90.0)       # Prairie Wolf
        self.assertEqual(gameplay.respawn_seconds(dict(raw={'19': 1})), 10.0)        # clamped up
        self.assertEqual(gameplay.respawn_seconds(dict(raw={'19': 999999})), 86400.0)
        self.assertEqual(gameplay.respawn_seconds(dict(raw={})), 180.0)              # default

    def test_wander_radius_only_for_movement_type_1(self):
        self.assertEqual(gameplay.wander_radius(dict(move=1, wander=4.0)), 4.0)
        self.assertEqual(gameplay.wander_radius(dict(move=0, wander=4.0)), 0.0)
        self.assertEqual(gameplay.wander_radius(dict(move=1, wander=500.0)), gameplay.MAX_WANDER_RADIUS)
        self.assertEqual(gameplay.wander_radius(dict(move=1, wander=math.nan)), 0.0)
        self.assertEqual(gameplay.wander_radius(None), 0.0)

    @unittest.skipUnless(spawner.ASSETS.exists(), 'game assets absent')
    def test_real_spawns_carry_movement_type_and_radius(self):
        from ocserver.game_data import build_game_data
        data = build_game_data(spawner.ASSETS)
        protos = {c['id']: c for c in data['creatures']}
        wolves = [r for r in data['spawns'] if r['entry'] == 756]     # Prairie Wolf
        self.assertTrue(wolves)
        self.assertTrue(all(r['wander'] == 4.0 for r in wolves))
        self.assertGreater(sum(r['move'] == 1 for r in wolves), len(wolves) // 2)   # most roam
        self.assertEqual(gameplay.respawn_seconds(protos[756]), 90.0)


class RoamAndRespawnTests(tc.CreatureCombatTests):
    """Reuses the combat fixture (logged-in hero, ticks driven by hand) without its tests."""

    async def spawn(self, offset=20, move=1, wander=4.0):
        self.game = self.session.gameplay
        self.ai = self.game.combat
        self.ai.reset()
        self.ai.rng = FixedRng()
        self.hero = character.wire_guid(self.session.selected_guid)
        x, y, z = self.session.hero_pos
        self.point = (x + offset, y, z)
        self.row = dict(id=12, entry=7, map=self.session.map_id, x=self.point[0], y=y, z=z,
                        facing=0, move=move, wander=wander)
        self.game.spawns = [self.row]
        if self.game.refresh_timer:
            self.game.refresh_timer.cancel()
        self.game.refresh()
        self.game.refresh_timer.cancel()
        guid = (0x40a << 32) | 12
        ops = await self.frames()
        self.assertEqual(ops[0], (0x94, build_creature_create(guid, 7, 7, self.session.map_id, self.point,
                                                              1, 30, display_id=7)))
        return guid

    async def test_idle_creature_roams_within_its_wander_radius(self):
        guid = await self.spawn()
        mob = self.game.creatures[guid]
        self.assertEqual((mob['home'], mob['wander']), (self.point, 4.0))
        self.ai.tick()                     # first idle tick: stagger 0 (FixedRng), so a leg starts
        dest = (self.point[0] + 4.0, self.point[1], self.point[2])
        # One 0x0096 per leg: u64 guid, u8 0, u8 0, i32 0, f32 speed 2.5, f32 0, position,
        # u32 0 path points, u8 0, destination, i32 -1 (MoveBase::LoadMoveInfoFromPack @0x100125ad4).
        self.assertEqual(await self.frames(), [(0x96, struct.pack(
            '<QBBiff3fIB3fi', guid, 0, 0, 0, combat.WANDER_SPEED, 0., *self.point, 0, 0, *dest, -1))])
        self.ai.tick(0.5)                                  # walking: the client interpolates
        self.assertEqual(await self.frames(), [])
        self.assertAlmostEqual(mob['pos'][0], self.point[0] + combat.WANDER_SPEED * 0.5, places=4)
        for _ in range(3):
            self.ai.tick(0.5)
        self.assertEqual(mob['pos'], dest)
        self.assertIsNone(mob['roam_to'])                  # arrived; the next leg waits a pause
        self.assertEqual(await self.frames(), [])
        mob['roam_at'] = 0
        self.ai.tick()                                     # same point again: too short, skipped
        self.assertEqual(await self.frames(), [])
        self.assertIsNone(mob['roam_to'])
        self.ai.rng = random.Random(7)
        mob['roam_at'] = 0
        self.ai.tick()
        ops = await self.frames()
        self.assertEqual([op for op, _ in ops], [0x96])
        self.assertLessEqual(math.dist(struct.unpack_from('<3f', ops[0][1], 39), self.point), 4.0 + 1e-4)

    async def test_movement_type_0_stands_still(self):
        guid = await self.spawn(move=0)
        self.game.creatures[guid]['roam_at'] = 0
        self.ai.tick()
        self.assertEqual(await self.frames(), [])
        self.assertEqual(self.game.creatures[guid]['pos'], self.point)

    async def test_stun_stops_a_roaming_creature(self):
        guid = await self.spawn()
        mob = self.game.creatures[guid]
        mob['roam_at'] = 0
        self.ai.tick()
        await self.frames()
        self.ai.tick(0.5)
        mob['cc_until'] = float('inf')
        self.ai.tick(0.5)
        pos = mob['pos']
        self.assertEqual(await self.frames(), [(0x96, struct.pack(
            '<QBBiff3fIB3fi', guid, 0, 0, 0, 0., 0., *pos, 0, 0, *pos, -1))])

    async def test_aggro_from_a_roam_leashes_back_to_the_spawn_point(self):
        guid = await self.spawn()
        mob = self.game.creatures[guid]
        mob['roam_at'] = 0
        self.ai.tick()
        self.ai.tick(0.5)
        await self.frames()
        self.game.hit(5233, guid, 5)
        self.assertNotIn('roam_to', mob)
        self.assertEqual(mob['ai'], 'chase')
        self.assertEqual(mob['home'], self.point)          # not where the hit landed
        await self.frames()

    async def test_killed_creature_respawns_at_its_spawn_point(self):
        guid = await self.spawn()
        mob = self.game.creatures[guid]
        self.assertEqual(mob['respawn'], 180.0)            # fixture template has no col 19
        mob['pos'] = (self.point[0] + 3, self.point[1], self.point[2])   # killed mid-roam
        self.game.templates[7]['raw']['19'] = 15
        mob['respawn'] = gameplay.respawn_seconds(self.game.templates[7])
        mob['hp'] = 1
        self.game.hit(5233, guid, 5)
        await self.frames()
        self.assertNotIn(guid, self.game.creatures)
        corpse = self.game.corpses.corpses[guid]
        self.assertLessEqual(corpse['timer'].when() - self.session.server.loop.time(), 15.0)
        self.game.refresh()                                # respawn time not up: nothing
        self.game.refresh_timer.cancel()
        self.assertNotIn(0x94, [op for op, _ in await self.frames()])
        self.game.dead_until[guid] = 0                     # time up, but the corpse still lies there
        self.game.refresh()
        self.game.refresh_timer.cancel()
        self.assertNotIn(0x94, [op for op, _ in await self.frames()])
        self.game.corpses.despawn(guid)
        self.assertEqual(await self.frames(), [(0x9c, struct.pack('<Q', guid))])
        self.game.refresh()
        self.game.refresh_timer.cancel()
        ops = await self.frames()
        # Same guid, back at the spawn row's point (not where it died), full HP.
        self.assertEqual(ops[0], (0x94, build_creature_create(guid, 7, 7, self.session.map_id, self.point,
                                                              1, 30, display_id=7)))
        self.assertEqual(self.game.creatures[guid]['hp'], 30)
        self.assertNotIn(guid, self.game.dead_until)

    async def test_respawn_takes_back_its_slot_from_a_farther_spawn(self):
        # Limit 1: the kill frees the slot, a farther spawn fills it, and when the respawn time is
        # up the nearer killed spawn replaces it (nearest spawns stay populated).
        guid = await self.spawn(offset=20)
        self.cfg.gameplay_max_creatures = 1
        x, y, z = self.session.hero_pos
        far_row = dict(self.row, id=13, x=x + 60)
        self.game.spawns = [self.row, far_row]
        far = (0x40a << 32) | 13
        self.game.creatures[guid]['hp'] = 1
        self.game.hit(5233, guid, 5)
        self.game.corpses.despawn(guid)
        await self.frames()
        self.game.refresh()
        self.game.refresh_timer.cancel()
        ops = await self.frames()
        self.assertEqual([struct.unpack_from('<Q', b)[0] for op, b in ops if op == 0x94], [far])
        self.game.dead_until[guid] = 0
        self.game.refresh()
        self.game.refresh_timer.cancel()
        ops = [(op, struct.unpack_from('<Q', b)[0]) for op, b in await self.frames() if op in (0x9c, 0x94)]
        self.assertEqual(ops, [(0x9c, far), (0x94, guid)])
        self.assertEqual(list(self.game.creatures), [guid])

    async def test_gm_spawned_creature_never_respawns_and_keeps_full_corpse_time(self):
        self.game = self.session.gameplay
        self.ai = self.game.combat
        self.ai.reset()
        x, y, z = self.session.hero_pos
        guid = self.game.add_creature(7, (x + 20, y, z))
        await self.frames()
        self.assertEqual((self.game.creatures[guid]['wander'], self.game.creatures[guid]['respawn']), (0., 0.))
        self.game.creatures[guid]['hp'] = 1
        self.game.hit(5233, guid, 5)
        await self.frames()
        self.assertNotIn(guid, self.game.dead_until)
        left = self.game.corpses.corpses[guid]['timer'].when() - self.session.server.loop.time()
        self.assertGreater(left, loot.CORPSE_SECONDS - 1)


# Run only this module's tests, not the inherited combat ones a second time.
for _name in [n for n in dir(tc.CreatureCombatTests) if n.startswith('test_')]:
    if _name not in RoamAndRespawnTests.__dict__:
        setattr(RoamAndRespawnTests, _name, None)

if __name__ == '__main__':
    unittest.main()

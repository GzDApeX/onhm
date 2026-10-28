"""Dungeon difficulty (0x0690 -> 0x0691/0x0692), legend instances, finder rewards (0x0A0F -> 0x0A10),
today's finished dungeons (0x0AC6 -> 0x0AC7) and the teleporter permission (0x0510 -> 0x0511),
dungeon_mode.py."""
import struct
import unittest

from ocserver import dungeon_mode as dm
from ocserver.protocol import character as ch

import test_groups



class LayoutTests(unittest.TestCase):
    def test_layouts(self):
        self.assertEqual(dm.build_mode_resp(True), b'\x01\0\0\0\0')
        self.assertEqual(dm.build_mode(False), b'\x00')
        self.assertEqual(dm.build_reward_info(3, 500, 40000), struct.pack('<iII', 3, 500, 40000))
        self.assertEqual(dm.build_today({15, 14}), struct.pack('<IIII', 14, 0, 15, 0))
        self.assertEqual(dm.build_teleport(True, 7), struct.pack('<BQ', 1, 7))

    def test_legend_levels_come_from_the_queue_table(self):
        levels = dm.legend_levels()
        self.assertEqual((levels[14], levels[25]), (60, 70))
        self.assertEqual(levels[29], 70)                   # Insane Arcadian: table 0 -> end-game 70
        self.assertEqual(levels[33], 70)                   # Flame: walk-in legend (dungeon_reward)

    def test_scale_uses_median_hp_per_level(self):
        server = type('S', (), {'gameplay_data': {'creatures': [
            {'id': 1, 'raw': {'4': 20, '7': 1000}}, {'id': 2, 'raw': {'4': 20, '7': 3000}},
            {'id': 3, 'raw': {'4': 60, '7': 10000}}, {'id': 4, 'raw': {'4': 60, '7': 999999, '3': 4}}]}})()
        modes = dm.DungeonModes(server)
        self.assertEqual(modes.scale(20, 1500, 60), (60, 7500))     # x 10000 / 2000
        self.assertEqual(modes.scale(65, 100, 60), (65, 100))       # already above: unchanged


class TwinTests(unittest.TestCase):
    def test_legend_twin_by_name_rank_and_level(self):
        t = lambda i, name, level, rank=2, hp=800, reaction=0: dict(
            id=i, name=name, raw={'3': rank, '4': level, '6': reaction, '7': hp})
        golem, twin, marker = t(1, 'Bone Golem', 20), t(2, 'Bone Golem', 60, hp=6856), t(3, 'Bone Golem', 60, 0, 10)
        server = type('S', (), {})()
        server.gameplay_data = dict(creatures=[golem, twin, marker, t(4, 'Bone Golem', 72, hp=66514),
                                               t(5, 'Bone Golem', 60, reaction=1), t(6, 'Imp', 20)])
        modes = dm.DungeonModes(server)
        self.assertIs(modes.twin(golem, 60), twin)              # same rank beats the 10-HP marker
        self.assertEqual(modes.twin(golem, 70)['id'], 4)         # within 3 levels of 70
        self.assertIsNone(modes.twin(server.gameplay_data['creatures'][5], 60))
        self.assertIsNone(modes.twin(twin, 60))                 # already at the legend level


class ModeFlowTests(test_groups.World):
    gameplay = True
    enter_map = test_groups.InstanceTests.enter_map

    async def test_switch_tells_the_group(self):
        await self.group_up()
        self.a.send(dm.C_MODE, b'\x01')
        self.assertEqual(await self.a.until(dm.MODE_RESP), dm.build_mode_resp(True))
        self.assertEqual(await self.b.until(dm.MODE), b'\x01')
        self.assertTrue(dm.chosen(self.session(self.b)))           # one mode per group

    async def test_low_level_gets_the_normal_dungeon(self):
        self.a.send(dm.C_MODE, b'\x01')
        await self.a.until(dm.MODE_RESP)
        self.a.chat('.dungeon 14')
        await self.enter_map(self.a, 14)
        self.assertFalse(self.session(self.a).instance.legend)

    async def test_legend_instance_raises_creatures(self):
        s = self.session(self.a)
        s.gm.set_fields({ch.F_LEVEL: 60})
        self.a.send(dm.C_MODE, b'\x01')
        await self.a.until(dm.MODE_RESP)
        self.a.chat('.dungeon 14')
        await self.enter_map(self.a, 14)
        self.assertTrue(s.instance.legend)
        level, hp = dm.creature_stats(s, 12, 500)
        self.assertEqual(level, 60)                        # Knahswahs legend: level-60 content
        self.assertGreaterEqual(hp, 500)
        # Back to normal: the empty legend copy is dropped on the next entry.
        self.a.chat('.dungeon leave')
        await self.enter_map(self.a, 1)
        self.a.send(dm.C_MODE, b'\x00')
        await self.a.until(dm.MODE_RESP)
        self.a.chat('.dungeon 14')
        await self.enter_map(self.a, 14)
        self.assertFalse(s.instance.legend)
        self.assertEqual(dm.creature_stats(s, 12, 500), (12, 500))

    async def test_rewards_today_and_last_boss(self):
        s = self.session(self.a)
        self.a.send(dm.C_REWARD_INFO, struct.pack('<i', 0))
        index, xp, copper = struct.unpack('<iII', await self.a.until(dm.REWARD_INFO))
        self.assertEqual((index, xp, copper), (0, 7400, 10000))   # dungeon_reward: what the panel shows
        self.a.send(dm.C_TODAY, struct.pack('<Q', self.a.guid))
        self.assertEqual(await self.a.until(dm.TODAY), b'')
        self.a.chat('.dungeon 14')
        await self.enter_map(self.a, 14)
        s.queued_spec = 0
        money = s.hero_fields.get(ch.F_MONEY, 0)
        dm.on_kill(s, {'entry': 2666})                              # Executioner: Cosmo still to come
        self.assertEqual(s.hero_fields.get(ch.F_MONEY, 0), money)
        dm.on_kill(s, {'entry': 2667})                              # Cosmo, the scripted final boss
        self.assertEqual(s.hero_fields[ch.F_MONEY], money + copper)
        self.assertIsNone(s.queued_spec)
        self.a.send(dm.C_TODAY, struct.pack('<Q', self.a.guid))
        self.assertEqual(await self.a.until(dm.TODAY), dm.build_today({14}))

    async def test_teleporter_permission(self):
        s = self.session(self.a)
        self.a.send(dm.C_TELEPORT, struct.pack('<Q', 77))
        self.assertEqual(await self.a.until(dm.TELEPORT), dm.build_teleport(False, 77))
        s.gameplay.npcs.visible[77] = dict(entry=1853, pos=s.hero_pos, flags=0x2000001, menu=0)
        self.a.send(dm.C_TELEPORT, struct.pack('<Q', 77))
        self.assertEqual(await self.a.until(dm.TELEPORT), dm.build_teleport(True, 77))


    async def test_entry_sends_mode_and_resets_the_finder_after_a_queued_run(self):
        s = self.session(self.a)
        dm.set_mode(s, True)
        s.queue_run = True
        dm.after_entry(s)
        self.assertEqual(await self.a.until(dm.MODE), b'\x01')
        self.assertEqual(await self.a.until(0x0A0E), struct.pack('<I', 2))   # finder back to idle
        self.assertFalse(s.queue_run)


    async def test_exhaustion_fields_and_legend_runs_use_them(self):
        s = self.session(self.a)
        self.assertEqual(dm.exhaustion_fields(s), {72: 0, 73: dm.MAX_EXHAUSTION})
        for _ in range(dm.MAX_EXHAUSTION // dm.LEGEND_EXHAUSTION):
            dm.tire(s)
        self.assertEqual(s.hero_fields[72], dm.MAX_EXHAUSTION)
        s.gm.set_fields({ch.F_LEVEL: 70})
        s.dungeon_queue.on_join(struct.pack('<Ii', 3, 1))        # legend Knahswahs: refused
        from ocserver import dungeon_queue as dq
        self.assertEqual(await self.a.until(dq.RESULT), dq.build_result(dq.ERR_LEVEL))


    async def test_mode_and_exhaustion_survive_a_restart(self):
        s = self.session(self.a)
        dm.set_mode(s, True)
        dm.tire(s)
        dm.DungeonModes.of(self.server).modes.clear()      # a restart drops what was in memory
        self.assertTrue(dm.chosen(s))
        self.assertEqual(dm.exhaustion_fields(s)[72], dm.LEGEND_EXHAUSTION)


if __name__ == '__main__':
    unittest.main()

"""The hero's auto attack (autoattack.py): 0x0137 -> 0x013B start, a 0x013E swing at the target
that takes its HP, and 0x013D when the target is gone. Before, 0x0137 cast spell 5 on the hero."""
import struct

from ocserver import autoattack
from ocserver.protocol import combat as wire
import test_quests as tq


class AutoAttackTests(tq.QuestFlowTests):
    givers = []
    test_offer_accept_kill_turn_in = None
    test_low_level_list_and_relog_restores_log = None

    async def test_swings_hit_the_target_until_it_dies(self):
        wolf = self.game.add_creature(tq.WOLF, pos=self.session.hero_pos)
        mob = self.game.creatures[wolf]
        await self.frames()
        self.send(0x138, struct.pack('<Q', wolf))
        self.send(0x137, struct.pack('<I', 0))
        frames = await self.frames()
        self.assertIn((autoattack.START_ATTACK, struct.pack('<QQ', self.guid, wolf)), frames)
        swings = [b for op, b in frames if op == wire.MELEE_RESULT]
        self.assertTrue(swings)
        unit, attacker, victim, source, result, amount = struct.unpack_from('<QQQQII', swings[0])
        self.assertEqual((attacker, victim), (self.guid, wolf))
        self.assertNotIn(0x0256, [op for op, _ in frames])      # no spell log: the swing shows it
        self.assertEqual(mob['hp'], mob['max_hp'] - amount)
        self.assertTrue(autoattack.of(self.game).active)
        mob['hp'] = 1                                          # next landed swing kills it
        swing = autoattack.of(self.game)
        swing.rng = type('R', (), {'random': lambda s: 0.5, 'randint': lambda s, a, b: b})()
        swing.timer.cancel()
        swing.swing()
        frames = await self.frames()
        self.assertNotIn(wolf, self.game.creatures)
        swing.timer and swing.timer.cancel()
        swing.swing()                                          # target gone: stop
        self.assertIn((wire.STOP_ATTACK, struct.pack('<Q', self.guid)), await self.frames())
        self.assertFalse(swing.active)

    async def test_out_of_reach_waits_and_no_target_does_nothing(self):
        self.send(0x137, struct.pack('<I', 0))
        self.assertNotIn(autoattack.START_ATTACK, [op for op, _ in await self.frames()])
        x, y, z = self.session.hero_pos
        wolf = self.game.add_creature(tq.WOLF, pos=(x + 50, y, z))
        hp = self.game.creatures[wolf]['hp']
        await self.frames()
        self.send(0x138, struct.pack('<Q', wolf))
        self.send(0x137, struct.pack('<I', 0))
        frames = await self.frames()
        self.assertNotIn(wire.MELEE_RESULT, [op for op, _ in frames])
        self.assertEqual(self.game.creatures[wolf]['hp'], hp)
        self.assertTrue(autoattack.of(self.game).active)       # still on: swings once in reach
        autoattack.of(self.game).stop()

    def ranger_attributes(self):
        from ocserver import hero_stats as hs
        a = [0] * hs.ATTR_U32
        a[hs.MH_MIN], a[hs.MH_MAX], a[hs.MH_SPEED] = 10, 12, 2000
        a[hs.RANGED_MIN], a[hs.RANGED_MAX], a[hs.RANGED_SPEED] = 20, 24, 2000
        return a

    async def test_a_bow_shoots_from_range_and_melee_up_close(self):
        x, y, z = self.session.hero_pos
        wolf = self.game.add_creature(tq.WOLF, pos=(x + 10, y, z))
        await self.frames()
        swing = autoattack.of(self.game)
        swing.attributes = self.ranger_attributes
        swing.rng = type('R', (), {'random': lambda s: 0.5, 'randint': lambda s, a, b: b})()
        self.send(0x138, struct.pack('<Q', wolf))
        self.send(0x137, struct.pack('<I', 0))
        frames = await self.frames()
        ops = [op for op, _ in frames]
        self.assertIn((autoattack.START_RANGED, autoattack.build_start_ranged(self.guid, wolf, autoattack.BOW_VISUAL)), frames)
        self.assertNotIn(autoattack.START_ATTACK, ops)                 # not the melee stance
        launch = next(b for op, b in frames if op == autoattack.RANGED_LAUNCH)
        self.assertEqual(struct.unpack('<QQIf', launch), (self.guid, wolf, autoattack.BOW_VISUAL, autoattack.SHOT_SPEED))
        self.assertNotIn(wire.MELEE_RESULT, ops)                       # the arrow is still flying
        import asyncio
        await asyncio.sleep(10 / autoattack.SHOT_SPEED + 0.1)
        self.assertIn(wire.MELEE_RESULT, [op for op, _ in await self.frames()])    # it landed
        self.game.creatures[wolf]['pos'] = (x + 2, y, z)               # the wolf comes close
        swing.timer.cancel()
        swing.swing()
        self.assertIn((autoattack.START_ATTACK, struct.pack('<QQ', self.guid, wolf)), await self.frames())
        swing.stop()

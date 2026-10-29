"""Power regeneration rules shared by heroes and party bots (power.py)."""
import unittest

from ocserver import power


class PowerTests(unittest.TestCase):
    def test_vigor_refills_fast_enough_for_rapid_shot(self):
        # Rapid Shot: 30 vigor on a 3 s cooldown (spell_new col 41 / col 17)
        self.assertGreaterEqual(power.regen(power.VIGOR, 100, 3.0, True), 30)
        self.assertEqual(power.regen(power.VIGOR, 100, 2.0, False), power.regen(power.VIGOR, 100, 2.0, True))

    def test_morale_comes_from_fighting(self):
        self.assertEqual(power.on_swing(power.MORALE), power.MORALE_PER_SWING)
        self.assertEqual(power.on_hit_taken(power.MORALE), power.MORALE_PER_HIT)
        self.assertEqual((power.on_swing(2), power.on_hit_taken(3)), (0, 0))   # only warriors
        # Swift Strike: 10 morale every 3 s, covered by a swing landed and the passive gain
        self.assertGreaterEqual(power.regen(power.MORALE, 100, 3.0, True) + power.MORALE_PER_SWING, 10)

    def test_mana_by_combat_state_and_restore(self):
        fight = power.regen(2, 7333, 2.0, True)
        rest = power.regen(2, 7333, 2.0, False)
        self.assertAlmostEqual(fight, 7333 * 0.025)
        self.assertGreater(rest, 2 * fight)                    # quick refill between pulls
        self.assertAlmostEqual(power.regen(2, 1000, 8.0, True, restore=40) - power.regen(2, 1000, 8.0, True), 40)
        self.assertTrue(power.uses_mana(2) and power.uses_mana(4))
        self.assertFalse(power.uses_mana(1) or power.uses_mana(3))


if __name__ == '__main__':
    unittest.main()

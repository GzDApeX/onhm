"""Power and out-of-combat health rules shared by heroes and party bots (power.py): the live game's
readings (ubiquitous-server docs/POWER_READINGS.md)."""
import unittest

from ocserver import power


class PowerTests(unittest.TestCase):
    def test_vigor_ticks_10_a_second_and_hits_take_it_down_to_20(self):
        self.assertEqual(power.passive(power.VIGOR, 50, 1.0, True), 10)
        self.assertEqual(power.after_hit_taken(power.VIGOR, 80, 60, 10), 76)      # 0.667 x 60 / 10 = 4
        self.assertEqual(power.after_hit_taken(power.VIGOR, 80, 15, 60), 79)      # at least 1
        self.assertEqual(power.after_hit_taken(power.VIGOR, 21, 600, 10), 20)     # never below 20
        self.assertEqual(power.after_hit_taken(power.VIGOR, 20, 600, 10), 20)

    def test_morale_from_fighting_and_drift_to_20(self):
        self.assertEqual(power.after_hit_taken(power.MORALE, 30, 50, 10), 36)     # 50 / 10 x 1.2
        self.assertEqual(power.after_hit_taken(power.MORALE, 30, 12, 60), 31)     # at least 1
        self.assertEqual(power.on_swing(power.MORALE, 100, 10, 2000, True), 17)   # 100 / 10 + 3.5 x 2
        self.assertEqual(power.on_swing(power.MORALE, 100, 10, 2000, False), 13)  # bonus halved
        self.assertEqual(power.on_swing(power.MORALE, 20, 10, 2000, False, off_hand=True), 5)   # minimum 5
        self.assertEqual(power.on_avoid(power.MORALE), 4)
        self.assertEqual(power.passive(power.MORALE, 73, 1.0, False), -2)        # 71, 69 ... 20
        self.assertEqual(power.passive(power.MORALE, 21, 1.0, False), -1)        # lands exactly on 20
        self.assertEqual(power.passive(power.MORALE, 6, 1.0, False), 2)
        self.assertEqual(power.passive(power.MORALE, 50, 1.0, True), 0)          # nothing in combat
        self.assertEqual(power.start_value(power.MORALE, 100), 20)
        self.assertEqual((power.on_swing(3, 100, 10, 2000, True), power.on_avoid(2)), (0, 0))   # warriors only

    def test_mana_ticks_from_wisdom(self):
        self.assertEqual(power.mana_tick(2, 25), 27)               # human mage, level 1
        self.assertEqual(power.mana_tick(4, 20), 33)               # human monk
        self.assertEqual((power.mana_tick(1, 30), power.mana_tick(3, 30)), (0, 0))
        self.assertEqual(power.mana_per_tick(27, True), 13)        # halved in combat, rounded down
        self.assertEqual(power.mana_per_tick(27, False), 27)
        self.assertTrue(power.uses_mana(2) and power.uses_mana(4))
        self.assertFalse(power.uses_mana(1) or power.uses_mana(3))


if __name__ == '__main__':
    unittest.main()

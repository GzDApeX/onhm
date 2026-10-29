"""Attribute buffs on the hero (hero_buffs.py): scrolls, food, blessings and passive talents change
the hero's real stats, kill XP, damage and healing; they end with their aura."""
import asyncio
import struct
import unittest

from ocserver import hero_buffs as hb, hero_stats as hs
from ocserver import spells as sp
from ocserver.protocol import character as ch
import test_quests as tq

SCROLL, SCROLL_SPELL = 3712, 4100          # a Scroll of Stamina-like item (aura 4 misc 27 +50)


def aura(kind, misc, base):
    return sp.Effect(1, 1, 0, 1, kind, 0, base, 0, misc)


class ComputeTests(unittest.TestCase):
    def stats(self, *effects):
        return hb.compute(1, 30, {}, None, (), list(effects))

    def test_flat_stats_go_through_the_item_stat_path(self):
        base, _ = self.stats()
        buffed, _ = self.stats(aura(hb.A_MOD_ATTR, 27, 50))                 # Stamina +50
        self.assertEqual(buffed['attributes'][hs.STAMINA], base['attributes'][hs.STAMINA] + 50)
        self.assertEqual(buffed['max_hp'], base['max_hp'] + 500)            # 10 HP per Stamina
        armour, _ = self.stats(aura(hb.A_MOD_ATTR, 0, 70))                  # Scroll of Protection
        self.assertEqual(armour['attributes'][hs.ARMOR], base['attributes'][hs.ARMOR] + 70)

    def test_chances_and_percentages(self):
        base, _ = self.stats()
        cake, _ = self.stats(aura(hb.A_MOD_ATTR, 18, 5), aura(hb.A_MOD_ATTR, 20, 5), aura(hb.A_MOD_ATTR, 90, 5))
        a, b = cake['attributes'], base['attributes']
        self.assertAlmostEqual(a[hs.CRIT_CHANCE], b[hs.CRIT_CHANCE] + 0.05)
        self.assertAlmostEqual(a[hs.BLOCK_CHANCE], b[hs.BLOCK_CHANCE] + 0.05)
        self.assertAlmostEqual(a[hs.SPELL_CRIT_CHANCE], b[hs.SPELL_CRIT_CHANCE] + 0.05)
        horn, _ = self.stats(aura(hb.A_MOD_ATTR_PCT, 25, 10))               # Strength +10 %
        self.assertEqual(horn['attributes'][hs.STRENGTH], b[hs.STRENGTH] + round(b[hs.STRENGTH] / 10))
        _, extras = self.stats(aura(hb.A_MOD_ATTR_PCT, 82, 50), aura(hb.A_MOD_ATTR_PCT, 83, 10))
        self.assertEqual((extras['xp'], extras['damage_taken']), (50, 10))
        hp, _ = self.stats(aura(hb.A_MOD_ATTR_PCT, 1, 5))
        self.assertEqual(hp['max_hp'], round(base['max_hp'] * 1.05))

    def test_unknown_codes_change_nothing(self):
        base, _ = self.stats()
        other, extras = self.stats(aura(hb.A_MOD_ATTR, 77, 99), aura(hb.A_MOD_ATTR_PCT, 99, 99))
        self.assertEqual(other, base)
        self.assertEqual(set(extras.values()), {0})


class ScrollFlowTests(tq.QuestFlowTests):
    givers = []
    items = [SCROLL]
    test_offer_accept_kill_turn_in = None
    test_low_level_list_and_relog_restores_log = None

    async def asyncSetUp(self):
        await super().asyncSetUp()
        book = self.game.book
        book.spells[SCROLL_SPELL] = sp.Spell(SCROLL_SPELL, 'Scroll of Stamina', aura_ms=1000, target=0,
                                             effects=[aura(hb.A_MOD_ATTR, 27, 50)])
        book.item_spells[SCROLL] = SCROLL_SPELL
        self.hero = self.guid & 0xffffffff

    async def test_scroll_raises_stamina_until_it_ends(self):
        before = self.session.hero_fields[ch.F_MAX_HP]
        row = self.db.add_item(self.hero, SCROLL, 1)
        self.send(0x31b, struct.pack('<iQIQfff', row['slot'], row['guid'], 1, self.guid, 0, 0, 0))
        frames = await self.frames()
        self.assertIn(0x02b6, [op for op, _ in frames])                   # the aura icon
        self.assertIn(0x0099, [op for op, _ in frames])                   # the new character sheet
        self.assertEqual(self.session.hero_fields[ch.F_MAX_HP], before + 500)
        self.assertEqual(len(hb.describe(self.session)), 1)
        await asyncio.sleep(1.3)                                           # the 1 s aura ends
        await self.frames()
        self.assertEqual(self.session.hero_fields[ch.F_MAX_HP], before)
        self.assertEqual(hb.describe(self.session), [])

    async def test_buffs_survive_a_relog(self):
        self.game.book.spells[SCROLL_SPELL].aura_ms = 600000
        before = self.session.hero_fields[ch.F_MAX_HP]
        row = self.db.add_item(self.hero, SCROLL, 1)
        self.send(0x31b, struct.pack('<iQIQfff', row['slot'], row['guid'], 1, self.guid, 0, 0, 0))
        await self.frames()
        self.assertEqual(self.session.hero_fields[ch.F_MAX_HP], before + 500)
        hb.save(self.session)
        self.session.hero_buffs, self.session._buffs_loaded = {}, None     # a new login
        hb.entered(self.session)
        self.assertEqual(len(hb.describe(self.session)), 1)
        self.assertEqual(self.session.hero_fields[ch.F_MAX_HP], before + 500)
        await asyncio.sleep(0.6)
        frames = await self.frames()
        self.assertIn(0x02b6, [op for op, _ in frames])                    # the icon again

    async def test_set_bonus_spells_by_pieces(self):
        book = self.game.book
        book.spells[9001] = sp.Spell(9001, 'Stamina Enhanced', effects=[aura(hb.A_MOD_ATTR, 27, 30)])
        hb._sets = {77: [(2, 9001)]}
        try:
            one = [{'105': 77}]
            self.assertEqual(hb.set_bonus_spells(book, one), [])
            self.assertEqual([s.id for s in hb.set_bonus_spells(book, one * 2)], [9001])
        finally:
            hb._sets = None

    async def test_gear_spells_on_hit_and_on_equip(self):
        book = self.game.book
        book.spells[9002] = sp.Spell(9002, 'Ice Crown', effects=[sp.Effect(1, 1, 0, 1, 15, 0, 50, 0, 9003)])
        axe = {'1': 2, '58': 9002, '59': 2}                    # a weapon whose spell fires on hit
        potion = {'1': 0, '58': 9002, '59': 0}                 # a consumable: its use spell, not passive
        self.assertEqual([s.id for s in hb.gear_spells(book, [axe, potion])], [9002])
        self.assertEqual([s.id for s in hb.worn_passives(book, [axe])], [9002])

    async def test_xp_blessing_scales_kill_xp(self):
        self.session.hero_extras = {'xp': 50}
        self.assertEqual(hb.scaled(self.session, 'xp', 100), 150)
        self.session.hero_extras = {}
        self.assertEqual(hb.scaled(self.session, 'xp', 100), 100)


if __name__ == '__main__':
    unittest.main()

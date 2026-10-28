"""Set bonus and talent procs (procs.py): what sets each one off, chance, internal cooldown and
stacks, on the hero (spellcast.py) and on party bots (bot_spells.py)."""
import random
import time
import unittest
from pathlib import Path
from unittest import mock

from ocserver import bot_spells, bots, gems, hero_buffs as hb, procs
from ocserver import spells as sp
from ocserver.protocol import character as ch, spell as wire
from ocserver.protocol.packet import PacketWriter
import test_quests as tq

SKILLS = Path(__file__).resolve().parents[1] / 'data' / 'catalog' / 'skills.json'
WOLF = tq.WOLF
BOLT, BONUS, FLAME, REMOVE, HURT_BONUS, ARMOUR = 9100, 9101, 9102, 9103, 9104, 9105


def aura(kind, misc, base, affect=sp.AFFECT_SELF):
    return sp.Effect(1, affect, 0, 1, kind, 0, base, 0, misc)


def now_effect(kind, misc, base, affect=sp.AFFECT_SELF):
    return sp.Effect(2, affect, 0, 0, kind, 0, base, 0, misc)


class Always:
    """Every chance passes; crit decides whether spells crit."""
    def __init__(self, crit=False):
        self.crit = crit

    def random(self):
        return 0.0 if self.crit else 0.99

    def randint(self, a, b):
        return a


class DataTests(unittest.TestCase):
    """The real client data (skills.json)."""
    @classmethod
    def setUpClass(cls):
        cls.book = sp.SpellBook.load(SKILLS)

    def procs(self, spell_id):
        return procs.of([self.book.get(spell_id)])

    def test_vanishing_magician_stacks_on_fireball_and_drops_on_a_crit(self):
        build, drop = self.procs(2708)
        fireball = sp.Spell(1, 'Fireball', mask=0x80)
        other = sp.Spell(2, 'Other', mask=0x1)
        self.assertEqual((build.spell, build.event, build.chance), (3982, 'cast', 100))
        self.assertTrue(build.matches('cast', fireball) and not build.matches('cast', other))
        self.assertEqual((drop.spell, drop.crit), (3983, True))
        self.assertTrue(drop.matches('cast', other, crit=True) and not drop.matches('cast', fireball))
        self.assertEqual(self.book.get(3982).stacks, 5)

    def test_events_from_the_texts(self):
        kinds = {sid: [(p.spell, p.event, p.detail) for p in self.procs(sid)]
                 for sid in (2707, 2719, 6822, 7111, 7105, 6839, 10689, 10250, 10438)}
        self.assertEqual(kinds[2707], [(2751, 'cast', '')])          # Strong Defender: Courage
        self.assertEqual(kinds[2719], [(2718, 'melee', '')])         # Rip: melee attacks, 10 %
        self.assertEqual(kinds[6822], [(6823, 'hurt', '')])          # Asylum: damage taken
        self.assertEqual(kinds[7111], [(7112, 'hurt', 'spell')])     # hit by a skill / spell
        self.assertEqual(kinds[7105], [(7106, 'hurt', 'cc')])        # while stunned
        self.assertEqual(kinds[6839], [(6840, 'melee', '')])
        self.assertTrue(self.procs(6839)[0].crit)
        self.assertEqual(kinds[10689], [(10667, 'tick', '')])        # Martial Master every 4 s
        self.assertEqual(kinds[10250], [(10210, 'kill', '')])        # Wrath of Frost
        self.assertEqual(kinds[10438], [(10418, 'parry', '')])       # Warpath
        self.assertEqual(self.procs(2719)[0].chance, 10)
        self.assertEqual(self.procs(10340), [])                      # Brutal Impulsion: not simulated

    def test_legendary_gems(self):
        gems_ = {sid: [(p.spell, p.event, p.detail, p.chance) for p in self.procs(sid)]
                 for sid in (11898, 11900, 11902, 11904, 11906, 11908, 11940)}
        self.assertEqual(gems_[11898], [(11899, 'melee', 'ranged', 25)])     # bow: ranged attacks
        self.assertEqual(gems_[11900], [(11901, 'melee', 'melee', 25)])      # polearm
        self.assertEqual(gems_[11908], [(11909, 'melee', 'melee', 30)])      # dagger
        self.assertEqual(gems_[11902], [(11903, 'hurt', '', 15)])            # shield: damage taken
        self.assertEqual(gems_[11904], [(11905, 'cast', '', 25)])            # hammer: healing spells
        self.assertEqual(gems_[11906], [(11907, 'cast', '', 30)])            # staff: attacking spells
        self.assertEqual(gems_[11940], [(11910, 'melee', '', 100)])          # warrior
        bow = self.procs(11898)[0]
        self.assertTrue(bow.matches('melee', detail=('ranged',)) and not bow.matches('melee', detail=('melee',)))
        self.assertEqual(procs.internal_cooldown(self.book, bow), 20000)
        heal = self.procs(11904)[0]
        self.assertTrue(heal.matches('cast', sp.Spell(0, 'a heal', mask=0x10000)))
        self.assertFalse(heal.matches('cast', sp.Spell(0, 'Fireball', mask=0x80)))

    def test_internal_cooldowns(self):
        self.assertEqual(procs.internal_cooldown(self.book, self.procs(2719)[0]), 12000)    # Rip
        self.assertEqual(procs.internal_cooldown(self.book, self.procs(10577)[0]), 600000)  # Gift of Life
        self.assertEqual(procs.internal_cooldown(self.book, self.procs(2708)[0]), 0)
        self.assertEqual(procs.internal_cooldown(self.book, self.procs(10689)[0]), 4000)

    def test_every_set_bonus_proc_names_a_known_spell(self):
        bonuses = {sid for set_bonuses in hb.item_sets().values() for _n, sid in set_bonuses}
        found = [p for sid in bonuses if self.book.get(sid) for p in self.procs(sid)]
        self.assertGreaterEqual(len(found), 35)
        missing = {p.spell for p in found if self.book.get(p.spell) is None}
        self.assertEqual(missing, set())

    def test_roll_chance_cooldown_and_stack(self):
        rip = self.procs(2719)
        ready = {}
        self.assertEqual(procs.roll(rip, self.book, ready, Always(), 'melee'), [])       # 0.99 > 10 %
        rng = random.Random(1)
        rng.random = lambda: 0.05
        fired = procs.roll(rip, self.book, ready, rng, 'melee')
        self.assertEqual([t.id for _p, t in fired], [2718])
        self.assertEqual(procs.roll(rip, self.book, ready, rng, 'melee'), [])            # 12 s cooldown
        flame, stacks, t = self.book.get(3982), {}, time.monotonic()
        self.assertEqual([procs.stack(stacks, flame, t, t + 6) for _ in range(7)], [1, 2, 3, 4, 5, 5, 5])
        self.assertEqual(procs.stack(stacks, flame, t + 7, t + 13), 1)                  # ran out: anew


class ProcFlowTests(tq.QuestFlowTests):
    givers = []
    test_offer_accept_kill_turn_in = None
    test_low_level_list_and_relog_restores_log = None

    async def asyncSetUp(self):
        await super().asyncSetUp()
        book = self.game.book
        book.spells[BOLT] = sp.Spell(BOLT, 'Bolt', mask=0x80, effects=[now_effect(sp.E_DAMAGE, 0, 5, sp.AFFECT_ENEMY)])
        # "Your Bolt triggers Flame on you, stacking up to 3 (Spell Haste +24 each); a spell crit removes it."
        book.spells[BONUS] = sp.Spell(BONUS, 'T1 FF', mask=0x80, effects=[aura(sp.A_TRIGGER, FLAME, 100),
                                                                          aura(sp.A_TRIGGER, REMOVE, 100)])
        book.spells[FLAME] = sp.Spell(FLAME, 'Flame', aura_ms=6000, target=0, stacks=3,
                                      effects=[aura(hb.A_MOD_ATTR, 27, 10)])
        book.spells[REMOVE] = sp.Spell(REMOVE, 'Removecasting', target=0, effects=[now_effect(12, FLAME, 0)])
        # "When you take damage: Armour +50 for 10 s."
        book.spells[HURT_BONUS] = sp.Spell(HURT_BONUS, 'T2 trigger', effects=[aura(sp.A_TRIGGER, ARMOUR, 100)])
        book.spells[ARMOUR] = sp.Spell(ARMOUR, 'Asylum', aura_ms=10000, target=0, effects=[aura(hb.A_MOD_ATTR, 0, 50)])
        procs.TRIGGERS[REMOVE] = ('cast', True, '', True)
        procs.TRIGGERS[ARMOUR] = ('hurt', False, '', False)
        self.caster = self.game.caster
        self.caster.rng = Always()
        if self.game.combat.timer:
            self.game.combat.timer.cancel()

    async def asyncTearDown(self):
        procs.TRIGGERS.pop(REMOVE, None)
        procs.TRIGGERS.pop(ARMOUR, None)
        await super().asyncTearDown()

    async def wolf(self):
        x, y, z = self.session.hero_pos
        guid = self.game.add_creature(WOLF, (x + 2, y, z))
        self.game.creatures[guid]['hp'] = self.game.creatures[guid]['max_hp'] = 100000
        await self.frames()
        return guid

    def wear(self, *bonus_ids):
        """As if the hero wore a set with these bonus spells (session._hero_stats recomputes them)."""
        spells = [self.game.book.get(b) for b in bonus_ids]
        patch = mock.patch.object(hb, 'set_bonus_spells', lambda book, raws: list(spells))
        patch.start()
        self.addCleanup(patch.stop)
        self.session.set_spells = list(spells)

    def bolt(self, wolf):
        mob = self.game.creatures[wolf]
        self.caster.apply(self.game.book.get(BOLT), wolf, mob['pos'], [], 0)

    async def test_set_proc_stacks_stats_and_a_crit_removes_it(self):
        self.wear(BONUS)
        wolf = await self.wolf()
        stamina = self.session.hero_fields[ch.F_MAX_HP]
        for _ in range(4):
            self.bolt(wolf)
        frames = await self.frames()
        adds = [b for op, b in frames if op == 0x02b6]
        self.assertEqual(self.caster.stacks[FLAME][1], 3)                          # capped at 3
        self.assertEqual(adds[-1][-4:], (3).to_bytes(4, 'little'))                 # the icon's stack count
        self.assertEqual(self.session.hero_fields[ch.F_MAX_HP], stamina + 3 * 10 * 10)   # 3 x Stamina +10
        self.caster.rng = Always(crit=True)
        self.bolt(wolf)                       # the crit: stack 4 lands (still 3), then the removal
        frames = await self.frames()
        self.assertIn(0x02b8, [op for op, _ in frames])
        self.assertNotIn(FLAME, self.caster.stacks)
        self.assertEqual(self.session.hero_fields[ch.F_MAX_HP], stamina)

    async def test_no_set_no_proc_and_other_spells_do_not_trigger(self):
        wolf = await self.wolf()
        self.bolt(wolf)
        self.assertNotIn(FLAME, self.caster.stacks)
        self.wear(BONUS)
        self.game.book.spells[BOLT].mask = 0x1
        self.bolt(wolf)
        self.assertNotIn(FLAME, self.caster.stacks)

    async def test_damage_taken_proc(self):
        self.wear(HURT_BONUS)
        wolf = await self.wolf()
        self.caster.hurt(wolf, 10, 'spell')
        self.assertIn(ARMOUR, hb.buffs(self.session))
        self.assertEqual(self.caster.stacks[ARMOUR][1], 1)

    async def test_legendary_gem_in_worn_gear_procs(self):
        book = self.game.book
        gem, armour = 10048, 7001
        book.spells[11902] = sp.Spell(11902, 'Fire Crown', effects=[aura(sp.A_TRIGGER, ARMOUR, 100)])
        self.server.item_catalog[gem] = dict(id=gem, name='Lava gem', raw={'5': 6, '58': 11902})
        self.server.item_catalog[armour] = dict(id=armour, name='Robe', raw={'1': 4, '5': 4})
        row = self.db.add_item(self.guid & 0xffffffff, armour, 1)
        gems.save(self.db, row['guid'], [(gem, 1), (0, 2), (0, 3)])
        self.assertEqual([s.id for s in gems.proc_spells(self.session, [row], book)], [11902])
        self.assertEqual(gems.proc_spells(self.session, [row], None), [])
        self.session.gem_spells = [book.get(11902)]
        procs.TRIGGERS[ARMOUR] = ('hurt', False, '', False)
        with mock.patch.object(gems, 'proc_spells', lambda *a: [book.get(11902)]):
            self.caster.hurt(await self.wolf(), 10, 'melee')
        self.assertIn(ARMOUR, hb.buffs(self.session))

    async def test_ranged_only_proc_skips_melee_hits(self):
        book = self.game.book
        book.spells[9201] = sp.Spell(9201, 'Phoenix Wing', effects=[aura(sp.A_TRIGGER, ARMOUR, 100)])
        procs.TRIGGERS[ARMOUR] = ('melee', False, 'ranged', False)
        self.wear(9201)
        self.caster.proc('melee', target=await self.wolf(), detail=('melee',))
        self.assertNotIn(ARMOUR, self.caster.stacks)
        self.caster.proc('melee', detail=('ranged',))
        self.assertIn(ARMOUR, self.caster.stacks)

    async def test_bot_gets_its_own_procs(self):
        self.send(0x420, PacketWriter().u32(3).u64(0).str16('.bot add mage').str16('').bytes())
        await self.frames()
        bot = bots.Bots.of(self.server).mine(self.session)[0]
        bot.passive_procs = procs.of([self.game.book.get(BONUS)])
        wolf = await self.wolf()
        mob = self.game.creatures[wolf]
        for _ in range(2):
            bot_spells.land(bot, self.game, self.game.book.get(BOLT), wolf, mob['pos'], rng=Always())
        self.assertEqual(bot.stacks[FLAME][1], 2)
        self.assertEqual(len([e for e in bot.buffs[FLAME][1]]), 2)
        bot_spells.land(bot, self.game, self.game.book.get(BOLT), wolf, mob['pos'], rng=Always(crit=True))
        self.assertNotIn(FLAME, bot.buffs)


if __name__ == '__main__':
    unittest.main()

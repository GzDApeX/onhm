"""Creature spells (creature_spells.py, kits from creature_spell_data.py): cast bars from the
creature guid, damage to the hero and bots, heals on allies, crowd control, interrupts, boss
phases, and party bots stepping out of area spells and interrupting."""
import json
import struct
import time
import unittest
from pathlib import Path

from ocserver import bots, creature_spell_data as csd, creature_spells as cs, spells as sp
from ocserver.protocol import character as ch, spell as wire
from ocserver.protocol.packet import PacketWriter
import test_quests as tq
from test_combat import AlwaysHit

CATALOG = Path(__file__).resolve().parents[1] / 'data/catalog'
STUN, BOLT, CURE, CLAP, FIRE = 445, 912, 1438, 1687, 2305


def effect(affect, aura, kind, base=0, radius=0.0, misc=0):
    return dict(affect=affect, radius=radius, aura=aura, type=kind, school=0, base=base, rand=0, misc=misc, label='')


def spell(sid, name, effects, cast=0, aura_ms=0, period=0, target=0, rng=0.0):
    return dict(id=sid, name=name, rank=1, line=sid, category=0, skillset=0, cast=cast, cooldown=0, gcd=0,
                target=target, aura_ms=aura_ms, period=period, power=0, cost=0, min_range=0.0, range=rng,
                speed=0.0, visual=7, mask=0, mask2=0, effects=effects)


def data(kit):
    """A small creature_spells.json: Knockdown (stun), Dark Curse (2 s cast, periodic), Cure II
    (2 s heal on a friend), Thunder clap XII (instant area), Erupt Fire (periodic ground area)."""
    return dict(
        spells={str(STUN): spell(STUN, 'Knock down', [1], aura_ms=1000),
                str(BOLT): spell(BOLT, 'Shadow curse VI', [2], cast=2000, aura_ms=4000, period=2000),
                str(CURE): spell(CURE, 'Cure II', [3], cast=2000, target=4),
                str(CLAP): spell(CLAP, 'Thunder clap XII', [4]),
                str(FIRE): spell(FIRE, 'Erupt fire', [5], aura_ms=4000, period=2000, rng=8.0)},
        effects={'1': effect(2, 1, sp.A_STUN), '2': effect(2, 1, sp.A_PERIODIC_DAMAGE, 35),
                 '3': effect(6, 0, sp.E_HEAL, 300), '4': effect(4, 0, sp.E_DAMAGE, 374, radius=4.0),
                 '5': effect(4, 1, sp.A_PERIODIC_DAMAGE, 400, radius=8.0)},
        kits={str(tq.WOLF): kit}, families={str(tq.WOLF): 'test'})


class BuilderTests(unittest.TestCase):
    def test_numeral_ranks(self):
        self.assertEqual(csd.stem_rank('Bite VII (Attack)'), ('Bite (Attack)', 7))
        self.assertEqual(csd.stem_rank('Thunder clap XII'), ('Thunder clap', 12))
        self.assertEqual(csd.stem_rank('Knock down'), ('Knock down', 0))

    def test_kits_by_family_and_rank(self):
        pool = {'bite (attack)': [(7, 1423), (9, 1924)], 'howling': [(2, 1425), (5, 1980)],
                'knock down': [(0, 445)], 'cut wound': [(0, 1608)], 'thunder clap': [(12, 1687)],
                'crack knee (1)': [(0, 1606)]}
        fam, kit = csd.kit_for({'4': 45, '3': 0}, 'Gray Wolf', pool)
        self.assertEqual((fam, kit), ('canine', [1924]))                 # level 45: rank IX of VII/IX
        self.assertEqual(csd.kit_for({'4': 19, '3': 2}, 'Rotten Jail Hound', pool)[1], [1423, 1980])
        self.assertEqual(csd.kit_for({'4': 1, '3': 0}, 'Prairie Wolf', pool), (None, []))
        self.assertEqual(csd.kit_for({'4': 10, '3': 0}, 'Rabbit', pool), (None, []))   # no family: melee
        boss = csd.kit_for({'4': 20, '3': 4}, 'Executioner of Knahswahs', pool)[1]
        self.assertEqual(boss[:3], [445, 1608, 1687])                    # stun, then the area spell
        self.assertEqual(len(boss), 4)


@unittest.skipUnless((CATALOG / 'creature_spells.json').exists(), 'catalog absent')
class CatalogTests(unittest.TestCase):
    def test_knahswahs_kits(self):
        d = json.loads((CATALOG / 'creature_spells.json').read_text())
        names = lambda e: [d['spells'][str(s)]['name'] for s in d['kits'].get(str(e), ())]
        self.assertEqual(names(2690), ['Knockdown', 'Cut Wound'])                   # Human Prisoner Capo
        self.assertIn('Thunder clap XII', names(2666))                             # Executioner (boss)
        self.assertEqual(len(names(2666)), 4)
        self.assertIn('Bite VII (Attack)', names(2673))                            # Rotten Jail Hound
        self.assertNotIn('2703', d['kits'])                                        # Andare is friendly


class CreatureSpellFlowTests(tq.QuestFlowTests):
    givers = []
    test_offer_accept_kill_turn_in = None
    test_low_level_list_and_relog_restores_log = None
    kit = [BOLT]

    async def asyncSetUp(self):
        await super().asyncSetUp()
        self.server.creature_spell_data = data(self.kit)
        self.cs = self.game.creature_spells
        self.cs.rng = AlwaysHit()
        self.wolf = self.game.add_creature(tq.WOLF)
        self.mob = self.game.creatures[self.wolf]
        self.mob['level'] = 20
        self.mob['hp'] = self.mob['max_hp'] = 1000
        self.session.hero_fields[ch.F_MAX_HP] = self.session.hero_fields[ch.F_HP] = 1000
        self.game.combat.aggro(self.wolf)
        self.mob['pos'] = self.session.hero_pos
        await self.frames()

    def step(self, now):
        mob = self.mob
        victim, pos, bot = self.game.combat.victim(mob)
        return self.cs.update(self.wolf, mob, victim, pos, bot, now)

    def cast_now(self, now):
        self.mob['next_spell'] = now
        return self.step(now)

    async def chat(self, text):
        self.send(0x420, PacketWriter().u32(3).u64(0).str16(text).str16('').bytes())
        return await self.frames()

    async def test_cast_bar_then_damage_from_the_creature(self):
        now = time.monotonic()
        self.assertFalse(self.step(now))                     # first fight step: schedules the spell
        self.assertTrue(self.cast_now(now))
        frames = await self.frames()
        start = next(b for op, b in frames if op == 0x24a)
        self.assertEqual(struct.unpack_from('<QIII', start), (self.wolf, BOLT, 2000, 7))
        self.assertTrue(self.step(now + 1.0))                # still casting: no swing, no move
        self.assertTrue(self.step(now + 2.1))
        frames = await self.frames()
        go = next(b for op, b in frames if op == 0x24b)
        self.assertEqual(struct.unpack_from('<QI', go), (self.wolf, BOLT))
        self.assertIn(0x2b6, [op for op, _ in frames])       # the curse's aura on the hero
        self.assertFalse(self.step(now + 2.2))               # back to melee until the next spell
        self.assertGreater(self.mob['next_spell'], now + 2.2)

    async def test_periodic_ticks_hurt_the_hero(self):
        self.mob['dmg'] = (44, 44)                           # a 44 swing (fixture has no damage data)
        self.cs.apply(self.wolf, cs.book(self.server)[BOLT], self.game.combat.hero(), self.session.hero_pos, 0)
        self.cs.tick(self.wolf, cs.book(self.server)[BOLT], cs.book(self.server)[BOLT].effects[0],
                     [self.game.combat.hero()], None)
        frames = await self.frames()
        log = next(b for op, b in frames if op == 0x256)
        attacker, victim, sid, result, amount = struct.unpack_from('<QQIii', log)
        self.assertEqual((attacker, victim, sid, result), (self.wolf, self.game.combat.hero(), BOLT, wire.DAMAGE_HIT))
        # Shadow curse VI is a level-30 spell: 35 x 20 / 30 = 23, within 0.15..0.8 x the 44 swing
        self.assertEqual(amount, 23)
        self.assertEqual(self.session.hero_fields[ch.F_HP], 1000 - 23)

    async def test_stun_blocks_and_breaks_the_heros_casts(self):
        self.cs.apply(self.wolf, cs.book(self.server)[STUN], self.game.combat.hero(), self.session.hero_pos, 0)
        self.assertTrue(self.cs.hero_blocked())
        await self.frames()
        self.send(0x247, struct.pack('<IQ', 5, self.wolf))
        frames = await self.frames()
        failed = next(b for op, b in frames if op == 0x251)
        self.assertEqual(struct.unpack_from('<QII', failed)[1:], (5, wire.INTERRUPTED))
        self.cs.hero_cc_until = 0
        self.assertFalse(self.cs.hero_blocked())

    async def test_creature_heals_a_hurt_ally(self):
        self.server.creature_spell_data = data([CURE, BOLT])
        self.mob.pop('kit', None)
        other = self.game.add_creature(tq.WOLF, pos=self.mob['pos'])
        ally = self.game.creatures[other]
        ally['ai'] = 'chase'
        ally['hp'], ally['max_hp'] = 100, 1000
        now = time.monotonic()
        self.cast_now(now)
        self.assertEqual(self.mob['cast']['spell'].id, CURE)
        self.assertEqual(self.mob['cast']['target'], other)
        self.step(now + 2.5)
        frames = await self.frames()
        heal = next(b for op, b in frames if op == 0x256)
        self.assertEqual(struct.unpack_from('<QQIi', heal), (self.wolf, other, CURE, wire.DAMAGE_HEAL))
        self.assertEqual(ally['hp'], 100 + 250)              # capped at 25 % of its max HP

    async def test_stunned_creature_loses_its_cast(self):
        self.cast_now(time.monotonic())
        await self.frames()
        self.mob['cc_until'] = time.monotonic() + 2         # the hero's stun (spellcast.py)
        self.game.combat.tick()
        frames = await self.frames()
        failed = next(b for op, b in frames if op == 0x251)
        self.assertEqual(struct.unpack_from('<QII', failed), (self.wolf, BOLT, wire.INTERRUPTED))
        self.assertNotIn('cast', self.mob)

    async def test_boss_phases_add_the_area_spell_then_enrage(self):
        self.server.creature_spell_data = data([STUN, BOLT, CLAP])
        self.mob.pop('kit', None)
        self.game.templates[tq.WOLF]['raw']['3'] = 4        # boss rank
        self.assertEqual([s.id for s in self.cs.usable(self.wolf, self.mob)], [STUN, BOLT])
        self.mob['hp'] = 500
        self.assertEqual([s.id for s in self.cs.usable(self.wolf, self.mob)], [STUN, BOLT, CLAP])
        self.assertNotIn('swing_scale', self.mob)
        self.mob['hp'] = 200
        self.cs.usable(self.wolf, self.mob)
        self.assertEqual(self.mob['swing_scale'], cs.ENRAGE)
        # a boss's area spell telegraphs (BOSS_WINDUP) even when the row is instant
        self.assertEqual(self.cs.cast_ms(self.mob, cs.book(self.server)[CLAP]), 2000)

    async def test_spells_hit_bots_too(self):
        await self.chat('.bot add mage')
        bot = bots.Bots.of(self.server).mine(self.session)[0]
        bot.pos = self.mob['pos']
        hp = bot.hp
        self.cs.apply(self.wolf, cs.book(self.server)[CLAP], 0, self.mob['pos'], 0)
        frames = await self.frames()
        victims = [struct.unpack_from('<QQ', b)[1] for op, b in frames if op == 0x256]
        self.assertIn(bot.guid, victims)
        self.assertIn(self.game.combat.hero(), victims)
        self.assertLess(bot.hp, hp)

    async def test_bot_steps_out_of_an_area_spell(self):
        await self.chat('.bot add mage')
        bot = bots.Bots.of(self.server).mine(self.session)[0]
        self.server.creature_spell_data = data([CLAP])
        self.mob.pop('kit', None)
        self.game.templates[tq.WOLF]['raw']['3'] = 4
        self.mob['hp'] = 400                                 # phase 2: the area spell is in
        bot.pos = self.mob['pos']
        self.cs.start(self.wolf, self.mob, cs.book(self.server)[CLAP], 0, self.mob['pos'], time.monotonic())
        await self.frames()
        bot.ready_at = 0
        self.assertTrue(bot.fight())
        frames = await self.frames()
        self.assertIn(0x223, [op for op, _ in frames])          # the bot runs out (MoveInfo)
        import math
        self.assertGreater(math.dist(bot.pos, self.mob['pos']), 4.0)

    async def test_bot_interrupts_a_cast(self):
        await self.chat('.bot add warrior')
        bot = bots.Bots.of(self.server).mine(self.session)[0]
        bot.pos = self.mob['pos']
        bot.interrupts = [sp.Spell(id=10387, name='Charge', range=20.0, aura_ms=1000, visual=1,
                                   effects=[sp.Effect(1, 2, 0, 1, sp.A_STUN, 0, 0, 0, 0)])]
        self.cast_now(time.monotonic())
        await self.frames()
        bot.ready_at = 0
        self.assertTrue(bot.fight())
        frames = await self.frames()
        self.assertIn(0x24a, [op for op, _ in frames])       # the bot's Charge
        failed = next(b for op, b in frames if op == 0x251)
        self.assertEqual(struct.unpack_from('<QII', failed), (self.wolf, BOLT, wire.INTERRUPTED))
        self.assertGreater(self.mob['cc_until'], time.monotonic())

    async def test_stunned_bot_does_nothing(self):
        await self.chat('.bot add mage')
        bot = bots.Bots.of(self.server).mine(self.session)[0]
        self.cs.control(bot.guid, sp.A_STUN, time.monotonic() + 5, self.wolf)
        self.game.target = self.wolf
        self.assertTrue(bot.fight())
        self.assertNotIn(0x24a, [op for op, _ in await self.frames()])


if __name__ == '__main__':
    unittest.main()

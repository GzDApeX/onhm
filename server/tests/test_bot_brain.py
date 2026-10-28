"""Party bot talent specs and the priority brain (bot_talents.py, bot_brain.tags, bot_spells.py,
bot_rotation.py): full specs that follow the Talent window's rules, every class spell sorted by
what it does, and the key decisions (group heal when the party is low, the tank's defensive at low
HP, area spells on a pack, buffs and DoTs kept up, no cooldowns wasted on a dying target)."""
import struct
import time
import unittest
from pathlib import Path

from ocserver import bot_brain as brain, bot_rotation, bot_spells, bot_talents, bots
from ocserver import hero_stats as hs
from ocserver import spells as spl
from ocserver.protocol.packet import PacketWriter
from ocserver.talents import points_for_level
import test_quests as tq

SKILLS = Path(__file__).resolve().parents[1] / 'data/catalog/skills.json'


def spell(sid, effects, cast=0, rng=10.0, aura_ms=0, cooldown=0, cost=0, period=0, target=spl.TARGET_ENEMY):
    """effects: (affect, radius, aura, type, school, base, rand, misc)"""
    return spl.Spell(id=sid, name=f's{sid}', cast=cast, range=rng, aura_ms=aura_ms, cooldown=cooldown,
                     cost=cost, period=period, target=target, effects=[spl.Effect(sid, *e) for e in effects])


def book(**kinds):
    out = {k: [] for k in brain.KINDS}
    out.update(kinds)
    return out


DAMAGE = spell(901, [(spl.AFFECT_ENEMY, 0.0, 0, spl.E_DAMAGE, 0, 50, 0, 0)], rng=0.0)
BIG_HIT = spell(902, [(spl.AFFECT_ENEMY, 0.0, 0, spl.E_DAMAGE, 0, 900, 0, 0)], rng=0.0, cooldown=15000)
HEAL = spell(911, [(spl.AFFECT_FRIEND, 0.0, 0, spl.E_HEAL, 0, 300, 0, 0)], target=spl.TARGET_FRIEND, cast=2000)
SLOW_HEAL = spell(914, [(spl.AFFECT_FRIEND, 0.0, 0, spl.E_HEAL, 0, 900, 0, 0)], target=spl.TARGET_FRIEND, cast=4000)
RING = spell(912, [(spl.AFFECT_PARTY, 20.0, 0, spl.E_HEAL, 0, 300, 0, 0)], target=spl.TARGET_NONE, cooldown=1000)
PRAYER = spell(913, [(spl.AFFECT_PARTY, 20.0, 0, spl.E_HEAL, 0, 600, 0, 0)], target=spl.TARGET_NONE, cooldown=60000)
GUARD = spell(921, [(spl.AFFECT_SELF, 0.0, 1, brain.A_MOD_ATTR_PCT, 0, -50, 0, bot_talents.U_DAMAGE_TAKEN)],
              target=spl.TARGET_NONE, aura_ms=20000, cooldown=120000)
SHOUT = spell(931, [(spl.AFFECT_PARTY, 10.0, 1, brain.A_MOD_ATTR, 0, 500, 0, bot_talents.U_MAX_HP)],
              target=spl.TARGET_NONE, aura_ms=60000, cooldown=1000)
BLEED = spell(941, [(spl.AFFECT_ENEMY, 0.0, 1, spl.A_PERIODIC_DAMAGE, 0, 100, 0, 0)], rng=0.0,
              aura_ms=12000, period=2000)


@unittest.skipUnless(SKILLS.exists(), 'no skills.json')
class SpecTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.book = spl.SpellBook.load(SKILLS)

    def names(self, klass, level, kind):
        talents = bot_talents.spec(self.book, klass, level)
        return [s.name for s in brain.sort_spells(self.book, klass, level, talents)[kind]]

    def test_every_spec_spends_its_points_by_the_talent_window_rules(self):
        for klass in (1, 2, 3, 4):
            for level in (9, 10, 20, 34, 50, 70):
                learned = bot_talents.spec(self.book, klass, level)
                self.assertEqual(sum(learned.values()), points_for_level(level), (klass, level))
                spent = {}
                # replay in tier order: each talent's tree needs `req` points below its tier
                for tid in sorted(learned, key=lambda t: self.book.talents[t]['tier']):
                    t = self.book.talents[tid]
                    self.assertIn(t['tree'], self.book.classes[klass]['trees'])
                    self.assertLessEqual(learned[tid], t['max_rank'])
                    below = sum(r for o, r in learned.items() if self.book.talents[o]['tree'] == t['tree']
                                and self.book.talents[o]['tier'] < t['tier'])
                    self.assertGreaterEqual(below, t['req'], t['name'])
                    for pre in t['prereq']:
                        self.assertEqual(learned.get(pre), self.book.talents[pre]['max_rank'], t['name'])
                    spent[t['tree']] = spent.get(t['tree'], 0) + learned[tid]

    def test_roles_pick_their_tree(self):
        self.assertEqual(bot_talents.tree_order(self.book, 1, 'tank')[0], 115)     # protection
        self.assertEqual(bot_talents.tree_order(self.book, 4, 'healer')[0], 120)   # holy
        self.assertEqual(bot_talents.tree_order(self.book, 1, 'dps')[0], 114)      # a dps warrior: arms
        self.assertEqual(bot_talents.tree_order(self.book, 2, 'dps')[0], 112)      # frost: Winter Sleep

    def test_talent_taught_spells_follow_the_spec(self):
        self.assertEqual(self.names(1, 9, 'taunt'), [])                            # no points yet
        self.assertIn('Guardian Stance', self.names(1, 20, 'defensive'))
        self.assertEqual(self.names(1, 40, 'area_taunt'), ['Counter Stance'])
        self.assertIn('Vitality Shout', self.names(1, 40, 'party_buff'))
        self.assertEqual(self.names(4, 60, 'group_heal'), ['Prayer of Pure Faith', 'Ring of Healing'])
        self.assertEqual(self.names(4, 30, 'mana'), ['Divine Breath'])
        self.assertEqual(self.names(2, 40, 'control'), ['Winter Sleep'])
        self.assertIn('Frozen Mind', self.names(2, 40, 'reset'))
        self.assertIn('Energy Field', self.names(2, 20, 'defensive'))
        self.assertIn('Lacerate', self.names(1, 20, 'dot'))
        self.assertIn('Charge', self.names(1, 20, 'gap'))
        self.assertIn('Acute Toxicity', self.names(3, 20, 'enchant'))
        self.assertIn('Shooter Stance', self.names(3, 20, 'offensive'))
        self.assertIn('Escape', self.names(3, 20, 'escape'))

    def test_every_class_spell_has_a_use(self):
        """At 70 every spell of the bot's kit is sorted into at least one kind."""
        for klass in (1, 2, 3, 4):
            talents = bot_talents.spec(self.book, klass, 70)
            for sid in self.book.kit(klass, 70, set(talents)):
                s = self.book.get(sid)
                if s is None or sid == spl.AUTO_ATTACK or not s.effects:
                    continue
                self.assertTrue(brain.tags(self.book, s), (klass, s.name))

    def test_talents_change_stats_and_spells(self):
        # Heavy Clash (Attack Power from Armor) on a level-70 protection warrior
        stats = hs.compute(1, 70, {})
        before = stats['attributes'][hs.ATTACK_POWER]
        learned = bot_talents.spec(self.book, 1, 70)
        bot_talents.apply_stats(stats, bot_talents.attribute_effects(bot_talents.passive_spells(self.book, learned)))
        self.assertGreater(stats['attributes'][hs.ATTACK_POWER], before)
        # Revelation (-500 ms cast time on heals) makes the monk's Rapid Healing faster
        monk = type('B', (), {'modifiers': lambda self: bot_talents.modifiers(SpecTests.book, bot_talents.spec(
            SpecTests.book, 4, 70))})()
        rapid = next(s for s in brain.sort_spells(self.book, 4, 70)['heal'] if s.name == 'Rapid Healing')
        self.assertLess(bot_spells.cast_ms_of(monk, rapid), rapid.cast)


class BrainFlow(tq.QuestFlowTests):
    givers = []
    test_offer_accept_kill_turn_in = None
    test_low_level_list_and_relog_restores_log = None

    async def chat(self, text):
        self.send(0x420, PacketWriter().u32(3).u64(0).str16(text).str16('').bytes())
        return await self.frames()

    async def add(self, klass, name):
        await self.chat(f'.bot add {klass} {name}')
        return next(b for b in bots.Bots.of(self.server).mine(self.session) if b.name == name)

    async def wolves(self, n, hp=10_000):
        out = [self.game.add_creature(tq.WOLF) for _ in range(n)]
        await self.frames()
        centre = self.game.creatures[out[0]]['pos']
        for i, w in enumerate(out):
            m = self.game.creatures[w]
            m['pos'] = (centre[0] + i, centre[1], centre[2])
            m['hp'] = m['max_hp'] = hp
            self.game.combat.aggro(w)
        return out

    def starts(self, frames, guid):
        return [struct.unpack_from('<QI', b)[1] for op, b in frames if op == 0x24a and b[:8] == struct.pack('<Q', guid)]

    def hurt_hero(self, share):
        from ocserver.protocol import character as ch
        top = self.session.hero_fields[ch.F_MAX_HP]
        self.session.gm.set_fields({ch.F_HP: int(top * share)})

    async def healer_party(self):
        sera = await self.add('monk', 'Sera')
        grim = await self.add('warrior', 'Grim')
        sera.book = book(heal=[HEAL], group_heal=[PRAYER, RING])
        sera.pos = grim.pos = self.session.hero_pos
        return sera, grim

    async def test_party_low_gets_the_big_group_heal(self):
        sera, grim = await self.healer_party()
        self.hurt_hero(0.3)
        grim.hp = grim.max_hp * 3 // 10
        sera.hp = sera.max_hp * 4 // 10
        await self.frames()
        sera.tick()
        self.assertEqual(self.starts(await self.frames(), sera.guid), [913])      # Prayer
        self.assertGreater(grim.hp, grim.max_hp * 3 // 10)

    async def test_two_hurt_get_the_cheap_group_heal_and_one_a_single(self):
        sera, grim = await self.healer_party()
        self.hurt_hero(0.6)
        grim.hp = grim.max_hp * 6 // 10
        await self.frames()
        sera.tick()
        self.assertEqual(self.starts(await self.frames(), sera.guid), [912])      # Ring
        grim.hp = grim.max_hp
        self.hurt_hero(0.6)                                      # only the master is hurt now
        sera.ready_at = 0
        sera.cooldowns.clear()
        await self.frames()
        sera.tick()
        self.assertEqual(self.starts(await self.frames(), sera.guid), [911])

    async def test_a_dying_member_gets_the_fast_heal_not_the_slow_big_one(self):
        sera, grim = await self.healer_party()
        sera.book = book(heal=[SLOW_HEAL, HEAL])
        grim.hp = grim.max_hp // 10
        await self.frames()
        sera.tick()
        self.assertEqual(self.starts(await self.frames(), sera.guid), [911])

    async def test_low_tank_uses_its_defensive_cooldown(self):
        grim = await self.add('warrior', 'Grim')
        grim.book = book(single=[DAMAGE], defensive=[GUARD])
        (wolf,) = await self.wolves(1)
        mob = self.game.creatures[wolf]
        self.game.combat.add_threat(wolf, grim.guid, 1000)
        mob['victim'] = grim.guid
        grim.pos = mob['pos']
        grim.hp = grim.max_hp * 3 // 10
        grim.tick()
        self.assertEqual(self.starts(await self.frames(), grim.guid), [921])
        self.assertTrue(grim.has_buff(921))
        self.assertEqual(grim.taken('damage_taken'), -50)
        self.assertEqual(grim.mitigate(1000), 500)
        grim.ready_at = 0
        grim.tick()                                              # already up: back to hitting
        self.assertEqual(self.starts(await self.frames(), grim.guid), [901])

    async def test_healthy_tank_keeps_its_big_cooldown(self):
        grim = await self.add('warrior', 'Grim')
        grim.book = book(single=[DAMAGE], defensive=[GUARD])
        (wolf,) = await self.wolves(1)
        mob = self.game.creatures[wolf]
        self.game.combat.add_threat(wolf, grim.guid, 1000)
        mob['victim'] = grim.guid
        grim.pos = mob['pos']
        grim.tick()
        self.assertEqual(self.starts(await self.frames(), grim.guid), [901])

    async def test_pack_gets_the_area_spell_and_one_enemy_the_single(self):
        elo = await self.add('mage', 'Elowen')
        frost = spell(951, [(spl.AFFECT_AREA, 10.0, 0, spl.E_DAMAGE, 0, 200, 0, 0)], cooldown=20000)
        elo.book = book(single=[DAMAGE], area=[frost])
        pack = await self.wolves(3)
        self.game.target = pack[0]
        elo.pos = self.game.creatures[pack[0]]['pos']
        elo.tick()
        self.assertEqual(self.starts(await self.frames(), elo.guid), [951])
        self.assertTrue(all(self.game.creatures[g]['hp'] < 10_000 for g in pack))

    async def test_party_buff_is_cast_once_and_raises_max_hp(self):
        grim = await self.add('warrior', 'Grim')
        sera = await self.add('monk', 'Sera')
        grim.book = book(single=[DAMAGE], party_buff=[SHOUT])
        sera.pos = grim.pos = self.session.hero_pos
        (wolf,) = await self.wolves(1)
        self.game.creatures[wolf]['victim'] = grim.guid
        top = sera.max_hp
        grim.tick()
        self.assertEqual(self.starts(await self.frames(), grim.guid), [931])
        self.assertEqual(sera.max_hp, top + 500)
        grim.ready_at = 0
        grim.tick()
        self.assertNotIn(931, self.starts(await self.frames(), grim.guid))

    async def test_dot_is_kept_up_and_not_stacked(self):
        shade = await self.add('ranger', 'Shade')
        shade.book = book(single=[DAMAGE], dot=[BLEED])
        (wolf,) = await self.wolves(1)
        self.game.target = wolf
        shade.pos = self.game.creatures[wolf]['pos']
        shade.tick()
        self.assertEqual(self.starts(await self.frames(), shade.guid), [941])
        self.assertTrue(bot_spells.on_target(self.game.creatures[wolf], 941, shade.guid))
        shade.ready_at = 0
        shade.tick()
        self.assertEqual(self.starts(await self.frames(), shade.guid), [901])

    async def test_nearly_dead_target_gets_no_cooldown(self):
        grim = await self.add('warrior', 'Grim')
        grim.book = book(single=[BIG_HIT, DAMAGE])
        (wolf,) = await self.wolves(1)
        self.game.target = wolf
        grim.pos = self.game.creatures[wolf]['pos']
        self.game.creatures[wolf]['hp'] = 40
        grim.tick()
        self.assertEqual(self.starts(await self.frames(), grim.guid), [901])
        self.assertEqual(grim.cooldowns.get(902, 0), 0)

    async def test_bots_get_their_spec_and_stats(self):
        grim = await self.add('warrior', 'Grim')
        if not self.game.book:
            self.skipTest('no skills.json in the fixture')
        self.assertEqual(sum(grim.talents.values()), points_for_level(grim.level))


class RotationUnits(unittest.TestCase):
    def test_heal_score_prefers_fast_heals_when_urgent(self):
        bot = type('B', (), {'stats': hs.compute(4, 40, {}), 'modifiers': lambda self: [], 'mana': 0})()
        fast = bot_rotation.heal_score(bot, HEAL, 1000, urgent=True)
        slow = bot_rotation.heal_score(bot, SLOW_HEAL, 1000, urgent=True)
        self.assertGreater(fast, slow)
        self.assertGreater(bot_rotation.heal_score(bot, SLOW_HEAL, 1000, urgent=False),
                           bot_rotation.heal_score(bot, HEAL, 1000, urgent=False))

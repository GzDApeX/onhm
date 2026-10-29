"""Creature aggro / chase / melee / leash and hero death + release (combat.py)."""
import math
import struct
import random
import unittest

from ocserver import combat
from ocserver.protocol import character, combat as wire, spell
from ocserver.protocol.packet import PacketReader
import test_gameplay as tg
from test_gameplay import read_frame


class AlwaysHit(random.Random):
    """random() above every avoidance chance; uniform() etc. still work from it."""
    def random(self):
        return 0.99


class CombatWireTests(unittest.TestCase):
    def test_creature_move_layout(self):
        # [C] MoveBase::LoadMoveInfoFromPack @0x100125ad4.
        body = wire.build_creature_move(9, (1., 2., 3.), (4., 5., 6.), 5.)
        self.assertEqual(body, struct.pack('<QBBiff', 9, 0, 0, 0, 5., 0.) + struct.pack('<fffIB', 1., 2., 3., 0, 0)
                         + struct.pack('<fffi', 4., 5., 6., -1))

    def test_combat_packets(self):
        # [C] HandleObjectCombat @0x100024ab8.
        self.assertEqual(wire.build_change_target(9, 7), struct.pack('<QQ', 9, 7))
        self.assertEqual(wire.build_unit_only(9), struct.pack('<Q', 9))
        self.assertEqual(wire.build_melee_result(9, 7, 0x14, 6), struct.pack('<QQQQIIIi', 9, 9, 7, 9, 0x14, 6, 0, 0))

    def test_death_and_revive(self):
        # [C] HandleUnitDead @0x10005e608, HandlePlayerRevive @0x10002050c.
        self.assertEqual(wire.build_unit_dead(7, (1., 2., 3.)), struct.pack('<Qfff', 7, 1., 2., 3.))
        self.assertEqual(wire.build_player_revive(7, (1., 2., 3.), 90, 100, 5, 10),
                         struct.pack('<QffffffIIII', 7, 1., 2., 3., 0., 0., 1., 90, 100, 5, 10))
        with self.assertRaises(ValueError):
            wire.build_unit_dead(7, (math.nan, 0., 0.))


class CreatureCombatTests(unittest.IsolatedAsyncioTestCase):
    creature_ai = True
    asyncSetUp = tg.GameplayFlowTests.asyncSetUp
    asyncTearDown = tg.GameplayFlowTests.asyncTearDown
    send = tg.GameplayFlowTests.send

    async def frames(self):
        """Everything the server sent before a ping round trip."""
        self.send(0x15, struct.pack('<I', 1))
        out = []
        while True:
            op, body = await read_frame(self.reader)
            if op == 0x16:
                return out
            out.append((op, body))

    async def asyncSetUpGame(self, offset, name='Wolf'):
        self.game = self.session.gameplay
        self.ai = self.game.combat
        self.ai.rng = AlwaysHit()                 # swings land: no miss/dodge/parry/block roll
        self.ai.reset()                       # drive ticks by hand
        self.hero = character.wire_guid(self.session.selected_guid)
        if name != 'Wolf':
            self.game.templates[784] = dict(id=784, name=name, name_id=1, display_id=1, raw={'4': 1, '7': 30})
        x, y, z = self.session.hero_pos
        guid = self.game.add_creature(7 if name == 'Wolf' else 784, (x + offset, y, z))
        await self.frames()
        return guid

    async def test_hit_aggro_then_chase_to_melee_and_swing(self):
        guid = await self.asyncSetUpGame(20)
        self.ai.tick()
        self.assertEqual(await self.frames(), [])          # 20 > aggro radius: stays put
        self.game.hit(5233, guid, 5)
        ops = await self.frames()
        self.assertEqual([op for op, _ in ops], [0x9e, 0x256, 0x13a, 0x142])
        self.assertEqual(ops[2][1], struct.pack('<QQ', guid, self.hero))
        start = self.game.creatures[guid]['pos']
        self.ai.tick(0.5)
        ops = await self.frames()
        self.assertEqual([op for op, _ in ops], [0x96, 0x142])
        self.assertEqual(ops[1][1], struct.pack('<Q', self.hero))   # hero enters combat
        r = PacketReader(ops[0][1])
        self.assertEqual((r.u64(), r.u8(), r.u8(), r.i32(), r.f32(), r.f32()), (guid, 0, 0, 0, combat.CHASE_SPEED, 0.))
        pos = (r.f32(), r.f32(), r.f32())
        self.assertAlmostEqual(math.dist(start, pos), combat.CHASE_SPEED * 0.5, places=3)
        self.assertEqual((r.u32(), r.u8()), (0, 0))
        dest = (r.f32(), r.f32(), r.f32())
        self.assertAlmostEqual(math.dist(dest, self.session.hero_pos), combat.MELEE_RANGE * 0.8, places=3)
        self.assertEqual(r.i32(), -1)
        for _ in range(10):
            self.ai.tick(0.5)
        self.assertLessEqual(math.dist(self.game.creatures[guid]['pos'], self.session.hero_pos), combat.MELEE_RANGE)
        await self.frames()
        self.game.creatures[guid]['next_swing'] = 0
        self.ai.tick(0.5)
        ops = await self.frames()
        self.assertEqual([op for op, _ in ops][:2], [0x13e, 0x9e])         # the swing, HP (a warrior: then morale)
        damage = combat.melee_damage(1)
        full = self.session.hero_fields[character.F_MAX_HP]          # hero_stats.py [I] max HP
        self.assertEqual(ops[0][1], struct.pack('<QQQQIIIi', guid, guid, self.hero, guid, spell.DAMAGE_HIT, damage, 0, 0))
        self.assertEqual(self.session.hero_fields[character.F_HP], full - damage)
        self.ai.tick(0.5)                                   # cooldown: no second swing yet
        self.assertEqual(await self.frames(), [])

    async def test_proximity_aggro_but_never_dummies(self):
        dummy = await self.asyncSetUpGame(2, name='Training Dummy')
        self.ai.tick()
        self.game.hit(5233, dummy, 5)
        self.assertEqual([op for op, _ in await self.frames()], [0x256])        # a dummy: just the number
        self.assertIsNone(self.game.creatures[dummy].get('ai'))
        x, y, z = self.session.hero_pos
        wolf = self.game.add_creature(7, (x + 4, y, z))
        await self.frames()
        self.ai.tick()
        ops = await self.frames()
        self.assertEqual([op for op, _ in ops][:2], [0x13a, 0x142])
        self.assertEqual(ops[0][1], struct.pack('<QQ', wolf, self.hero))

    async def test_passive_creatures_only_fight_back(self):
        guid = await self.asyncSetUpGame(2)
        self.game.creatures[guid]['passive'] = True       # creature_proto col 6 == 2
        self.ai.tick()
        self.assertIsNone(self.game.creatures[guid].get('ai'))
        self.game.hit(5233, guid, 5)
        self.assertEqual(self.game.creatures[guid].get('ai'), 'chase')

    async def test_leash_returns_home_and_refills(self):
        guid = await self.asyncSetUpGame(4)
        self.ai.tick()
        await self.frames()
        home = self.game.creatures[guid]['home']
        self.game.creatures[guid]['hp'] = 10
        x, y, z = self.session.hero_pos
        self.session.hero_pos = (x + 200, y, z)
        self.ai.tick()
        ops = await self.frames()
        self.assertEqual([op for op, _ in ops], [0x13d, 0x13a, 0x143, 0x143])
        self.assertEqual(ops[1][1], struct.pack('<QQ', guid, 0))
        self.assertEqual(ops[3][1], struct.pack('<Q', self.hero))   # hero leaves combat
        self.game.creatures[guid]['pos'] = (home[0] - 3, home[1], home[2])
        self.ai.tick(0.5)
        self.assertEqual([op for op, _ in await self.frames()], [0x96])
        self.ai.tick(0.5)
        ops = await self.frames()
        self.assertEqual([op for op, _ in ops], [0x96, 0x9e])
        self.assertEqual(self.game.creatures[guid]['hp'], 30)
        self.assertIsNone(self.game.creatures[guid]['ai'])

    async def test_hero_death_blocks_casts_and_release_revives_at_spawn(self):
        guid = await self.asyncSetUpGame(2)
        self.ai.tick()
        await self.frames()
        self.session.hero_fields[character.F_HP] = 3
        self.game.creatures[guid]['next_swing'] = 0
        self.ai.tick()
        ops = await self.frames()
        # The hero leaves combat (0x143 for the hero) before dying, so the client allows logout.
        self.assertEqual([op for op, _ in ops], [0x13e, 0x9e, 0x143, 0x507, 0x13d, 0x13a, 0x143])
        self.assertEqual(struct.unpack_from('<IIi', ops[0][1], 32)[:2], (spell.DAMAGE_HIT, 3))
        self.assertEqual(ops[2][1], struct.pack('<Q', self.hero))
        self.assertEqual(ops[3][1], struct.pack('<Qfff', self.hero, *self.session.hero_pos))
        self.assertTrue(self.ai.hero_dead)
        self.assertFalse(self.game.cast(5233, guid))
        self.ai.tick()                                       # dead: nobody re-aggroes
        self.assertNotIn(0x13a, [op for op, _ in await self.frames()])
        cfg = self.cfg
        hp = self.session.hero_fields[character.F_MAX_HP]
        res = self.session.hero_fields[character.F_MAX_RESOURCE]
        self.send(0x501)
        ops = await self.frames()
        self.assertEqual([op for op, _ in ops], [0x502])
        self.assertEqual(ops[0][1], struct.pack('<QffffffIIII', self.hero, cfg.spawn_x, cfg.spawn_y, cfg.spawn_z,
                                                0., 0., 1., hp, hp, res, res))
        self.assertFalse(self.ai.hero_dead)
        self.assertEqual(self.session.hero_fields[character.F_HP], hp)
        self.send(0x501)                                     # alive: ignored
        self.assertEqual(await self.frames(), [])

    async def test_revive_here_rune_request_revives_where_the_hero_died(self):
        guid = await self.asyncSetUpGame(2)
        self.ai.tick()
        await self.frames()
        died_at = self.session.hero_pos
        self.session.hero_fields[character.F_HP] = 3
        self.game.creatures[guid]['next_swing'] = 0
        self.ai.tick()
        await self.frames()
        self.assertTrue(self.ai.hero_dead)
        self.send(0x002B, struct.pack('<I', 7))              # other rune uses: ignored
        self.assertEqual(await self.frames(), [])
        self.send(0x002B, struct.pack('<I', 2))              # DlgRevival "revive here"
        ops = await self.frames()
        self.assertEqual([op for op, _ in ops], [0x502])
        for got, want in zip(struct.unpack_from('<fff', ops[0][1], 8), died_at):
            self.assertAlmostEqual(got, want, places=4)
        self.assertFalse(self.ai.hero_dead)

    async def test_revive_at_nearest_graveyard_with_aggro_grace(self):
        import ocserver.combat as combat
        guid = await self.asyncSetUpGame(2)
        x, y, z = self.session.hero_pos
        m = self.session.map_id
        self.game.graveyards = [dict(id=1, map=m, x=x + 500, y=y, z=z),
                                dict(id=2, map=m, x=x + 1, y=y, z=z),      # nearest on this map
                                dict(id=3, map=m + 1, x=x, y=y, z=z)]      # other map: ignored
        self.ai.tick()
        await self.frames()
        self.session.hero_fields[character.F_HP] = 3
        self.game.creatures[guid]['next_swing'] = 0
        self.ai.tick()
        await self.frames()
        self.assertTrue(self.ai.hero_dead)
        self.session.hero_pos = (x + 900, y, z)               # client drift while dead: use death spot
        self.send(0x501)
        ops = await self.frames()
        for got, want in zip(struct.unpack_from('<fff', ops[0][1], 8), (x + 1, y, z)):
            self.assertAlmostEqual(got, want, places=3)
        # The killer walked home next to the graveyard; the revived hero gets a grace window.
        self.game.creatures[guid]['ai'] = None
        self.game.creatures[guid]['pos'] = (x + 2, y, z)
        self.ai.tick()
        self.assertNotIn(0x13a, [op for op, _ in await self.frames()])
        self.ai.grace_until = 0                               # grace over: proximity aggro again
        self.ai.tick()
        self.assertIn(0x13a, [op for op, _ in await self.frames()])
        self.assertGreater(combat.REVIVE_GRACE_SECONDS, 0)

    async def test_timer_ticks_and_close_cancels(self):
        await self.asyncSetUpGame(30)
        self.ai.start()
        handle = self.ai.timer
        self.assertIsNotNone(handle)
        self.game.close()
        self.assertTrue(handle.cancelled())


if __name__ == '__main__':
    unittest.main()


class DefendTests(unittest.TestCase):
    """[I] creature swings against the hero's defence (combat.defend)."""

    class Roll:
        def __init__(self, value):
            self.value = value

        def random(self):
            return self.value

    def attrs(self, dodge=0.0, parry=0.0, block=0.0, block_value=0, mitigation=0.0):
        from ocserver import hero_stats as hs
        a = [0] * hs.ATTR_U32
        a[hs.DODGE_CHANCE], a[hs.PARRY_CHANCE], a[hs.BLOCK_CHANCE] = dodge, parry, block
        a[hs.BLOCK_VALUE], a[hs.MITIGATION] = block_value, mitigation
        return a

    def test_avoidance_order_and_mitigation(self):
        from ocserver.combat import MISS_CHANCE, defend
        from ocserver.protocol import spell as sp
        a = self.attrs(dodge=0.1, parry=0.1, block=0.1, block_value=5, mitigation=0.5)
        self.assertEqual(defend(20, a, self.Roll(0.0)), (sp.DAMAGE_MISS, 0))
        self.assertEqual(defend(20, a, self.Roll(MISS_CHANCE + 0.05)), (sp.DAMAGE_DODGE, 0))
        self.assertEqual(defend(20, a, self.Roll(MISS_CHANCE + 0.15)), (sp.DAMAGE_PARRY, 0))
        self.assertEqual(defend(20, a, self.Roll(MISS_CHANCE + 0.25)), (sp.DAMAGE_HIT, 5))   # 20*0.5-5
        self.assertEqual(defend(20, a, self.Roll(0.99)), (sp.DAMAGE_HIT, 10))
        self.assertEqual(defend(8, a, self.Roll(MISS_CHANCE + 0.25)), (sp.DAMAGE_BLOCK, 0))  # 4-5 -> 0
        self.assertEqual(defend(1, self.attrs(mitigation=0.75), self.Roll(0.99)), (sp.DAMAGE_HIT, 1))


class CreatureDamageTests(unittest.TestCase):
    """creature_proto col 14/15 damage (col 53/54 is money), the per-level curve for templates
    without it and the data's rank factors (combat.creature_damage)."""
    T = {1: {'raw': {'4': 20, '14': 80, '15': 160, '53': 9000, '54': 9999}},
         2: {'raw': {'4': 60, '14': 1000, '15': 1400}},
         3: {'raw': {'4': 40}}, 4: {'raw': {'4': 60, '3': 4}}, 5: {'raw': {'4': 60, '3': 4, '14': 2400, '15': 3500}}}

    def test_damage(self):
        from ocserver import combat
        curve = combat.damage_curve(self.T)
        self.assertEqual(combat.creature_damage(curve, self.T[1], 20), (80, 160))     # its own columns
        lo, hi = combat.creature_damage(curve, self.T[3], 40)                          # curve: 120..1200 -> 660
        self.assertLess(lo, 660); self.assertGreater(hi, 660)
        self.assertEqual(combat.creature_damage(curve, self.T[5], 60), (2400, 3500))  # no boss cap
        lo, hi = combat.creature_damage(curve, self.T[4], 60)                          # rank 4: 6.6 x 1200
        self.assertAlmostEqual((lo + hi) / 2, 6.6 * 1200, delta=2)
        legend = combat.creature_damage(curve, self.T[1], 60, native=20)              # raised along the curve
        self.assertGreater(legend[0], 80 * 5)


class PackTests(unittest.TestCase):
    """Group mentality (CreatureAI.pack): spawn packs (creature_spawns col 34) and neighbours."""

    def test_pack_members(self):
        from ocserver import combat
        spawned = lambda pos: dict(pos=pos, hp=10, spawned=True, passive=False, name='Prisoner')
        g = type('G', (), {})()
        g.creatures = {(0x40a << 32) | 1: spawned((0, 0, 0)), (0x40a << 32) | 2: spawned((30, 0, 0)),
                       (0x40a << 32) | 3: spawned((3, 0, 0)), (0x40a << 32) | 4: spawned((60, 0, 0))}
        g.is_dummy = lambda m: False
        server = type('S', (), {'gameplay_data': {'spawns': [dict(id=1, leader=0), dict(id=2, leader=1),
                                                            dict(id=3, leader=0), dict(id=4, leader=0)]}})()
        ai = combat.CreatureAI.__new__(combat.CreatureAI)
        ai.g, ai.s = g, type('Sess', (), {'server': server, 'instance': None})()
        self.assertEqual(sorted(x & 0xff for x in ai.pack((0x40a << 32) | 1)), [2, 3])   # linked + 3 m away
        self.assertEqual(ai.pack((0x40a << 32) | 4), [])


class WeaponDamageTests(unittest.TestCase):
    def test_weapon_skills_add_attack_power_and_crits(self):
        import random
        from ocserver import hero_stats as hs, spells as sp
        a = [0] * hs.ATTR_U32
        a[hs.RANGED_MIN] = a[hs.RANGED_MAX] = 250
        a[hs.RANGED_SPEED], a[hs.RANGED_AP_DPS] = 2000, 1400 / 14
        a[hs.MH_MIN] = a[hs.MH_MAX] = 100
        a[hs.MH_SPEED], a[hs.AP_DPS] = 3000, 700 / 14
        shot = sp.Effect(1, 1, 0, 0, sp.E_RANGED_WEAPON, 7, 224, 0, 0)               # Rapid Shot
        snipe = sp.Effect(1, 1, 0, 0, sp.E_RANGED_WEAPON, 7, 936, 0, 210)             # 210 % weapon
        rng = random.Random(1)
        self.assertEqual(combat.weapon_damage(shot, a, rng), 250 + 200 + 224)        # roll + AP/14 x 2 s + base
        self.assertEqual(combat.weapon_damage(snipe, a, rng), (250 + 200) * 2.1 + 936)
        strike = sp.Effect(1, 1, 0, 0, 23, 0, 50, 0, 0)                               # a melee strike
        self.assertEqual(combat.weapon_damage(strike, a, rng), 100 + 150 + 50)
        self.assertEqual(combat.crit_multiplier(shot), 2.0)
        self.assertEqual(combat.crit_multiplier(None), 2.0)                           # a swing
        self.assertEqual(combat.crit_multiplier(sp.Effect(1, 1, 0, 0, 2, 1, 10, 0, 0)), 1.5)   # Fireball


class HasteTests(unittest.TestCase):
    def test_haste_shortens_casts_and_swings(self):
        from ocserver import combat, hero_stats as hs, spells as sp
        a = [0] * hs.ATTR_U32
        a[hs.HASTE_RATIO], a[hs.SPELL_HASTE_RATIO] = 0.25, 0.5
        shot = sp.Spell(1, 'Rapid Shot', cast=1000, effects=[sp.Effect(1, 1, 0, 0, 28, 7, 10, 0, 0)])
        bolt = sp.Spell(2, 'Fireball', cast=1500, effects=[sp.Effect(1, 1, 0, 0, 2, 1, 10, 0, 0)])
        self.assertAlmostEqual(combat.hasted(1000, shot, a), 800)        # weapon skill: haste
        self.assertAlmostEqual(combat.hasted(1500, bolt, a), 1000)       # magic: spell haste
        self.assertAlmostEqual(combat.hasted(2000, None, a), 1600)       # a swing
        self.assertEqual(combat.hasted(0, bolt, a), 0)
        self.assertEqual(combat.hasted(1000, shot, None), 1000)


class ArmorTests(unittest.TestCase):
    def test_armour_cuts_physical_damage_only(self):
        from ocserver import combat, spells as sp
        mob = {'armor': 636}
        self.assertEqual(combat.armor_cut(mob, 1000, 70), round(1000 * (1 - 636 / (636 + 467.5 * 70 - 22167.5))))
        self.assertEqual(combat.armor_cut({'armor': 0}, 1000, 70), 1000)
        self.assertEqual(combat.armor_cut(None, 1000, 70), 1000)
        self.assertEqual(combat.armor_cut({'armor': 99999}, 4, 1), 1)          # at least 1
        self.assertTrue(combat.physical(sp.Effect(1, 1, 0, 0, 23, 0, 10, 0, 0)))  # weapon strike
        self.assertFalse(combat.physical(sp.Effect(1, 1, 0, 0, 1, 1, 10, 0, 0)))  # Fireball (fire)


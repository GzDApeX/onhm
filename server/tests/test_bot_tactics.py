"""Party bot tactics and control (bots.py, bot_menu.py): taunts, crowd control on adds, melee
behind the target, stepping out of area spells with MoveInfo walks, fighting on and
resurrecting when the master dies, and the client-UI bot menus (trade / invite / kick)."""
import math
import struct
import time
import unittest

from ocserver import bot_brain as brain, bots, bot_menu
from ocserver import spells as spl
from ocserver.protocol import character as ch, npc as proto
from ocserver.protocol.packet import PacketWriter
import test_quests as tq


def spell(sid, effects, cast=0, rng=10.0, aura_ms=0):
    return spl.Spell(id=sid, name=f's{sid}', cast=cast, range=rng, aura_ms=aura_ms,
                     effects=[spl.Effect(sid, *e) for e in effects])


DAMAGE = spell(901, [(spl.AFFECT_ENEMY, 0.0, 0, spl.E_DAMAGE, 0, 50, 0, 0)], rng=0.0)
TAUNT = spell(902, [(spl.AFFECT_ENEMY, 0.0, 0, brain.E_THREAT, 0, 12000, 0, 0)], rng=0.0)
SLEEP = spell(903, [(spl.AFFECT_ENEMY, 0.0, 1, spl.A_SLEEP, 0, 0, 0, 0)], rng=25.0, aura_ms=8000)
RESURRECT = spell(904, [(spl.AFFECT_CORPSE, 0.0, 0, brain.E_REVIVE, 0, 50, 0, 50)], rng=20.0)


def book(**kinds):
    out = {k: [] for k in ('single', 'area', 'heal', 'group_heal', 'taunt', 'control', 'resurrect')}
    out.update(kinds)
    return out


class KitTests(unittest.TestCase):
    def test_real_kits_have_taunts_control_and_resurrect(self):
        from pathlib import Path
        path = Path(__file__).resolve().parents[1] / 'data/catalog/skills.json'
        if not path.exists():
            self.skipTest('no skills.json')
        book_ = spl.SpellBook.load(path)
        names = {k: {kind: [s.name for s in v] for kind, v in brain.sort_spells(book_, k, 40).items()} for k in (1, 2, 3, 4)}
        self.assertEqual(names[1]['taunt'], ['Shield Slap'])
        self.assertEqual(names[2]['control'], ['Winter Sleep'])
        self.assertEqual(names[3]['control'], ['Shadow Strike'])
        self.assertEqual(names[4]['resurrect'], ['Resurrect'])


class Tactics(tq.QuestFlowTests):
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

    # -- 1. crowd control and taunts ----------------------------------------------------
    async def test_tank_taunts_the_add_on_the_healer(self):
        sera = await self.add('monk', 'Sera')
        grim = await self.add('warrior', 'Grim')
        grim.book = book(single=[DAMAGE], taunt=[TAUNT])
        wolf, other = await self.wolves(2)
        mob = self.game.creatures[wolf]
        self.game.combat.add_threat(wolf, sera.guid, 500)          # the healer drew it
        mob['victim'] = sera.guid
        self.game.creatures[other]['victim'] = grim.guid
        grim.pos = mob['pos']
        grim.tick()
        self.assertEqual(self.starts(await self.frames(), grim.guid), [902])
        self.assertEqual(self.game.combat.victim(mob)[0], grim.guid)

    async def test_tank_keeps_morale_for_its_taunt(self):
        grim = await self.add('warrior', 'Grim')
        hit = spl.Spell(id=906, name='hit', cost=20)
        slap = spl.Spell(id=907, name='slap', cost=30)
        grim.book = book(single=[hit], taunt=[slap])
        grim.mana = 40
        self.assertTrue(grim.ready(hit, 0))
        self.assertFalse(grim.affordable(hit, 0))                # 40 - 20 < 30
        self.assertTrue(grim.affordable(slap, 0))
        grim.mana = 50
        self.assertTrue(grim.affordable(hit, 0))

    async def test_damage_bot_sleeps_an_extra_add_and_leaves_it_alone(self):
        elo = await self.add('mage', 'Elowen')
        elo.book = book(single=[spell(905, [(spl.AFFECT_ENEMY, 0.0, 0, spl.E_DAMAGE, 0, 50, 0, 0)], rng=25.0)],
                        control=[SLEEP])
        pack = await self.wolves(3)
        self.game.target = pack[0]
        elo.pos = self.game.creatures[pack[0]]['pos']
        elo.tick()
        self.assertEqual(self.starts(await self.frames(), elo.guid), [903])
        slept = [g for g in pack if bots.controlled(self.game.creatures[g])]
        self.assertEqual(len(slept), 1)
        self.assertNotEqual(slept[0], pack[0])                   # not the master's target
        elo.ready_at = 0
        elo.tick()                                               # one add at a time: attacks now
        self.assertEqual(self.starts(await self.frames(), elo.guid), [905])
        self.assertNotEqual(elo.target, slept[0])

    async def test_interrupt_kit_counts_spell_interrupt_effects(self):
        from ocserver import creature_spells as cs
        kick = spell(906, [(spl.AFFECT_ENEMY, 0.0, 0, cs.SPELL_INTERRUPT, 0, 0, 0, 0)], rng=0.0)

        class Book:
            classes = {4: {'lines': ()}}

            def kit(self, *_):
                return {906}

            def get(self, sid):
                return kick if sid == 906 else None
        self.assertEqual(cs.interrupts(Book(), type('B', (), {'klass': 4, 'level': 10})()), [kick])

    # -- 2. positioning --------------------------------------------------------------------
    async def test_melee_damage_bot_stands_behind_its_target(self):
        grim = await self.add('warrior', 'Grim')
        rogue = await self.add('ranger', 'Shade')
        rogue.book = book(single=[DAMAGE])
        (wolf,) = await self.wolves(1)
        mob = self.game.creatures[wolf]
        self.game.combat.add_threat(wolf, grim.guid, 1000)
        x, y, z = mob['pos']
        grim.pos = (x, y, z - 2)                                 # the tank in front (-z)
        rogue.pos = (x + 0.5, y, z - 1.5)                       # next to the tank: in front
        self.game.target = wolf
        rogue.tick()
        frames = await self.frames()
        self.assertIn(0x223, [op for op, _ in frames])           # walks (MoveInfo) round it
        self.assertEqual(self.starts(frames, rogue.guid), [])
        self.assertGreater(rogue.pos[2], z)                      # now on the far side (+z)
        rogue.ready_at = 0
        rogue.stop_walk()
        rogue.tick()
        self.assertEqual(self.starts(await self.frames(), rogue.guid), [901])

    async def test_bot_walks_out_of_an_area_spell_and_not_back_in(self):
        elo = await self.add('mage', 'Elowen')
        elo.book = book(single=[spell(905, [(spl.AFFECT_ENEMY, 0.0, 0, spl.E_DAMAGE, 0, 50, 0, 0)], rng=25.0)])
        (wolf,) = await self.wolves(1)
        self.game.target = wolf
        cs = self.game.creature_spells
        cs.zones.append((elo.pos, 6.0, time.monotonic() + 5))
        elo.tick()
        frames = await self.frames()
        self.assertIn(0x223, [op for op, _ in frames])           # a player run out
        self.assertGreaterEqual(math.dist(elo.pos, cs.zones[0][0]), 6.0)
        self.assertTrue(elo.unsafe(cs.zones[0][0]))              # and won't walk back into it
        elo.stop_walk()

    # -- 4. the master dies ----------------------------------------------------------------
    async def test_bots_finish_the_fight_and_the_monk_resurrects_the_master(self):
        sera = await self.add('monk', 'Sera')
        sera.book = book(resurrect=[RESURRECT])
        grim = await self.add('warrior', 'Grim')
        (wolf,) = await self.wolves(1)
        mob = self.game.creatures[wolf]
        self.game.combat.hero_died(wolf)
        self.assertEqual(mob.get('ai'), 'chase')                 # bots stand: the fight goes on
        self.assertIn(self.game.combat.victim(mob)[0], (sera.guid, grim.guid))
        self.game.combat.evade(wolf, mob)                        # ... and is over
        await self.frames()
        sera.pos = self.game.combat.death_pos
        sera.tick()
        frames = await self.frames()
        self.assertEqual(self.starts(frames, sera.guid), [904])
        self.assertFalse(self.game.combat.hero_dead)
        revive = next(b for op, b in frames if op == 0x502)
        hp, top = struct.unpack_from('<II', revive, 8 + 24)
        self.assertEqual(hp, top // 2)                           # Revive base 50 % HP

    async def test_master_and_bots_dead_is_a_wipe(self):
        elo = await self.add('mage', 'Elowen')
        (wolf,) = await self.wolves(1)
        mob = self.game.creatures[wolf]
        self.game.combat.hero_died(wolf)
        self.assertEqual(mob.get('ai'), 'chase')
        elo.die(wolf)
        self.assertEqual(mob.get('ai'), 'evade')
        elo.calm_since = -1e9
        elo.tick()
        self.assertFalse(elo.alive)                              # waits for the master
        self.game.combat.release_soul()
        elo.tick(); elo.calm_since = -1e9; elo.tick()
        self.assertTrue(elo.alive)

    # -- 3. control from the client's UI ----------------------------------------------------
    async def test_trade_on_a_bot_then_close_opens_its_orders(self):
        elo = await self.add('mage', 'Elowen')
        self.send(0x0687, PacketWriter().u64(elo.guid).u32(1).bytes())
        self.send(0x0687, PacketWriter().u64(elo.guid).u32(5).bytes())        # the trade window closed empty
        frames = await self.frames()
        self.assertIn((0x0517, proto.build_gossip(elo.guid, bot_menu.ORDERS)), frames)
        self.assertNotIn(struct.pack('<QI', elo.guid, 3), [b for op, b in frames if op == 0x0685])  # not refused
        for script, check in ((4, lambda: elo.hold is not None), (3, lambda: elo.hold is None),
                              (1, lambda: bots.Bots.of(self.server).clearing(self.session)),
                              (2, lambda: not bots.Bots.of(self.server).clearing(self.session))):
            self.send(0x0687, PacketWriter().u64(elo.guid).u32(1).bytes())
            self.send(0x0687, PacketWriter().u64(elo.guid).u32(5).bytes())
            await self.frames()
            self.send(0x0518, PacketWriter().u64(elo.guid).u32(script).u32(2).u32(0).bytes())
            frames = await self.frames()
            self.assertTrue(any(op == 0x421 for op, _ in frames))
            self.assertTrue(check(), script)

    async def test_invite_by_class_name_kick_and_class_swap(self):
        self.send(0x0406, PacketWriter().u32(2).str16('monk').bytes())
        await self.frames()
        mine = bots.Bots.of(self.server).mine(self.session)
        self.assertEqual([b.klass for b in mine], [4])
        sera = mine[0]
        self.send(0x0406, PacketWriter().u32(1).u64(sera.guid).bytes())
        self.assertIn((0x0517, proto.build_gossip(sera.guid, bot_menu.CLASS)), await self.frames())
        self.send(0x0518, PacketWriter().u64(sera.guid).u32(3).u32(2).u32(0).bytes())     # arcane: mage
        await self.frames()
        mine = bots.Bots.of(self.server).mine(self.session)
        self.assertEqual([b.klass for b in mine], [2])
        self.assertEqual(set(self.server.groups.group_of(self.guid).members), {self.guid, mine[0].guid})
        self.send(0x040D, PacketWriter().u64(mine[0].guid).bytes())
        await self.frames()
        self.assertEqual(bots.Bots.of(self.server).mine(self.session), [])
        self.send(0x0406, PacketWriter().u32(2).str16('party').bytes())
        await self.frames()
        self.assertEqual(len(bots.Bots.of(self.server).mine(self.session)), 3)


if __name__ == '__main__':
    unittest.main()

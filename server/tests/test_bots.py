"""Party bots (bots.py): `.bot add` shows a Player (0x0094, guid 0x20a7e...), forms the group
(0x0410) with the bot in it, the bot follows the hero with 0x0096 moves, and leaves with it."""
import asyncio
import struct
import unittest
import unittest.mock

from ocserver import bot_brain as brain, bots
from ocserver.protocol import character as ch, item as it, team as tp, world
from ocserver.protocol.packet import PacketWriter
import test_quests as tq


class GuidTests(unittest.TestCase):
    def test_bot_guids_are_players_but_never_real_characters(self):
        g = bots.bot_guid(1)
        self.assertEqual(g >> 32, 0x20a)
        self.assertTrue(bots.is_bot_guid(g))
        self.assertFalse(bots.is_bot_guid(0x20a00000001))


class FacingTests(unittest.TestCase):
    def test_facing_matches_the_heros_own_runs(self):
        for (dx, dz), facing in (((0.0, -1.0), 0.0), ((-0.50, -0.87), -0.56), ((0.17, -0.99), 0.17)):
            self.assertAlmostEqual(bots.facing_of(dx, dz), facing, delta=0.05)


class PartyTests(unittest.TestCase):
    def test_party_is_tank_healer_and_two_dps(self):
        self.assertEqual(bots.party_for(1), [4, 2, 3])          # warrior tanks: monk, mage, ranger
        self.assertEqual(bots.party_for(4), [1, 2, 3])          # monk heals: warrior, mage, ranger
        self.assertEqual(bots.party_for(2), [1, 4, 3])          # mage: warrior, monk, ranger
        self.assertEqual(bots.party_for(1, [4]), [2, 3])
        self.assertEqual(bots.party_for(1, [2, 3]), [4])


CATALOG = __import__('pathlib').Path(__file__).resolve().parents[1] / 'data/catalog'


@unittest.skipUnless((CATALOG / 'skills.json').exists() and (CATALOG / 'items.json').exists(), 'catalog absent')
class BrainDataTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        import json
        from ocserver.spells import SpellBook
        g = json.loads((CATALOG / 'gameplay.json').read_text())
        cls.data = g
        cls.book = SpellBook.load(CATALOG / 'skills.json', {s['id']: s for s in g['spells']})
        cls.catalog = {i['id']: i for i in json.loads((CATALOG / 'items.json').read_text())}

    def names(self, klass, level, role):
        return [s.name for s in brain.sort_spells(self.book, klass, level)[role]]

    def test_spells_are_sorted_by_what_they_do(self):
        self.assertIn('Frost Blast', self.names(2, 60, 'area'))
        self.assertIn('Fireball', self.names(2, 60, 'single'))
        self.assertIn('Split Shot', self.names(3, 60, 'area'))
        self.assertEqual(self.names(4, 60, 'group_heal'), ['Prayer of Pure Faith', 'Ring of Healing'])
        self.assertIn('Rapid Healing', self.names(4, 60, 'heal'))

    def test_dungeon_level_is_its_creatures_level(self):
        server = type('S', (), {'gameplay_data': self.data})()
        self.assertEqual(brain.dungeon_level(server, 14), 20)    # Knahswahs Jail
        self.assertEqual(brain.dungeon_level(server, 100), 12)   # Pirate Island

    def test_gear_fits_class_and_level(self):
        for klass, armour in ((1, {4, 5, 0}), (2, {1, 6, 0}), (3, {2, 0}), (4, {1, 6, 0})):
            worn = brain.best_gear(self.catalog, klass, 20)
            self.assertGreater(len(worn), 8)
            for _slot, (entry, raw) in worn.items():
                self.assertTrue(brain.wearable(raw, klass, 20), entry)
                if int(raw['1']) == 4:
                    self.assertIn(int(raw.get('2', 0)), armour)

    def test_sets_from_60_and_scanner_weapons_at_70(self):
        name = lambda e: self.catalog[e]['name']
        for klass in (1, 2, 3, 4):
            for level in (60, 70):
                pieces = brain.pick_set(self.catalog, klass, level, 'Aldric')
                self.assertGreaterEqual(len(pieces), 5, (klass, level))
                slots = [it.equip_slot_for(raw, set()) for _, raw in pieces]
                self.assertEqual(len(slots), len(set(slots)))           # one piece per slot
                for entry, raw in pieces:
                    self.assertNotIn('combatant', name(entry).lower())  # PvP sets stay for arena
                    self.assertNotIn('test', name(entry).lower().split())
                    self.assertTrue(brain.wearable(raw, klass, level))
                worn = {e for e, _ in brain.best_gear(self.catalog, klass, level, 'Aldric').values()}
                self.assertTrue({e for e, _ in pieces} <= worn)
        self.assertEqual(brain.pick_set(self.catalog, 1, 50), brain.pick_set(self.catalog, 1, 50, 'x'))
        warrior = brain.best_gear(self.catalog, 1, 70)
        self.assertEqual({warrior[it.MAIN_HAND_SLOT][0], warrior[it.OFF_HAND_SLOT][0]}, {9932, 9939})
        mage = brain.best_gear(self.catalog, 2, 70)
        self.assertEqual(mage[it.MAIN_HAND_SLOT][0], 9938)
        self.assertNotIn(it.OFF_HAND_SLOT, mage)                      # Fan of Prophecy: two hands
        self.assertNotIn(9932, {e for e, _ in brain.best_gear(self.catalog, 1, 69).values()})


class BotFlowTests(tq.QuestFlowTests):
    givers = []
    test_offer_accept_kill_turn_in = None
    test_low_level_list_and_relog_restores_log = None

    async def chat(self, text):
        self.send(0x420, PacketWriter().u32(3).u64(0).str16(text).str16('').bytes())
        return await self.frames()

    async def test_add_shows_a_player_and_forms_the_group(self):
        frames = await self.chat('.bot add mage')
        creates = [b for op, b in frames if op == 0x94]
        self.assertEqual(len(creates), 1)
        guid = struct.unpack_from('<Q', creates[0])[0]
        self.assertTrue(bots.is_bot_guid(guid))
        self.assertIn(tp.CREATE, [op for op, _ in frames])
        group = self.server.groups.group_of(self.guid)
        self.assertEqual(set(group.members), {self.guid, guid})
        self.assertEqual(group.leader, self.guid)

    async def test_bot_follows_the_hero(self):
        await self.chat('.bot add warrior Grim')
        bot = bots.Bots.of(self.server).mine(self.session)[0]
        self.assertEqual(bot.name, 'Grim')
        x, y, z = self.session.hero_pos
        self.session.hero_pos = (x + 20, y, z)
        bot.follow()
        frames = await self.frames()
        moves = [b for op, b in frames if op == 0x223]        # a player's run (MoveInfo)
        self.assertEqual(len(moves), 1)
        guid, *_pos, facing, _zero, moving, speed, dx, dy, dz = struct.unpack('<Q4fIB4f', moves[0])
        self.assertEqual((guid, moving, speed), (bot.guid, 1, self.session.cfg.run_speed))
        self.assertGreater(dx, 0.9)                               # towards the hero, +x
        self.assertLess(abs(bot.pos[0] - (x + 20)), 6)
        bot.stop_walk()
        bot.follow()                                      # already on its spot: no move
        self.assertNotIn(0x223, [op for op, _ in await self.frames()])

    async def test_bot_attacks_what_fights_the_hero(self):
        await self.chat('.bot add warrior Grim')
        bot = bots.Bots.of(self.server).mine(self.session)[0]
        wolf = self.game.add_creature(tq.WOLF)
        await self.frames()
        mob = self.game.creatures[wolf]
        bot.tick()
        self.assertNotIn(0x24a, [op for op, _ in await self.frames()])   # not fighting yet: no attack
        self.game.combat.aggro(wolf)
        self.game.target = wolf
        bot.tick()                                        # walks into melee range first
        self.assertIn(0x223, [op for op, _ in await self.frames()])
        self.assertLess(__import__('math').dist(bot.pos, mob['pos']), bots.MELEE)
        bot.ready_at = 0                                  # skip the walking time
        before = mob['hp']
        bot.tick()
        frames = await self.frames()
        ops = [op for op, _ in frames]
        self.assertIn(0x24a, ops)
        self.assertIn(0x24b, ops)
        start = next(b for op, b in frames if op == 0x24a)
        self.assertEqual(struct.unpack_from('<QI', start), (bot.guid, 10258))     # Swift Strike
        log = next(b for op, b in frames if op == 0x256)
        attacker, victim = struct.unpack_from('<QQ', log)
        self.assertEqual((attacker, victim), (bot.guid, wolf))
        self.assertLess(mob['hp'], before)

    async def test_monk_heals_a_hurt_master(self):
        from ocserver.protocol import character as ch
        await self.chat('.bot add monk Sera')
        bot = bots.Bots.of(self.server).mine(self.session)[0]
        top = self.session.hero_fields[ch.F_MAX_HP]
        self.session.gm.set_fields({ch.F_HP: top // 3})
        await self.frames()
        bot.tick()
        frames = await self.frames()
        self.assertEqual(struct.unpack_from('<QI', next(b for op, b in frames if op == 0x24a)), (bot.guid, 10473))
        self.assertGreater(self.session.hero_fields[ch.F_HP], top // 3)

    async def test_warrior_bot_pulls_aggro_and_takes_the_hits(self):
        await self.chat('.bot add warrior Grim')
        bot = bots.Bots.of(self.server).mine(self.session)[0]
        wolf = self.game.add_creature(tq.WOLF)
        await self.frames()
        mob = self.game.creatures[wolf]
        mob['hp'] = mob['max_hp'] = 10_000
        self.game.combat.aggro(wolf)
        self.game.hit(5, wolf, 10)                         # the hero hits first: 10 threat
        self.game.hit(10258, wolf, 10, attacker=bot.guid)  # warrior bot: 10 x 3 = 30 threat
        self.assertEqual(self.game.combat.victim(mob)[0], bot.guid)
        bot.pos = mob['pos']
        mob['next_swing'] = 0
        from test_combat import AlwaysHit
        self.game.combat.rng = AlwaysHit()                 # no dodge/parry: bots defend like heroes
        hp = bot.hp
        self.game.combat._chase(wolf, mob, self.session.hero_pos, __import__('time').monotonic(), 0.5)
        frames = await self.frames()
        self.assertIn((0x13a, struct.pack('<QQ', wolf, bot.guid)), frames)        # ChangeTarget
        melee = next(b for op, b in frames if op == 0x13e)
        self.assertEqual(struct.unpack_from('<QQQ', melee)[2], bot.guid)
        self.assertLess(bot.hp, hp)

    async def test_bot_dies_drops_threat_and_revives_after_the_fight(self):
        await self.chat('.bot add mage')
        bot = bots.Bots.of(self.server).mine(self.session)[0]
        wolf = self.game.add_creature(tq.WOLF)
        await self.frames()
        mob = self.game.creatures[wolf]
        self.game.combat.aggro(wolf)
        self.game.combat.add_threat(wolf, bot.guid, 100)
        bot.hp = 1
        from test_combat import AlwaysHit
        bot.take_swing(wolf, mob, AlwaysHit())             # no dodge: the swing lands
        frames = await self.frames()
        self.assertIn(0x507, [op for op, _ in frames])
        self.assertFalse(bot.alive)
        self.assertNotIn(bot.guid, mob['threat'])
        self.assertEqual(self.game.combat.victim(mob)[0], self.guid)
        bot.tick()                                         # still fighting: stays dead
        self.assertFalse(bot.alive)
        self.game.combat.evade(wolf, mob)
        with unittest.mock.patch.object(bots, 'REVIVE_AFTER', 0):
            bot.tick()                                     # fight over: calm starts
            bot.tick()                                     # ... and it gets up
        self.assertTrue(bot.alive)
        self.assertEqual(bot.hp, bot.max_hp)
        self.assertIn(0x502, [op for op, _ in await self.frames()])

    async def test_dungeon_entry_fills_the_group_and_exit_dismisses_it(self):
        from types import SimpleNamespace
        manager = bots.Bots.of(self.server)
        await self.chat('.bot add monk Sera')                  # added by hand: stays
        self.session.instance = SimpleNamespace(id=1, dungeon=SimpleNamespace(map_id=14))
        manager.entered(self.session)
        mine = manager.mine(self.session)
        self.assertEqual(sorted(b.klass for b in mine), [2, 3, 4])     # warrior hero: + mage, ranger
        self.assertEqual([b.auto for b in mine], [False, True, True])
        self.session.instance = None
        manager.entered(self.session)
        self.assertEqual([b.name for b in manager.mine(self.session)], ['Sera'])
        manager.auto_off.add(self.guid)
        self.session.instance = SimpleNamespace(id=1, dungeon=SimpleNamespace(map_id=14))
        manager.entered(self.session)
        self.assertEqual(len(manager.mine(self.session)), 1)
        self.session.instance = None

    async def test_bot_party_fills_the_group_without_the_hero_in_its_own_frames(self):
        frames = await self.chat('.bot party')
        self.assertEqual(sorted(b.klass for b in bots.Bots.of(self.server).mine(self.session)), [2, 3, 4])
        creates = [b for op, b in frames if op == tp.CREATE]
        self.assertTrue(creates)
        from ocserver.protocol.packet import PacketReader
        r = PacketReader(creates[0])                            # sent when the first bot joins
        self.assertEqual(r.u64(), self.guid)                    # the hero leads
        r.u32(); r.u32(); r.str16()
        self.assertEqual(r.u32(), 1)                            # ... but is not in its own list
        self.assertNotEqual(r.u64(), self.guid)
        self.assertEqual(len([op for op, _ in frames if op == tp.MEMBER_ADD]), 2)
        frames = await self.chat('.bot party')
        self.assertTrue(any(b'already' in body for op, body in frames if op == 0x421))

    def spell(self, sid, affect, base=50, radius=0.0, heal=False, rng=10.0):
        from ocserver import spells as spl
        kind = spl.E_HEAL if heal else spl.E_DAMAGE
        return spl.Spell(id=sid, name=f's{sid}', cast=0, range=rng,
                         effects=[spl.Effect(sid, affect, radius, 0, kind, 0, base, 0, 0)])

    async def test_dps_uses_its_area_spell_on_a_pack(self):
        from ocserver import spells as spl
        await self.chat('.bot add mage')
        bot = bots.Bots.of(self.server).mine(self.session)[0]
        bot.book = {'single': [self.spell(901, spl.AFFECT_ENEMY)],
                    'area': [self.spell(902, spl.AFFECT_AREA_TARGET, radius=8.0)], 'heal': [], 'group_heal': []}
        wolves = [self.game.add_creature(tq.WOLF) for _ in range(3)]
        await self.frames()
        centre = self.game.creatures[wolves[0]]['pos']
        for w in wolves:
            self.game.creatures[w]['pos'] = centre
            self.game.combat.aggro(w)
        self.game.target = wolves[0]
        bot.pos = centre
        bot.tick()
        start = next(b for op, b in await self.frames() if op == 0x24a)
        self.assertEqual(struct.unpack_from('<QI', start), (bot.guid, 902))

    async def test_dps_single_target_on_one_enemy(self):
        from ocserver import spells as spl
        await self.chat('.bot add mage')
        bot = bots.Bots.of(self.server).mine(self.session)[0]
        bot.book = {'single': [self.spell(901, spl.AFFECT_ENEMY)],
                    'area': [self.spell(902, spl.AFFECT_AREA_TARGET, radius=8.0)], 'heal': [], 'group_heal': []}
        wolf = self.game.add_creature(tq.WOLF)
        await self.frames()
        self.game.combat.aggro(wolf)
        self.game.target = wolf
        bot.pos = self.game.creatures[wolf]['pos']
        bot.tick()
        start = next(b for op, b in await self.frames() if op == 0x24a)
        self.assertEqual(struct.unpack_from('<QI', start), (bot.guid, 901))

    async def test_healer_rings_two_hurt_members_and_single_heals_one(self):
        from ocserver import spells as spl
        from ocserver.protocol import character as ch
        await self.chat('.bot add monk Sera')
        await self.chat('.bot add warrior Grim')
        sera, grim = bots.Bots.of(self.server).mine(self.session)
        sera.book = {'single': [], 'area': [], 'heal': [self.spell(911, spl.AFFECT_FRIEND, 300, heal=True)],
                     'group_heal': [self.spell(912, spl.AFFECT_PARTY, 300, radius=20.0, heal=True)]}
        top = self.session.hero_fields[ch.F_MAX_HP]
        self.session.gm.set_fields({ch.F_HP: top // 2})
        grim.hp = grim.max_hp // 2
        sera.pos = grim.pos = self.session.hero_pos
        await self.frames()
        sera.tick()
        start = next(b for op, b in await self.frames() if op == 0x24a)
        self.assertEqual(struct.unpack_from('<QI', start), (sera.guid, 912))      # Ring of Healing
        self.assertGreater(grim.hp, grim.max_hp // 2)
        grim.hp = grim.max_hp
        self.session.gm.set_fields({ch.F_HP: top // 2})
        sera.ready_at = 0
        sera.cooldowns[912] = 1e12                                               # ring on cooldown
        await self.frames()
        sera.tick()
        start = next(b for op, b in await self.frames() if op == 0x24a)
        self.assertEqual(struct.unpack_from('<QI', start), (sera.guid, 911))

    async def test_clear_mode_pulls_the_nearest_enemy_after_resting(self):
        from ocserver.protocol import character as ch
        await self.chat('.bot add mage')
        bot = bots.Bots.of(self.server).mine(self.session)[0]
        wolf = self.game.add_creature(tq.WOLF)
        await self.frames()
        bot.tick()
        self.assertIsNone(self.game.creatures[wolf].get('ai'))      # not clearing: leaves it alone
        frames = await self.chat('.bot clear')
        self.assertTrue(any(b'clearing' in body for op, body in frames if op == 0x421))
        top = self.session.hero_fields[ch.F_MAX_HP]
        self.session.gm.set_fields({ch.F_HP: top // 4})               # hurt: rest first
        bot.tick()
        self.assertIsNone(self.game.creatures[wolf].get('ai'))
        self.session.gm.set_fields({ch.F_HP: top})
        bot.tick()
        self.assertEqual(self.game.creatures[wolf].get('ai'), 'chase')
        self.assertIn(bot.guid, self.game.creatures[wolf]['threat'])
        await self.chat('.bot stop')
        self.assertFalse(bots.Bots.of(self.server).clearing(self.session))

    async def test_group_limit_and_remove(self):
        for klass in ('warrior', 'mage', 'monk'):
            await self.chat(f'.bot add {klass}')
        frames = await self.chat('.bot add ranger')
        self.assertTrue(any(b'full' in body for op, body in frames if op == 0x421))
        frames = await self.chat('.bot remove all')
        self.assertEqual(len([op for op, _ in frames if op == 0x9c]), 3)
        self.assertEqual(bots.Bots.of(self.server).mine(self.session), [])
        self.assertIsNone(self.server.groups.group_of(self.guid))


if __name__ == '__main__':
    unittest.main()


class QueueTests(unittest.TestCase):
    def test_table_and_resolve(self):
        from ocserver import dungeon_queue as dq
        self.assertEqual(len(dq.TABLE), 18)
        q = dq.DungeonQueue.__new__(dq.DungeonQueue)
        q.s = type('S', (), {'hero_fields': {}, 'selected_row': {'level': 25}})()
        self.assertEqual(q.resolve(0), (0, 14))                 # Knahswahs, level 10+
        self.assertIsNone(q.resolve(1))                         # its legend entry needs 60
        self.assertIsNone(q.resolve(4))                         # Eristar needs 30
        self.assertEqual(q.resolve(-1), (2, 15))                # random: highest allowed (Swamp Eye 20)
        q.s.selected_row = {'level': 70}
        self.assertEqual(q.resolve(-1, dq.RANDOM_LEGEND)[0] % 2, 1)   # random legend: a legend entry
        self.assertEqual(q.resolve(17), (17, 29))               # Insane Arcadian legend (table level 0)
        self.assertTrue(dq.is_legend(17))


class UpkeepTests(tq.QuestFlowTests):
    """Mana, resting, potions and ranged positioning (bots.py)."""
    givers = []
    test_offer_accept_kill_turn_in = None
    test_low_level_list_and_relog_restores_log = None

    async def chat(self, text):
        self.send(0x420, PacketWriter().u32(3).u64(0).str16(text).str16('').bytes())
        return await self.frames()

    async def bot(self, klass='mage'):
        await self.chat(f'.bot add {klass}')
        return bots.Bots.of(self.server).mine(self.session)[0]

    async def test_spells_cost_mana_and_it_comes_back(self):
        from ocserver import spells as spl
        bot = await self.bot()
        spell = spl.Spell(9001, 'Test Bolt', cost=30)
        bot.mana = 20
        self.assertFalse(bot.ready(spell, 0))                  # can't afford it
        bot.mana = 100
        self.assertTrue(bot.ready(spell, 0))
        bot.cast_spell(spell, 0, bot.pos, lambda g: None)
        self.assertEqual(bot.mana, 70)
        self.assertIn((0x9e, world.build_value_update(bot.guid, {ch.F_RESOURCE: 70})), await self.frames())
        before = bot.mana
        bot.regen(1.0)                                         # out of a fight: power.MANA_REST
        from ocserver import hero_stats, power
        restore = bot.stats['attributes'][hero_stats.RESOURCE_REGEN]
        self.assertAlmostEqual(bot.mana, min(bot.max_mana, before + power.regen(bot.klass, bot.max_mana, 1.0, False, restore)))

    async def test_low_bot_sits_down_and_stands_when_full(self):
        bot = await self.bot()
        await self.frames()
        bot.hp = bot.max_hp // 4
        bot.tick()                                             # no fight: sits down
        self.assertTrue(bot.resting)
        self.assertIn(0x503, [op for op, _ in await self.frames()])
        hp = bot.hp
        bot.regen(1.0)
        self.assertGreater(bot.hp, hp)                         # resting heals quickly
        bot.hp, bot.mana = bot.max_hp, bot.max_mana
        bot.tick()
        self.assertFalse(bot.resting)                          # full: stands up

    async def test_resting_bot_follows_when_the_master_walks_off(self):
        bot = await self.bot()
        bot.hp = bot.max_hp // 4
        bot.tick()
        self.assertTrue(bot.resting)
        x, y, z = self.session.hero_pos
        self.session.hero_pos = (x + 30, y, z)
        bot.tick()
        self.assertFalse(bot.resting)

    async def test_hurt_bot_drinks_a_potion_in_a_fight(self):
        from ocserver import spells as spl
        bot = await self.bot('warrior')
        book = self.game.book
        book.spells[294] = spl.Spell(294, 'Healing Potion', effects=[spl.Effect(425, 1, 0, 0, spl.E_HEAL, 0, 476, 0, 0)])
        book.item_spells[3712] = 294
        self.server.item_catalog[3712] = dict(raw={'16': 1})
        wolf = self.game.add_creature(tq.WOLF)
        self.game.combat.aggro(wolf)
        await self.frames()
        bot.hp = 10
        self.assertTrue(bot.drink(self.game))
        self.assertEqual(bot.hp, min(bot.max_hp, 10 + 476))
        bot.hp = 10
        self.assertFalse(bot.drink(self.game))                 # cooldown

    async def test_ranged_bots_fan_out_at_their_distance(self):
        import math
        mage = await self.bot('mage')
        await self.chat('.bot add ranger')
        ranger = bots.Bots.of(self.server).mine(self.session)[1]
        x, y, z = self.session.hero_pos
        target = (x, y, z + 30)
        a, b = mage.stand_spot(target, 30), ranger.stand_spot(target, 30)
        self.assertAlmostEqual(math.dist(a, target), bots.RANGED_STAND)
        self.assertAlmostEqual(math.dist(b, target), bots.RANGED_STAND)
        self.assertGreater(math.dist(a, b), 5)                 # not on one spot
        self.assertLess(math.dist(a, self.session.hero_pos), 30)   # on the master's side


class QueueFlowTests(tq.QuestFlowTests):
    """The queue pop over the wire: 0x0A07 join -> 0x0A0A, then 0x0A0B carries the hero's role."""
    givers = []
    test_offer_accept_kill_turn_in = None
    test_low_level_list_and_relog_restores_log = None

    async def test_pop_sends_the_role(self):
        from ocserver import dungeon_queue as dq
        self.session.gm.set_fields({ch.F_LEVEL: 20})
        queue = self.session.dungeon_queue
        queue.on_join(struct.pack('<Ii', 1, 0))
        frames = dict(await self.frames())
        self.assertEqual(frames[dq.RESULT], dq.build_result(0, int(dq.POP_SECONDS)))
        queue.timer.cancel()
        queue.pop()
        role = dq.ROLE_OF_CLASS.get(self.session.selected_row['class'], dq.ROLE_DPS)
        self.assertEqual(dict(await self.frames())[dq.CONFIRM], dq.build_confirm(role))

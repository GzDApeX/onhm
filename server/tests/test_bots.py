"""Party bots (bots.py): `.bot add` shows a Player (0x0094, guid 0x20a7e...), forms the group
(0x0410) with the bot in it, the bot follows the hero with 0x0096 moves, and leaves with it."""
import asyncio
import struct
import unittest
import unittest.mock

from ocserver import bots
from ocserver.protocol import team as tp
from ocserver.protocol.packet import PacketWriter
import test_quests as tq


class GuidTests(unittest.TestCase):
    def test_bot_guids_are_players_but_never_real_characters(self):
        g = bots.bot_guid(1)
        self.assertEqual(g >> 32, 0x20a)
        self.assertTrue(bots.is_bot_guid(g))
        self.assertFalse(bots.is_bot_guid(0x20a00000001))


class PartyTests(unittest.TestCase):
    def test_party_is_tank_healer_and_two_dps(self):
        self.assertEqual(bots.party_for(1), [4, 2, 3])          # warrior tanks: monk, mage, ranger
        self.assertEqual(bots.party_for(4), [1, 2, 3])          # monk heals: warrior, mage, ranger
        self.assertEqual(bots.party_for(2), [1, 4, 3])          # mage: warrior, monk, ranger
        self.assertEqual(bots.party_for(1, [4]), [2, 3])
        self.assertEqual(bots.party_for(1, [2, 3]), [4])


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
        moves = [b for op, b in frames if op == 0x96]
        self.assertEqual(len(moves), 1)
        self.assertEqual(struct.unpack_from('<Q', moves[0])[0], bot.guid)
        self.assertLess(abs(bot.pos[0] - (x + 20)), 6)
        bot.follow()                                      # already on its spot: no move
        self.assertNotIn(0x96, [op for op, _ in await self.frames()])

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
        self.assertIn(0x96, [op for op, _ in await self.frames()])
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
        bot.take_swing(wolf, mob)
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

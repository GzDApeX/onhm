"""Party bots (bots.py): `.bot add` shows a Player (0x0094, guid 0x20a7e...), forms the group
(0x0410) with the bot in it, the bot follows the hero with 0x0096 moves, and leaves with it."""
import asyncio
import struct
import unittest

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

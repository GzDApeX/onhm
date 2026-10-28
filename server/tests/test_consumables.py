"""Potions, food and scrolls from the bag (consumables.py, spellcast item casts): C2S 0x031B with a
consumable heals / restores mana / feeds over time, uses one item and starts the cooldown."""
import struct

from ocserver import spells as sp
from ocserver.protocol import character as ch
from ocserver.protocol.packet import PacketWriter
import test_quests as tq

POTION, MANA, BREAD = 3712, 3718, 3000
HEAL_SPELL, MANA_SPELL, BREAD_SPELL = 294, 299, 22


def potion(spell_id, name, effect):
    return sp.Spell(spell_id, name, cooldown=30000, gcd=1000, target=0, effects=[effect])


class ConsumableFlowTests(tq.QuestFlowTests):
    givers = []
    items = [POTION, MANA, BREAD]
    test_offer_accept_kill_turn_in = None
    test_low_level_list_and_relog_restores_log = None

    async def asyncSetUp(self):
        await super().asyncSetUp()
        book = self.game.book
        book.spells[HEAL_SPELL] = potion(HEAL_SPELL, 'Healing Potion', sp.Effect(425, 1, 0, 0, sp.E_HEAL, 0, 476, 0, 0))
        book.spells[MANA_SPELL] = potion(MANA_SPELL, 'Mana Potion', sp.Effect(430, 1, 0, 0, sp.E_POWER, 0, 773, 0, 0))
        book.spells[BREAD_SPELL] = sp.Spell(BREAD_SPELL, 'Dinner Bread', aura_ms=20000, period=4000, effects=[
            sp.Effect(40, 1, 0, 1, sp.A_EAT, -1, 36, 0, 0), sp.Effect(41, 1, 0, 1, sp.A_DRINK, -1, 48, 0, 0)])
        book.item_spells.update({POTION: HEAL_SPELL, MANA: MANA_SPELL, BREAD: BREAD_SPELL})
        self.hero = self.guid & 0xffffffff

    async def use(self, row):
        self.send(0x31b, struct.pack('<iQIQfff', row['slot'], row['guid'], 1, self.guid, 0, 0, 0))
        return await self.frames()

    def count(self, entry):
        return sum(r['count'] for r in self.db.list_items(self.hero) if r['entry_id'] == entry)

    async def test_healing_potion_heals_uses_one_and_cools_down(self):
        row = self.db.add_item(self.hero, POTION, 2)
        top = self.session.hero_fields[ch.F_MAX_HP]
        self.session.gm.set_fields({ch.F_HP: 1})
        await self.frames()
        frames = await self.use(row)
        ops = [op for op, _ in frames]
        self.assertIn(0x024b, ops)                                     # SpellGo
        self.assertIn(0x024f, ops)                                     # 30 s cooldown
        self.assertEqual(self.session.hero_fields[ch.F_HP], min(top, 1 + 476))
        self.assertEqual(self.count(POTION), 1)
        self.game.ready_at = 0
        await self.use(next(r for r in self.db.list_items(self.hero) if r['entry_id'] == POTION))
        self.assertEqual(self.count(POTION), 1)                        # on cooldown: kept

    async def test_mana_potion_restores_resource(self):
        row = self.db.add_item(self.hero, MANA, 1)
        self.session.gm.set_fields({ch.F_MAX_RESOURCE: 2000, ch.F_RESOURCE: 100})
        await self.frames()
        await self.use(row)
        self.assertEqual(self.session.hero_fields[ch.F_RESOURCE], 873)
        self.assertEqual(self.count(MANA), 0)

    async def test_food_ticks_and_not_in_combat(self):
        row = self.db.add_item(self.hero, BREAD, 2)
        wolf = self.game.add_creature(tq.WOLF)
        self.game.combat.aggro(wolf)
        await self.frames()
        await self.use(row)
        self.assertEqual(self.count(BREAD), 2)                         # fighting: refused
        del self.game.creatures[wolf]
        ticks = []
        self.game.caster.later = lambda delay, fn, *args: ticks.append((delay, fn, args))
        self.session.gm.set_fields({ch.F_HP: 1, ch.F_MAX_RESOURCE: 500, ch.F_RESOURCE: 0})
        await self.use(row)
        self.assertEqual(self.count(BREAD), 1)
        timed = sorted(d for d, fn, a in ticks if fn == self.game.caster.tick)
        self.assertEqual(timed, [4.0, 4.0, 8.0, 8.0, 12.0, 12.0, 16.0, 16.0, 20.0, 20.0])
        for _d, fn, args in ticks:
            if fn == self.game.caster.tick:
                fn(*args)
        # five Eat ticks (out-of-combat HP regen may add a little on top)
        self.assertGreaterEqual(self.session.hero_fields[ch.F_HP], min(self.session.hero_fields[ch.F_MAX_HP], 1 + 5 * 36))
        self.assertEqual(self.session.hero_fields[ch.F_RESOURCE], 5 * 48)

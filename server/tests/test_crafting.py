"""Handbooks and crafting (crafting.py): exact bytes for C2S 0x031B and the craft replies, the
client data, and the world flow of learning Bronze Boots from its handbook and crafting it."""
import json
import struct
import unittest

from ocserver.crafting import GREY_RANGE, SKILL_GAIN, parse_use_item
from ocserver.protocol import quest, spell, world
from ocserver.protocol.item import build_inventory_init, build_item_count, build_item_object_create, build_object_remove
from ocserver.protocol.packet import PacketWriter
import test_item_spawner as spawner
import test_quests as tq

FOUNDRY, BOOTS_RECIPE = 1394, 1231
BOOTS_BOOK, BOOTS, BRONZE, FLUX = 5590, 5371, 5192, 5426


class UseItemBytesTests(unittest.TestCase):
    def test_parse_use_item(self):
        # [C] SendUseItem @0x10004b568: i32 slot, u64 guid, then SpellCastTarget::Write
        # @0x1000f9cb8 (u32 mask, u64 guid, f32 x, y, z); Hero::UseItem targets the hero target.
        payload = bytes.fromhex('15000000' '0100000000000400' '01000000' '0700000000000a00'
                                '0000803f' '00000040' '00004040')
        self.assertEqual(len(payload), 36)
        self.assertEqual(parse_use_item(payload),
                         (21, 0x0004000000000001, 1, 0x000a000000000007, (1.0, 2.0, 3.0)))


class CraftingDataTests(unittest.TestCase):
    def test_committed_data(self):
        data = json.loads((tq.DATA / 'quests.json').read_text())
        # Handbook: Bronze Boots: use spell 1310 "learn Bronze boot" -> effect 1659 Learn Spell 1231.
        self.assertEqual(data['handbooks'][str(BOOTS_BOOK)], dict(spells=[BOOTS_RECIPE], requires=FOUNDRY, skill=200))
        # spell_creation 1231: 4 Bronze Mineral + 2 x 5426 -> Bronze Boots 5371, handbook 5590.
        self.assertEqual(data['recipes'][str(BOOTS_RECIPE)],
                         dict(reagents=[[BRONZE, 4], [FLUX, 2]], product=BOOTS, count=1, handbook=BOOTS_BOOK,
                              skill=200, duration=3000, visual=139))
        self.assertEqual(data['recipes']['1230']['product'], 5370)         # the teacher's Bronze glove

    @unittest.skipUnless(spawner.ASSETS.exists(), 'game assets absent')
    def test_extraction_matches_committed_data(self):
        from ocserver.game_data import build_quest_data
        built = json.loads(json.dumps(build_quest_data(spawner.ASSETS)))
        committed = json.loads((tq.DATA / 'quests.json').read_text())
        self.assertEqual((built['handbooks'], built['recipes']), (committed['handbooks'], committed['recipes']))


def crafting_data():
    data = tq.crafting_data()
    data['professions'][str(BOOTS_RECIPE)] = 23
    data['handbooks'] = {str(BOOTS_BOOK): dict(spells=[BOOTS_RECIPE], requires=FOUNDRY, skill=200)}
    data['recipes'] = {str(BOOTS_RECIPE): dict(reagents=[[BRONZE, 4], [FLUX, 2]], product=BOOTS, count=1,
                                              handbook=BOOTS_BOOK, skill=200, duration=0, visual=139)}
    return data


class CraftingFlowTests(tq.QuestFlowTests):
    givers = [tq.MASTOO]
    items = [BOOTS_BOOK, BOOTS, BRONZE, FLUX]
    quest_data = staticmethod(crafting_data)
    world_data = staticmethod(tq.crafting_world)
    test_offer_accept_kill_turn_in = None
    test_low_level_list_and_relog_restores_log = None

    async def chat(self, text):
        self.send(0x420, PacketWriter().u32(3).u64(0).str16(text).str16('').bytes())
        return await self.frames()

    async def use(self, row):
        self.send(0x31b, struct.pack('<iQIQfff', row['slot'], row['guid'], 1, self.guid, 0, 0, 0))
        return await self.frames()

    async def test_handbook_teaches_recipe_and_crafting_raises_skill(self):
        hero = self.guid & 0xffffffff
        book = self.db.add_item(hero, BOOTS_BOOK, 1)

        # Without Primary Foundry the handbook is refused and stays in the bag.
        self.assertEqual(await self.use(book), [])
        await self.chat('.profskill 300')
        self.assertEqual(await self.use(book), [])
        self.db.learn_spell(hero, FOUNDRY)

        # Using it: the handbook leaves the bag, the recipe is learned (0x0257) and saved.
        frames = await self.use(book)
        self.assertEqual(frames, [(0x9c, build_object_remove(book['guid'])),
                                  (0x257, quest.build_spell_learn(BOOTS_RECIPE)),
                                  (0x9e, world.build_value_update(self.guid, {68: 23}))])
        self.assertIn(BOOTS_RECIPE, self.db.character_spells(hero, 1))
        self.assertNotIn(BOOTS_BOOK, [r['entry_id'] for r in self.db.list_items(hero)])

        # Crafting without the reagents fails (0x0251).
        self.send(0x247, struct.pack('<IQ', BOOTS_RECIPE, 0))
        self.assertEqual(await self.frames(), [(0x251, spell.build_spell_failed(self.guid, BOOTS_RECIPE, 0x8005))])

        bronze = self.db.add_item(hero, BRONZE, 5)
        flux = self.db.add_item(hero, FLUX, 2)
        self.send(0x247, struct.pack('<IQ', BOOTS_RECIPE, 0))
        frames = await self.frames()
        boots = next(r for r in self.db.list_items(hero) if r['entry_id'] == BOOTS)
        pos = self.session.hero_pos
        self.assertEqual(frames, [
            (0x24a, spell.build_spell_start(self.guid, BOOTS_RECIPE, 0, 139, self.guid, pos)),
            (0x9c, build_object_remove(flux['guid'])),                          # smallest stack first
            (0x31c, build_item_count(bronze['slot'], bronze['guid'], 1)),
            (0xac8, build_inventory_init(self.guid, self.session.storage.sizes())),                       # the bag was empty at login
            (0x94, build_item_object_create(boots['guid'], BOOTS, 1, boots['slot'],
                                            raw=self.server.item_catalog[BOOTS]['raw'])),
            (0x9e, world.build_value_update(self.guid, {77: 300 + SKILL_GAIN})),
            (0x24b, spell.build_spell_go(self.guid, BOOTS_RECIPE, 139, self.guid, pos))])
        self.assertEqual(self.db.get_character(hero)['profession_skill'], 300 + SKILL_GAIN)
        self.assertEqual(sorted((r['entry_id'], r['count']) for r in self.db.list_items(hero)),
                         [(BRONZE, 1), (BOOTS, 1)])

        # At the recipe's skill + 200 the craft still works but the skill stays.
        await self.chat(f'.profskill {200 + GREY_RANGE}')
        self.db.add_item(hero, BRONZE, 3)
        self.db.add_item(hero, FLUX, 2)
        self.send(0x247, struct.pack('<IQ', BOOTS_RECIPE, 0))
        frames = await self.frames()
        self.assertEqual([op for op, _ in frames], [0x24a, 0x9c, 0x9c, 0x9c, 0x94, 0x24b])   # 2 flux, bronze 1 + 3
        self.assertEqual(self.db.get_character(hero)['profession_skill'], 200 + GREY_RANGE)

        # The recipe is known now: a second handbook is refused.
        self.assertEqual(await self.use(self.db.add_item(hero, BOOTS_BOOK, 1)), [])


if __name__ == '__main__':
    unittest.main()

"""Professions after the teacher: learning recipes from handbooks and crafting. Data: the
`handbooks` and `recipes` sections of quests.json (game_data.build_quest_data).

Wire, all [C]:
  * C2S 0x031B CGameSession::SendUseItem @0x10004b568 (from Hero::UseItem @0x100113354 via
    DlgItemInfo::SendUseItemRequest @0x100246238): i32 bag slot, u64 item guid, then
    SpellCastTarget::Write @0x1000f9cb8 (u32 mask, u64 guid, f32 x, y, z).
  * Crafting is a spell cast: ProductsGroup::onClicked @0x1001dfb74 calls Hero::CastSpell
    @0x10010f0bc with the recipe spell, which sends C2S 0x0247 (u32 spell, u64 current target).
    S2C 0x024B SpellGo for that spell reaches DlgBusinessSkills::onSpellSuccess @0x1001e551c
    (from CGameSession::HandleSpellGo @0x10006a67c: success sound, product list and level text
    refresh); 0x0251 SpellCastFailed reaches DlgBusinessSkills::onSpellFailed @0x1001e547c.
    0x024A SpellStart carries the cast time the progress bar shows.

[I policy]
  * A handbook is used only by a hero who knows the profession spell it requires (col 19) with at
    least its required skill (col 111), and only if it teaches something new. Its spells are
    learned (0x0257, saved) and one handbook leaves the bag (0x031C / 0x009C). No reply to 0x031B
    itself (none is known); a refused use is only logged.
  * A craft needs the recipe learned, every reagent in the bag and a free bag slot; it is checked
    again when the cast finishes. Reagents go (smallest stacks first), the product arrives in a
    new bag slot (0x0094), then SpellGo. Failures send SpellCastFailed 0x8005 (generic; the
    client already greys out recipes without materials, so the code is rarely seen).
  * Skill gain: +SKILL_GAIN (one point as the card shows it; the client prints the skill /10)
    per craft while the skill is below the recipe's required skill + GREY_RANGE.
    [C] ProductsGroup::_updateMakeDetailText @0x1001de958 shows its "no skill gain" style text
    once hero +0x134 (field 77) minus the handbook's required value reaches 200 [I that the
    value it reads is col 111]. spell_creation cols 25 (10000), 41 and 42 are [U] and unused:
    a craft always succeeds.
"""
import logging

from .item_service import delete_bag_item
from .protocol import character as ch, spell
from .protocol.item import BAG_END, BAG_START, build_inventory_init, build_item_object_create
from .quests import F_PROFESSION_SKILL, load_quest_data

log = logging.getLogger(__name__)

SKILL_GAIN = 10
GREY_RANGE = 200
MAX_SKILL = 0xffff        # same [I] cap as .profskill
FAILED = 0x8005


def parse_use_item(payload):
    """[C] 0x031B: i32 slot, u64 item guid, SpellCastTarget (u32 mask, u64 guid, f32 xyz)."""
    from .protocol.packet import PacketReader
    r = PacketReader(payload)
    slot, guid = r.i32(), r.u64()
    mask, target = r.u32(), r.u64()
    return slot, guid, mask, target, (r.f32(), r.f32(), r.f32())


class Crafting:
    def __init__(self, gameplay):
        self.g = gameplay
        self.s = gameplay.s
        data = load_quest_data(self.s.server)
        self.handbooks = {int(k): v for k, v in data.get('handbooks', {}).items()}
        self.recipes = {int(k): v for k, v in data.get('recipes', {}).items()}
        self.timer = None

    def reset(self):
        if self.timer:
            self.timer.cancel()
        self.timer = None

    def known(self):
        return set(self.s.db.character_spells(self.s.selected_guid, self.s.selected_row['class']))

    def skill(self):
        return self.s.hero_fields.get(F_PROFESSION_SKILL, self.s.selected_row['profession_skill'])

    def bag(self):
        return [r for r in self.s.db.list_items(self.s.selected_guid) if BAG_START <= r['slot'] < BAG_END]

    # -- handbooks ----------------------------------------------------------------
    def use_item(self, slot, guid):
        row = next((r for r in self.bag() if r['slot'] == slot and r['guid'] == guid), None)
        book = self.handbooks.get(row['entry_id']) if row else None
        if book is None:
            if row is not None:
                from . import consumables
                return consumables.use(self.g, row)        # potions, food, scrolls
            log.info('%s item use at slot %d (%#x) not supported', self.s.peer, slot, guid)
            return False
        known = self.known()
        new = [s for s in book['spells'] if s not in known]
        if book['requires'] and book['requires'] not in known:
            reason = f"needs profession spell {book['requires']}"
        elif self.skill() < book['skill']:
            reason = f"needs skill {book['skill']}"
        elif not new:
            reason = 'already known'
        else:
            reason = None
        if reason:
            log.info('%s handbook %d refused: %s', self.s.peer, row['entry_id'], reason)
            return False
        delete_bag_item(self.s.server, self.s.db, self.s.selected_guid, guid, slot, 1)
        self.g.quests.teach(new)
        return True

    # -- crafting -------------------------------------------------------------------
    def missing(self, recipe):
        have = {}
        for r in self.bag():
            have[r['entry_id']] = have.get(r['entry_id'], 0) + r['count']
        return [(e, n) for e, n in recipe['reagents'] if have.get(e, 0) < n]

    def bag_full(self, recipe):
        rows = self.bag()
        used = {r['slot'] for r in rows}
        freed = sum(1 for r in rows if any(r['entry_id'] == e and r['count'] <= n for e, n in recipe['reagents']))
        return sum(1 for s in range(BAG_START, BAG_END) if s not in used) + freed == 0

    def check(self, entry, recipe):
        if entry not in self.known():
            return 'recipe not learned'
        if self.missing(recipe):
            return f'missing reagents {self.missing(recipe)}'
        if self.bag_full(recipe):
            return 'bag full'
        return None

    def cast(self, entry):
        recipe = self.recipes[entry]
        if self.g.casting:
            return self.g.fail(entry, 0x8008)        # [C] CanCast: currently casting
        reason = self.check(entry, recipe)
        if reason:
            log.info('%s craft %d refused: %s', self.s.peer, entry, reason)
            return self.g.fail(entry, FAILED)
        hero = ch.wire_guid(self.s.selected_guid)
        self.s.send(0x024a, spell.build_spell_start(hero, entry, recipe['duration'], recipe['visual'],
                                                    hero, self.s.hero_pos))
        self.g.casting = True

        def complete():
            self.timer = None
            self.g.casting = False
            if self.g.closed or not self.s.world_ready:
                return
            self.finish(entry, recipe)
        if recipe['duration']:
            self.timer = self.s.server.loop.call_later(recipe['duration'] / 1000, complete)
        else:
            complete()
        return True

    def finish(self, entry, recipe):
        reason = self.check(entry, recipe)
        if reason:
            log.info('%s craft %d failed at the end: %s', self.s.peer, entry, reason)
            return self.g.fail(entry, FAILED)
        self.g.quests._take_items(dict(recipe['reagents']))
        item = self.s.db.add_item(self.s.selected_guid, recipe['product'], recipe['count'])
        if not self.s.inventory_initialized:
            self.s.send(0x0ac8, self.s.inventory_header())
            self.s.inventory_initialized = True
        catalog = getattr(self.s.server, 'item_catalog', {})
        self.s.send(0x0094, build_item_object_create(item['guid'], recipe['product'], recipe['count'], item['slot'],
                                                     raw=(catalog.get(recipe['product']) or {}).get('raw')))
        skill = self.skill()
        if skill < min(MAX_SKILL, recipe['skill'] + GREY_RANGE):
            skill = min(MAX_SKILL, skill + SKILL_GAIN)
            self.s.db.update_character(self.s.selected_guid, {'profession_skill': skill})
            self.s.selected_row = self.s.db.get_character(self.s.selected_guid)
            self.s.gm.set_fields({F_PROFESSION_SKILL: skill})
        hero = ch.wire_guid(self.s.selected_guid)
        self.s.send(0x024b, spell.build_spell_go(hero, entry, recipe['visual'], hero, self.s.hero_pos))
        self.g.quests.sync_items()
        log.info('%s crafted %d x%d with recipe %d; skill %d', self.s.peer, recipe['product'],
                 recipe['count'], entry, skill)
        return True

"""Consumables used from the bag (C2S 0x031B SendUseItem): potions, food and drink, scrolls.

Data [I]: items with col 1 == 0 name their use spell in col 58 (skills.json `item_spells`,
spell_data.py). The spell runs through spellcast.py as the hero's own cast without the
spellbook check or a cost: its cast time, cooldown (0x024f, col 17: potions 30 s) and effects
apply as for any spell. Effects simulated for items: Health (immediate heal), Power Recover
(mana potions), Eat / Drink auras (HP / resource every period), Teleport Spot (scrolls: col 11
is the teleport_spot), timed attribute auras (scrolls, cakes, elixirs, blessings) change the
hero's stats, XP, damage and healing while they last (hero_buffs.py).

Policy [I]: one item is used up when the cast starts; food and drink (Eat / Drink auras) only out
of combat, as in other games of the kind; handbooks stay with crafting.py.
"""
import logging

from . import spells as sp
from .protocol import character as ch

log = logging.getLogger(__name__)

FOOD = {sp.A_EAT, sp.A_DRINK}


def use_spell(book, entry):
    sid = getattr(book, 'item_spells', {}).get(entry) if book is not None else None
    return book.get(sid) if sid else None


def is_food(spell):
    return any(e.aura and e.type in FOOD for e in spell.effects)


def in_combat(game):
    hero = ch.wire_guid(game.s.selected_guid)
    return any(m.get('ai') == 'chase' and m.get('victim', hero) == hero for m in game.creatures.values())


def use(game, row):
    """True when the item at `row` was used (and one taken from the stack)."""
    from .item_service import delete_bag_item
    s = game.s
    spell = use_spell(game.book, row['entry_id'])
    if spell is None:
        log.info('%s item %d has no use spell', s.peer, row['entry_id'])
        return False
    if is_food(spell) and in_combat(game):
        s.party.system("You can't eat or drink while in combat.")
        return False
    if not game.caster.cast(spell.id, 0, item=True):
        return False
    delete_bag_item(s.server, s.db, s.selected_guid, row['guid'], row['slot'], 1)
    log.info('%s used %d (%s)', s.peer, row['entry_id'], spell.name)
    return True

"""Power (mana / morale / vigor) regeneration for heroes and party bots: one set of rules.

[C data] character_class col 1 is each class's power type: warrior 2, mage 1, ranger 3, monk 1,
the WoW power types shifted by one (mana, rage, -, energy). Morale works like rage (built by
fighting) and Vigor like energy (refills on its own, fast); both are 100-point pools
(hero_stats.FIXED_RESOURCE_MAX, as the live readings show). Spell costs are the client's own
(spell_new col 41, what the tooltips show) and stay as they are.

Rates [I], tuned 2026-10-29 (the old ones, mana 1 % of max and vigor 2.5 / morale 1 per second,
left a level-70 monk out of mana after 14 s and a ranger able to fire one Rapid Shot per 12 s):
  - Vigor: VIGOR_PER_SECOND always (WoW energy's 10 / s): Rapid Shot (30, 3 s cooldown) can go
    out on cooldown with Shadow Strike between.
  - Morale: MORALE_PER_SECOND always, plus MORALE_PER_SWING for each melee swing that lands
    and MORALE_PER_HIT for each creature swing taken (as rage).
  - Mana: MANA_COMBAT of the maximum per second in a fight, MANA_REST out of it (a quick refill
    between pulls), plus the Restore stat (hero_stats.RESOURCE_REGEN, per 8 s: Wisdom and
    mana-regen items).
"""
MORALE, VIGOR = 1, 3                   # classes with a fixed pool (hero_stats.RESOURCE_NAMES)
VIGOR_PER_SECOND = 10.0
MORALE_PER_SECOND = 2.0
MORALE_PER_SWING = 5
MORALE_PER_HIT = 3
MANA_COMBAT = 0.0125                   # 2.5 % of max per 2 s
MANA_REST = 0.03                       # 6 % of max per 2 s out of combat
RESTORE_PERIOD = 8.0                   # the Restore stat is "per 8 sec" on the character sheet


def uses_mana(klass):
    return klass not in (MORALE, VIGOR)


def regen(klass, maximum, seconds, in_combat, restore=0):
    """Points of power `klass` gets back over `seconds`."""
    if klass == VIGOR:
        return VIGOR_PER_SECOND * seconds
    if klass == MORALE:
        return MORALE_PER_SECOND * seconds
    share = MANA_COMBAT if in_combat else MANA_REST
    return (maximum * share + restore / RESTORE_PERIOD) * seconds


def on_swing(klass):
    """Morale for a melee swing that lands (warriors only)."""
    return MORALE_PER_SWING if klass == MORALE else 0


def on_hit_taken(klass):
    """Morale for a creature swing taken (warriors only)."""
    return MORALE_PER_HIT if klass == MORALE else 0

"""Power (mana / morale / vigor) and out-of-combat health for heroes and party bots: one set of rules.

[C data] character_class col 1 is each class's power type: warrior 2, mage 1, ranger 3, monk 1,
the WoW power types shifted by one (mana, rage, -, energy). Spell costs are the client's own
(spell_new col 41, what the tooltips show).

Rates are the live game's, read off the character sheet and power bar on the live client and
published as facts in the ubiquitous-server project's docs/POWER_READINGS.md (facts only, no
code taken; credited in docs/GAMEPLAY.md). They replace this server's own guesses of 2026-10-29.
  - Vigor (ranger), 100 at every level: +10 every second, in and out of combat. Each hit taken
    costs 0.667 x damage / level (at least 1, fractions cut), never below 20.
  - Morale (warrior), 100 at every level, rests at 20: no passive gain in combat; out of combat it
    drifts 2 a second toward 20 (up or down). A hit taken gives damage / level x 1.2 (at least 1);
    a hit landed damage / level + 3.5 x the swing time in seconds (half for the off hand, halved
    again unless a crit), at least 5; a dodge, parry or block +4.
  - Mana (mage, monk): a tick every 8 s of the hero's Restore (hero_stats.RESOURCE_REGEN = this
    tick + items' mana regen), halved in combat (rounded down). The tick: mage (5 + sqrt(Wisdom)) x
    Wisdom x 0.07 + 10, monk (8 + sqrt(Wisdom)) x Wisdom x 0.08 + 14, rounded down.
  - Health: out of combat only, a tick every 8 s of hero_stats.HP_REGEN (class fit of the same
    readings + items' health regen); nothing in combat.
"""
import math

MORALE, VIGOR = 1, 3                   # classes with a fixed pool (hero_stats.RESOURCE_NAMES)
VIGOR_PER_SECOND = 10
VIGOR_FLOOR = 20
VIGOR_LOSS = 0.667
MORALE_REST = 20
MORALE_DRIFT = 2                       # per second, out of combat
MORALE_HIT_TAKEN = 1.2
MORALE_SWING_BONUS = 3.5               # x swing seconds
MORALE_SWING_MIN = 5
MORALE_AVOID = 4
TICK_SECONDS = 8.0                     # mana and health


def uses_mana(klass):
    return klass not in (MORALE, VIGOR)


def mana_tick(klass, wisdom):
    """Mana back every 8 s out of combat, before items (0 for warriors and rangers)."""
    if klass == 2:
        return int((5 + math.sqrt(wisdom)) * wisdom * 0.07 + 10)
    if uses_mana(klass):
        return int((8 + math.sqrt(wisdom)) * wisdom * 0.08 + 14)
    return 0


def mana_per_tick(restore, in_combat):
    return restore // 2 if in_combat else restore


def start_value(klass, maximum):
    """The bar on entering the world: morale at its rest value, the others full."""
    return min(maximum, MORALE_REST) if klass == MORALE else maximum


def passive(klass, current, seconds, in_combat):
    """Vigor's and morale's change over `seconds` (mana and health tick separately)."""
    if klass == VIGOR:
        return VIGOR_PER_SECOND * seconds
    if klass == MORALE and not in_combat and current != MORALE_REST:
        step = min(abs(current - MORALE_REST), MORALE_DRIFT * seconds)
        return step if current < MORALE_REST else -step
    return 0


def after_hit_taken(klass, current, damage, level):
    """The bar after taking a hit of `damage`: morale up, vigor down (not below 20)."""
    level = max(1, level)
    if klass == MORALE and damage > 0:
        return current + max(1, int(damage / level * MORALE_HIT_TAKEN))
    if klass == VIGOR and damage > 0 and current > VIGOR_FLOOR:
        return max(VIGOR_FLOOR, current - max(1, int(VIGOR_LOSS * damage / level)))
    return current


def on_swing(klass, damage, level, swing_ms, crit, off_hand=False):
    """Morale for a melee hit that lands (warriors only)."""
    if klass != MORALE or damage <= 0:
        return 0
    bonus = MORALE_SWING_BONUS * (swing_ms or 2000) / 1000 * (0.5 if off_hand else 1) * (1 if crit else 0.5)
    return max(MORALE_SWING_MIN, int(damage / max(1, level) + bonus))


def on_avoid(klass):
    """Morale for a dodge, parry or block (warriors only)."""
    return MORALE_AVOID if klass == MORALE else 0

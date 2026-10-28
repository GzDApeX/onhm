"""Hero XP and levels. Wire facts are [C]; the curve is [I], fitted to the game's own rewards.

[C] ChrBasePage::UpdateProperty @0x10019f268 shows fields 57/58 (m_values+0xe4/+0xe8) as
"XP: cur / required" and fills the bar with cur/required, or full when required == 0.
[C] HandleGetExp @0x100025e74 (S2C 0x00A1): u32 gained -> floating "+N", u8 bit 0 -> level-up
effect and message. The client holds no level -> required-XP table (searched tables.bin and
the binary's data segments; 2026-10-23 also the APK's tables.bin/conf.bin and libgame.so), so the
original curve is [U]. The curve here is [I], fitted to [C data] rewards:
  * quests.tbl col 108 XP grows as ~6 x level^2 (median per quest level: 20 -> 2200, 40 -> 9600,
    60 -> 22300, 69 -> 28600); a level takes ~20 quests' worth, as in WoW: 120 L^2 + 200 L.
    All quests of levels 60-69 together give 6.3 M XP against 5.0 M needed, 40-49 1.1 M of 2.3 M.
  * dungeon_reward XP (the finder panel): 7400 for the level-10 Knahswahs = half a level,
    14,000 at 20, 34,900 at 45, 99,200 for level 50/60 runs: a run is a third to half a level.
[C data] game_data.py derives the cap (70) from the highest quest level; heroes at or above it
(GM-set 80s included) gain no XP and get required 0, which the client draws as a full bar.
"""
DEFAULT_LEVEL_CAP = 70


def level_cap(data) -> int:
    return int((data or {}).get('level_cap') or DEFAULT_LEVEL_CAP)


def required_xp(level: int, cap: int = DEFAULT_LEVEL_CAP) -> int:
    """[I] XP needed to go from `level` to `level + 1`: 320 at level 1, 14,000 at 10, 585,120 at 69."""
    if level >= cap:
        return 0
    from .hero_stats import _at, curves
    table = curves().get('xp')
    value = _at(table, level) if table else None
    return int(value) if value else 120 * level * level + 200 * level


ELITE_XP = 2.0      # [I] WoW: elites and bosses (creature_proto col 3 rank 1..5) pay double


def kill_xp(creature_level: int, hero_level: int, rank: int = 0) -> int:
    """[C data: live readings] 50 + 5 x the hero's level (10: 100, 30: 200, 50: 300); +5 % per
    level the creature is above the hero, up to +50 %; 1 or 2 levels below -10 % each,
    further below falling linearly to 0 at the grey gap 5 + hero_level // 20 (hero 10: 9 -> 90,
    8 -> 80, 7 -> 40, 5 -> 0; hero 30: 27 -> 100, 25 -> 33, 24 -> 0). Elites and bosses (ranks
    1..5) pay ELITE_XP times that [I]."""
    base = (50 + 5 * hero_level) * (ELITE_XP if rank else 1)
    diff = creature_level - hero_level
    if diff >= 0:
        return round(base * (1 + 0.05 * min(diff, 10)))
    below = -diff
    grey = 5 + hero_level // 20
    if below >= grey:
        return 0
    if below <= 2:
        return round(base * (1 - 0.1 * below))
    return max(1, round(base * (1 - below / grey)))


def add_xp(level: int, xp: int, amount: int, cap: int = DEFAULT_LEVEL_CAP):
    """Apply `amount` XP; returns (level, xp, gained) after any number of level-ups. At the cap
    the remainder is dropped and xp stays 0."""
    if level >= cap:
        return level, 0, 0
    xp += amount
    start = level
    while level < cap and xp >= required_xp(level, cap):
        xp -= required_xp(level, cap)
        level += 1
    if level >= cap:
        xp = 0
    return level, xp, level - start


def clamp_xp(level: int, xp: int, cap: int = DEFAULT_LEVEL_CAP) -> int:
    """Stored XP for display: 0 at/above the cap, below the requirement otherwise (a level set by
    the editor/GM can lower the requirement under the saved XP)."""
    need = required_xp(level, cap)
    return 0 if need == 0 else max(0, min(xp, need - 1))


GROUP_BONUS = 0.1   # [I] +10% total XP per member beyond the first


def group_kill_xp(creature_level: int, levels, rank: int = 0) -> list[int]:
    """[I] A group kill: each member gets kill_xp for their own level, times
    (1 + GROUP_BONUS x (n - 1)) / n, so a pair earns 55% each and a full group of four 32.5%.
    Members for whom the creature is grey get 0."""
    n = len(levels)
    factor = (1 + GROUP_BONUS * (n - 1)) / n if n else 0
    return [round(kill_xp(creature_level, level, rank) * factor) if kill_xp(creature_level, level, rank) else 0
            for level in levels]

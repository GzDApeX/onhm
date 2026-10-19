"""Hero XP and levels. Wire facts are [C]; every number below is a local [I] policy.

[C] ChrBasePage::UpdateProperty @0x10019f268 shows fields 57/58 (m_values+0xe4/+0xe8) as
"XP: cur / required" and fills the bar with cur/required, or full when required == 0.
[C] HandleGetExp @0x100025e74 (S2C 0x00A1): u32 gained -> floating "+N", u8 bit 0 -> level-up
effect and message. The client holds no level -> required-XP table (searched tables.bin and
the binary's data segments), so the original curve is [U]; the curve here is [I].
[C data] game_data.py derives the cap (70) from the highest quest level; heroes at or above it
(GM-set 80s included) gain no XP and get required 0, which the client draws as a full bar.
"""
DEFAULT_LEVEL_CAP = 70


def level_cap(data) -> int:
    return int((data or {}).get('level_cap') or DEFAULT_LEVEL_CAP)


def required_xp(level: int, cap: int = DEFAULT_LEVEL_CAP) -> int:
    """[I] XP needed to go from `level` to `level + 1`: 200 at level 1, 107,640 at 69."""
    if level >= cap:
        return 0
    return 20 * level * level + 180 * level


def kill_xp(creature_level: int, hero_level: int) -> int:
    """[I] WoW-like kill reward: 45 + 5 x creature level, +5% per level the creature is above
    the hero (up to +20%), scaled down linearly for lower creatures to 0 ("grey") once the gap
    reaches 5 + hero_level // 10."""
    base = 45 + 5 * creature_level
    diff = creature_level - hero_level
    if diff >= 0:
        return round(base * (1 + 0.05 * min(diff, 4)))
    zero_gap = 5 + hero_level // 10
    if -diff >= zero_gap:
        return 0
    return max(1, round(base * (1 + diff / zero_gap)))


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


def group_kill_xp(creature_level: int, levels) -> list[int]:
    """[I] A group kill: each member gets kill_xp for their own level, times
    (1 + GROUP_BONUS x (n - 1)) / n, so a pair earns 55% each and a full group of four 32.5%.
    Members for whom the creature is grey get 0."""
    n = len(levels)
    factor = (1 + GROUP_BONUS * (n - 1)) / n if n else 0
    return [round(kill_xp(creature_level, level) * factor) if kill_xp(creature_level, level) else 0
            for level in levels]

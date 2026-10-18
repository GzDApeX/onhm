"""Creature ObjectCreate [C] HandleObjectCreate @0x100024140 / SpawnUnit @0x10012f848.

Guid high=0x40a. Same Locatable/Unit chain as hero (0x100122cc4/0x10014fc68).
Creature::LoadFromCreatePacket @0x1001046cc then reads:
 u32 fields[32..51]; u32 name string id, title string id;
 u32 entry (CreatureAppearance/CreaturePrototype lookup);
 u32 x3 -> +0x690/+0x694/+0x698 [U] zero; skipped u32 zero;
 u32 team -> +0x3b8; f32 xyz -> SetPosition;
 skipped u32 x3 zero; u32 +0x6e4 [U] zero; u32 emote zero;
 u32 +0x630 NPC interaction flags (see protocol/npc.py); u8 +0x6dc, u8 +0x6e8 [U] zero;
 u32 +0x69c [U] zero; u8 flags zero; u8 visibility +0x6dd = 1.
[C] ObjectServer::Update @0x10012ef8c refuses AddUnit for creatures
whose +0x6dd bit 0 is clear, and removes them if already visible.
[C] UpdateDisplay @0x100105094 uses Unit field 6 as CreatureDisplayInfo ID.
No variable counts follow; Unit aura count is explicitly zero.
[C] Unit::CanAttack @0x10014ebec compares teams at +0x3b8.
[I policy] Local wildlife uses team 1 against the hero's team 0; NPCs share team 0,
so CanAttack is false and Hero::StartInteractive @0x1001126f8 takes the NPC branch.
"""
import math

from .packet import PacketWriter
from . import character as ch


def build_creature_create(guid, entry, name_id, map_id, pos, level=1, hp=100, team=1, display_id=0, npc_flags=0):
    if guid >> 32 != 0x40a or not 0 < entry <= 0xffffffff:
        raise ValueError('invalid creature guid/entry')
    if not all(math.isfinite(v) for v in pos) or not 1 <= hp <= 0xffffffff:
        raise ValueError('invalid creature position/HP')
    if not 0 <= npc_flags <= 0xffffffff:
        raise ValueError('invalid NPC flags')
    fields = {ch.F_LEVEL: level, ch.F_HP: hp, ch.F_MAX_HP: hp, ch.F_DISPLAY_ID: display_id}
    w = PacketWriter().u64(guid).u32(map_id).u64(0)
    for value in (*pos, 0., 0., 1.):
        w.f32(value)
    w.u32(0)
    for i in range(1, 32):
        w.u32(fields.get(i, 0))
    w.u8(0).u8(0).u8(0).u32(team).u32(0)
    for _ in range(20):
        w.u32(0)
    w.u32(name_id).u32(0).u32(entry)
    for _ in range(4):
        w.u32(0)
    w.u32(team)
    for value in pos:
        w.f32(value)
    for _ in range(5):
        w.u32(0)
    w.u32(npc_flags)
    w.u8(0).u8(0).u32(0).u8(0).u8(1)
    return w.bytes()

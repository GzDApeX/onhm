"""Creature movement, melee, hero death and revive packets.

0x0096 HandleObjectUpdatePosition @0x100062668: u64 guid, then the unit's
LoadFromMovePacket (vtable +0x2b8; Creature::LoadFromMovePacket @0x100104cac) ->
MoveBase::LoadMoveInfoFromPack @0x100125ad4:
  u8  -> owner +0x5b8 (bit 0)                      [U] 0
  u8  -> MoveBase +0x1b0                           [U] 0
  i32 mode -> MoveBase +0x1ac; < 0 = stop (speed 0, idle state 5, nothing more is read);
             5 sets owner +0x31c                   [U] 0
  f32 field 19, f32 field 20 (speed; MoveBase::SetOwnerMoveToPos @0x1001257f8 moves at
      field19 * (1 + field20), the same formula as the hero's walk speed)
  f32 x, y, z  current position -> SetPosition
  u32 n path points (0xffffffff = position sync only; > 0x20 clears the path)
  n x (f32 x, y, z); u32 path index only when n > 0
  u8  -> +0x19c (1 = only settle on the ground; MoveBase::Update @0x1001253b8)  0
  f32 x, y, z  destination -> +0x1a0. With n == 0, MoveBase::Update walks straight to it
      and switches to idle within 0.02 of it, so destination == position is a stop.
      With n >= 2 it walks to path[index], moves the index on within 0.02 (x/z) of each point
      and stops at the destination after the last one (Y from the path points feeds
      Unit::CalcYSpeed; SetOwnerMoveToPos snaps every step to CPhysics::GetHeight probed from
      the higher of the current and target Y + 0.5, so path Y must not sit under the ground).
      build_creature_move(path=[pos, ..., dest]) sends index 1. [U] in game.
  i32 -> reader returns when < 0 (the >= 0 tail is a 0x40a-only target record)  -1

HandleObjectCombat @0x100024ab8 (one handler; every opcode starts with u64 unit, which must
exist client side):
  0x013a u64 unit, u64 target -> vtable +0x200 (sets the unit's target; 0 clears it)
  0x013d u64 unit             -> Unit::StopAttack @0x1001500a4
  0x013e u64 unit, u64 attacker, u64 victim, u64 source, u32 result, u32 amount,
         u32 [U] (CombatLog +0x24), i32 [U]. Plays the attacker's swing (custom state
         0x1000, 0x2000 for result 5 = crit) toward the victim and queues a CombatLog that
         CombatLogMgr::Update @0x10010201c draws over the victim 250 ms later. Only queued
         when the hero is the attacker, victim or source. Unit::DisplayCombatLog @0x10014f0a4
         always draws when the victim is the hero. With the last i32 < 1 and result != -1 the
         attacker also enters state 0xa8 [U].
  0x0142 / 0x0143 u64 unit -> Unit::SetInCombat(true / false) @0x1001500ac (the creature plays
         its aggro sound); for the hero also DlgHUD::NotifyHeroCombatState.

0x0507 HandleUnitDead @0x10005e608: u64 guid, f32 x, y, z (placed on the ground), then
  vtable +0x218 OnDead (Hero::OnDead @0x10010b6b4 -> Unit::ApplyAuthoritativeDeadState). An
  optional tail (u64 killer, u32, u8, u8) is only read when bytes remain; it only feeds arena
  messages, so it is omitted. Hero::UpdateReborn @0x10010b7ac then opens DlgRevival (status
  1) 2 s into the "die" animation; its release button sends SendReleaseSoul (C2S 0x0501,
  empty, @0x1000623a4).

0x0502 HandlePlayerRevive @0x10002050c: u64 guid, f32 x, y, z, f32 direction x, y, z,
  u32 field 7 (HP), u32 field 8 (max HP), u32 field 10, u32 field 11 (resource / max) ->
  SetU32Value x4, SetDirection, SetPosition, OnRevive (Hero::OnRevive @0x10010bb30 resets the
  camera and closes DlgRevival).
Opcode slots [C]: InitPacketHandlerTable @0x1000229d8 stores the handlers at this+0x6a8 +
16*opcode (0x96 @0x100022b54, 0x502 @0x10002338c, 0x507 @0x10002337c).
"""
import math

from .packet import PacketWriter

CHANGE_TARGET, STOP_ATTACK, MELEE_RESULT = 0x013a, 0x013d, 0x013e
COMBAT_ON, COMBAT_OFF = 0x0142, 0x0143
UPDATE_POSITION, UNIT_DEAD, PLAYER_REVIVE = 0x0096, 0x0507, 0x0502


def _vec(w, values):
    values = tuple(values)
    if len(values) != 3 or not all(math.isfinite(v) for v in values):
        raise ValueError('invalid vector')
    for v in values:
        w.f32(v)
    return w


MAX_PATH_POINTS = 32


def build_creature_move(guid, pos, dest, speed, path=None):
    """path: [pos, corner, ..., dest] (at most 32 points) to walk around obstacles."""
    w = PacketWriter().u64(guid).u8(0).u8(0).i32(0).f32(speed).f32(0.)
    _vec(w, pos)
    if path and len(path) > 2:
        if len(path) > MAX_PATH_POINTS:
            raise ValueError('path too long')
        w.u32(len(path))
        for point in path:
            _vec(w, point)
        w.u32(1)
    else:
        w.u32(0)
    w.u8(0)
    return _vec(w, dest).i32(-1).bytes()


def build_change_target(unit, target):
    return PacketWriter().u64(unit).u64(target).bytes()


def build_unit_only(unit):
    """0x013d stop attack, 0x0142 / 0x0143 combat on / off."""
    return PacketWriter().u64(unit).bytes()


def build_melee_result(attacker, victim, result, amount):
    return (PacketWriter().u64(attacker).u64(attacker).u64(victim).u64(attacker)
            .u32(result).u32(amount).u32(0).i32(0).bytes())


def build_unit_dead(guid, pos):
    return _vec(PacketWriter().u64(guid), pos).bytes()


def build_player_revive(guid, pos, hp, max_hp, resource, max_resource, direction=(0., 0., 1.)):
    w = _vec(_vec(PacketWriter().u64(guid), pos), direction)
    return w.u32(hp).u32(max_hp).u32(resource).u32(max_resource).bytes()

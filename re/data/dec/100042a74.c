// ==== SendTrackEvent @ 100042a74 ====

/* WARNING: Removing unreachable block (ram,0x000100042b18) */
/* CGameSession::SendTrackEvent(TrackClientEventType, TrackClientEventOperator, std::string const&,
   std::string const&) */

void __thiscall
CGameSession::SendTrackEvent
          (undefined8 param_1,undefined4 param_2,undefined4 param_3,undefined8 *param_4,
          undefined8 *param_5)

{
  ulong uVar1;
  ulong uVar2;
  undefined8 *puVar3;
  undefined **local_190;
  ulong local_188;
  undefined4 *local_180;
  undefined8 local_178;
  long local_170;
  ulong uStack_168;
  undefined2 local_160;
  undefined4 local_15c;
  undefined4 uStack_158;
  undefined2 uStack_154;
  long local_58;
  
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  local_178 = 0;
  local_160 = 0x11;
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
  local_190 = &PTR_FUN_100e709f8;
  local_188 = 0x100;
  uVar2 = param_4[1];
  if (-1 < (char)*(byte *)((long)param_4 + 0x17)) {
    uVar2 = (ulong)*(byte *)((long)param_4 + 0x17);
  }
  uStack_168 = 10;
  uStack_154 = (undefined2)uVar2;
  local_170 = 10;
  uVar2 = uVar2 & 0xffff;
  local_180 = &local_15c;
  local_15c = param_2;
  uStack_158 = param_3;
  if (uVar2 != 0) {
    puVar3 = (void *)*param_4;
    if (-1 < *(char *)((long)param_4 + 0x17)) {
      puVar3 = param_4;
    }
    uVar1 = uVar2 + 10;
    if (0x100 < uVar1) {
      (*(code *)PTR_FUN_100e70a10)(&local_190,uVar1);
    }
    if (uStack_168 < uVar1) {
      uStack_168 = uVar1;
    }
    _memcpy((void *)((long)local_180 + local_170),puVar3,uVar2);
    local_170 = local_170 + uVar2;
  }
  uVar2 = param_5[1];
  if (-1 < (char)*(byte *)((long)param_5 + 0x17)) {
    uVar2 = (ulong)*(byte *)((long)param_5 + 0x17);
  }
  uVar1 = local_170 + 2;
  if (local_188 < uVar1) {
    (*(code *)local_190[3])(&local_190,uVar1);
  }
  if (uStack_168 < uVar1) {
    uStack_168 = uVar1;
  }
  *(short *)((long)local_180 + local_170) = (short)uVar2;
  local_170 = local_170 + 2;
  uVar2 = uVar2 & 0xffff;
  if (uVar2 != 0) {
    puVar3 = (void *)*param_5;
    if (-1 < *(char *)((long)param_5 + 0x17)) {
      puVar3 = param_5;
    }
    uVar1 = local_170 + uVar2;
    if (local_188 < uVar1) {
      (*(code *)local_190[3])(&local_190,uVar1);
    }
    if (uStack_168 < uVar1) {
      uStack_168 = uVar1;
    }
    _memcpy((void *)((long)local_180 + local_170),puVar3,uVar2);
    local_170 = local_170 + uVar2;
  }
  CClientSession::SendPacket(*(CClientSession **)PTR_s_instance_100f7da70,(INetPacket *)&local_190);
  local_190 = &PTR_FUN_100e709f8;
  if ((local_180 != (undefined4 *)0x0) && (local_180 != &local_15c)) {
    operator_delete__(local_180);
  }
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

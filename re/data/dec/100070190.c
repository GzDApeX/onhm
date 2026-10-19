// ==== SendTeamInvite @ 100070190 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CGameSession::SendTeamInvite(std::string) */

void __thiscall CGameSession::SendTeamInvite(CGameSession *this,undefined8 *param_2)

{
  ulong uVar1;
  ulong uVar2;
  undefined8 *puVar3;
  undefined **local_190;
  undefined8 local_188;
  undefined4 *local_180;
  undefined8 local_178;
  long local_170;
  ulong uStack_168;
  undefined2 local_160;
  undefined4 local_15c;
  undefined2 local_158;
  long local_58;
  
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  local_178 = 0;
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
  local_160 = 0x406;
  local_190 = &PTR_FUN_100e709f8;
  local_188 = 0x100;
  local_15c = 2;
  uVar2 = param_2[1];
  if (-1 < (char)*(byte *)((long)param_2 + 0x17)) {
    uVar2 = (ulong)*(byte *)((long)param_2 + 0x17);
  }
  uStack_168 = _UNK_100d09598;
  local_158 = (undefined2)uVar2;
  local_170 = _DAT_100d09590 + 2;
  uVar2 = uVar2 & 0xffff;
  local_180 = &local_15c;
  if (uVar2 != 0) {
    puVar3 = (void *)*param_2;
    if (-1 < *(char *)((long)param_2 + 0x17)) {
      puVar3 = param_2;
    }
    uVar1 = local_170 + uVar2;
    if (0x100 < uVar1) {
      (*(code *)PTR_FUN_100e70a10)(&local_190,uVar1);
    }
    if (uStack_168 < uVar1) {
      uStack_168 = uVar1;
    }
    _memcpy((void *)((long)local_180 + local_170),puVar3,uVar2);
    local_170 = local_170 + uVar2;
  }
  CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_190);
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

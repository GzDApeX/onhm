// ==== HandleTeamInvite @ 100070a78 ====

/* CGameSession::HandleTeamInvite(INetPacket&) */

void __thiscall CGameSession::HandleTeamInvite(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  char ****ppppcVar2;
  int iVar3;
  void *pvVar4;
  IGM *this_00;
  ulong uVar5;
  ulonglong unaff_x20;
  ulong uVar6;
  char ***local_1b8;
  undefined8 uStack_1b0;
  long local_1a8;
  undefined **local_1a0;
  undefined8 local_198;
  undefined1 *local_190;
  undefined8 local_188;
  undefined8 local_180;
  undefined8 uStack_178;
  undefined2 local_170;
  undefined1 local_16c [260];
  long local_68;
  
  local_68 = *(long *)PTR____stack_chk_guard_100f7c500;
  uStack_1b0 = 0;
  uVar5 = *(ulong *)(param_1 + 0x18);
  uVar1 = uVar5 + 8;
  uVar6 = *(ulong *)(param_1 + 0x28);
  if (uVar1 <= uVar6) {
    unaff_x20 = *(ulonglong *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar5 = uVar1;
  }
  uVar1 = uVar5 + 2;
  if (uVar6 < uVar1) {
    local_1b8 = (char ***)0x0;
    local_1a8 = 0;
  }
  else {
    uVar5 = (ulong)*(ushort *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar1;
    local_1b8 = (char ***)0x0;
    local_1a8 = 0;
    if ((uVar5 != 0) && (uVar5 <= uVar6 - uVar1)) {
      pvVar4 = operator_new__(uVar5);
      if (uVar1 + uVar5 <= uVar6) {
        _memcpy(pvVar4,(void *)(*(long *)(param_1 + 0x10) + uVar1),uVar5);
        *(ulong *)(param_1 + 0x18) = uVar1 + uVar5;
      }
      std::string::append((char *)&local_1b8,(ulong)pvVar4);
      operator_delete__(pvVar4);
    }
  }
  iVar3 = DlgChatControl::IsPlayerMaskOff(unaff_x20);
  if (iVar3 == 0) {
    this_00 = *(IGM **)(*(long *)PTR_s_instance_100f7db88 + 0x178);
    if ((this_00 != (IGM *)0x0) && (this_00[0x7fc] == (IGM)0x1)) {
      ppppcVar2 = (char ****)local_1b8;
      if (-1 < local_1a8) {
        ppppcVar2 = &local_1b8;
      }
      IGM::SetInvited(this_00,unaff_x20,(char *)ppppcVar2);
    }
  }
  else {
    local_188 = 0;
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
    local_170 = 0x408;
    local_1a0 = &PTR_FUN_100e709f8;
    local_198 = 0x100;
    local_16c[0] = 0;
    uStack_178 = 1;
    local_180 = 1;
    local_190 = local_16c;
    CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_1a0);
    local_1a0 = &PTR_FUN_100e709f8;
    if ((local_190 != (undefined1 *)0x0) && (local_190 != local_16c)) {
      operator_delete__(local_190);
    }
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  }
  if (local_1a8 < 0) {
    operator_delete(local_1b8);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_68) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}

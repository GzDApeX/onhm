// ==== HandleGuildInviteRecvInvitor @ 100026f98 ====

/* CGameSession::HandleGuildInviteRecvInvitor(INetPacket&) */

void __thiscall CGameSession::HandleGuildInviteRecvInvitor(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  int iVar2;
  long lVar3;
  void *pvVar4;
  char *pcVar5;
  ulong uVar6;
  ulong uVar7;
  ulong uVar8;
  void *local_280;
  undefined8 uStack_278;
  long local_270;
  char acStack_268 [512];
  long local_68;
  
  local_68 = *(long *)PTR____stack_chk_guard_100f7c500;
  lVar3 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (lVar3 != 0) {
    local_280 = (void *)0x0;
    uStack_278 = 0;
    local_270 = 0;
    uVar6 = *(ulong *)(param_1 + 0x18);
    uVar1 = uVar6 + 2;
    uVar8 = *(ulong *)(param_1 + 0x28);
    if (uVar1 <= uVar8) {
      uVar7 = (ulong)*(ushort *)(*(long *)(param_1 + 0x10) + uVar6);
      *(ulong *)(param_1 + 0x18) = uVar1;
      local_280 = (void *)0x0;
      local_270 = 0;
      uVar6 = uVar1;
      if ((uVar7 != 0) && (uVar7 <= uVar8 - uVar1)) {
        pvVar4 = operator_new__(uVar7);
        if (uVar1 + uVar7 <= uVar8) {
          _memcpy(pvVar4,(void *)(*(long *)(param_1 + 0x10) + uVar1),uVar7);
          *(ulong *)(param_1 + 0x18) = uVar1 + uVar7;
        }
        std::string::append((char *)&local_280,(ulong)pvVar4);
        operator_delete__(pvVar4);
        uVar6 = *(ulong *)(param_1 + 0x18);
        uVar8 = *(ulong *)(param_1 + 0x28);
      }
    }
    if ((uVar8 < uVar6 + 4) ||
       (iVar2 = *(int *)(*(long *)(param_1 + 0x10) + uVar6), *(ulong *)(param_1 + 0x18) = uVar6 + 4,
       iVar2 == 0)) {
      pcVar5 = (char *)CStringManager::GetString(0x34c);
      _snprintf(acStack_268,0x200,pcVar5);
      Hero::ReportError(acStack_268,0);
    }
    else {
      SendGetGuildMemberInfo(this);
    }
    if (local_270 < 0) {
      operator_delete(local_280);
    }
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

// ==== HandleGuildInvite @ 100026a04 ====

/* CGameSession::HandleGuildInvite(INetPacket&) */

void __thiscall CGameSession::HandleGuildInvite(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  int iVar2;
  long lVar3;
  void *pvVar4;
  char *pcVar5;
  char *pcVar6;
  ulong uVar7;
  int unaff_w23;
  ulong uVar8;
  void *local_280;
  undefined8 uStack_278;
  long local_270;
  char acStack_268 [512];
  long local_68;
  
  local_68 = *(long *)PTR____stack_chk_guard_100f7c500;
  lVar3 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (lVar3 == 0) goto LAB_100026c2c;
  uStack_278 = 0;
  uVar7 = *(ulong *)(param_1 + 0x18);
  uVar1 = uVar7 + 4;
  uVar8 = *(ulong *)(param_1 + 0x28);
  if (uVar1 <= uVar8) {
    unaff_w23 = *(int *)(*(long *)(param_1 + 0x10) + uVar7);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar7 = uVar1;
  }
  uVar1 = uVar7 + 2;
  if (uVar8 < uVar1) {
    local_280 = (void *)0x0;
    local_270 = 0;
  }
  else {
    uVar7 = (ulong)*(ushort *)(*(long *)(param_1 + 0x10) + uVar7);
    *(ulong *)(param_1 + 0x18) = uVar1;
    local_280 = (void *)0x0;
    local_270 = 0;
    if ((uVar7 != 0) && (uVar7 <= uVar8 - uVar1)) {
      pvVar4 = operator_new__(uVar7);
      if (uVar1 + uVar7 <= uVar8) {
        _memcpy(pvVar4,(void *)(*(long *)(param_1 + 0x10) + uVar1),uVar7);
        *(ulong *)(param_1 + 0x18) = uVar1 + uVar7;
      }
      std::string::append((char *)&local_280,(ulong)pvVar4);
      operator_delete__(pvVar4);
    }
  }
  if (unaff_w23 < 99) {
    if (unaff_w23 != 1) {
      if (unaff_w23 == 0x61) {
        iVar2 = 0x34f;
        goto LAB_100026be0;
      }
      if (unaff_w23 != 0x62) goto LAB_100026c1c;
      pcVar5 = (char *)CStringManager::GetString(0x350);
      goto LAB_100026c10;
    }
    pcVar5 = (char *)CStringManager::GetString(0x34e);
    _snprintf(acStack_268,0x200,pcVar5);
    Hero::ReportError(acStack_268,DAT_100fdade4,0,0);
  }
  else {
    if (unaff_w23 < 0x65) {
      if (unaff_w23 == 99) {
        iVar2 = 0x351;
      }
      else {
        if (unaff_w23 != 100) goto LAB_100026c1c;
        iVar2 = 0x352;
      }
    }
    else if (unaff_w23 == 0x65) {
      iVar2 = 0x353;
    }
    else {
      if (unaff_w23 != 0x66) goto LAB_100026c1c;
      iVar2 = 0x542;
    }
LAB_100026be0:
    pcVar6 = (char *)CStringManager::GetString(iVar2);
    pcVar5 = acStack_268;
    _snprintf(acStack_268,0x200,pcVar6);
LAB_100026c10:
    Hero::ReportError(pcVar5,0);
  }
LAB_100026c1c:
  if (local_270 < 0) {
    operator_delete(local_280);
  }
LAB_100026c2c:
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

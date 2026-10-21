// ==== HandleAllotItemError @ 10004ea04 ====

/* CGameSession::HandleAllotItemError(INetPacket&) */

void __thiscall CGameSession::HandleAllotItemError(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  void *pvVar2;
  char *pcVar3;
  ulong uVar4;
  ulong uVar5;
  void *local_170;
  undefined8 uStack_168;
  long local_160;
  char acStack_158 [256];
  long local_58;
  
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  local_170 = (void *)0x0;
  uStack_168 = 0;
  local_160 = 0;
  uVar1 = *(long *)(param_1 + 0x18) + 2;
  uVar5 = *(ulong *)(param_1 + 0x28);
  if (uVar1 <= uVar5) {
    uVar4 = (ulong)*(ushort *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
    local_170 = (void *)0x0;
    local_160 = 0;
    if ((uVar4 != 0) && (uVar4 <= uVar5 - uVar1)) {
      pvVar2 = operator_new__(uVar4);
      if (uVar1 + uVar4 <= uVar5) {
        _memcpy(pvVar2,(void *)(*(long *)(param_1 + 0x10) + uVar1),uVar4);
        *(ulong *)(param_1 + 0x18) = uVar1 + uVar4;
      }
      std::string::append((char *)&local_170,(ulong)pvVar2);
      operator_delete__(pvVar2);
    }
  }
  pcVar3 = (char *)CStringManager::GetString(0x207d);
  _snprintf(acStack_158,0x100,pcVar3);
  ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  Hero::ReportError(acStack_158,0);
  if (local_160 < 0) {
    operator_delete(local_170);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

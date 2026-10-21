// ==== HandleLeaderboardBroadcast @ 100029fcc ====

/* CGameSession::HandleLeaderboardBroadcast(INetPacket&) */

void __thiscall CGameSession::HandleLeaderboardBroadcast(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  char cVar2;
  void *pvVar3;
  ulong uVar4;
  ulong uVar5;
  undefined2 uVar6;
  DlgLeaderboardHint *pDVar7;
  ulong uVar8;
  void *local_80;
  undefined8 uStack_78;
  long local_70;
  void *local_68;
  undefined8 uStack_60;
  long local_58;
  
  uStack_60 = 0;
  uVar4 = *(ulong *)(param_1 + 0x18);
  uVar5 = uVar4 + 2;
  uVar8 = *(ulong *)(param_1 + 0x28);
  if (uVar8 < uVar5) {
    uVar6 = 0;
  }
  else {
    uVar6 = *(undefined2 *)(*(long *)(param_1 + 0x10) + uVar4);
    *(ulong *)(param_1 + 0x18) = uVar5;
    uVar1 = uVar4 + 4;
    uVar4 = uVar5;
    uVar5 = uVar1;
  }
  if (uVar8 < uVar5) {
    local_68 = (void *)0x0;
    local_58 = 0;
    uVar5 = uVar4;
  }
  else {
    uVar4 = (ulong)*(ushort *)(*(long *)(param_1 + 0x10) + uVar4);
    *(ulong *)(param_1 + 0x18) = uVar5;
    local_68 = (void *)0x0;
    local_58 = 0;
    if ((uVar4 != 0) && (uVar4 <= uVar8 - uVar5)) {
      pvVar3 = operator_new__(uVar4);
      if (uVar5 + uVar4 <= uVar8) {
        _memcpy(pvVar3,(void *)(*(long *)(param_1 + 0x10) + uVar5),uVar4);
        *(ulong *)(param_1 + 0x18) = uVar5 + uVar4;
      }
      std::string::append((char *)&local_68,(ulong)pvVar3);
      operator_delete__(pvVar3);
      uVar8 = *(ulong *)(param_1 + 0x28);
      uVar5 = *(ulong *)(param_1 + 0x18);
    }
  }
  if ((((uVar8 < uVar5 + 1) ||
       (cVar2 = *(char *)(*(long *)(param_1 + 0x10) + uVar5), *(ulong *)(param_1 + 0x18) = uVar5 + 1
       , cVar2 == '\0')) && (*(long *)PTR_s_instance_100f7db78 != 0)) &&
     (pDVar7 = *(DlgLeaderboardHint **)(*(long *)PTR_s_instance_100f7db78 + 0x590),
     pDVar7 != (DlgLeaderboardHint *)0x0)) {
    if (local_58 < 0) {
      FUN_10000f614(&local_80,local_68,uStack_60);
    }
    else {
      uStack_78 = uStack_60;
      local_80 = local_68;
      local_70 = local_58;
    }
    DlgLeaderboardHint::AddHint(pDVar7,uVar6,&local_80);
    if (local_70 < 0) {
      operator_delete(local_80);
    }
  }
  if (local_58 < 0) {
    operator_delete(local_68);
  }
  return;
}

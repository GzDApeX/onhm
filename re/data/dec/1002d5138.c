// ==== UpdateLottoList @ 1002d5138 ====

/* CStoreLotto::UpdateLottoList(INetPacket&) */

void __thiscall CStoreLotto::UpdateLottoList(CStoreLotto *this,INetPacket *param_1)

{
  undefined *puVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  ulong uVar5;
  ulong uVar6;
  long lVar7;
  ulong uVar8;
  undefined1 uVar9;
  long lVar10;
  CStoreLotto *pCVar11;
  int unaff_w28;
  
  puVar1 = PTR_s_instance_100f7dbe8;
  iVar2 = UIWaitMgr::IsWaiting(*(UIWaitMgr **)PTR_s_instance_100f7dbe8);
  if (iVar2 != 0) {
    UIWaitMgr::CancelWait(*(UIWaitMgr **)puVar1,(long)this);
  }
  uVar5 = *(ulong *)(param_1 + 0x18);
  uVar6 = uVar5 + 1;
  if (*(ulong *)(param_1 + 0x28) < uVar6) {
    uVar9 = 0;
    uVar6 = uVar5;
  }
  else {
    uVar9 = *(undefined1 *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar6;
  }
  if (*(ulong *)(param_1 + 0x28) < uVar6 + 4) {
    uVar3 = *(uint *)(this + 0x53c);
    if ((int)uVar3 < 0) goto LAB_1002d51e8;
LAB_1002d51bc:
    if (uVar3 < 4) goto LAB_1002d51f0;
    uVar4 = 3;
  }
  else {
    uVar3 = *(uint *)(*(long *)(param_1 + 0x10) + uVar6);
    *(uint *)(this + 0x53c) = uVar3;
    *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 4;
    if (-1 < (int)uVar3) goto LAB_1002d51bc;
LAB_1002d51e8:
    uVar4 = 0;
  }
  *(undefined4 *)(this + 0x53c) = uVar4;
LAB_1002d51f0:
  lVar10 = 0;
  s_bHasLottoFreeChanceHL = 0;
  pCVar11 = this + 0x514;
  do {
    if (lVar10 < *(int *)(this + 0x53c)) {
      uVar6 = *(ulong *)(param_1 + 0x18);
      uVar5 = *(ulong *)(param_1 + 0x28);
      if (uVar6 + 1 <= uVar5) {
        this[lVar10 + 0x510] = *(CStoreLotto *)(*(long *)(param_1 + 0x10) + uVar6);
        uVar6 = *(long *)(param_1 + 0x18) + 1;
        *(ulong *)(param_1 + 0x18) = uVar6;
        uVar5 = *(ulong *)(param_1 + 0x28);
      }
      uVar8 = uVar6 + 4;
      if (uVar8 <= uVar5) {
        *(int *)pCVar11 = *(int *)(*(long *)(param_1 + 0x10) + uVar6);
        lVar7 = *(long *)(param_1 + 0x18);
        uVar6 = lVar7 + 4;
        *(ulong *)(param_1 + 0x18) = uVar6;
        uVar5 = *(ulong *)(param_1 + 0x28);
        uVar8 = lVar7 + 8;
      }
      if (uVar8 <= uVar5) {
        unaff_w28 = *(int *)(*(long *)(param_1 + 0x10) + uVar6);
        *(ulong *)(param_1 + 0x18) = uVar8;
        uVar6 = uVar8;
        uVar8 = uVar8 + 4;
      }
      if (uVar8 <= uVar5) {
        *(int *)(pCVar11 + 0xc) = *(int *)(*(long *)(param_1 + 0x10) + uVar6);
        *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 4;
      }
      *(int *)(pCVar11 + 0x18) = unaff_w28;
      if ((((*(int *)pCVar11 == 0) &&
           (s_bHasLottoFreeChanceHL = uVar9, iVar2 = Game::IsInGame(), iVar2 != 0)) &&
          ((s_bHasCheckedLottoFreeChance & 1) == 0)) &&
         ((lVar7 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0), lVar7 != 0 &&
          (0x45 < *(uint *)(*(long *)(lVar7 + 0x18) + 0xc))))) {
        if (DlgStore::s_bHasLottoFunc == '\x01') {
          TeachMgr::CheckHint(*(TeachMgr **)PTR_s_instance_100f7dbd8,0x27,(LocatableObject *)0x0);
        }
        s_bHasCheckedLottoFreeChance = 1;
      }
    }
    lVar10 = lVar10 + 1;
    pCVar11 = pCVar11 + 4;
  } while (lVar10 != 3);
  UpdateLottoListDisplay(this);
  return;
}

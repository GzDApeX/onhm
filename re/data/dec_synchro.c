// ==== SynchroBagItems @ 100119430 ====

/* Hero::SynchroBagItems() */

void __thiscall Hero::SynchroBagItems(Hero *this)

{
  long lVar1;
  uint uVar2;
  undefined8 uVar3;
  BaseBag *pBVar4;
  int iVar5;
  Hero *pHVar6;
  uint uVar7;
  long lVar8;
  
  for (pHVar6 = *(Hero **)(this + 0x738); pHVar6 != this + 0x730; pHVar6 = *(Hero **)(pHVar6 + 8)) {
    if (*(long *)(this + 0x8900) != 0) {
      pBVar4 = *(BaseBag **)(pHVar6 + 0x10);
      lVar1 = *(long *)(this + 0x8900) + 0x70;
      lVar8 = (long)*(int *)(pHVar6 + 0x18) * 8;
      uVar7 = *(uint *)(&DAT_100d0ff60 + lVar8);
      uVar2 = *(uint *)(&DAT_100d0ff70 + lVar8);
      if ((int)uVar7 < (int)uVar2) {
        iVar5 = 0;
        do {
          if (uVar7 < 0x1d1) {
            uVar3 = *(undefined8 *)(lVar1 + (ulong)uVar7 * 8);
          }
          else {
            uVar3 = 0;
          }
          BaseBag::SetItemData(pBVar4,iVar5,uVar3,1);
          uVar7 = uVar7 + 1;
          iVar5 = iVar5 + 1;
        } while (uVar2 != uVar7);
      }
      uVar7 = *(uint *)(&DAT_100d0ff64 + lVar8);
      uVar2 = *(uint *)(&DAT_100d0ff74 + lVar8);
      if ((int)uVar7 < (int)uVar2) {
        iVar5 = 0;
        do {
          if (uVar7 < 0x1d1) {
            uVar3 = *(undefined8 *)(lVar1 + (ulong)uVar7 * 8);
          }
          else {
            uVar3 = 0;
          }
          BaseBag::SetItemData(pBVar4,iVar5,uVar3,1);
          uVar7 = uVar7 + 1;
          iVar5 = iVar5 + 1;
        } while (uVar2 != uVar7);
      }
    }
  }
  return;
}



// ==== SwapItem @ 10012124c ====

/* ItemStorage::SwapItem(int, int) */

undefined8 __thiscall ItemStorage::SwapItem(ItemStorage *this,int param_1,int param_2)

{
  long *plVar1;
  long lVar2;
  
  lVar2 = *(long *)(this + (long)param_1 * 8 + 0x70);
  *(undefined8 *)(this + (long)param_1 * 8 + 0x70) = 0;
  if (lVar2 != 0) {
    *(undefined4 *)(lVar2 + 0x20) = 0xffffffff;
  }
  plVar1 = *(long **)(this + (long)param_2 * 8 + 0x70);
  *(undefined8 *)(this + (long)param_2 * 8 + 0x70) = 0;
  if (plVar1 != (long *)0x0) {
    *(undefined4 *)(plVar1 + 4) = 0xffffffff;
  }
  if (lVar2 == 0) {
    return 0;
  }
  if ((uint)param_2 < 0x1d1) {
    *(long *)(this + (ulong)(uint)param_2 * 8 + 0x70) = lVar2;
    *(int *)(lVar2 + 0x20) = param_2;
  }
  if (((uint)param_1 < 0x1d1) && (plVar1 != (long *)0x0)) {
    if (*(long *)(this + (ulong)(uint)param_1 * 8 + 0x70) != 0) {
      (**(code **)(*plVar1 + 8))();
      return 0;
    }
    *(long **)(this + (ulong)(uint)param_1 * 8 + 0x70) = plVar1;
    *(int *)(plVar1 + 4) = param_1;
  }
  IGM::RefreshItemDlg(*(IGM **)(*(long *)PTR_s_instance_100f7db88 + 0x178));
  return 1;
}




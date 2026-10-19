// ==== Update @ 1003784a0 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CPageAuction::Update(int) */

void __thiscall CPageAuction::Update(CPageAuction *this,int param_1)

{
  uint uVar1;
  uint uVar2;
  CPageAuction *pCVar3;
  uint uVar4;
  undefined *puVar5;
  int iVar6;
  BaseBag *pBVar7;
  ScrollCycle *this_00;
  ulong uVar8;
  char *pcVar9;
  bool bVar10;
  undefined8 in_x6;
  undefined8 in_x7;
  long *plVar11;
  long lVar12;
  DlgSplitItem *this_01;
  ulong uVar13;
  BaseBag BVar14;
  long lVar15;
  bool local_59;
  char acStack_58 [16];
  long local_48;
  
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  DlgBase::Update((DlgBase *)this,param_1);
  local_59 = false;
  ScrollCycle::Update(*(ScrollCycle **)(this + 0x228),param_1);
  uVar4 = *(uint *)(*(long *)(*(long *)(this + 0x3c0) + 0x2e0) + 0x3c);
  uVar13 = (ulong)uVar4;
  pCVar3 = this + 0x3c8;
  iVar6 = ScrollCycle::GetElementItemData(*(ScrollCycle **)(this + 0x228),0);
  if (iVar6 < 0) {
    BVar14 = (BaseBag)0x0;
LAB_100378528:
    pBVar7 = *(BaseBag **)pCVar3;
  }
  else {
    pBVar7 = *(BaseBag **)pCVar3;
    if (iVar6 < (int)uVar4) {
      BVar14 = (BaseBag)0x1;
      BaseBag::SwitchPage(pBVar7,iVar6,true);
      goto LAB_100378528;
    }
    BVar14 = (BaseBag)0x0;
  }
  pBVar7[0x280] = BVar14;
  local_59 = false;
  BaseBag::Update(pBVar7,param_1,&local_59);
  if (local_59 == true) {
    lVar15 = 0;
  }
  else {
    iVar6 = ScrollCycle::GetElementItemData(*(ScrollCycle **)(this + 0x228),1);
    if (iVar6 < 0) {
      BVar14 = (BaseBag)0x0;
LAB_100378590:
      pBVar7 = *(BaseBag **)(this + 0x3d0);
    }
    else {
      pBVar7 = *(BaseBag **)(this + 0x3d0);
      if (iVar6 < (int)uVar4) {
        BVar14 = (BaseBag)0x1;
        BaseBag::SwitchPage(pBVar7,iVar6,true);
        goto LAB_100378590;
      }
      BVar14 = (BaseBag)0x0;
    }
    pBVar7[0x280] = BVar14;
    local_59 = false;
    BaseBag::Update(pBVar7,param_1,&local_59);
    if ((local_59 & 1U) == 0) {
      iVar6 = ScrollCycle::GetElementItemData(*(ScrollCycle **)(this + 0x228),2);
      if (iVar6 < 0) {
        BVar14 = (BaseBag)0x0;
LAB_1003785f4:
        pBVar7 = *(BaseBag **)(this + 0x3d8);
      }
      else {
        pBVar7 = *(BaseBag **)(this + 0x3d8);
        if (iVar6 < (int)uVar4) {
          BVar14 = (BaseBag)0x1;
          BaseBag::SwitchPage(pBVar7,iVar6,true);
          goto LAB_1003785f4;
        }
        BVar14 = (BaseBag)0x0;
      }
      pBVar7[0x280] = BVar14;
      local_59 = false;
      BaseBag::Update(pBVar7,param_1,&local_59);
      if ((local_59 & 1U) == 0) goto LAB_100378770;
      lVar15 = 2;
    }
    else {
      lVar15 = 1;
    }
  }
  iVar6 = *(int *)(*(long *)(pCVar3 + lVar15 * 8) + 0x358);
  if ((iVar6 < 0) || ((int)uVar4 <= iVar6)) goto LAB_100378770;
  this_00 = *(ScrollCycle **)(this + 0x228);
  uVar1 = (*(int *)(this_00 + 0x5c) - *(int *)(this_00 + 0x50)) + 2;
  uVar2 = (iVar6 - *(int *)(this_00 + 0x50)) + 3;
  if ((int)uVar2 <= (int)(uVar1 & ((int)uVar1 >> 0x1f ^ 0xffffffffU))) {
    uVar1 = uVar2;
  }
  ScrollCycle::SetCurItemPointer(this_00,uVar1 & ((int)uVar1 >> 0x1f ^ 0xffffffffU),0.0);
  iVar6 = ScrollCycle::GetElementItemData(*(ScrollCycle **)(this + 0x228),0);
  if (iVar6 < 0) {
    BVar14 = (BaseBag)0x0;
LAB_10037869c:
    pBVar7 = *(BaseBag **)pCVar3;
  }
  else {
    pBVar7 = *(BaseBag **)pCVar3;
    if (iVar6 < (int)uVar4) {
      BVar14 = (BaseBag)0x1;
      BaseBag::SwitchPage(pBVar7,iVar6,true);
      goto LAB_10037869c;
    }
    BVar14 = (BaseBag)0x0;
  }
  pBVar7[0x280] = BVar14;
  iVar6 = ScrollCycle::GetElementItemData(*(ScrollCycle **)(this + 0x228),1);
  if (iVar6 < 0) {
    BVar14 = (BaseBag)0x0;
LAB_1003786e0:
    pBVar7 = *(BaseBag **)(this + 0x3d0);
  }
  else {
    pBVar7 = *(BaseBag **)(this + 0x3d0);
    if (iVar6 < (int)uVar4) {
      BVar14 = (BaseBag)0x1;
      BaseBag::SwitchPage(pBVar7,iVar6,true);
      goto LAB_1003786e0;
    }
    BVar14 = (BaseBag)0x0;
  }
  pBVar7[0x280] = BVar14;
  iVar6 = ScrollCycle::GetElementItemData(*(ScrollCycle **)(this + 0x228),2);
  if (iVar6 < 0) {
    BVar14 = (BaseBag)0x0;
LAB_100378724:
    pBVar7 = *(BaseBag **)(this + 0x3d8);
  }
  else {
    pBVar7 = *(BaseBag **)(this + 0x3d8);
    if (iVar6 < (int)uVar4) {
      BVar14 = (BaseBag)0x1;
      BaseBag::SwitchPage(pBVar7,iVar6,true);
      goto LAB_100378724;
    }
    BVar14 = (BaseBag)0x0;
  }
  pBVar7[0x280] = BVar14;
  uVar4 = *(uint *)(*(long *)(this + 0x228) + 0x54);
  if ((uVar4 != (uint)lVar15) && (uVar4 < 3)) {
    BaseBag::copyBagDragItem
              (*(BaseBag **)(pCVar3 + (ulong)uVar4 * 8),*(BaseBag **)(pCVar3 + lVar15 * 8));
    BaseBag::RefreshDragRelatedInfo(*(BaseBag **)(pCVar3 + (ulong)uVar4 * 8));
    BaseBag::ResetBagDragItem(*(BaseBag **)(pCVar3 + lVar15 * 8));
    BaseBag::RefreshDragRelatedInfo(*(BaseBag **)(pCVar3 + lVar15 * 8));
  }
LAB_100378770:
  uVar8 = ScrollCycle::IsIdelState(*(ScrollCycle **)(this + 0x228));
  lVar15 = *(long *)(this + 0x228);
  plVar11 = *(long **)(lVar15 + 0x98);
  if ((uVar8 & 1) == 0) {
    *(undefined1 *)(*plVar11 + 0x103) = 1;
    lVar15 = plVar11[2];
    *(undefined1 *)(plVar11[1] + 0x103) = 1;
    *(undefined1 *)(lVar15 + 0x103) = 1;
  }
  else {
    *(undefined1 *)(*plVar11 + 0x103) = 0;
    lVar12 = plVar11[2];
    *(undefined1 *)(plVar11[1] + 0x103) = 0;
    *(undefined1 *)(lVar12 + 0x103) = 0;
    lVar12 = *(long *)(this + 0x3c0);
    uVar4 = *(uint *)(lVar15 + 0x54);
    lVar15 = lVar12;
    if (uVar4 < 3) {
      lVar15 = *(long *)(pCVar3 + (ulong)uVar4 * 8);
      *(long *)(this + 0x3c0) = lVar15;
      *(long *)(this + 0x110) = lVar15;
      *(undefined1 *)(plVar11[uVar4] + 0x103) = 1;
      if (lVar12 != lVar15) {
        (**(code **)(*(long *)this + 0x140))(this);
        lVar15 = *(long *)(this + 0x3c0);
      }
    }
    uVar8 = (ulong)(*(int *)(lVar15 + 0x358) + 1);
    _sprintf(acStack_58,"%d / %d");
    BaseMenu::SetSWFText
              ((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),*(undefined8 *)(this + 0x3e0),
               acStack_58,ram0x000100ff068c,0,0,in_x6,in_x7,uVar8,uVar13);
  }
  if ((*(int *)(*(long *)pCVar3 + 0x348) < 0) && (*(int *)(*(long *)(this + 0x3d0) + 0x348) < 0)) {
    bVar10 = (bool)((byte)~(byte)((uint)*(undefined4 *)(*(long *)(this + 0x3d8) + 0x348) >> 0x18) >>
                   7);
  }
  else {
    bVar10 = true;
  }
  BaseBag::UpdateForPressStage(*(BaseBag **)(this + 0x3c0),param_1,bVar10);
  if (((*(int *)(this + 0x884) == 1) && (*(int *)(*(long *)(this + 0x3c0) + 0x264) != 0)) &&
     (iVar6 = System::GetAppTime(), 0x5db < (uint)(iVar6 - *(int *)(this + 0x880)))) {
    if (*(Item **)(this + 0x888) != (Item *)0x0) {
      Item::GetSlotTag(*(Item **)(this + 0x888));
    }
    puVar5 = PTR_s_instance_100f7dbe0;
    lVar15 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    iVar6 = ItemStorage::FindFreeInventorySubSlot(*(ItemStorage **)(lVar15 + 0x8900),0);
    if (iVar6 == -1) {
      *(undefined4 *)(this + 0x884) = 0;
      ObjectMgr::GetHero(*(ObjectMgr **)puVar5);
      pcVar9 = (char *)CStringManager::GetString(0x2025);
      Hero::ReportError(pcVar9,0);
    }
    else {
      *(undefined4 *)(this + 0x884) = 2;
      this_01 = *(DlgSplitItem **)(*(long *)PTR_s_instance_100f7db78 + 0x438);
      (**(code **)(*(long *)this_01 + 0x88))(this_01,1,1);
      DlgSplitItem::SetMaxCount(this_01,*(int *)(*(long *)(*(long *)(this + 0x888) + 0x18) + 0xc));
      DlgSplitItem::SetTextField(this_01,(void *)0x0);
    }
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_48) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}

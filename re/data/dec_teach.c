// refs to 0x1003a7b8c:
//   from Entry Point  (no fn)
//   from 1011903ee  (no fn)
//   from 1003a7890  in Update @ 1003a7370
// refs to 0x1003a8144:
//   from Entry Point  (no fn)
//   from 1011903fe  (no fn)

// ==== Update @ 1003a7370 ====

/* TeachMgr::Update(int) */

void __thiscall TeachMgr::Update(TeachMgr *this,int param_1)

{
  TeachMgr *pTVar1;
  undefined *puVar2;
  bool bVar3;
  bool bVar4;
  undefined1 uVar5;
  byte bVar6;
  TeachMgr TVar7;
  int iVar8;
  Hero *pHVar9;
  long *plVar10;
  long *plVar11;
  long *plVar12;
  DlgTeachHintTrigger *this_00;
  ulong uVar13;
  long lVar14;
  TeachMgr TVar15;
  TeachMgr TVar16;
  TeachMgr *pTVar17;
  DlgTeachTip *this_01;
  int *piVar18;
  uint uVar19;
  TeachMgr *pTVar20;
  long lVar21;
  
  if ((IsUpdateTipOver == '\x01') &&
     (pHVar9 = (Hero *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0),
     pHVar9 != (Hero *)0x0)) {
    uVar13 = (*(long *)(this + 0x28) - *(long *)(this + 0x20) >> 3) * 0x286bca1b;
    if (0 < (int)uVar13) {
      lVar21 = 0;
      uVar13 = uVar13 & 0x7fffffff;
      uVar19 = 1;
      do {
        iVar8 = Hero::IsTutorialOver(pHVar9,uVar19);
        lVar14 = *(long *)(this + 0x20);
        *(char *)((int *)(lVar14 + lVar21) + 2) = (char)iVar8;
        if (iVar8 != 0) {
          CancelTip(this,*(int *)(lVar14 + lVar21));
        }
        lVar21 = lVar21 + 0x98;
        uVar19 = uVar19 + 1;
        uVar13 = uVar13 - 1;
      } while (uVar13 != 0);
    }
    lVar21 = *(long *)(this + 8);
    uVar13 = (*(long *)(this + 0x10) - lVar21 >> 3) * 0x286bca1b;
    if (0 < (int)uVar13) {
      uVar13 = uVar13 & 0x7fffffff;
      uVar19 = 0x100;
      lVar14 = 8;
      do {
        uVar5 = Hero::IsTutorialOver(pHVar9,uVar19);
        lVar21 = *(long *)(this + 8);
        *(undefined1 *)(lVar21 + lVar14) = uVar5;
        uVar19 = uVar19 + 1;
        lVar14 = lVar14 + 0x98;
        uVar13 = uVar13 - 1;
      } while (uVar13 != 0);
    }
    *(undefined1 *)(lVar21 + 0x1730) = 0;
    *(undefined1 *)(lVar21 + 0x1990) = 0;
    *(undefined1 *)(lVar21 + 0x1a28) = 0;
    bVar6 = Hero::IsTutorialOver(pHVar9,0xfffe);
    this[0x72] = (TeachMgr)(bVar6 ^ 1);
    bVar6 = Hero::IsTutorialOver(pHVar9,0xfffd);
    this[0x71] = (TeachMgr)(bVar6 ^ 1);
    TVar7 = (TeachMgr)Hero::IsTutorialOver(pHVar9,0xffff);
    this[0x70] = TVar7;
    lVar21 = *(long *)(this + 0x20);
    if (((*(byte *)(lVar21 + 0x430) & 1) != 0) && ((*(byte *)(lVar21 + 0x858) & 1) == 0)) {
      *(undefined1 *)(lVar21 + 0x430) = 0;
    }
    IsUpdateTipOver = '\0';
    if (*(long *)(this + 0x48) != 0) {
      plVar12 = *(long **)(this + 0x38);
      plVar11 = *(long **)(this + 0x40);
      while (plVar11 != plVar12) {
        lVar21 = plVar11[2];
        plVar10 = *(long **)(lVar21 + 0x18);
        if (plVar10 != (long *)0x0) {
          (**(code **)(*plVar10 + 8))();
          *(undefined8 *)(lVar21 + 0x18) = 0;
        }
        lVar21 = *plVar11;
        plVar10 = (long *)plVar11[1];
        *(long **)(lVar21 + 8) = plVar10;
        *plVar10 = lVar21;
        *(long *)(this + 0x48) = *(long *)(this + 0x48) + -1;
        operator_delete(plVar11);
        plVar11 = plVar10;
      }
      CancelTip(this,*(int *)plVar12[2]);
    }
    Hero::EnableNavigation(pHVar9,false);
    Hero::EnableLimitArea(pHVar9,false);
    puVar2 = PTR_s_instance_100f7db78;
    DlgHUD::TeachCancelAllTip(*(DlgHUD **)(*(long *)PTR_s_instance_100f7db78 + 0x240));
    CGuideLineMgr::ClearAllLine(*(CGuideLineMgr **)PTR_s_instance_100f7dac0);
    _ClearEffect(this);
    lVar21 = *(long *)(this + 0x60);
    if (lVar21 != 0) {
      pTVar20 = this + 0x50;
      uVar19 = *(uint *)(this + 0x78);
      if (uVar19 != 0xffffffff) {
        pTVar20 = *(TeachMgr **)pTVar20;
      }
      pTVar17 = *(TeachMgr **)(this + 0x58);
      if (*(TeachMgr **)(this + 0x58) != pTVar20) {
        do {
          lVar21 = *(long *)(pTVar17 + 0x10);
          plVar12 = *(long **)(lVar21 + 0x18);
          if (plVar12 != (long *)0x0) {
            (**(code **)(*plVar12 + 8))();
            *(undefined8 *)(lVar21 + 0x18) = 0;
          }
          lVar21 = *(long *)pTVar17;
          pTVar1 = *(TeachMgr **)(pTVar17 + 8);
          *(TeachMgr **)(lVar21 + 8) = pTVar1;
          *(long *)pTVar1 = lVar21;
          *(long *)(this + 0x60) = *(long *)(this + 0x60) + -1;
          operator_delete(pTVar17);
          pTVar17 = pTVar1;
        } while (pTVar1 != pTVar20);
        uVar19 = *(uint *)(this + 0x78);
        lVar21 = *(long *)(this + 0x60);
      }
      bVar3 = true;
      bVar4 = false;
      if (uVar19 < 0x3c) {
        bVar4 = SBORROW4((int)lVar21,1);
        bVar3 = (int)lVar21 + -1 < 0;
      }
      if (bVar3 == bVar4) {
        *(undefined1 *)(*(long *)(this + 8) + (ulong)uVar19 * 0x98 + 10) = 0;
        plVar11 = *(long **)(this + 0x50);
        lVar14 = *plVar11;
        plVar12 = (long *)plVar11[1];
        *(long **)(lVar14 + 8) = plVar12;
        *plVar12 = lVar14;
        *(long *)(this + 0x60) = lVar21 + -1;
        operator_delete(plVar11);
        this_01 = *(DlgTeachTip **)(*(long *)puVar2 + 0x550);
        DlgTeachTip::ShowHintAnimation(this_01,true);
        (**(code **)(*(long *)this_01 + 0x88))(this_01,0,1);
        *(undefined4 *)(this + 0x78) = 0xffffffff;
      }
    }
    lVar21 = *(long *)puVar2;
    plVar12 = *(long **)(lVar21 + 0x558);
    if (((plVar12 != (long *)0x0) && (plVar12[1] != 0)) && (*(char *)(plVar12[1] + 0x103) == '\x01')
       ) {
      (**(code **)(*plVar12 + 0x88))(plVar12,0,1);
      lVar21 = *(long *)puVar2;
    }
    plVar12 = *(long **)(lVar21 + 0x550);
    if (((plVar12 != (long *)0x0) && (plVar12[1] != 0)) && (*(char *)(plVar12[1] + 0x103) == '\x01')
       ) {
      (**(code **)(*plVar12 + 0x88))(plVar12,0,1);
    }
  }
  if (((((byte)this[0x70] & 1) == 0) &&
      (lVar21 = *(long *)(this + 0x20),
      (*(byte *)(lVar21 + 0xa0) & *(byte *)(lVar21 + 8) &
       *(byte *)(lVar21 + 0x138) & *(byte *)(lVar21 + 0x268) &
       *(byte *)(lVar21 + 0x430) & *(byte *)(lVar21 + 0x4c8) & *(byte *)(lVar21 + 0x560) &
       *(byte *)(lVar21 + 0x5f8) & *(byte *)(lVar21 + 0x690) & *(byte *)(lVar21 + 0x728) &
       *(byte *)(lVar21 + 0x858) & *(byte *)(lVar21 + 0x8f0)) != 0)) &&
     (this[0x70] = (TeachMgr)0x1, *(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178) != 0)) {
    CGameSession::SendDisableTutorial(*(CGameSession **)PTR_s_instance_100f7da70,0xffff,true);
  }
  TVar7 = this[0x71];
  if (((byte)TVar7 & 1) == 0) {
    if (((byte)this[0x72] & 1) == 0) {
      return;
    }
    if (((byte)this[0x68] & 1) != 0) goto LAB_1003a7894;
    TVar15 = (TeachMgr)0x1;
LAB_1003a77cc:
    this[0x69] = TVar15;
    if (this[0x72] == (TeachMgr)0x1) {
      TVar16 = (TeachMgr)0x1;
      for (lVar21 = *(long *)(this + 8); lVar21 != *(long *)(this + 0x10); lVar21 = lVar21 + 0x98) {
        TVar16 = (TeachMgr)((byte)TVar16 & *(byte *)(lVar21 + 8));
      }
    }
    else {
      TVar16 = (TeachMgr)0x1;
    }
    this[0x6a] = TVar16;
    this[0x68] = (TeachMgr)((byte)TVar16 & (byte)TVar15);
    if (TVar15 != (TeachMgr)0x0) {
      pHVar9 = (Hero *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
      Hero::EnableLimitArea(pHVar9,false);
      TVar7 = (TeachMgr)((byte)this[0x71] & 1);
    }
    if (TVar7 == (TeachMgr)0x0) goto LAB_1003a7894;
  }
  else if (((byte)this[0x68] & 1) == 0) {
    TVar15 = (TeachMgr)0x1;
    for (lVar21 = *(long *)(this + 0x20); lVar21 != *(long *)(this + 0x28); lVar21 = lVar21 + 0x98)
    {
      TVar15 = (TeachMgr)((byte)TVar15 & *(byte *)(lVar21 + 8));
    }
    goto LAB_1003a77cc;
  }
  if (((((byte)this[0x69] & 1) == 0) &&
      (lVar21 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0), lVar21 != 0)) &&
     (2 < *(uint *)(*(long *)(lVar21 + 0x18) + 0xc))) {
    SetNeedTutorial(this,false);
    return;
  }
LAB_1003a7894:
  if ((this[0x71] == (TeachMgr)0x1) && (((byte)this[0x69] & 1) == 0)) {
    if ((0 < *(int *)(this + 0x48)) &&
       ((*(DlgTeachTip **)(*(long *)PTR_s_instance_100f7db78 + 0x550))[0x2d1] == (DlgTeachTip)0x1))
    {
      piVar18 = *(int **)(*(long *)(this + 0x38) + 0x10);
      DlgTeachTip::DisplayTip
                (*(DlgTeachTip **)(*(long *)PTR_s_instance_100f7db78 + 0x550),*piVar18,0);
      *(int *)(this + 0x6c) = *piVar18;
    }
    _UpdateTutorial((int)this);
    if (this[0x71] == (TeachMgr)0x1) {
      lVar21 = *(long *)(this + 0x20);
      bVar6 = *(byte *)(lVar21 + 0xa0) & *(byte *)(lVar21 + 8) &
              *(byte *)(lVar21 + 0x138) & *(byte *)(lVar21 + 0x268) &
              *(byte *)(lVar21 + 0x430) & *(byte *)(lVar21 + 0x4c8) & *(byte *)(lVar21 + 0x560) &
              *(byte *)(lVar21 + 0x5f8) & *(byte *)(lVar21 + 0x690) & *(byte *)(lVar21 + 0x728) &
              *(byte *)(lVar21 + 0x858) & *(byte *)(lVar21 + 0x8f0) ^ 1;
    }
    else {
      bVar6 = 0;
    }
    pHVar9 = (Hero *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    Hero::EnableLimitArea(pHVar9,(bool)(bVar6 & 1));
    CGuideLineMgr::Update(*(CGuideLineMgr **)PTR_s_instance_100f7dac0,param_1);
  }
  if (((this[0x69] == (TeachMgr)0x1) && (this[0x72] == (TeachMgr)0x1)) &&
     (((byte)this[0x6a] & 1) == 0)) {
    if ((((*(int *)(this + 0x78) == -1) && (0 < *(int *)(this + 0x60))) &&
        (*(char *)(*(long *)(*(long *)PTR_s_instance_100f7db78 + 0x550) + 0x2d1) == '\x01')) &&
       (this_00 = *(DlgTeachHintTrigger **)(*(long *)PTR_s_instance_100f7db78 + 0x558),
       this_00[0x271] == (DlgTeachHintTrigger)0x1)) {
      piVar18 = *(int **)(*(long *)(this + 0x50) + 0x10);
      DlgTeachHintTrigger::SetHint(this_00,*piVar18);
      *(int *)(this + 0x78) = *piVar18;
    }
    _UpdateHint((int)this);
    return;
  }
  return;
}




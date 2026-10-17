// ==== Show @ 1002bb000 ====

/* DlgShortcutBar::Show(bool, bool) */

void DlgShortcutBar::Show(bool param_1,bool param_2)

{
  DlgShortcutBar *pDVar1;
  bool bVar2;
  undefined *puVar3;
  int iVar4;
  DlgShortcutBar *this;
  long *plVar5;
  byte bVar6;
  DlgShortcutBar *pDVar7;
  long lVar8;
  char *pcVar9;
  long lVar10;
  
  puVar3 = PTR_s_instance_100f7db78;
  this = (DlgShortcutBar *)(ulong)param_1;
  bVar2 = (bool)(param_2 & _g_showDlgShortCut);
  if (bVar2 != true) goto LAB_1002bb184;
  pDVar1 = this + 600;
  pDVar7 = pDVar1;
  lVar8 = 0;
  if (*(long *)PTR_s_instance_100f7db48 != 0) {
    lVar8 = *(long *)PTR_s_instance_100f7db48 + 8;
  }
  do {
    pDVar7 = *(DlgShortcutBar **)(pDVar7 + 8);
    if (pDVar7 == pDVar1) {
      plVar5 = operator_new(0x18);
      plVar5[1] = (long)pDVar1;
      plVar5[2] = lVar8;
      lVar8 = *(long *)(this + 600);
      *plVar5 = lVar8;
      *(long **)(lVar8 + 8) = plVar5;
      *(long **)(this + 600) = plVar5;
      *(long *)(this + 0x268) = *(long *)(this + 0x268) + 1;
      iVar4 = TeachMgr::IsNeedCheckTutorial();
      goto joined_r0x0001002bb0a8;
    }
  } while (*(long *)(pDVar7 + 0x10) != lVar8);
  iVar4 = TeachMgr::IsNeedCheckTutorial();
joined_r0x0001002bb0a8:
  if ((iVar4 == 0) ||
     (iVar4 = TeachMgr::IsTipOver(*(TeachMgr **)PTR_s_instance_100f7dbd8,0xe,0), iVar4 != 0)) {
    lVar8 = *(long *)puVar3;
    if (lVar8 == 0) {
      pcVar9 = "no_igm";
      goto LAB_1002bb160;
    }
    lVar10 = *(long *)(lVar8 + 0x290);
    if ((((lVar10 != 0) && (*(long *)(lVar10 + 8) != 0)) &&
        (*(char *)(*(long *)(lVar10 + 8) + 0x103) == '\x01')) &&
       ((*(byte *)(lVar10 + 0x3f4) & 1) != 0)) {
      pcVar9 = "chat_text_input";
      goto LAB_1002bb160;
    }
    if (((*(long *)(lVar8 + 0x288) != 0) &&
        (lVar10 = *(long *)(*(long *)(lVar8 + 0x288) + 8), lVar10 != 0)) &&
       ((*(byte *)(lVar10 + 0x103) & 1) != 0)) {
      pcVar9 = "chat_control_show";
      goto LAB_1002bb160;
    }
    if (((*(long *)(lVar8 + 0x440) != 0) &&
        (lVar8 = *(long *)(*(long *)(lVar8 + 0x440) + 8), lVar8 != 0)) &&
       (*(char *)(lVar8 + 0x103) == '\x01')) {
      pcVar9 = "trade_show";
      goto LAB_1002bb160;
    }
  }
  else {
    pcVar9 = "tutorial_common_attack";
LAB_1002bb160:
    if (pcVar9 != "OK") {
      return;
    }
  }
  if ((*(byte *)(*(long *)(this + 8) + 0x103) & 1) == 0) {
    UpdateItem(this);
  }
LAB_1002bb184:
  *(bool *)(*(long *)(this + 0x288) + 0x103) = bVar2;
  DlgBase::DoShowParent((DlgBase *)this,bVar2);
  if (this[0x5f0] == (DlgShortcutBar)0x1) {
    bVar6 = 0;
    if (*(long *)(this + 8) != 0) {
      bVar6 = *(byte *)(*(long *)(this + 8) + 0x103);
    }
  }
  else {
    bVar6 = 0;
  }
  DisplayLayout::SetIgHudShortcutBarMapShift((bool)(bVar6 & 1));
  lVar8 = *(long *)puVar3;
  if (*(MenuFX **)(lVar8 + 0x28) != (MenuFX *)0x0) {
    DisplayLayout::ApplyIgHudRightClusterShift(*(MenuFX **)(lVar8 + 0x28));
    lVar8 = *(long *)puVar3;
  }
  *(undefined8 *)(this + 0x118) = *(undefined8 *)(lVar8 + 0x548);
  return;
}



// ==== Show @ 100230d50 ====

/* DlgHUD::Show(bool, bool) */

void __thiscall DlgHUD::Show(DlgHUD *this,bool param_1,bool param_2)

{
  undefined *puVar1;
  bool bVar2;
  long *plVar3;
  long lVar4;
  int iVar5;
  
  puVar1 = PTR_s_instance_100f7db78;
  if (param_1) {
    MD5_Checking(true);
    bVar2 = (bool)_g_showDlgHud;
    DlgBase::Show((DlgBase *)this,(bool)_g_showDlgHud,param_2);
    if ((bVar2 & 1U) != 0) {
      plVar3 = *(long **)(*(long *)puVar1 + 600);
      if (plVar3 == (long *)0x0) {
        iVar5 = 1;
      }
      else {
        iVar5 = 1;
        (**(code **)(*plVar3 + 0x88))(plVar3,1,1);
      }
      goto LAB_100230e08;
    }
  }
  else {
    DlgBase::Show((DlgBase *)this,false,param_2);
  }
  lVar4 = *(long *)(this + 0x4e8);
  if ((lVar4 == 0) || (*(long *)(this + 0x4f0) == 0)) {
    BindDpsControls(this);
    lVar4 = *(long *)(this + 0x4e8);
    if (lVar4 == 0) {
      iVar5 = 0;
      goto LAB_100230e08;
    }
  }
  iVar5 = 0;
  *(undefined1 *)(lVar4 + 0x103) = 0;
LAB_100230e08:
  plVar3 = *(long **)(*(long *)puVar1 + 0x498);
  if (plVar3 != (long *)0x0) {
    (**(code **)(*plVar3 + 0x88))(plVar3,iVar5,0);
  }
  if (_g_pDlgEnemyBuff != (long *)0x0) {
    (**(code **)(*_g_pDlgEnemyBuff + 0x88))(_g_pDlgEnemyBuff,iVar5,0);
  }
  if (iVar5 != 0) {
    NotifyNewLetter(this);
    return;
  }
  if (*(long *)(this + 0x390) != 0) {
    *(undefined1 *)(*(long *)(this + 0x390) + 0x103) = 0;
  }
  return;
}



// ==== Init @ 10035ea20 ====

/* IGM::Init(unsigned int) */

void IGM::Init(uint param_1)

{
  int iVar1;
  ulong uVar2;
  long *plVar3;
  
  uVar2 = (ulong)param_1;
  plVar3 = (long *)(uVar2 + 0x40);
  std::string::assign((char *)plVar3);
  if (((*(char *)(uVar2 + 0x57) < '\0') && (plVar3 = (long *)*plVar3, plVar3 == (long *)0x0)) ||
     ((iVar1 = _strcmp((char *)plVar3,"LGM"), iVar1 != 0 &&
      ((iVar1 = _strcmp((char *)plVar3,"IGM"), iVar1 != 0 &&
       (iVar1 = _strcmp((char *)plVar3,"store"), iVar1 != 0)))))) {
    _IsDevice_iPad();
  }
  std::string::assign((char *)(uVar2 + 0x58));
  BaseMenu::DoLoadSWF((BaseMenu *)(uVar2 + 8));
  return;
}




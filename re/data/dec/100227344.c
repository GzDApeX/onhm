// ==== SetMemberInfo @ 100227344 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* DlgGuildInteractor::SetMemberInfo(GMember_Info_Client const&) */

void __thiscall
DlgGuildInteractor::SetMemberInfo(DlgGuildInteractor *this,GMember_Info_Client *param_1)

{
  DlgGuildInteractor *pDVar1;
  GMember_Info_Client *pGVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  char cVar6;
  long lVar7;
  string *psVar8;
  string *psVar9;
  ButtonUnit *pBVar10;
  undefined8 uVar11;
  uint uVar12;
  undefined8 uVar13;
  undefined8 uVar14;
  
  lVar7 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  std::string::operator=((string *)(this + 0x308),(string *)param_1);
  psVar9 = (string *)(param_1 + 0x18);
  std::string::operator=((string *)(this + 800),psVar9);
  pDVar1 = this + 0x338;
  uVar3 = *(undefined4 *)(param_1 + 0x50);
  uVar14 = *(undefined8 *)(param_1 + 0x30);
  uVar13 = *(undefined8 *)(param_1 + 0x48);
  uVar11 = *(undefined8 *)(param_1 + 0x40);
  *(undefined8 *)(this + 0x340) = *(undefined8 *)(param_1 + 0x38);
  *(undefined8 *)pDVar1 = uVar14;
  *(undefined8 *)(this + 0x350) = uVar13;
  *(undefined8 *)(this + 0x348) = uVar11;
  *(undefined4 *)(this + 0x358) = uVar3;
  ButtonUnitGroup::EnableButtonAll((ButtonUnitGroup *)(this + 0x230),true);
  iVar4 = *(int *)(lVar7 + 8);
  iVar5 = *(int *)(param_1 + 0x40);
  lVar7 = *(long *)(*(long *)(this + 0x60) + 0x4e8);
  cVar6 = *(char *)(lVar7 + 0x6455);
  if ((char)param_1[0x2f] < '\0') {
    if (*(long *)(param_1 + 0x20) == 0) goto LAB_1002273f0;
    psVar8 = *(string **)psVar9;
  }
  else {
    psVar8 = psVar9;
    if (param_1[0x2f] == (GMember_Info_Client)0x0) {
LAB_1002273f0:
      psVar8 = (string *)CStringManager::GetString(0x526);
    }
  }
  Guild_UI::gud_TextEditButton::SetText
            ((gud_TextEditButton *)(this + 0x268),psVar8,ram0x000100fe7c10);
  if ((1 < *(uint *)(lVar7 + 0x6488)) ||
     ((*(uint *)pDVar1 <= *(uint *)(lVar7 + 0x6488) &&
      (*(int *)(lVar7 + 0x6498) != *(int *)(this + 0x348))))) {
    if ((char)param_1[0x2f] < '\0') {
      if (*(long *)(param_1 + 0x20) == 0) goto LAB_100227464;
      psVar9 = *(string **)psVar9;
    }
    else if (param_1[0x2f] == (GMember_Info_Client)0x0) {
LAB_100227464:
      psVar9 = (string *)CStringManager::GetString(0x526);
    }
    Guild_UI::gud_TextEditButton::SetText
              ((gud_TextEditButton *)(this + 0x268),psVar9,ram0x000100fe7be4);
  }
  pGVar2 = *(GMember_Info_Client **)param_1;
  if (-1 < (char)param_1[0x17]) {
    pGVar2 = param_1;
  }
  BaseMenu::SetSWFText(*(BaseMenu **)(this + 0x60),*(undefined8 *)(this + 0x260),pGVar2,0,0,0);
  if (iVar5 == iVar4) {
    pBVar10 = (ButtonUnit *)
              ButtonUnitGroup::GetButton
                        ((ButtonUnitGroup *)(this + 0x230),*(character **)(this + 0x2e0));
    ButtonUnit::EnableButton(pBVar10,false);
    pBVar10 = (ButtonUnit *)
              ButtonUnitGroup::GetButton
                        ((ButtonUnitGroup *)(this + 0x230),*(character **)(this + 0x2d0));
    ButtonUnit::EnableButton(pBVar10,false);
    pBVar10 = (ButtonUnit *)
              ButtonUnitGroup::GetButton
                        ((ButtonUnitGroup *)(this + 0x230),*(character **)(this + 0x2d8));
    ButtonUnit::EnableButton(pBVar10,false);
    pBVar10 = (ButtonUnit *)
              ButtonUnitGroup::GetButton
                        ((ButtonUnitGroup *)(this + 0x230),*(character **)(this + 0x2f0));
    ButtonUnit::EnableButton(pBVar10,false);
    pBVar10 = (ButtonUnit *)
              ButtonUnitGroup::GetButton
                        ((ButtonUnitGroup *)(this + 0x230),*(character **)(this + 0x2f8));
    ButtonUnit::EnableButton(pBVar10,false);
    pBVar10 = (ButtonUnit *)
              ButtonUnitGroup::GetButton
                        ((ButtonUnitGroup *)(this + 0x230),*(character **)(this + 0x2e8));
    if (cVar6 == '\0') {
      uVar11 = CStringManager::GetString(0x342);
      ButtonUnit::SetText(pBVar10,uVar11,DAT_100fe7bd0,0);
      goto LAB_100227610;
    }
  }
  else {
    pBVar10 = (ButtonUnit *)
              ButtonUnitGroup::GetButton
                        ((ButtonUnitGroup *)(this + 0x230),*(character **)(this + 0x2e8));
    uVar11 = CStringManager::GetString(0x343);
    ButtonUnit::SetText(pBVar10,uVar11,DAT_100fe7bd0,0);
    uVar12 = *(uint *)(lVar7 + 0x6488);
    if (uVar12 < *(uint *)(this + 0x338)) {
      if ((1 < uVar12) || (uVar12 != 0 && *(uint *)(this + 0x338) - uVar12 < 2)) goto LAB_1002275a4;
    }
    else {
LAB_1002275a4:
      pBVar10 = (ButtonUnit *)
                ButtonUnitGroup::GetButton
                          ((ButtonUnitGroup *)(this + 0x230),*(character **)(this + 0x2e8));
      ButtonUnit::EnableButton(pBVar10,false);
      pBVar10 = (ButtonUnit *)
                ButtonUnitGroup::GetButton
                          ((ButtonUnitGroup *)(this + 0x230),*(character **)(this + 0x2f0));
      ButtonUnit::EnableButton(pBVar10,false);
      pBVar10 = (ButtonUnit *)
                ButtonUnitGroup::GetButton
                          ((ButtonUnitGroup *)(this + 0x230),*(character **)(this + 0x2f8));
      ButtonUnit::EnableButton(pBVar10,false);
    }
    if (((byte)param_1[0x3c] & 1) != 0) goto LAB_100227610;
    pBVar10 = (ButtonUnit *)
              ButtonUnitGroup::GetButton
                        ((ButtonUnitGroup *)(this + 0x230),*(character **)(this + 0x2d0));
    ButtonUnit::EnableButton(pBVar10,false);
    pBVar10 = (ButtonUnit *)
              ButtonUnitGroup::GetButton
                        ((ButtonUnitGroup *)(this + 0x230),*(character **)(this + 0x2d8));
  }
  ButtonUnit::EnableButton(pBVar10,false);
LAB_100227610:
  uVar12 = *(uint *)pDVar1;
  if (2 < uVar12) {
    pBVar10 = (ButtonUnit *)
              ButtonUnitGroup::GetButton
                        ((ButtonUnitGroup *)(this + 0x230),*(character **)(this + 0x2f8));
    ButtonUnit::EnableButton(pBVar10,false);
    uVar12 = *(uint *)(this + 0x338);
  }
  if (uVar12 != 0) {
    return;
  }
  pBVar10 = (ButtonUnit *)
            ButtonUnitGroup::GetButton
                      ((ButtonUnitGroup *)(this + 0x230),*(character **)(this + 0x2f0));
  ButtonUnit::EnableButton(pBVar10,false);
  return;
}

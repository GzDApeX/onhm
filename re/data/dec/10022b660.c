// ==== SetInfo @ 10022b660 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* DlgGuildManage::SetInfo() */

void __thiscall DlgGuildManage::SetInfo(DlgGuildManage *this)

{
  int iVar1;
  bool bVar2;
  long lVar3;
  ButtonUnit *pBVar4;
  long *plVar5;
  
  lVar3 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (*(int *)(lVar3 + 0x7eb0) < 1) {
    return;
  }
  Guild_UI::gud_TextEditButton::SetText((gud_TextEditButton *)(this + 0x268),"",DAT_100fe7e10);
  plVar5 = (long *)(lVar3 + 0x2c18);
  if (*(char *)(lVar3 + 0x2c2f) < '\0') {
    plVar5 = (long *)*plVar5;
  }
  Guild_UI::gud_TextEditButton::SetText((gud_TextEditButton *)(this + 0x2e0),plVar5,_DAT_100fe7e14);
  plVar5 = (long *)(lVar3 + 0x2b90);
  if (*(char *)(lVar3 + 0x2ba7) < '\0') {
    if (*(long *)(lVar3 + 0x2b98) == 0) goto LAB_10022b704;
    plVar5 = (long *)*plVar5;
  }
  else if (*(char *)(lVar3 + 0x2ba7) == '\0') {
LAB_10022b704:
    plVar5 = (long *)CStringManager::GetString(0x32b);
  }
  Guild_UI::gud_TextEditButton::SetText((gud_TextEditButton *)(this + 0x360),plVar5,DAT_100fe7e10);
  plVar5 = (long *)(lVar3 + 0x2bb0);
  if (*(char *)(lVar3 + 0x2bc7) < '\0') {
    if (*(long *)(lVar3 + 0x2bb8) == 0) goto LAB_10022b744;
    plVar5 = (long *)*plVar5;
  }
  else if (*(char *)(lVar3 + 0x2bc7) == '\0') {
LAB_10022b744:
    plVar5 = (long *)CStringManager::GetString(0x32c);
  }
  Guild_UI::gud_TextEditButton::SetText((gud_TextEditButton *)(this + 0x3d8),plVar5,DAT_100fe7e10);
  plVar5 = (long *)(lVar3 + 0x2bd0);
  if (*(char *)(lVar3 + 0x2be7) < '\0') {
    if (*(long *)(lVar3 + 0x2bd8) == 0) goto LAB_10022b784;
    plVar5 = (long *)*plVar5;
  }
  else if (*(char *)(lVar3 + 0x2be7) == '\0') {
LAB_10022b784:
    plVar5 = (long *)CStringManager::GetString(0x32d);
  }
  Guild_UI::gud_TextEditButton::SetText((gud_TextEditButton *)(this + 0x450),plVar5,DAT_100fe7e10);
  plVar5 = (long *)(lVar3 + 0x2bf0);
  if (*(char *)(lVar3 + 0x2c07) < '\0') {
    if (*(long *)(lVar3 + 0x2bf8) != 0) {
      plVar5 = (long *)*plVar5;
      goto LAB_10022b7d0;
    }
  }
  else if (*(char *)(lVar3 + 0x2c07) != '\0') goto LAB_10022b7d0;
  plVar5 = (long *)CStringManager::GetString(0x32e);
LAB_10022b7d0:
  Guild_UI::gud_TextEditButton::SetText((gud_TextEditButton *)(this + 0x4c8),plVar5,DAT_100fe7e10);
  Guild_UI::gud_TextEditButton::GetText((gud_TextEditButton *)(this + 0x360));
  std::string::assign((char *)(this + 0x560));
  Guild_UI::gud_TextEditButton::GetText((gud_TextEditButton *)(this + 0x3d8));
  std::string::assign((char *)(this + 0x578));
  Guild_UI::gud_TextEditButton::GetText((gud_TextEditButton *)(this + 0x450));
  std::string::assign((char *)(this + 0x590));
  Guild_UI::gud_TextEditButton::GetText((gud_TextEditButton *)(this + 0x4c8));
  std::string::assign((char *)(this + 0x5a8));
  bVar2 = *(bool *)(*(long *)(*(long *)(this + 0x60) + 0x4e8) + 0x6455);
  pBVar4 = (ButtonUnit *)
           ButtonUnitGroup::GetButton
                     ((ButtonUnitGroup *)(this + 0x230),*(character **)(this + 0x558));
  ButtonUnit::EnableButton(pBVar4,bVar2);
  iVar1 = *(int *)(*(long *)(*(long *)(this + 0x60) + 0x4e8) + 0x6488);
  pBVar4 = (ButtonUnit *)
           ButtonUnitGroup::FindButton
                     ((ButtonUnitGroup *)(this + 0x230),*(character **)(this + 0x3c8));
  if (pBVar4 != (ButtonUnit *)0x0) {
    ButtonUnit::EnableButton(pBVar4,iVar1 == 0);
  }
  pBVar4 = (ButtonUnit *)
           ButtonUnitGroup::FindButton
                     ((ButtonUnitGroup *)(this + 0x230),*(character **)(this + 0x440));
  if (pBVar4 != (ButtonUnit *)0x0) {
    ButtonUnit::EnableButton(pBVar4,iVar1 == 0);
  }
  pBVar4 = (ButtonUnit *)
           ButtonUnitGroup::FindButton
                     ((ButtonUnitGroup *)(this + 0x230),*(character **)(this + 0x4b8));
  if (pBVar4 != (ButtonUnit *)0x0) {
    ButtonUnit::EnableButton(pBVar4,iVar1 == 0);
  }
  pBVar4 = (ButtonUnit *)
           ButtonUnitGroup::FindButton
                     ((ButtonUnitGroup *)(this + 0x230),*(character **)(this + 0x530));
  if (pBVar4 == (ButtonUnit *)0x0) {
    return;
  }
  ButtonUnit::EnableButton(pBVar4,iVar1 == 0);
  return;
}

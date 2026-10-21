// ==== MessageInputCallback @ 10028a0f4 ====

/* DlgPVPTopList::MessageInputCallback(void*) */

void __thiscall DlgPVPTopList::MessageInputCallback(DlgPVPTopList *this,void *param_1)

{
  DlgPVPTopList *pDVar1;
  DlgPVPTopList *pDVar2;
  CGameSession *pCVar3;
  void *local_50;
  undefined8 uStack_48;
  long local_40;
  
  if (param_1 != (void *)0x0) {
    pDVar1 = this + 0x2e0;
    std::string::assign((char *)pDVar1);
    pDVar2 = pDVar1;
    if ((char)this[0x2f7] < '\0') {
      pDVar2 = *(DlgPVPTopList **)pDVar1;
    }
    BaseMenu::SetSWFTextLengthProtect
              ((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),*(undefined8 *)(this + 0x2d8),
               pDVar2,DAT_100feb0e0,1);
    pCVar3 = *(CGameSession **)PTR_s_instance_100f7da70;
    if ((char)this[0x2f7] < '\0') {
      FUN_10000f614(&local_50,*(undefined8 *)(this + 0x2e0),*(undefined8 *)(this + 0x2e8));
    }
    else {
      uStack_48 = *(undefined8 *)(this + 0x2e8);
      local_50 = *(void **)pDVar1;
      local_40 = *(long *)(this + 0x2f0);
    }
    CGameSession::SendArenaGetSearchFromTopList(pCVar3,&local_50,1);
    if (local_40 < 0) {
      operator_delete(local_50);
    }
  }
  return;
}

// ==== Show @ 10028acdc ====

/* DlgPVPTopList::Show(bool) */

void __thiscall DlgPVPTopList::Show(DlgPVPTopList *this,bool param_1)

{
  DlgPVPTopList *pDVar1;
  undefined *puVar2;
  int iVar3;
  long lVar4;
  DlgPVPTopList *pDVar5;
  CGameSession *pCVar6;
  void *local_50;
  undefined8 uStack_48;
  long local_40;
  
  DlgBase::Show((DlgBase *)this,param_1,true);
  Reset(this);
  puVar2 = PTR_s_instance_100f7db78;
  if (param_1) {
    iVar3 = (**(code **)(**(long **)(*(long *)PTR_s_instance_100f7db78 + 0x360) + 0xa0))();
    if (iVar3 != 0) {
      (**(code **)(**(long **)(*(long *)puVar2 + 0x360) + 0x88))
                (*(long **)(*(long *)puVar2 + 0x360),0,1);
    }
    iVar3 = (**(code **)(**(long **)(*(long *)puVar2 + 0x2e8) + 0xa0))();
    if (iVar3 != 0) {
      (**(code **)(**(long **)(*(long *)puVar2 + 0x2e8) + 0x88))
                (*(long **)(*(long *)puVar2 + 0x2e8),0,1);
    }
    iVar3 = (**(code **)(**(long **)(*(long *)puVar2 + 0x310) + 0xa0))();
    if (iVar3 != 0) {
      (**(code **)(**(long **)(*(long *)puVar2 + 0x310) + 0x88))
                (*(long **)(*(long *)puVar2 + 0x310),0,1);
    }
    iVar3 = (**(code **)(**(long **)(*(long *)puVar2 + 0x300) + 0xa0))();
    if (iVar3 != 0) {
      (**(code **)(**(long **)(*(long *)puVar2 + 0x300) + 0x88))
                (*(long **)(*(long *)puVar2 + 0x300),0,1);
    }
    iVar3 = (**(code **)(**(long **)(*(long *)puVar2 + 0x3a8) + 0xa0))();
    if (iVar3 != 0) {
      (**(code **)(**(long **)(*(long *)puVar2 + 0x3a8) + 0x88))
                (*(long **)(*(long *)puVar2 + 0x3a8),0,1);
    }
    iVar3 = (**(code **)(**(long **)(*(long *)puVar2 + 0x410) + 0xa0))();
    if (iVar3 != 0) {
      (**(code **)(**(long **)(*(long *)puVar2 + 0x410) + 0x88))
                (*(long **)(*(long *)puVar2 + 0x410),0,1);
    }
    iVar3 = (**(code **)(**(long **)(*(long *)puVar2 + 0x358) + 0xa0))();
    if (iVar3 != 0) {
      (**(code **)(**(long **)(*(long *)puVar2 + 0x358) + 0x88))
                (*(long **)(*(long *)puVar2 + 0x358),0,1);
    }
    iVar3 = (**(code **)(**(long **)(*(long *)puVar2 + 0x428) + 0xa0))();
    if (iVar3 != 0) {
      (**(code **)(**(long **)(*(long *)puVar2 + 0x428) + 0x88))
                (*(long **)(*(long *)puVar2 + 0x428),0,1);
    }
    iVar3 = (**(code **)(**(long **)(*(long *)puVar2 + 0x440) + 0xa0))();
    if (iVar3 != 0) {
      (**(code **)(**(long **)(*(long *)puVar2 + 0x440) + 200))();
    }
    ShowContent(this);
    lVar4 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    if (lVar4 != 0) {
      pDVar1 = this + 0x2e0;
      std::string::assign((char *)pDVar1);
      pDVar5 = pDVar1;
      if ((char)this[0x2f7] < '\0') {
        pDVar5 = *(DlgPVPTopList **)pDVar1;
      }
      BaseMenu::SetSWFTextLengthProtect
                ((BaseMenu *)(*(long *)puVar2 + 8),*(undefined8 *)(this + 0x2d8),pDVar5,
                 DAT_100feb0e0,1);
      pCVar6 = *(CGameSession **)PTR_s_instance_100f7da70;
      if ((char)this[0x2f7] < '\0') {
        FUN_10000f614(&local_50,*(undefined8 *)(this + 0x2e0),*(undefined8 *)(this + 0x2e8));
      }
      else {
        uStack_48 = *(undefined8 *)(this + 0x2e8);
        local_50 = *(void **)pDVar1;
        local_40 = *(long *)(this + 0x2f0);
      }
      CGameSession::SendArenaGetSearchFromTopList(pCVar6,&local_50,0);
      if (local_40 < 0) {
        operator_delete(local_50);
      }
    }
  }
  return;
}

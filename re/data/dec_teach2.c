// ==== IsNeedCheckTutorial @ 1003a7fa4 ====

/* TeachMgr::IsNeedCheckTutorial() */

byte TeachMgr::IsNeedCheckTutorial(void)

{
  byte bVar1;
  
  bVar1 = 0;
  if (*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178) != 0) {
    bVar1 = *(byte *)(*(long *)PTR_s_instance_100f7dbd8 + 0x69) ^ 1;
  }
  return bVar1 & 1;
}



// ==== IsTipOver @ 1003a7e50 ====

/* TeachMgr::IsTipOver(int, TeachMenu::eTeachType) */

byte __thiscall TeachMgr::IsTipOver(TeachMgr *this,uint param_1,int param_3)

{
  long lVar1;
  long lVar2;
  
  if (param_3 == 0) {
    if ((int)param_1 < 0) {
      return 1;
    }
    if (((byte)this[0x71] & 1) == 0) {
      return 1;
    }
    lVar1 = *(long *)(this + 0x20);
    lVar2 = *(long *)(this + 0x28);
  }
  else {
    if ((int)param_1 < 0) {
      return 1;
    }
    if (((byte)this[0x72] & 1) == 0) {
      return 1;
    }
    lVar1 = *(long *)(this + 8);
    lVar2 = *(long *)(this + 0x10);
  }
  if ((int)((ulong)(lVar2 - lVar1) >> 3) * 0x286bca1b < (int)param_1) {
    return 1;
  }
  return *(byte *)(lVar1 + (ulong)param_1 * 0x98 + 8) & 1;
}



// ==== SetNeedTutorial @ 1003a7b8c ====

/* TeachMgr::SetNeedTutorial(bool) */

void __thiscall TeachMgr::SetNeedTutorial(TeachMgr *this,bool param_1)

{
  long *plVar1;
  long *plVar2;
  undefined *puVar3;
  Hero *pHVar4;
  long *plVar5;
  long lVar6;
  
  this[0x71] = (TeachMgr)param_1;
  if (*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178) == 0) {
    return;
  }
  CGameSession::SendDisableTutorial(*(CGameSession **)PTR_s_instance_100f7da70,0xfffd,!param_1);
  puVar3 = PTR_s_instance_100f7dbe0;
  if (!param_1) {
    pHVar4 = (Hero *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    Hero::EnableNavigation(pHVar4,false);
    pHVar4 = (Hero *)ObjectMgr::GetHero(*(ObjectMgr **)puVar3);
    Hero::EnableLimitArea(pHVar4,false);
    CGuideLineMgr::ClearAllLine(*(CGuideLineMgr **)PTR_s_instance_100f7dac0);
    if (*(long *)(this + 0x48) != 0) {
      plVar1 = *(long **)(this + 0x38);
      plVar2 = *(long **)(this + 0x40);
      while (plVar2 != plVar1) {
        lVar6 = plVar2[2];
        plVar5 = *(long **)(lVar6 + 0x18);
        if (plVar5 != (long *)0x0) {
          (**(code **)(*plVar5 + 8))();
          *(undefined8 *)(lVar6 + 0x18) = 0;
        }
        lVar6 = *plVar2;
        plVar5 = (long *)plVar2[1];
        *(long **)(lVar6 + 8) = plVar5;
        *plVar5 = lVar6;
        *(long *)(this + 0x48) = *(long *)(this + 0x48) + -1;
        operator_delete(plVar2);
        plVar2 = plVar5;
      }
      CancelTip(this,*(int *)(this + 0x6c));
    }
    DlgHUD::TeachCancelAllTip(*(DlgHUD **)(*(long *)PTR_s_instance_100f7db78 + 0x240));
    return;
  }
  TimeoutHint(this,*(int *)(this + 0x78));
  return;
}




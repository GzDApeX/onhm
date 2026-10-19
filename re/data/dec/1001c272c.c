// ==== ShowPage @ 1001c272c ====

/* DlgAuction::ShowPage(int) */

void __thiscall DlgAuction::ShowPage(DlgAuction *this,int param_1)

{
  BaseMenu *pBVar1;
  undefined *puVar2;
  undefined8 uVar3;
  CPageAuctionList *pCVar4;
  int iVar5;
  undefined8 uVar6;
  long lVar7;
  
  puVar2 = PTR_s_instance_100f7db78;
  if (3 < (uint)param_1) {
    return;
  }
  DlgMsgBox::CancelMsg(*(DlgMsgBox **)(*(long *)PTR_s_instance_100f7db78 + 0x3d0),this);
  lVar7 = *(long *)puVar2;
  uVar6 = *(undefined8 *)(this + 0x270);
  uVar3 = CStringManager::GetString(0x354);
  pBVar1 = (BaseMenu *)(lVar7 + 8);
  if (param_1 < 2) {
    if (param_1 == 0) {
      BaseMenu::SetSWFText(pBVar1,uVar6,uVar3,0xff330033,0,0);
      lVar7 = *(long *)puVar2;
      uVar6 = *(undefined8 *)(this + 0x278);
      uVar3 = CStringManager::GetString(0x355);
      BaseMenu::SetSWFText((BaseMenu *)(lVar7 + 8),uVar6,uVar3,0,0,0);
      lVar7 = *(long *)puVar2;
      uVar6 = *(undefined8 *)(this + 0x280);
      uVar3 = CStringManager::GetString(0x356);
      BaseMenu::SetSWFText((BaseMenu *)(lVar7 + 8),uVar6,uVar3,0,0,0);
      lVar7 = *(long *)puVar2;
      uVar6 = *(undefined8 *)(this + 0x288);
      uVar3 = CStringManager::GetString(0x357);
      BaseMenu::SetSWFText((BaseMenu *)(lVar7 + 8),uVar6,uVar3,0,0,0);
      RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar2 + 0x28),*(character **)(this + 0x290),1,
                          false);
      RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar2 + 0x28),*(character **)(this + 0x298),0,
                          false);
      RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar2 + 0x28),*(character **)(this + 0x2a0),0,
                          false);
      RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar2 + 0x28),*(character **)(this + 0x2a8),0,
                          false);
      (**(code **)(**(long **)(this + 600) + 0x88))(*(long **)(this + 600),1,1);
      (**(code **)(**(long **)(this + 0x260) + 0x88))(*(long **)(this + 0x260),0,1);
      (**(code **)(**(long **)(this + 0x268) + 0x88))(*(long **)(this + 0x268),0,1);
      if (this[0x2d5] == (DlgAuction)0x1) {
        lVar7 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
        *(undefined8 *)(lVar7 + 0x7eb4) = 0;
        *(undefined1 *)(lVar7 + 0x7ebc) = 0;
      }
      if ((this[0x2d4] == (DlgAuction)0x1) && (this[0x2d5] == (DlgAuction)0x1)) {
        this[0x2d5] = (DlgAuction)0x0;
        CPageBid::ClearData(*(CPageBid **)(this + 600));
        CPageBid::QueryData(*(CPageBid **)(this + 600));
      }
    }
    else {
      BaseMenu::SetSWFText(pBVar1,uVar6,uVar3,0,0,0);
      lVar7 = *(long *)puVar2;
      uVar6 = *(undefined8 *)(this + 0x278);
      uVar3 = CStringManager::GetString(0x355);
      BaseMenu::SetSWFText((BaseMenu *)(lVar7 + 8),uVar6,uVar3,0xff330033,0,0);
      lVar7 = *(long *)puVar2;
      uVar6 = *(undefined8 *)(this + 0x280);
      uVar3 = CStringManager::GetString(0x356);
      BaseMenu::SetSWFText((BaseMenu *)(lVar7 + 8),uVar6,uVar3,0,0,0);
      lVar7 = *(long *)puVar2;
      uVar6 = *(undefined8 *)(this + 0x288);
      uVar3 = CStringManager::GetString(0x357);
      BaseMenu::SetSWFText((BaseMenu *)(lVar7 + 8),uVar6,uVar3,0,0,0);
      RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar2 + 0x28),*(character **)(this + 0x290),0,
                          false);
      RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar2 + 0x28),*(character **)(this + 0x298),1,
                          false);
      RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar2 + 0x28),*(character **)(this + 0x2a0),0,
                          false);
      RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar2 + 0x28),*(character **)(this + 0x2a8),0,
                          false);
      (**(code **)(**(long **)(this + 600) + 0x88))(*(long **)(this + 600),0,1);
      (**(code **)(**(long **)(this + 0x260) + 0x88))(*(long **)(this + 0x260),1,1);
      (**(code **)(**(long **)(this + 0x268) + 0x88))(*(long **)(this + 0x268),0,1);
    }
  }
  else {
    if (param_1 == 2) {
      BaseMenu::SetSWFText(pBVar1,uVar6,uVar3,0,0,0);
      lVar7 = *(long *)puVar2;
      uVar6 = *(undefined8 *)(this + 0x278);
      uVar3 = CStringManager::GetString(0x355);
      BaseMenu::SetSWFText((BaseMenu *)(lVar7 + 8),uVar6,uVar3,0,0,0);
      lVar7 = *(long *)puVar2;
      uVar6 = *(undefined8 *)(this + 0x280);
      uVar3 = CStringManager::GetString(0x356);
      BaseMenu::SetSWFText((BaseMenu *)(lVar7 + 8),uVar6,uVar3,0xff330033,0,0);
      lVar7 = *(long *)puVar2;
      uVar6 = *(undefined8 *)(this + 0x288);
      uVar3 = CStringManager::GetString(0x357);
      BaseMenu::SetSWFText((BaseMenu *)(lVar7 + 8),uVar6,uVar3,0,0,0);
      RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar2 + 0x28),*(character **)(this + 0x290),0,
                          false);
      RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar2 + 0x28),*(character **)(this + 0x298),0,
                          false);
      RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar2 + 0x28),*(character **)(this + 0x2a0),1,
                          false);
      RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar2 + 0x28),*(character **)(this + 0x2a8),0,
                          false);
      (**(code **)(**(long **)(this + 600) + 0x88))(*(long **)(this + 600),0,1);
      CPageBid::ClearData(*(CPageBid **)(this + 600));
      (**(code **)(**(long **)(this + 0x260) + 0x88))(*(long **)(this + 0x260),0,1);
      pCVar4 = *(CPageAuctionList **)(this + 0x268);
      if ((*(long *)(pCVar4 + 8) != 0) && (*(char *)(*(long *)(pCVar4 + 8) + 0x103) == '\x01')) {
        (**(code **)(*(long *)pCVar4 + 0x88))(pCVar4,0,1);
        pCVar4 = *(CPageAuctionList **)(this + 0x268);
      }
      CPageAuctionList::ClearData(pCVar4);
      (**(code **)(**(long **)(this + 0x268) + 0x88))(*(long **)(this + 0x268),1,1);
      pCVar4 = *(CPageAuctionList **)(this + 0x268);
      iVar5 = 1;
    }
    else {
      BaseMenu::SetSWFText(pBVar1,uVar6,uVar3,0,0,0);
      lVar7 = *(long *)puVar2;
      uVar6 = *(undefined8 *)(this + 0x278);
      uVar3 = CStringManager::GetString(0x355);
      BaseMenu::SetSWFText((BaseMenu *)(lVar7 + 8),uVar6,uVar3,0,0,0);
      lVar7 = *(long *)puVar2;
      uVar6 = *(undefined8 *)(this + 0x280);
      uVar3 = CStringManager::GetString(0x356);
      BaseMenu::SetSWFText((BaseMenu *)(lVar7 + 8),uVar6,uVar3,0,0,0);
      lVar7 = *(long *)puVar2;
      uVar6 = *(undefined8 *)(this + 0x288);
      uVar3 = CStringManager::GetString(0x357);
      BaseMenu::SetSWFText((BaseMenu *)(lVar7 + 8),uVar6,uVar3,0xff330033,0,0);
      RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar2 + 0x28),*(character **)(this + 0x290),0,
                          false);
      RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar2 + 0x28),*(character **)(this + 0x298),0,
                          false);
      RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar2 + 0x28),*(character **)(this + 0x2a0),0,
                          false);
      RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar2 + 0x28),*(character **)(this + 0x2a8),1,
                          false);
      (**(code **)(**(long **)(this + 600) + 0x88))(*(long **)(this + 600),0,1);
      CPageBid::ClearData(*(CPageBid **)(this + 600));
      (**(code **)(**(long **)(this + 0x260) + 0x88))(*(long **)(this + 0x260),0,1);
      pCVar4 = *(CPageAuctionList **)(this + 0x268);
      if ((*(long *)(pCVar4 + 8) != 0) && (*(char *)(*(long *)(pCVar4 + 8) + 0x103) == '\x01')) {
        (**(code **)(*(long *)pCVar4 + 0x88))(pCVar4,0,1);
        pCVar4 = *(CPageAuctionList **)(this + 0x268);
      }
      CPageAuctionList::ClearData(pCVar4);
      (**(code **)(**(long **)(this + 0x268) + 0x88))(*(long **)(this + 0x268),1,1);
      pCVar4 = *(CPageAuctionList **)(this + 0x268);
      iVar5 = 0;
    }
    CPageAuctionList::QueryData(pCVar4,iVar5);
    this[0x2d5] = (DlgAuction)0x1;
  }
  *(int *)(this + 0x2d0) = param_1;
                    /* WARNING: Could not recover jumptable at 0x0001001c2db8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(long *)this + 0x140))(this);
  return;
}

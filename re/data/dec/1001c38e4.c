// ==== AuctionCancelResp @ 1001c38e4 ====

/* DlgAuction::AuctionCancelResp(int) */

void __thiscall DlgAuction::AuctionCancelResp(DlgAuction *this,int param_1)

{
  long lVar1;
  char *pcVar2;
  undefined8 uVar3;
  
  if (*(int *)(this + 0x2d0) == 3) {
    lVar1 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    if (param_1 < 1) {
      lVar1 = *(long *)(*(long *)PTR_s_instance_100f7db78 + 0x3d0);
      if (lVar1 != 0) {
        uVar3 = CStringManager::GetString(0x5be);
        DlgMsgBox::ShowMsg(lVar1,uVar3,0,10,2,1,0,0,1,"","",0,0x10,DAT_100fe54b0,DAT_100fe54b0,0);
      }
    }
    else {
      CPageAuctionList::QueryData(*(CPageAuctionList **)(this + 0x268),0);
      if (lVar1 != 0) {
        pcVar2 = (char *)CStringManager::GetString(0x52c);
        Hero::ReportError(pcVar2,0);
        return;
      }
    }
  }
  return;
}

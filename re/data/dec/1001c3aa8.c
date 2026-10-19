// ==== AuctionBidResp @ 1001c3aa8 ====

/* DlgAuction::AuctionBidResp(int) */

void __thiscall DlgAuction::AuctionBidResp(DlgAuction *this,int param_1)

{
  long lVar1;
  undefined8 uVar2;
  char *pcVar3;
  
  if (*(int *)(this + 0x2d0) == 0) {
    lVar1 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    if (param_1 < 1) {
      if (param_1 == -1) {
        lVar1 = *(long *)(*(long *)PTR_s_instance_100f7db78 + 0x3d0);
        if (lVar1 != 0) {
          uVar2 = CStringManager::GetString(0x20a4);
          DlgMsgBox::ShowMsg(lVar1,uVar2,0,10,2,1,0,0,1,"","",0,0x10,DAT_100fe54b0,DAT_100fe54b0,0);
        }
      }
      else if (lVar1 != 0) {
        pcVar3 = (char *)CStringManager::GetString(0x525);
        Hero::ReportError(pcVar3,0);
        return;
      }
    }
    else {
      CPageBid::QueryData(*(CPageBid **)(this + 600));
      if (lVar1 != 0) {
        uVar2 = CStringManager::GetString(0x52a);
        Hero::ReportError(uVar2,DAT_100fe54cc,0,0);
        return;
      }
    }
  }
  return;
}

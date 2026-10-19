// ==== AuctionBNResp @ 1001c39e0 ====

/* DlgAuction::AuctionBNResp(int) */

void __thiscall DlgAuction::AuctionBNResp(DlgAuction *this,int param_1)

{
  long lVar1;
  char *pcVar2;
  undefined8 uVar3;
  
  if ((*(uint *)(this + 0x2d0) & 0xfffffffd) == 0) {
    lVar1 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    if (param_1 < 1) {
      if (lVar1 != 0) {
        pcVar2 = (char *)CStringManager::GetString(0x525);
        Hero::ReportError(pcVar2,0);
        return;
      }
    }
    else {
      if (*(int *)(this + 0x2d0) == 2) {
        CPageAuctionList::QueryData(*(CPageAuctionList **)(this + 0x268),1);
      }
      else if (*(int *)(this + 0x2d0) == 0) {
        CPageBid::QueryData(*(CPageBid **)(this + 600));
      }
      if (lVar1 != 0) {
        uVar3 = CStringManager::GetString(0x52b);
        Hero::ReportError(uVar3,DAT_100fe54cc,0,0);
        return;
      }
    }
  }
  return;
}

// ==== AuctionAddResp @ 1001c3858 ====

/* DlgAuction::AuctionAddResp(int) */

void __thiscall DlgAuction::AuctionAddResp(DlgAuction *this,int param_1)

{
  long lVar1;
  undefined8 uVar2;
  
  if ((*(int *)(this + 0x2d0) == 1) &&
     (lVar1 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0), 0 < param_1)) {
    CPageAuction::ResetAuction(*(CPageAuction **)(this + 0x260));
    CPageAuction::UpdateItem(*(CPageAuction **)(this + 0x260));
    if (lVar1 != 0) {
      uVar2 = CStringManager::GetString(0x528);
      Hero::ReportError(uVar2,DAT_100fe54cc,0,0);
      return;
    }
  }
  return;
}

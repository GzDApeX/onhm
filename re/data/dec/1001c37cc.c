// ==== AuctionGetResp @ 1001c37cc ====

/* DlgAuction::AuctionGetResp() */

void __thiscall DlgAuction::AuctionGetResp(DlgAuction *this)

{
  long lVar1;
  
  if (*(int *)(this + 0x2d0) - 2U < 2) {
    (**(code **)(**(long **)(this + 0x268) + 0x90))();
  }
  else if (*(int *)(this + 0x2d0) == 0) {
    (**(code **)(**(long **)(this + 600) + 0x90))();
    lVar1 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    if ((lVar1 != 0) && (0 < *(int *)(lVar1 + 0x7eb4))) {
      this[0x2d4] = (DlgAuction)0x1;
    }
  }
                    /* WARNING: Could not recover jumptable at 0x0001001c3854. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(long *)this + 0x140))(this);
  return;
}

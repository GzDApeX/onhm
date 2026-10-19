// ==== GetData @ 10036cfa4 ====

/* MenuUI::CAuctionData::GetData(int) */

long MenuUI::CAuctionData::GetData(int param_1)

{
  long lVar1;
  long lVar2;
  
  lVar1 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  lVar2 = 0;
  if (((uint)param_1 < 0x19) && (lVar1 != 0)) {
    if (param_1 < *(int *)(lVar1 + 0x7eb4)) {
      lVar2 = lVar1 + (ulong)(uint)param_1 * 0x70 + 0x750;
    }
    else {
      lVar2 = 0;
    }
  }
  return lVar2;
}

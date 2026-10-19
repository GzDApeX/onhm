// ==== GetCount @ 10036cf78 ====

/* MenuUI::CAuctionData::GetCount() */

undefined4 MenuUI::CAuctionData::GetCount(void)

{
  undefined4 uVar1;
  long lVar2;
  
  lVar2 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  uVar1 = 0;
  if (lVar2 != 0) {
    uVar1 = *(undefined4 *)(lVar2 + 0x7eb4);
  }
  return uVar1;
}

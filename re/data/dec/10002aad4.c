// ==== HandleGetBlackMarketGoods @ 10002aad4 ====

/* CGameSession::HandleGetBlackMarketGoods(INetPacket&) */

void __thiscall CGameSession::HandleGetBlackMarketGoods(CGameSession *this,INetPacket *param_1)

{
  undefined *puVar1;
  int iVar2;
  DlgBlackMarket *this_00;
  DlgBlackMarketBid *this_01;
  
  CBlackMarketData::LoadGoodsFromPacket(*(CBlackMarketData **)PTR_s_instance_100f7db30,param_1);
  puVar1 = PTR_s_instance_100f7db78;
  if ((*(long *)PTR_s_instance_100f7db78 != 0) &&
     (this_00 = *(DlgBlackMarket **)(*(long *)PTR_s_instance_100f7db78 + 0x5d8),
     this_00 != (DlgBlackMarket *)0x0)) {
    iVar2 = (**(code **)(*(long *)this_00 + 0xa0))(this_00);
    if (iVar2 == 0) {
                    /* WARNING: Could not recover jumptable at 0x00010002ab80. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (**(code **)(*(long *)this_00 + 0x88))(this_00,1,1);
      return;
    }
    DlgBlackMarket::SetNeedRefresh(this_00,true);
    this_01 = *(DlgBlackMarketBid **)(*(long *)puVar1 + 0x5e0);
    if ((this_01 != (DlgBlackMarketBid *)0x0) &&
       (iVar2 = (**(code **)(*(long *)this_01 + 0xa0))(this_01), iVar2 != 0)) {
      DlgBlackMarketBid::ShowContent(this_01);
      return;
    }
  }
  return;
}

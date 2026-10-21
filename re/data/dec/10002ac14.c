// ==== HandleGetBlackMarketGoodsBidderList @ 10002ac14 ====

/* CGameSession::HandleGetBlackMarketGoodsBidderList(INetPacket&) */

void __thiscall
CGameSession::HandleGetBlackMarketGoodsBidderList(CGameSession *this,INetPacket *param_1)

{
  undefined *puVar1;
  int iVar2;
  DlgBlackMarketBidderList *this_00;
  DlgBlackMarketBid *this_01;
  DlgBlackMarket *this_02;
  
  CBlackMarketData::LoadFromPacketBidderList(*(CBlackMarketData **)PTR_s_instance_100f7db30,param_1)
  ;
  puVar1 = PTR_s_instance_100f7db78;
  if (((*(long *)PTR_s_instance_100f7db78 != 0) &&
      (this_00 = *(DlgBlackMarketBidderList **)(*(long *)PTR_s_instance_100f7db78 + 0x5e8),
      this_00 != (DlgBlackMarketBidderList *)0x0)) &&
     (iVar2 = (**(code **)(*(long *)this_00 + 0xa0))(this_00), iVar2 != 0)) {
    DlgBlackMarketBidderList::SetNeedRefresh(this_00,true);
    this_01 = *(DlgBlackMarketBid **)(*(long *)puVar1 + 0x5e0);
    if ((this_01 != (DlgBlackMarketBid *)0x0) &&
       (iVar2 = (**(code **)(*(long *)this_01 + 0xa0))(this_01), iVar2 != 0)) {
      DlgBlackMarketBid::ShowContent(this_01);
    }
    this_02 = *(DlgBlackMarket **)(*(long *)puVar1 + 0x5d8);
    if ((this_02 != (DlgBlackMarket *)0x0) &&
       (iVar2 = (**(code **)(*(long *)this_02 + 0xa0))(this_02), iVar2 != 0)) {
      DlgBlackMarket::SetNeedRefresh(this_02,true);
      return;
    }
  }
  return;
}

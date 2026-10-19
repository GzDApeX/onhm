// ==== HandleGetAuction @ 100026440 ====

/* CGameSession::HandleGetAuction(INetPacket&) */

void __thiscall CGameSession::HandleGetAuction(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  CGameSession *this_00;
  ulong uVar2;
  long lVar3;
  int unaff_w19;
  DlgAuction *this_01;
  uint unaff_w21;
  uint uVar4;
  Hero *pHVar5;
  Item *pIVar6;
  ulong uVar7;
  
  this_00 = (CGameSession *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (this_00 == (CGameSession *)0x0) {
    return;
  }
  uVar2 = *(ulong *)(param_1 + 0x18);
  uVar7 = uVar2 + 4;
  if (uVar7 <= *(ulong *)(param_1 + 0x28)) {
    unaff_w19 = *(int *)(*(long *)(param_1 + 0x10) + uVar2);
    *(ulong *)(param_1 + 0x18) = uVar7;
    uVar1 = uVar2 + 8;
    uVar2 = uVar7;
    uVar7 = uVar1;
  }
  if (uVar7 <= *(ulong *)(param_1 + 0x28)) {
    uVar4 = *(uint *)(*(long *)(param_1 + 0x10) + uVar2);
    *(ulong *)(param_1 + 0x18) = uVar7;
    if (uVar4 == 0) goto LAB_10002653c;
    unaff_w21 = uVar4;
    if ((unaff_w19 == 1) && (uVar4 == 1)) {
      if (*(int *)(this_00 + 0x7eb8) < 2) {
        unaff_w21 = 1;
      }
      else {
        uVar4 = 1;
        unaff_w21 = 1;
        if (1 < *(int *)(this_00 + 0x7eb4)) {
          *(Hero *)(this_00 + 0x7ebc) = (Hero)0x1;
          Hero::UpdateSingleAuctionItem((Hero *)this_00,param_1);
          goto LAB_10002653c;
        }
      }
    }
  }
  uVar4 = unaff_w21;
  *(int *)(this_00 + 0x7eb8) = unaff_w19;
  *(uint *)(this_00 + 0x7eb4) = uVar4;
  *(Hero *)(this_00 + 0x7ebc) = (Hero)0x1;
  if (0 < (int)uVar4) {
    pHVar5 = (Hero *)(this_00 + 0x750);
    pIVar6 = (Item *)(this_00 + 0x1240);
    uVar7 = (ulong)uVar4;
    do {
      this_00 = (CGameSession *)UnpackAuctionInfo(this_00,(Auction *)pHVar5,pIVar6,param_1);
      pIVar6 = pIVar6 + 0x100;
      pHVar5 = pHVar5 + 0x70;
      uVar7 = uVar7 - 1;
    } while (uVar7 != 0);
  }
LAB_10002653c:
  lVar3 = *(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178);
  if (((lVar3 != 0) && (*(char *)(lVar3 + 0x7fc) == '\x01')) &&
     (this_01 = *(DlgAuction **)(lVar3 + 0x448), this_01 != (DlgAuction *)0x0)) {
    DlgAuction::AuctionGetResp(this_01);
    CPageBid::QueryReturned(*(CPageBid **)(this_01 + 600),unaff_w19,uVar4);
    return;
  }
  return;
}

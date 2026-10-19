// ==== HandleCancelAuction @ 10002662c ====

/* CGameSession::HandleCancelAuction(INetPacket&) */

void __thiscall CGameSession::HandleCancelAuction(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  int iVar2;
  long lVar3;
  undefined1 auVar4 [12];
  
  auVar4 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  iVar2 = auVar4._8_4_;
  if (auVar4._0_8_ != 0) {
    uVar1 = *(long *)(param_1 + 0x18) + 4;
    if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
      iVar2 = *(int *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
      *(ulong *)(param_1 + 0x18) = uVar1;
    }
    lVar3 = *(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178);
    if (((lVar3 != 0) && (*(char *)(lVar3 + 0x7fc) == '\x01')) &&
       (*(DlgAuction **)(lVar3 + 0x448) != (DlgAuction *)0x0)) {
      DlgAuction::AuctionCancelResp(*(DlgAuction **)(lVar3 + 0x448),iVar2);
      return;
    }
  }
  return;
}

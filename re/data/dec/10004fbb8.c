// ==== HandleItemStorageSortItems @ 10004fbb8 ====

/* CGameSession::HandleItemStorageSortItems(INetPacket&) */

void __thiscall CGameSession::HandleItemStorageSortItems(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  byte bVar2;
  DlgItem *this_00;
  ItemMsgPacket *pIVar3;
  ulong uVar4;
  ulong uVar5;
  
  uVar5 = *(ulong *)(param_1 + 0x18);
  uVar4 = uVar5 + 1;
  if (uVar4 <= *(ulong *)(param_1 + 0x28)) {
    *(ulong *)(param_1 + 0x18) = uVar4;
    uVar1 = uVar5 + 2;
    uVar5 = uVar4;
    uVar4 = uVar1;
  }
  if (((*(ulong *)(param_1 + 0x28) < uVar4) ||
      (bVar2 = *(byte *)(*(long *)(param_1 + 0x10) + uVar5), *(ulong *)(param_1 + 0x18) = uVar4,
      (bVar2 & 1) != 0)) &&
     (this_00 = *(DlgItem **)(*(long *)PTR_s_instance_100f7db78 + 0x2e8), this_00 != (DlgItem *)0x0)
     ) {
    this_00[0x2c0] = (DlgItem)0x1;
    DlgItem::ShowAutoSortAnim(this_00,false);
  }
  pIVar3 = operator_new(0x28);
  *(undefined8 *)(pIVar3 + 8) = 0;
  *(undefined8 *)pIVar3 = 0;
  *(undefined8 *)(pIVar3 + 0x18) = 0;
  *(undefined8 *)(pIVar3 + 0x10) = 0;
  *(undefined8 *)(pIVar3 + 0x20) = 0;
  *(undefined4 *)pIVar3 = 0x18;
  Draw2dMsgMgr::AddMsgPack(*(Draw2dMsgMgr **)PTR_s_instance_100f7da90,pIVar3,true);
  return;
}

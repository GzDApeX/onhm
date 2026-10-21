// ==== HandlePlayerGetItem @ 1000260ec ====

/* CGameSession::HandlePlayerGetItem(INetPacket&) */

void __thiscall CGameSession::HandlePlayerGetItem(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  ItemMsgPacket *pIVar3;
  ulong uVar4;
  ulong uVar5;
  
  pIVar3 = operator_new(0x28);
  *(undefined8 *)(pIVar3 + 8) = 0;
  *(undefined8 *)pIVar3 = 0;
  *(undefined8 *)(pIVar3 + 0x18) = 0;
  *(undefined8 *)(pIVar3 + 0x10) = 0;
  *(undefined8 *)(pIVar3 + 0x20) = 0;
  *(undefined4 *)pIVar3 = 0x10;
  uVar5 = *(ulong *)(param_1 + 0x18);
  uVar1 = uVar5 + 4;
  uVar4 = *(ulong *)(param_1 + 0x28);
  if (uVar1 <= uVar4) {
    *(undefined4 *)(pIVar3 + 8) = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar2 = uVar5 + 8;
    uVar5 = uVar1;
    uVar1 = uVar2;
  }
  uVar2 = uVar1;
  if (uVar1 <= uVar4) {
    *(undefined4 *)(pIVar3 + 0xc) = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar2 = uVar1 + 4;
    uVar5 = uVar1;
  }
  if (uVar2 <= uVar4) {
    *(undefined4 *)(pIVar3 + 4) = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar2;
  }
  Draw2dMsgMgr::AddMsgPack(*(Draw2dMsgMgr **)PTR_s_instance_100f7da90,pIVar3,false);
  return;
}

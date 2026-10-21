// ==== HandleGetExp @ 100025e74 ====

/* CGameSession::HandleGetExp(INetPacket&) */

void __thiscall CGameSession::HandleGetExp(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  undefined *puVar2;
  long *plVar3;
  ItemMsgPacket *pIVar4;
  ulong uVar5;
  int unaff_w21;
  byte bVar6;
  
  plVar3 = (long *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  uVar5 = *(ulong *)(param_1 + 0x18);
  uVar1 = uVar5 + 4;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    unaff_w21 = *(int *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar5 = uVar1;
  }
  if (*(ulong *)(param_1 + 0x28) < uVar5 + 1) {
    bVar6 = 0;
  }
  else {
    bVar6 = *(byte *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar5 + 1;
  }
  puVar2 = PTR_s_instance_100f7da90;
  if (unaff_w21 != 0) {
    pIVar4 = operator_new(0x28);
    *(undefined8 *)(pIVar4 + 8) = 0;
    *(undefined8 *)pIVar4 = 0;
    *(undefined8 *)(pIVar4 + 0x18) = 0;
    *(undefined8 *)(pIVar4 + 0x10) = 0;
    *(undefined8 *)(pIVar4 + 0x20) = 0;
    *(undefined4 *)pIVar4 = 0x11;
    *(int *)(pIVar4 + 4) = unaff_w21;
    Draw2dMsgMgr::AddMsgPack(*(Draw2dMsgMgr **)puVar2,pIVar4,false);
  }
  if ((bVar6 & 1) == 0) {
    return;
  }
  (**(code **)(*plVar3 + 0x370))(plVar3);
  if ((4 < *(uint *)(plVar3[3] + 0xc)) &&
     (plVar3 = *(long **)(*(long *)PTR_s_instance_100f7db78 + 0x5d0), plVar3 != (long *)0x0)) {
    (**(code **)(*plVar3 + 0x88))(plVar3,1,1);
  }
  pIVar4 = operator_new(0x28);
  *(undefined8 *)(pIVar4 + 8) = 0;
  *(undefined8 *)pIVar4 = 0;
  *(undefined8 *)(pIVar4 + 0x18) = 0;
  *(undefined8 *)(pIVar4 + 0x10) = 0;
  *(undefined8 *)(pIVar4 + 0x20) = 0;
  *(undefined4 *)pIVar4 = 0x12;
  Draw2dMsgMgr::AddMsgPack(*(Draw2dMsgMgr **)puVar2,pIVar4,false);
  return;
}

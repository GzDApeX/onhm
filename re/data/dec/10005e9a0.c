// ==== HandleLeaderChange @ 10005e9a0 ====

/* CGameSession::HandleLeaderChange(INetPacket&) */

void __thiscall CGameSession::HandleLeaderChange(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  undefined *puVar2;
  long lVar3;
  long lVar4;
  ulong uVar5;
  ulonglong unaff_x20;
  int unaff_w22;
  
  uVar5 = *(ulong *)(param_1 + 0x18);
  uVar1 = uVar5 + 8;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    unaff_x20 = *(ulonglong *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar5 = uVar1;
  }
  if (uVar5 + 4 <= *(ulong *)(param_1 + 0x28)) {
    unaff_w22 = *(int *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar5 + 4;
  }
  lVar3 = ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,unaff_x20);
  if (lVar3 != 0) {
    *(undefined8 *)(lVar3 + 0x640) = 0;
    puVar2 = PTR_s_instance_100f7dbe0;
    for (; unaff_w22 != 0; unaff_w22 = unaff_w22 + -1) {
      uVar1 = *(long *)(param_1 + 0x18) + 8;
      if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
        unaff_x20 = *(ulonglong *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
        *(ulong *)(param_1 + 0x18) = uVar1;
      }
      lVar4 = ObjectMgr::GetUnit(*(ObjectMgr **)puVar2,unaff_x20);
      if (lVar4 != 0) {
        *(undefined8 *)(lVar4 + 0x640) = *(undefined8 *)(lVar3 + 8);
      }
    }
  }
  return;
}

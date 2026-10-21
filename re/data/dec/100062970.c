// ==== HandlePlayerPosition @ 100062970 ====

/* CGameSession::HandlePlayerPosition(INetPacket&) */

void __thiscall CGameSession::HandlePlayerPosition(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  long *plVar3;
  long lVar4;
  ulong uVar5;
  ulong uVar6;
  ulonglong unaff_x19;
  undefined8 local_30;
  undefined4 local_28;
  
  local_30 = 0;
  local_28 = 0;
  uVar6 = *(ulong *)(param_1 + 0x18);
  uVar1 = uVar6 + 8;
  uVar5 = *(ulong *)(param_1 + 0x28);
  if (uVar1 <= uVar5) {
    unaff_x19 = *(ulonglong *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar6 = uVar1;
  }
  uVar1 = uVar6 + 4;
  if (uVar1 <= uVar5) {
    local_30 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar2 = uVar6 + 8;
    uVar6 = uVar1;
    uVar1 = uVar2;
  }
  uVar2 = uVar1;
  if (uVar1 <= uVar5) {
    local_30 = CONCAT44(*(undefined4 *)(*(long *)(param_1 + 0x10) + uVar6),(undefined4)local_30);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar2 = uVar1 + 4;
    uVar6 = uVar1;
  }
  if (uVar2 <= uVar5) {
    local_28 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar2;
  }
  plVar3 = (long *)ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,unaff_x19);
  if ((plVar3 != (long *)0x0) &&
     (lVar4 = ObjectMgr::GetUnit(*(ObjectMgr **)PTR_s_instance_100f7dbe0,unaff_x19), lVar4 == 0)) {
    (**(code **)(*plVar3 + 0x68))(plVar3,&local_30);
  }
  return;
}

// ==== HandleBusTeleportCost @ 1000627ec ====

/* CGameSession::HandleBusTeleportCost(INetPacket&) */

void CGameSession::HandleBusTeleportCost(INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  long in_x1;
  uint in_w2;
  uint in_w3;
  uint in_w8;
  ulong uVar3;
  ulong uVar4;
  
  uVar4 = *(ulong *)(in_x1 + 0x18);
  uVar1 = uVar4 + 4;
  uVar3 = *(ulong *)(in_x1 + 0x28);
  if (uVar1 <= uVar3) {
    in_w8 = *(uint *)(*(long *)(in_x1 + 0x10) + uVar4);
    *(ulong *)(in_x1 + 0x18) = uVar1;
    uVar2 = uVar4 + 8;
    uVar4 = uVar1;
    uVar1 = uVar2;
  }
  uVar2 = uVar1;
  if (uVar1 <= uVar3) {
    in_w2 = *(uint *)(*(long *)(in_x1 + 0x10) + uVar4);
    *(ulong *)(in_x1 + 0x18) = uVar1;
    uVar2 = uVar1 + 4;
    uVar4 = uVar1;
  }
  if (uVar2 <= uVar3) {
    in_w3 = *(uint *)(*(long *)(in_x1 + 0x10) + uVar4);
    *(ulong *)(in_x1 + 0x18) = uVar2;
  }
  if (*(DlgAreaMap **)(*(long *)PTR_s_instance_100f7db78 + 0x360) != (DlgAreaMap *)0x0) {
    DlgAreaMap::ShowTeleportCostMsg
              (*(DlgAreaMap **)(*(long *)PTR_s_instance_100f7db78 + 0x360),in_w8,in_w2,in_w3);
    return;
  }
  return;
}

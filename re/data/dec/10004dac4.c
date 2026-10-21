// ==== HandleLootItemRemove @ 10004dac4 ====

/* CGameSession::HandleLootItemRemove(INetPacket&) */

void CGameSession::HandleLootItemRemove(INetPacket *param_1)

{
  ulong uVar1;
  long in_x1;
  ulonglong in_x2;
  ulong uVar2;
  long in_x9;
  ulong uVar3;
  long lVar4;
  ulong uVar5;
  
  uVar3 = *(ulong *)(in_x1 + 0x18);
  uVar2 = uVar3 + 8;
  uVar5 = *(ulong *)(in_x1 + 0x28);
  if (uVar2 <= uVar5) {
    in_x9 = *(long *)(*(long *)(in_x1 + 0x10) + uVar3);
    *(ulong *)(in_x1 + 0x18) = uVar2;
    uVar3 = uVar2;
  }
  uVar1 = uVar3 + 4;
  if (uVar1 <= uVar5) {
    uVar2 = (ulong)*(uint *)(*(long *)(in_x1 + 0x10) + uVar3);
    *(ulong *)(in_x1 + 0x18) = uVar1;
    uVar3 = uVar1;
  }
  if (uVar3 + 8 <= uVar5) {
    in_x2 = *(ulonglong *)(*(long *)(in_x1 + 0x10) + uVar3);
    *(ulong *)(in_x1 + 0x18) = uVar3 + 8;
  }
  lVar4 = *(long *)(*(IGM **)(*(long *)PTR_s_instance_100f7db88 + 0x178) + 0x2d0);
  if ((lVar4 != 0) && (*(long *)(lVar4 + 0xd8) == in_x9)) {
    IGM::RemoveLootItem(*(IGM **)(*(long *)PTR_s_instance_100f7db88 + 0x178),(int)uVar2,in_x2);
    return;
  }
  return;
}

// ==== LoadFromVipInfoPacket @ 10013286c ====

/* Player::LoadFromVipInfoPacket(INetPacket&) */

void __thiscall Player::LoadFromVipInfoPacket(Player *this,INetPacket *param_1)

{
  long lVar1;
  ulong uVar2;
  ulong uVar3;
  long lVar4;
  
  lVar1 = *(long *)(param_1 + 0x18);
  uVar3 = lVar1 + 4;
  uVar2 = *(ulong *)(param_1 + 0x28);
  if (uVar2 < uVar3) {
    if (uVar3 <= uVar2) goto LAB_1001328d4;
LAB_100132888:
    if (uVar3 <= uVar2) goto LAB_1001328fc;
LAB_100132890:
    if (uVar3 <= uVar2) goto LAB_100132924;
LAB_100132898:
    if (uVar3 <= uVar2) goto LAB_10013294c;
  }
  else {
    *(undefined4 *)(this + 0x6dc) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
    lVar4 = *(long *)(param_1 + 0x18);
    lVar1 = lVar4 + 4;
    *(long *)(param_1 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_1 + 0x28);
    uVar3 = lVar4 + 8;
    if (uVar2 < uVar3) goto LAB_100132888;
LAB_1001328d4:
    *(undefined4 *)(this + 0x6e0) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
    lVar4 = *(long *)(param_1 + 0x18);
    lVar1 = lVar4 + 4;
    *(long *)(param_1 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_1 + 0x28);
    uVar3 = lVar4 + 8;
    if (uVar2 < uVar3) goto LAB_100132890;
LAB_1001328fc:
    *(undefined4 *)(this + 0x6e4) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
    lVar4 = *(long *)(param_1 + 0x18);
    lVar1 = lVar4 + 4;
    *(long *)(param_1 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_1 + 0x28);
    uVar3 = lVar4 + 8;
    if (uVar2 < uVar3) goto LAB_100132898;
LAB_100132924:
    *(undefined4 *)(this + 0x6e8) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
    lVar4 = *(long *)(param_1 + 0x18);
    lVar1 = lVar4 + 4;
    *(long *)(param_1 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_1 + 0x28);
    uVar3 = lVar4 + 8;
    if (uVar3 <= uVar2) {
LAB_10013294c:
      *(undefined4 *)(this + 0x6ec) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
      lVar4 = *(long *)(param_1 + 0x18);
      lVar1 = lVar4 + 4;
      *(long *)(param_1 + 0x18) = lVar1;
      if (*(ulong *)(param_1 + 0x28) < lVar4 + 8U) {
        return;
      }
      goto LAB_100132974;
    }
  }
  if (uVar2 < uVar3) {
    return;
  }
LAB_100132974:
  *(undefined4 *)(this + 0x6f0) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
  *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 4;
  return;
}

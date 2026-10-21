// ==== LoadSpecDunRewardInfoFromPacket @ 100391570 ====

/* CRandDungeon::LoadSpecDunRewardInfoFromPacket(INetPacket&) */

void __thiscall
CRandDungeon::LoadSpecDunRewardInfoFromPacket(CRandDungeon *this,INetPacket *param_1)

{
  uint in_w8;
  ulong uVar1;
  ulong uVar2;
  long lVar3;
  ulong uVar4;
  
  lVar3 = *(long *)(param_1 + 0x18);
  uVar1 = lVar3 + 4;
  uVar2 = *(ulong *)(param_1 + 0x28);
  if (uVar1 <= uVar2) {
    in_w8 = *(uint *)(*(long *)(param_1 + 0x10) + lVar3);
    *(ulong *)(param_1 + 0x18) = uVar1;
    if ((-1 < (int)in_w8) &&
       ((int)in_w8 < (int)((ulong)(*(long *)(this + 0x78) - *(long *)(this + 0x70)) >> 5))) {
      uVar4 = lVar3 + 8;
      if (uVar4 <= uVar2) {
        *(undefined4 *)(*(long *)(this + 0x70) + (ulong)in_w8 * 0x20 + 0x18) =
             *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar1);
        lVar3 = *(long *)(param_1 + 0x18);
        uVar1 = lVar3 + 4;
        *(ulong *)(param_1 + 0x18) = uVar1;
        uVar2 = *(ulong *)(param_1 + 0x28);
        uVar4 = lVar3 + 8;
      }
      if (uVar4 <= uVar2) {
        *(undefined4 *)(*(long *)(this + 0x70) + (ulong)in_w8 * 0x20 + 0x1c) =
             *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar1);
        *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 4;
      }
    }
  }
  if (((*(long *)PTR_s_instance_100f7db78 != 0) &&
      (lVar3 = *(long *)(*(long *)PTR_s_instance_100f7db78 + 0x358), lVar3 != 0)) &&
     (*(uint *)(lVar3 + 0x628) == in_w8)) {
    CRandDungeonDlg::UpdateRewardDisplay((CRandDungeonDlg *)(lVar3 + 0x458));
    return;
  }
  return;
}

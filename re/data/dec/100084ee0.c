// ==== OnStickerPackageUnlockUpdate @ 100084ee0 ====

/* AnimateStickerMgr::OnStickerPackageUnlockUpdate(INetPacket&) */

void __thiscall
AnimateStickerMgr::OnStickerPackageUnlockUpdate(AnimateStickerMgr *this,INetPacket *param_1)

{
  ulong uVar1;
  DlgChatControl *this_00;
  undefined4 *puVar2;
  ulong uVar3;
  ulong extraout_x9;
  AnimateStickerMgr *pAVar4;
  int iVar5;
  uint local_64;
  undefined4 **local_60;
  uint *puStack_58;
  AnimateStickerMgr *local_50;
  undefined4 *local_48;
  
  pAVar4 = this + 0x20;
  puVar2 = *(undefined4 **)pAVar4;
  *(undefined4 **)(this + 0x28) = puVar2;
  uVar3 = *(ulong *)(param_1 + 0x18);
  if (uVar3 + 4 <= *(ulong *)(param_1 + 0x28)) {
    iVar5 = *(int *)(*(long *)(param_1 + 0x10) + uVar3);
    *(ulong *)(param_1 + 0x18) = uVar3 + 4;
    if (0 < iVar5) {
      do {
        uVar1 = *(long *)(param_1 + 0x18) + 4;
        if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
          local_64 = *(uint *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
          uVar3 = (ulong)local_64;
          *(ulong *)(param_1 + 0x18) = uVar1;
        }
        local_60 = &local_48;
        puStack_58 = &local_64;
        local_50 = pAVar4;
        local_48 = puVar2;
        if (puVar2 < *(undefined4 **)(this + 0x30)) {
          *puVar2 = (int)uVar3;
          puVar2 = puVar2 + 1;
        }
        else {
          FUN_10001aedc(&local_60);
          puVar2 = local_48;
          uVar3 = extraout_x9;
        }
        *(undefined4 **)(this + 0x28) = puVar2;
        iVar5 = iVar5 + -1;
      } while (iVar5 != 0);
    }
  }
  if ((*(long *)PTR_s_instance_100f7db78 != 0) &&
     (this_00 = *(DlgChatControl **)(*(long *)PTR_s_instance_100f7db78 + 0x288),
     this_00 != (DlgChatControl *)0x0)) {
    DlgChatControl::OnStickerPackageUnlockUpdate(this_00);
  }
  return;
}

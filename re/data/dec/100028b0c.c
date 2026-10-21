// ==== HandleAchievement @ 100028b0c ====

/* CGameSession::HandleAchievement(INetPacket&) */

CGameSession * __thiscall CGameSession::HandleAchievement(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  DlgAchievementHint *this_00;
  CGameSession *pCVar2;
  ulong uVar3;
  ulong uVar4;
  int iVar5;
  ulong uVar6;
  
  if (*(short *)(param_1 + 0x30) == 0x897) {
    uVar4 = *(ulong *)(param_1 + 0x18) + 8;
    uVar6 = *(ulong *)(param_1 + 0x18);
    if (uVar4 <= *(ulong *)(param_1 + 0x28)) {
      *(ulong *)(param_1 + 0x18) = uVar4;
      uVar6 = uVar4;
    }
    if (uVar6 + 4 <= *(ulong *)(param_1 + 0x28)) {
      uVar4 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar6);
      *(ulong *)(param_1 + 0x18) = uVar6 + 4;
    }
    if (*(long *)PTR_s_instance_100f7db78 != 0) {
      this_00 = *(DlgAchievementHint **)(*(long *)PTR_s_instance_100f7db78 + 0x580);
      this = (CGameSession *)0x0;
      if (this_00 != (DlgAchievementHint *)0x0) {
        pCVar2 = (CGameSession *)DlgAchievementHint::AddAchievement(this_00,(int)uVar4);
        return pCVar2;
      }
    }
  }
  else if (*(short *)(param_1 + 0x30) == 0x896) {
    uVar6 = *(ulong *)(param_1 + 0x18);
    uVar4 = uVar6 + 4;
    uVar3 = *(ulong *)(param_1 + 0x28);
    if (uVar4 <= uVar3) {
      *(ulong *)(param_1 + 0x18) = uVar4;
      uVar1 = uVar6 + 8;
      uVar6 = uVar4;
      uVar4 = uVar1;
    }
    if (uVar4 <= uVar3) {
      iVar5 = *(int *)(*(long *)(param_1 + 0x10) + uVar6);
      *(ulong *)(param_1 + 0x18) = uVar4;
      if (0 < iVar5) {
        do {
          uVar6 = uVar4 + 4;
          if (uVar6 <= uVar3) {
            *(ulong *)(param_1 + 0x18) = uVar6;
            uVar4 = uVar6;
          }
          iVar5 = iVar5 + -1;
        } while (iVar5 != 0);
      }
    }
  }
  return this;
}

// ==== PushPlayerMovePath @ 100133734 ====

/* Player::PushPlayerMovePath(MoveInfo&, unsigned short, int) */

void __thiscall
Player::PushPlayerMovePath(Player *this,MoveInfo *param_1,ushort param_2,int param_3)

{
  long *plVar1;
  int iVar2;
  long *plVar3;
  long *plVar4;
  long ****pppplVar5;
  long ****pppplVar6;
  long *****ppppplVar7;
  long *****ppppplVar8;
  long lVar9;
  long *plVar10;
  uint local_b8;
  undefined4 uStack_b4;
  long lStack_b0;
  long lStack_a8;
  long lStack_a0;
  long lStack_98;
  long local_90;
  long lStack_88;
  long local_80;
  int local_78;
  undefined4 uStack_74;
  long ****local_70;
  long ****local_68;
  long local_60;
  undefined4 local_58;
  
  lStack_a8 = *(long *)(param_1 + 8);
  lStack_b0 = *(long *)param_1;
  lStack_98 = *(long *)(param_1 + 0x18);
  lStack_a0 = *(long *)(param_1 + 0x10);
  local_b8 = (uint)param_2;
  lStack_88 = *(long *)(param_1 + 0x28);
  local_90 = *(long *)(param_1 + 0x20);
  local_80 = *(long *)(param_1 + 0x30);
  uStack_74 = 2;
  local_60 = 0;
  local_58 = 0;
  local_78 = param_3;
  local_70 = (long ****)&local_70;
  local_68 = (long ****)&local_70;
  iVar2 = FitPlayerMovePath(this,(PlayerPath *)&local_b8);
  if (iVar2 == 0) {
    if (0x1d < *(ulong *)(this + 0x668)) {
      *(int *)(this + 0x64c) = *(int *)(this + 0x64c) + 1;
      goto joined_r0x000100133868;
    }
  }
  else {
    plVar3 = operator_new(0x78);
    *plVar3 = 0;
    plVar3[1] = 0;
    plVar3[7] = local_90;
    plVar3[6] = lStack_98;
    plVar3[9] = local_80;
    plVar3[8] = lStack_88;
    plVar3[3] = lStack_b0;
    plVar3[2] = CONCAT44(uStack_b4,local_b8);
    plVar3[5] = lStack_a0;
    plVar3[4] = lStack_a8;
    plVar1 = plVar3 + 0xb;
    plVar3[10] = CONCAT44(uStack_74,local_78);
    plVar3[0xb] = (long)plVar1;
    plVar3[0xc] = (long)plVar1;
    plVar3[0xd] = 0;
    if ((long *****)local_68 != &local_70) {
      lVar9 = 1;
      ppppplVar8 = (long *****)local_68;
      plVar10 = plVar1;
      do {
        plVar4 = operator_new(0x20);
        plVar4[2] = (long)ppppplVar8[2];
        *(undefined4 *)(plVar4 + 3) = *(undefined4 *)(ppppplVar8 + 3);
        *plVar4 = (long)plVar10;
        plVar4[1] = (long)plVar1;
        plVar10[1] = (long)plVar4;
        plVar3[0xb] = (long)plVar4;
        plVar3[0xd] = lVar9;
        ppppplVar8 = (long *****)ppppplVar8[1];
        lVar9 = lVar9 + 1;
        plVar10 = plVar4;
      } while (ppppplVar8 != &local_70);
    }
    *(undefined4 *)(plVar3 + 0xe) = local_58;
    lVar9 = *(long *)(this + 0x658);
    *plVar3 = lVar9;
    plVar3[1] = (long)(this + 0x658);
    *(long **)(lVar9 + 8) = plVar3;
    *(long **)(this + 0x658) = plVar3;
    *(long *)(this + 0x668) = *(long *)(this + 0x668) + 1;
  }
  *(undefined4 *)(this + 0x64c) = 0;
joined_r0x000100133868:
  if (local_60 != 0) {
    pppplVar5 = (long ****)local_70[1];
    pppplVar6 = (long ****)*local_68;
    pppplVar6[1] = (long ***)pppplVar5;
    *pppplVar5 = (long ***)pppplVar6;
    local_60 = 0;
    ppppplVar8 = (long *****)local_68;
    while (ppppplVar8 != &local_70) {
      ppppplVar7 = (long *****)ppppplVar8[1];
      operator_delete(ppppplVar8);
      ppppplVar8 = ppppplVar7;
    }
  }
  return;
}

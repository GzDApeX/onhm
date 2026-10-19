// ==== LoadMoveInfoFromPack @ 100125ad4 ====

/* MoveBase::LoadMoveInfoFromPack(INetPacket&) */

void MoveBase::LoadMoveInfoFromPack(INetPacket *param_1)

{
  int iVar1;
  byte bVar2;
  Object *this;
  long *plVar3;
  long in_x1;
  ulonglong extraout_x1;
  ulonglong extraout_x1_00;
  ulonglong uVar4;
  ulong uVar5;
  ulong uVar6;
  long lVar7;
  uint uVar8;
  ulong uVar9;
  byte in_w10;
  long lVar10;
  ulong uVar11;
  INetPacket *pIVar12;
  float in_s0;
  float unaff_s8;
  undefined4 uVar13;
  undefined4 uVar14;
  undefined4 uVar15;
  uint local_6c;
  undefined4 uStack_68;
  undefined4 local_64;
  undefined8 local_60;
  undefined4 local_58;
  
  uVar11 = *(ulong *)(in_x1 + 0x18);
  uVar9 = uVar11 + 1;
  uVar5 = *(ulong *)(in_x1 + 0x28);
  if (uVar9 <= uVar5) {
    in_w10 = *(byte *)(*(long *)(in_x1 + 0x10) + uVar11);
    *(ulong *)(in_x1 + 0x18) = uVar9;
    uVar6 = uVar11 + 2;
    uVar11 = uVar9;
    uVar9 = uVar6;
  }
  uVar6 = uVar11;
  if (uVar9 <= uVar5) {
    bVar2 = *(byte *)(*(long *)(in_x1 + 0x10) + uVar11);
    *(ulong *)(in_x1 + 0x18) = uVar9;
    uVar11 = uVar9;
    uVar6 = (ulong)bVar2;
  }
  param_1[0x1b0] = SUB81(uVar6,0);
  this = *(Object **)param_1;
  this[0x5b8] = (Object)(in_w10 & 1);
  uVar9 = uVar11 + 4;
  if (uVar5 < uVar9) {
    this[0x31c] = (Object)0x0;
    uVar9 = uVar11;
LAB_100125b98:
    this[0x31c] = (Object)0x1;
  }
  else {
    iVar1 = *(int *)(*(long *)(in_x1 + 0x10) + uVar11);
    *(ulong *)(in_x1 + 0x18) = uVar9;
    *(int *)(param_1 + 0x1ac) = iVar1;
    this[0x31c] = (Object)0x0;
    if (iVar1 < 0) {
      Object::SetF32Value(this,0x13,0.0);
      Object::SetF32Value(*(Object **)param_1,0x14,0.0);
      StateManager::SetState(*(StateManager **)(*(long *)param_1 + 0x498),5,0);
      (**(code **)(**(long **)param_1 + 0x58))(0);
      local_60 = 0;
      local_58 = 0;
      (**(code **)(**(long **)param_1 + 0x50))(*(long **)param_1,&local_60);
      return;
    }
    if (iVar1 == 5) goto LAB_100125b98;
  }
  uVar11 = uVar9 + 4;
  if (uVar11 <= uVar5) {
    in_s0 = *(float *)(*(long *)(in_x1 + 0x10) + uVar9);
    *(ulong *)(in_x1 + 0x18) = uVar11;
    uVar6 = uVar9 + 8;
    uVar9 = uVar11;
    uVar11 = uVar6;
  }
  if (uVar11 <= uVar5) {
    unaff_s8 = *(float *)(*(long *)(in_x1 + 0x10) + uVar9);
    *(ulong *)(in_x1 + 0x18) = uVar11;
  }
  Object::SetF32Value(this,0x13,in_s0);
  Object::SetF32Value(*(Object **)param_1,0x14,unaff_s8);
  local_60 = 0;
  local_58 = 0;
  uVar11 = *(ulong *)(in_x1 + 0x18);
  uVar9 = uVar11 + 4;
  uVar5 = *(ulong *)(in_x1 + 0x28);
  uStack_68 = 0;
  if (uVar5 < uVar9) {
    local_6c = 0;
  }
  else {
    local_6c = *(uint *)(*(long *)(in_x1 + 0x10) + uVar11);
    local_60 = (ulong)local_6c;
    *(ulong *)(in_x1 + 0x18) = uVar9;
    uVar6 = uVar11 + 8;
    uVar11 = uVar9;
    uVar9 = uVar6;
  }
  if (uVar9 <= uVar5) {
    uStack_68 = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar11);
    local_60 = CONCAT44(uStack_68,(undefined4)local_60);
    *(ulong *)(in_x1 + 0x18) = uVar9;
    uVar11 = uVar9;
    uVar9 = uVar9 + 4;
  }
  local_64 = local_58;
  uVar6 = uVar9;
  if (uVar9 <= uVar5) {
    local_64 = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar11);
    *(ulong *)(in_x1 + 0x18) = uVar9;
    uVar6 = uVar9 + 4;
    uVar11 = uVar9;
  }
  local_58 = local_64;
  if (uVar5 < uVar6) {
LAB_100125d20:
    FitSyncPos((MoveBase *)param_1,(vector3d *)&local_6c);
    return;
  }
  uVar8 = *(uint *)(*(long *)(in_x1 + 0x10) + uVar11);
  *(ulong *)(in_x1 + 0x18) = uVar6;
  if (uVar8 == 0xffffffff) goto LAB_100125d20;
  plVar3 = *(long **)param_1;
  if (plVar3 == (long *)0x0) {
    return;
  }
  pIVar12 = param_1 + 8;
  *(uint *)pIVar12 = uVar8;
  if (0x20 < (int)uVar8) {
    *(undefined4 *)(param_1 + 0x198) = 0;
    *(undefined8 *)(param_1 + 0x180) = 0;
    *(undefined8 *)(param_1 + 0x178) = 0;
    *(undefined8 *)(param_1 + 400) = 0;
    *(undefined8 *)(param_1 + 0x188) = 0;
    *(undefined8 *)(param_1 + 0x160) = 0;
    *(undefined8 *)(param_1 + 0x158) = 0;
    *(undefined8 *)(param_1 + 0x170) = 0;
    *(undefined8 *)(param_1 + 0x168) = 0;
    *(undefined8 *)(param_1 + 0x140) = 0;
    *(undefined8 *)(param_1 + 0x138) = 0;
    *(undefined8 *)(param_1 + 0x150) = 0;
    *(undefined8 *)(param_1 + 0x148) = 0;
    *(undefined8 *)(param_1 + 0x120) = 0;
    *(undefined8 *)(param_1 + 0x118) = 0;
    *(undefined8 *)(param_1 + 0x130) = 0;
    *(undefined8 *)(param_1 + 0x128) = 0;
    *(undefined8 *)(param_1 + 0x100) = 0;
    *(undefined8 *)(param_1 + 0xf8) = 0;
    *(undefined8 *)(param_1 + 0x110) = 0;
    *(undefined8 *)(param_1 + 0x108) = 0;
    *(undefined8 *)(param_1 + 0xe0) = 0;
    *(undefined8 *)(param_1 + 0xd8) = 0;
    *(undefined8 *)(param_1 + 0xf0) = 0;
    *(undefined8 *)(param_1 + 0xe8) = 0;
    *(undefined8 *)(param_1 + 0xc0) = 0;
    *(undefined8 *)(param_1 + 0xb8) = 0;
    *(undefined8 *)(param_1 + 0xd0) = 0;
    *(undefined8 *)(param_1 + 200) = 0;
    *(undefined8 *)(param_1 + 0xa0) = 0;
    *(undefined8 *)(param_1 + 0x98) = 0;
    *(undefined8 *)(param_1 + 0xb0) = 0;
    *(undefined8 *)(param_1 + 0xa8) = 0;
    *(undefined8 *)(param_1 + 0x80) = 0;
    *(undefined8 *)(param_1 + 0x78) = 0;
    *(undefined8 *)(param_1 + 0x90) = 0;
    *(undefined8 *)(param_1 + 0x88) = 0;
    *(undefined8 *)(param_1 + 0x60) = 0;
    *(undefined8 *)(param_1 + 0x58) = 0;
    *(undefined8 *)(param_1 + 0x70) = 0;
    *(undefined8 *)(param_1 + 0x68) = 0;
    *(undefined8 *)(param_1 + 0x40) = 0;
    *(undefined8 *)(param_1 + 0x38) = 0;
    *(undefined8 *)(param_1 + 0x50) = 0;
    *(undefined8 *)(param_1 + 0x48) = 0;
    *(undefined8 *)(param_1 + 0x20) = 0;
    *(undefined8 *)(param_1 + 0x18) = 0;
    *(undefined8 *)(param_1 + 0x30) = 0;
    *(undefined8 *)(param_1 + 0x28) = 0;
    *(undefined8 *)(param_1 + 0x10) = 0;
    *(undefined8 *)pIVar12 = 0;
    return;
  }
  uVar4 = extraout_x1;
  if ((*(byte *)(plVar3 + 0x22) & 1) == 0) {
    (**(code **)(*plVar3 + 0x68))(plVar3,&local_60);
    uVar8 = *(uint *)pIVar12;
    uVar6 = *(ulong *)(in_x1 + 0x18);
    uVar4 = extraout_x1_00;
  }
  if (0 < (int)uVar8) {
    uVar9 = (ulong)uVar8;
    pIVar12 = param_1 + 0x18;
    do {
      uVar11 = uVar6 + 4;
      uVar5 = *(ulong *)(in_x1 + 0x28);
      if (uVar5 < uVar11) {
        if (uVar11 <= uVar5) goto LAB_100125e40;
LAB_100125e0c:
        if (uVar11 <= uVar5) goto LAB_100125e68;
      }
      else {
        *(undefined4 *)(pIVar12 + -8) = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar6);
        lVar10 = *(long *)(in_x1 + 0x18);
        uVar6 = lVar10 + 4;
        *(ulong *)(in_x1 + 0x18) = uVar6;
        uVar5 = *(ulong *)(in_x1 + 0x28);
        uVar11 = lVar10 + 8;
        if (uVar5 < uVar11) goto LAB_100125e0c;
LAB_100125e40:
        *(undefined4 *)(pIVar12 + -4) = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar6);
        lVar10 = *(long *)(in_x1 + 0x18);
        uVar6 = lVar10 + 4;
        *(ulong *)(in_x1 + 0x18) = uVar6;
        if (lVar10 + 8U <= *(ulong *)(in_x1 + 0x28)) {
LAB_100125e68:
          *(undefined4 *)pIVar12 = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar6);
          uVar6 = *(long *)(in_x1 + 0x18) + 4;
          *(ulong *)(in_x1 + 0x18) = uVar6;
        }
      }
      pIVar12 = pIVar12 + 0xc;
      uVar9 = uVar9 - 1;
    } while (uVar9 != 0);
    if (uVar6 + 4 <= *(ulong *)(in_x1 + 0x28)) {
      *(undefined4 *)(param_1 + 0xc) = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar6);
      uVar6 = *(long *)(in_x1 + 0x18) + 4;
      *(ulong *)(in_x1 + 0x18) = uVar6;
    }
  }
  uVar9 = *(ulong *)(in_x1 + 0x28);
  if (uVar6 + 1 <= uVar9) {
    param_1[0x19c] = *(INetPacket *)(*(long *)(in_x1 + 0x10) + uVar6);
    uVar6 = *(long *)(in_x1 + 0x18) + 1;
    *(ulong *)(in_x1 + 0x18) = uVar6;
    uVar9 = *(ulong *)(in_x1 + 0x28);
  }
  uVar11 = uVar6 + 4;
  if (uVar9 < uVar11) {
    if (uVar11 <= uVar9) goto LAB_100125f28;
LAB_100125eec:
    if (uVar11 <= uVar9) goto LAB_100125f50;
  }
  else {
    *(undefined4 *)(param_1 + 0x1a0) = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar6);
    lVar10 = *(long *)(in_x1 + 0x18);
    uVar6 = lVar10 + 4;
    *(ulong *)(in_x1 + 0x18) = uVar6;
    uVar9 = *(ulong *)(in_x1 + 0x28);
    uVar11 = lVar10 + 8;
    if (uVar9 < uVar11) goto LAB_100125eec;
LAB_100125f28:
    *(undefined4 *)(param_1 + 0x1a4) = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar6);
    lVar10 = *(long *)(in_x1 + 0x18);
    uVar6 = lVar10 + 4;
    *(ulong *)(in_x1 + 0x18) = uVar6;
    uVar9 = *(ulong *)(in_x1 + 0x28);
    uVar11 = lVar10 + 8;
    if (uVar11 <= uVar9) {
LAB_100125f50:
      *(undefined4 *)(param_1 + 0x1a8) = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar6);
      lVar10 = *(long *)(in_x1 + 0x18);
      uVar6 = lVar10 + 4;
      *(ulong *)(in_x1 + 0x18) = uVar6;
      uVar9 = *(ulong *)(in_x1 + 0x28);
      uVar11 = lVar10 + 8;
      if (uVar9 < uVar11) {
        return;
      }
      goto LAB_100125f78;
    }
  }
  if (uVar9 < uVar11) {
    return;
  }
LAB_100125f78:
  lVar10 = *(long *)(in_x1 + 0x10);
  iVar1 = *(int *)(lVar10 + uVar6);
  *(ulong *)(in_x1 + 0x18) = uVar11;
  if (iVar1 < 0) {
    return;
  }
  uVar5 = uVar11 + 1;
  if (uVar9 < uVar5) {
    return;
  }
  bVar2 = *(byte *)(lVar10 + uVar11);
  *(ulong *)(in_x1 + 0x18) = uVar5;
  if (iVar1 != 1) {
    return;
  }
  if ((bVar2 & 1) == 0) {
    return;
  }
  uVar11 = uVar11 + 9;
  if (uVar11 <= uVar9) {
    uVar4 = *(ulonglong *)(lVar10 + uVar5);
    *(ulong *)(in_x1 + 0x18) = uVar11;
    uVar5 = uVar11;
  }
  uVar11 = uVar5 + 4;
  uVar13 = 0;
  if (uVar9 < uVar11) {
    uVar14 = 0;
    uVar6 = uVar11;
    uVar11 = uVar5;
  }
  else {
    uVar14 = *(undefined4 *)(lVar10 + uVar5);
    *(ulong *)(in_x1 + 0x18) = uVar11;
    uVar6 = uVar5 + 8;
  }
  uVar5 = uVar6;
  if (uVar6 <= uVar9) {
    uVar13 = *(undefined4 *)(lVar10 + uVar11);
    *(ulong *)(in_x1 + 0x18) = uVar6;
    uVar5 = uVar6 + 4;
    uVar11 = uVar6;
  }
  uVar15 = 0;
  if (uVar5 <= uVar9) {
    uVar15 = *(undefined4 *)(lVar10 + uVar11);
    *(ulong *)(in_x1 + 0x18) = uVar5;
  }
  lVar10 = ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,uVar4);
  if (lVar10 == 0) {
    return;
  }
  lVar7 = *(long *)param_1;
  if (((**(uint **)(lVar7 + 0x18) ^ 0xffffffff) & 0x40a) != 0) {
    return;
  }
  *(undefined8 *)(lVar7 + 0x640) = *(undefined8 *)(lVar10 + 8);
  *(undefined4 *)(lVar7 + 0x648) = uVar14;
  *(undefined4 *)(lVar7 + 0x64c) = uVar13;
  *(undefined4 *)(lVar7 + 0x650) = uVar15;
  return;
}

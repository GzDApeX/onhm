// ==== LoadFromCreatePacket @ 10011c638 ====

/* Item::LoadFromCreatePacket(INetPacket&) */

void Item::LoadFromCreatePacket(INetPacket *param_1)

{
  uint uVar1;
  Item *this;
  int iVar2;
  INetPacket *in_x1;
  int in_w2;
  ulong uVar3;
  ulong uVar4;
  ulong uVar5;
  long lVar6;
  long lVar7;
  INetPacket *pIVar8;
  ulong uVar9;
  undefined8 local_38;
  undefined8 uStack_30;
  undefined8 local_28;
  
  *(undefined8 *)(param_1 + 0xec) = 0;
  *(undefined8 *)(param_1 + 0xe4) = 0;
  *(undefined8 *)(param_1 + 0xdc) = 0;
  *(undefined8 *)(param_1 + 0xd4) = 0;
  *(undefined8 *)(param_1 + 0xcc) = 0;
  *(undefined8 *)(param_1 + 0xc4) = 0;
  uVar3 = *(ulong *)(in_x1 + 0x18);
  uVar5 = uVar3 + 4;
  uVar4 = *(ulong *)(in_x1 + 0x28);
  if (uVar5 <= uVar4) {
    *(undefined4 *)(param_1 + 0x20) = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar3);
    lVar6 = *(long *)(in_x1 + 0x18);
    uVar3 = lVar6 + 4;
    *(ulong *)(in_x1 + 0x18) = uVar3;
    uVar4 = *(ulong *)(in_x1 + 0x28);
    uVar5 = lVar6 + 8;
  }
  if (uVar4 < uVar5) {
    this = (Item *)0x0;
    uVar9 = uVar5;
    if (uVar4 < uVar5) goto LAB_10011c6d8;
LAB_10011c6ac:
    iVar2 = *(int *)(*(long *)(in_x1 + 0x10) + uVar3);
    *(ulong *)(in_x1 + 0x18) = uVar9;
  }
  else {
    this = (Item *)(ulong)*(uint *)(*(long *)(in_x1 + 0x10) + uVar3);
    *(ulong *)(in_x1 + 0x18) = uVar5;
    uVar9 = uVar5 + 4;
    uVar3 = uVar5;
    if (uVar9 <= uVar4) goto LAB_10011c6ac;
LAB_10011c6d8:
    iVar2 = 0;
  }
  *(int *)(param_1 + 0x50) = (int)this;
  *(int *)(param_1 + 0x54) = iVar2;
  GetNameWithPrefix(this,iVar2,in_w2);
  if ((char)param_1[0x4f] < '\0') {
    operator_delete(*(void **)(param_1 + 0x38));
  }
  *(undefined8 *)(param_1 + 0x40) = uStack_30;
  *(undefined8 *)(param_1 + 0x38) = local_38;
  *(undefined8 *)(param_1 + 0x48) = local_28;
  lVar6 = *(long *)(in_x1 + 0x18);
  uVar5 = lVar6 + 4;
  uVar3 = *(ulong *)(in_x1 + 0x28);
  if (uVar3 < uVar5) {
    if (uVar5 <= uVar3) goto LAB_10011c814;
LAB_10011c724:
    if (uVar5 <= uVar3) goto LAB_10011c83c;
LAB_10011c72c:
    if (uVar5 <= uVar3) goto LAB_10011c864;
LAB_10011c734:
    if (uVar5 <= uVar3) goto LAB_10011c73c;
  }
  else {
    *(undefined4 *)(param_1 + 0x24) = *(undefined4 *)(*(long *)(in_x1 + 0x10) + lVar6);
    lVar7 = *(long *)(in_x1 + 0x18);
    lVar6 = lVar7 + 4;
    *(long *)(in_x1 + 0x18) = lVar6;
    uVar3 = *(ulong *)(in_x1 + 0x28);
    uVar5 = lVar7 + 8;
    if (uVar3 < uVar5) goto LAB_10011c724;
LAB_10011c814:
    *(undefined4 *)(param_1 + 0x28) = *(undefined4 *)(*(long *)(in_x1 + 0x10) + lVar6);
    lVar7 = *(long *)(in_x1 + 0x18);
    lVar6 = lVar7 + 4;
    *(long *)(in_x1 + 0x18) = lVar6;
    uVar3 = *(ulong *)(in_x1 + 0x28);
    uVar5 = lVar7 + 8;
    if (uVar3 < uVar5) goto LAB_10011c72c;
LAB_10011c83c:
    *(undefined4 *)(param_1 + 0x2c) = *(undefined4 *)(*(long *)(in_x1 + 0x10) + lVar6);
    lVar7 = *(long *)(in_x1 + 0x18);
    lVar6 = lVar7 + 4;
    *(long *)(in_x1 + 0x18) = lVar6;
    uVar3 = *(ulong *)(in_x1 + 0x28);
    uVar5 = lVar7 + 8;
    if (uVar3 < uVar5) goto LAB_10011c734;
LAB_10011c864:
    *(undefined4 *)(param_1 + 0x30) = *(undefined4 *)(*(long *)(in_x1 + 0x10) + lVar6);
    lVar7 = *(long *)(in_x1 + 0x18);
    lVar6 = lVar7 + 4;
    *(long *)(in_x1 + 0x18) = lVar6;
    if (lVar7 + 8U <= *(ulong *)(in_x1 + 0x28)) {
LAB_10011c73c:
      *(undefined4 *)(param_1 + 0x34) = *(undefined4 *)(*(long *)(in_x1 + 0x10) + lVar6);
      *(long *)(in_x1 + 0x18) = *(long *)(in_x1 + 0x18) + 4;
    }
  }
  Object::SetU32Value((Object *)param_1,3,in_x1);
  Object::SetU32Value((Object *)param_1,4,in_x1);
  Object::SetU32Value((Object *)param_1,5,in_x1);
  Object::SetU32Value((Object *)param_1,6,in_x1);
  Object::SetU32Value((Object *)param_1,7,in_x1);
  lVar6 = *(long *)(in_x1 + 0x18);
  uVar5 = lVar6 + 4;
  uVar3 = *(ulong *)(in_x1 + 0x28);
  if (uVar5 <= uVar3) {
    *(undefined4 *)(param_1 + 0xa4) = *(undefined4 *)(*(long *)(in_x1 + 0x10) + lVar6);
    lVar7 = *(long *)(in_x1 + 0x18);
    lVar6 = lVar7 + 4;
    *(long *)(in_x1 + 0x18) = lVar6;
    uVar3 = *(ulong *)(in_x1 + 0x28);
    uVar5 = lVar7 + 8;
  }
  if (uVar3 < uVar5) {
    uVar1 = *(uint *)(param_1 + 0x58);
  }
  else {
    uVar1 = *(uint *)(*(long *)(in_x1 + 0x10) + lVar6);
    *(uint *)(param_1 + 0x58) = uVar1;
    lVar6 = *(long *)(in_x1 + 0x18) + 4;
    *(long *)(in_x1 + 0x18) = lVar6;
  }
  if (uVar1 != 0) {
    uVar5 = (ulong)uVar1;
    pIVar8 = param_1 + 0x60;
    do {
      uVar3 = lVar6 + 4;
      uVar4 = *(ulong *)(in_x1 + 0x28);
      if (uVar3 <= uVar4) {
        *(undefined4 *)(pIVar8 + -4) = *(undefined4 *)(*(long *)(in_x1 + 0x10) + lVar6);
        lVar7 = *(long *)(in_x1 + 0x18);
        lVar6 = lVar7 + 4;
        *(long *)(in_x1 + 0x18) = lVar6;
        uVar4 = *(ulong *)(in_x1 + 0x28);
        uVar3 = lVar7 + 8;
      }
      if (uVar3 <= uVar4) {
        *(undefined4 *)pIVar8 = *(undefined4 *)(*(long *)(in_x1 + 0x10) + lVar6);
        lVar6 = *(long *)(in_x1 + 0x18) + 4;
        *(long *)(in_x1 + 0x18) = lVar6;
      }
      pIVar8 = pIVar8 + 8;
      uVar5 = uVar5 - 1;
    } while (uVar5 != 0);
  }
  uVar5 = lVar6 + 4;
  uVar3 = *(ulong *)(in_x1 + 0x28);
  if (uVar3 < uVar5) {
    if (uVar5 <= uVar3) goto LAB_10011c9a8;
LAB_10011c930:
    if (uVar5 <= uVar3) goto LAB_10011c9d0;
LAB_10011c938:
    if (uVar5 <= uVar3) goto LAB_10011c9f8;
LAB_10011c940:
    if (uVar5 <= uVar3) goto LAB_10011ca20;
LAB_10011c948:
    if (uVar3 < uVar5) {
LAB_10011c950:
      if (uVar3 < uVar5) {
        return;
      }
      goto LAB_10011c958;
    }
  }
  else {
    *(undefined4 *)(param_1 + 0xa8) = *(undefined4 *)(*(long *)(in_x1 + 0x10) + lVar6);
    lVar7 = *(long *)(in_x1 + 0x18);
    lVar6 = lVar7 + 4;
    *(long *)(in_x1 + 0x18) = lVar6;
    uVar3 = *(ulong *)(in_x1 + 0x28);
    uVar5 = lVar7 + 8;
    if (uVar3 < uVar5) goto LAB_10011c930;
LAB_10011c9a8:
    *(undefined4 *)(param_1 + 0xac) = *(undefined4 *)(*(long *)(in_x1 + 0x10) + lVar6);
    lVar7 = *(long *)(in_x1 + 0x18);
    lVar6 = lVar7 + 4;
    *(long *)(in_x1 + 0x18) = lVar6;
    uVar3 = *(ulong *)(in_x1 + 0x28);
    uVar5 = lVar7 + 8;
    if (uVar3 < uVar5) goto LAB_10011c938;
LAB_10011c9d0:
    *(undefined4 *)(param_1 + 0xb8) = *(undefined4 *)(*(long *)(in_x1 + 0x10) + lVar6);
    lVar7 = *(long *)(in_x1 + 0x18);
    lVar6 = lVar7 + 4;
    *(long *)(in_x1 + 0x18) = lVar6;
    uVar3 = *(ulong *)(in_x1 + 0x28);
    uVar5 = lVar7 + 8;
    if (uVar3 < uVar5) goto LAB_10011c940;
LAB_10011c9f8:
    *(undefined4 *)(param_1 + 0xb0) = *(undefined4 *)(*(long *)(in_x1 + 0x10) + lVar6);
    lVar7 = *(long *)(in_x1 + 0x18);
    lVar6 = lVar7 + 4;
    *(long *)(in_x1 + 0x18) = lVar6;
    uVar3 = *(ulong *)(in_x1 + 0x28);
    uVar5 = lVar7 + 8;
    if (uVar3 < uVar5) goto LAB_10011c948;
LAB_10011ca20:
    *(undefined4 *)(param_1 + 0xbc) = *(undefined4 *)(*(long *)(in_x1 + 0x10) + lVar6);
    lVar7 = *(long *)(in_x1 + 0x18);
    lVar6 = lVar7 + 4;
    *(long *)(in_x1 + 0x18) = lVar6;
    uVar3 = *(ulong *)(in_x1 + 0x28);
    uVar5 = lVar7 + 8;
    if (uVar3 < uVar5) goto LAB_10011c950;
  }
  *(undefined4 *)(param_1 + 0xb4) = *(undefined4 *)(*(long *)(in_x1 + 0x10) + lVar6);
  lVar7 = *(long *)(in_x1 + 0x18);
  lVar6 = lVar7 + 4;
  *(long *)(in_x1 + 0x18) = lVar6;
  if (*(ulong *)(in_x1 + 0x28) < lVar7 + 8U) {
    return;
  }
LAB_10011c958:
  *(undefined4 *)(param_1 + 0xc0) = *(undefined4 *)(*(long *)(in_x1 + 0x10) + lVar6);
  *(long *)(in_x1 + 0x18) = *(long *)(in_x1 + 0x18) + 4;
  return;
}

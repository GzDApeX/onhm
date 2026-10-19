// ==== LoadFromCreatePacket @ 100145c68 ====

/* StaticObject::LoadFromCreatePacket(INetPacket&) */

void StaticObject::LoadFromCreatePacket(INetPacket *param_1)

{
  ulong uVar1;
  int iVar2;
  CTableCache *pCVar3;
  INetPacket *in_x1;
  ulong uVar4;
  ulong uVar5;
  long lVar6;
  ulong uVar7;
  undefined4 in_s1;
  undefined4 in_s2;
  undefined4 local_2c;
  undefined4 uStack_28;
  undefined4 local_24;
  
  local_2c = LocatableObject::LoadFromCreatePacket((LocatableObject *)param_1,in_x1);
  uVar4 = *(ulong *)(in_x1 + 0x18);
  uVar7 = uVar4 + 4;
  uVar5 = *(ulong *)(in_x1 + 0x28);
  if (uVar5 < uVar7) {
    if (uVar5 < uVar7) goto LAB_100145ca0;
LAB_100145d5c:
    *(undefined4 *)(param_1 + 0x640) = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar4);
    lVar6 = *(long *)(in_x1 + 0x18);
    uVar4 = lVar6 + 4;
    *(ulong *)(in_x1 + 0x18) = uVar4;
    uVar5 = *(ulong *)(in_x1 + 0x28);
    uVar7 = lVar6 + 8;
    if (uVar7 <= uVar5) goto LAB_100145d84;
LAB_100145ca8:
    if (uVar7 <= uVar5) {
LAB_100145cb0:
      *(undefined4 *)(param_1 + 0x650) = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar4);
      uVar4 = *(long *)(in_x1 + 0x18) + 4;
      *(ulong *)(in_x1 + 0x18) = uVar4;
      uVar5 = *(ulong *)(in_x1 + 0x28);
    }
  }
  else {
    *(undefined4 *)(param_1 + 0x654) = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar4);
    lVar6 = *(long *)(in_x1 + 0x18);
    uVar4 = lVar6 + 4;
    *(ulong *)(in_x1 + 0x18) = uVar4;
    uVar5 = *(ulong *)(in_x1 + 0x28);
    uVar7 = lVar6 + 8;
    if (uVar7 <= uVar5) goto LAB_100145d5c;
LAB_100145ca0:
    if (uVar5 < uVar7) goto LAB_100145ca8;
LAB_100145d84:
    *(undefined4 *)(param_1 + 0x64c) = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar4);
    lVar6 = *(long *)(in_x1 + 0x18);
    uVar4 = lVar6 + 4;
    *(ulong *)(in_x1 + 0x18) = uVar4;
    uVar5 = *(ulong *)(in_x1 + 0x28);
    if (lVar6 + 8U <= uVar5) goto LAB_100145cb0;
  }
  if (uVar4 + 1 <= uVar5) {
    param_1[0x67c] = *(INetPacket *)(*(long *)(in_x1 + 0x10) + uVar4);
    uVar4 = *(long *)(in_x1 + 0x18) + 1;
    *(ulong *)(in_x1 + 0x18) = uVar4;
    uVar5 = *(ulong *)(in_x1 + 0x28);
  }
  uVar7 = uVar4 + 4;
  if (uVar7 <= uVar5) {
    *(undefined4 *)(param_1 + 0x680) = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar4);
    lVar6 = *(long *)(in_x1 + 0x18);
    uVar4 = lVar6 + 4;
    *(ulong *)(in_x1 + 0x18) = uVar4;
    uVar5 = *(ulong *)(in_x1 + 0x28);
    uVar7 = lVar6 + 8;
  }
  if (uVar5 < uVar7) {
    iVar2 = *(int *)(param_1 + 0x684);
  }
  else {
    iVar2 = *(int *)(*(long *)(in_x1 + 0x10) + uVar4);
    *(int *)(param_1 + 0x684) = iVar2;
    uVar4 = *(long *)(in_x1 + 0x18) + 4;
    *(ulong *)(in_x1 + 0x18) = uVar4;
  }
  if (iVar2 == 0) {
    *(undefined4 *)(param_1 + 0x684) = 200;
  }
  uVar7 = uVar4 + 4;
  uVar5 = *(ulong *)(in_x1 + 0x28);
  if (uVar5 < uVar7) {
    if (uVar5 < uVar7) goto LAB_100145dec;
LAB_100145e98:
    *(undefined4 *)(*(long *)(param_1 + 0x18) + 4) =
         *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar4);
    lVar6 = *(long *)(in_x1 + 0x18);
    uVar4 = lVar6 + 4;
    *(ulong *)(in_x1 + 0x18) = uVar4;
    uVar5 = *(ulong *)(in_x1 + 0x28);
    if (uVar5 < lVar6 + 8U) goto LAB_100145e10;
  }
  else {
    *(undefined4 *)(param_1 + 0x688) = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar4);
    lVar6 = *(long *)(in_x1 + 0x18);
    uVar4 = lVar6 + 4;
    *(ulong *)(in_x1 + 0x18) = uVar4;
    uVar5 = *(ulong *)(in_x1 + 0x28);
    uVar7 = lVar6 + 8;
    if (uVar7 <= uVar5) goto LAB_100145e98;
LAB_100145dec:
    if (uVar5 < uVar7) goto LAB_100145e10;
  }
  *(undefined4 *)(param_1 + 0x644) = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar4);
  uVar4 = *(long *)(in_x1 + 0x18) + 4;
  *(ulong *)(in_x1 + 0x18) = uVar4;
  uVar5 = *(ulong *)(in_x1 + 0x28);
LAB_100145e10:
  if (uVar4 + 1 <= uVar5) {
    param_1[0x649] = *(INetPacket *)(*(long *)(in_x1 + 0x10) + uVar4);
    uVar4 = *(long *)(in_x1 + 0x18) + 1;
    *(ulong *)(in_x1 + 0x18) = uVar4;
    uVar5 = *(ulong *)(in_x1 + 0x28);
  }
  uVar7 = uVar4 + 4;
  if (uVar7 <= uVar5) {
    local_2c = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar4);
    *(ulong *)(in_x1 + 0x18) = uVar7;
    uVar1 = uVar4 + 8;
    uVar4 = uVar7;
    uVar7 = uVar1;
  }
  uVar1 = uVar7;
  uStack_28 = in_s1;
  if (uVar7 <= uVar5) {
    uStack_28 = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar4);
    *(ulong *)(in_x1 + 0x18) = uVar7;
    uVar1 = uVar7 + 4;
    uVar4 = uVar7;
  }
  if (uVar1 <= uVar5) {
    in_s2 = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar4);
    *(ulong *)(in_x1 + 0x18) = uVar1;
  }
  local_24 = in_s2;
  (**(code **)(*(long *)param_1 + 0x348))(param_1,&local_2c);
  pCVar3 = DatabaseMgr::GetTable<StaticObjectPrototype>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
  lVar6 = (**(code **)(*(long *)pCVar3 + 0x38))(pCVar3,*(undefined4 *)(param_1 + 0x654));
  if (lVar6 != 0) {
    *(long *)(param_1 + 0x630) = lVar6;
  }
  return;
}

// ==== CreateItemByPacket @ 1001212e8 ====

/* ItemStorage::CreateItemByPacket(INetPacket&) */

Item * __thiscall ItemStorage::CreateItemByPacket(ItemStorage *this,INetPacket *param_1)

{
  Item *this_00;
  long lVar1;
  Hero *pHVar2;
  
  this_00 = operator_new(0x100);
  Item::Item(this_00);
  (**(code **)(*(long *)this_00 + 0x18))(this_00,param_1);
  lVar1 = Item::GetProto(this_00);
  if (lVar1 == 0) {
    (**(code **)(*(long *)this_00 + 8))(this_00);
    this_00 = (Item *)0x0;
  }
  else {
    lVar1 = Item::GetProto(this_00);
    if (*(int *)(lVar1 + 0xe8) != 0) {
      pHVar2 = *(Hero **)(this + 8);
      lVar1 = Item::GetProto(this_00);
      Hero::LoadSpellProto(pHVar2,*(uint *)(lVar1 + 0xe8));
    }
    lVar1 = Item::GetProto(this_00);
    if (*(int *)(lVar1 + 0x100) != 0) {
      pHVar2 = *(Hero **)(this + 8);
      lVar1 = Item::GetProto(this_00);
      Hero::LoadSpellProto(pHVar2,*(uint *)(lVar1 + 0x100));
    }
  }
  return this_00;
}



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



// ==== AddItemToSlot @ 100120e94 ====

/* ItemStorage::AddItemToSlot(Item*, int) */

undefined8 __thiscall ItemStorage::AddItemToSlot(ItemStorage *this,Item *param_1,int param_2)

{
  if ((uint)param_2 < 0x1d1) {
    if (*(long *)(this + (ulong)(uint)param_2 * 8 + 0x70) != 0) {
      if (param_1 != (Item *)0x0) {
        (**(code **)(*(long *)param_1 + 8))(param_1);
      }
      return 0x6002;
    }
    *(Item **)(this + (ulong)(uint)param_2 * 8 + 0x70) = param_1;
    *(int *)(param_1 + 0x20) = param_2;
  }
  IGM::RefreshItemDlg(*(IGM **)(*(long *)PTR_s_instance_100f7db88 + 0x178));
  return 0x6000;
}



// ==== LoadFromCreatePacket @ 100121498 ====

/* ItemStorage::LoadFromCreatePacket(INetPacket&) */

void __thiscall ItemStorage::LoadFromCreatePacket(ItemStorage *this,INetPacket *param_1)

{
  uint uVar1;
  int iVar2;
  long *plVar3;
  long lVar4;
  ulong uVar5;
  long lVar6;
  ulong uVar7;
  long unaff_x23;
  
  CleanStorage(this);
  lVar4 = *(long *)(param_1 + 0x18);
  uVar7 = lVar4 + 4;
  uVar5 = *(ulong *)(param_1 + 0x28);
  if (uVar5 < uVar7) {
    if (uVar7 <= uVar5) goto LAB_100121518;
LAB_1001214d4:
    if (uVar7 <= uVar5) goto LAB_100121540;
LAB_1001214dc:
    if (uVar7 <= uVar5) goto LAB_100121568;
LAB_1001214e4:
    if (uVar5 < uVar7) goto LAB_10012160c;
  }
  else {
    *(undefined4 *)(this + 0xef8) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar4);
    lVar6 = *(long *)(param_1 + 0x18);
    lVar4 = lVar6 + 4;
    *(long *)(param_1 + 0x18) = lVar4;
    uVar5 = *(ulong *)(param_1 + 0x28);
    uVar7 = lVar6 + 8;
    if (uVar5 < uVar7) goto LAB_1001214d4;
LAB_100121518:
    *(undefined4 *)(this + 0xefc) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar4);
    lVar6 = *(long *)(param_1 + 0x18);
    lVar4 = lVar6 + 4;
    *(long *)(param_1 + 0x18) = lVar4;
    uVar5 = *(ulong *)(param_1 + 0x28);
    uVar7 = lVar6 + 8;
    if (uVar5 < uVar7) goto LAB_1001214dc;
LAB_100121540:
    *(undefined4 *)(this + 0xf00) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar4);
    lVar6 = *(long *)(param_1 + 0x18);
    lVar4 = lVar6 + 4;
    *(long *)(param_1 + 0x18) = lVar4;
    uVar5 = *(ulong *)(param_1 + 0x28);
    uVar7 = lVar6 + 8;
    if (uVar5 < uVar7) goto LAB_1001214e4;
LAB_100121568:
    *(undefined4 *)(this + 0xf04) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar4);
    lVar6 = *(long *)(param_1 + 0x18);
    lVar4 = lVar6 + 4;
    *(long *)(param_1 + 0x18) = lVar4;
    uVar7 = lVar6 + 8;
    if (*(ulong *)(param_1 + 0x28) < uVar7) goto LAB_10012160c;
  }
  iVar2 = *(int *)(*(long *)(param_1 + 0x10) + lVar4);
  *(ulong *)(param_1 + 0x18) = uVar7;
  for (; iVar2 != 0; iVar2 = iVar2 + -1) {
    uVar7 = *(long *)(param_1 + 0x18) + 8;
    if (uVar7 <= *(ulong *)(param_1 + 0x28)) {
      unaff_x23 = *(long *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
      *(ulong *)(param_1 + 0x18) = uVar7;
    }
    plVar3 = (long *)CreateItemByPacket(this,param_1);
    if (plVar3 != (long *)0x0) {
      plVar3[1] = unaff_x23;
      uVar1 = *(uint *)(plVar3 + 4);
      if (uVar1 < 0x1d1) {
        if (*(long *)(this + (ulong)uVar1 * 8 + 0x70) == 0) {
          *(long **)(this + (ulong)uVar1 * 8 + 0x70) = plVar3;
        }
        else {
          (**(code **)(*plVar3 + 8))();
        }
      }
    }
  }
LAB_10012160c:
  (**(code **)(**(long **)(this + 8) + 0x3b8))();
                    /* WARNING: Could not recover jumptable at 0x000100121638. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(**(long **)(this + 8) + 0x3b0))();
  return;
}




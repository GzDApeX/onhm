// ==== HandleSocialUpdate @ 10005ecf8 ====

/* CGameSession::HandleSocialUpdate(INetPacket&) */

void __thiscall CGameSession::HandleSocialUpdate(CGameSession *this,INetPacket *param_1)

{
  int iVar1;
  undefined8 uVar2;
  void *pvVar3;
  uint uVar4;
  ulong uVar5;
  long lVar6;
  DlgFriendList *this_00;
  ulong uVar7;
  int unaff_w23;
  ulong unaff_x24;
  ulong uVar8;
  undefined8 local_e0;
  void *pvStack_d8;
  undefined8 uStack_d0;
  long lStack_c8;
  byte local_c0;
  int local_bc;
  uint uStack_b8;
  undefined4 uStack_b4;
  undefined4 uStack_b0;
  undefined4 uStack_ac;
  undefined4 uStack_a8;
  undefined8 uStack_a4;
  undefined2 local_9c;
  void *local_98;
  undefined8 uStack_90;
  long local_88;
  void *local_78;
  undefined8 uStack_70;
  long local_68;
  
  if (*(Hero **)(this + 0x5c0) == (Hero *)0x0) {
    return;
  }
  Hero::SocialClear(*(Hero **)(this + 0x5c0),true);
  Hero::SocialClear(*(Hero **)(this + 0x5c0),false);
  uStack_70 = 0;
  uVar5 = *(ulong *)(param_1 + 0x18);
  uVar7 = uVar5 + 4;
  uVar8 = *(ulong *)(param_1 + 0x28);
  if (uVar7 <= uVar8) {
    unaff_w23 = *(int *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar7;
    uVar5 = uVar7;
  }
  uVar7 = uVar5 + 2;
  if (uVar8 < uVar7) {
    local_78 = (void *)0x0;
    local_68 = 0;
    uVar7 = uVar5;
  }
  else {
    uVar5 = (ulong)*(ushort *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar7;
    local_78 = (void *)0x0;
    local_68 = 0;
    if ((uVar5 != 0) && (uVar5 <= uVar8 - uVar7)) {
      pvVar3 = operator_new__(uVar5);
      unaff_x24 = uVar7 + uVar5;
      if (unaff_x24 <= uVar8) {
        _memcpy(pvVar3,(void *)(*(long *)(param_1 + 0x10) + uVar7),uVar5);
        *(ulong *)(param_1 + 0x18) = unaff_x24;
      }
      std::string::append((char *)&local_78,(ulong)pvVar3);
      operator_delete__(pvVar3);
      uVar7 = *(ulong *)(param_1 + 0x18);
      uVar8 = *(ulong *)(param_1 + 0x28);
    }
  }
  uVar5 = uVar7 + 4;
  if (uVar5 <= uVar8) {
    uVar4 = *(uint *)(*(long *)(param_1 + 0x10) + uVar7);
    unaff_x24 = (ulong)uVar4;
    *(ulong *)(param_1 + 0x18) = uVar5;
    if (uVar4 == 0) goto LAB_10005f0a4;
  }
  do {
    local_98 = (void *)0x0;
    uStack_90 = 0;
    local_88 = 0;
    local_e0 = 0;
    uStack_d0 = 0;
    local_c0 = 0;
    uStack_b4 = 0;
    uStack_b0 = 0;
    local_bc = 0;
    uStack_b8 = 0;
    uStack_a4 = 0;
    uStack_ac = 0;
    uStack_a8 = 0;
    local_9c = 0;
    uVar5 = *(ulong *)(param_1 + 0x18);
    uVar7 = uVar5 + 8;
    uVar8 = *(ulong *)(param_1 + 0x28);
    if (uVar7 <= uVar8) {
      local_e0 = *(undefined8 *)(*(long *)(param_1 + 0x10) + uVar5);
      *(ulong *)(param_1 + 0x18) = uVar7;
      uVar5 = uVar7;
    }
    uVar7 = uVar5 + 2;
    if (uVar8 < uVar7) {
      pvStack_d8 = (void *)0x0;
      lStack_c8 = 0;
      uVar7 = uVar5;
    }
    else {
      uVar5 = (ulong)*(ushort *)(*(long *)(param_1 + 0x10) + uVar5);
      *(ulong *)(param_1 + 0x18) = uVar7;
      pvStack_d8 = (void *)0x0;
      lStack_c8 = 0;
      if ((uVar5 != 0) && (uVar5 <= uVar8 - uVar7)) {
        pvVar3 = operator_new__(uVar5);
        uVar7 = *(long *)(param_1 + 0x18) + uVar5;
        if (uVar7 <= *(ulong *)(param_1 + 0x28)) {
          _memcpy(pvVar3,(void *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),uVar5);
          *(ulong *)(param_1 + 0x18) = uVar7;
        }
        std::string::append((char *)&pvStack_d8,(ulong)pvVar3);
        operator_delete__(pvVar3);
        uVar7 = *(ulong *)(param_1 + 0x18);
        uVar8 = *(ulong *)(param_1 + 0x28);
      }
    }
    uVar5 = uVar7 + 1;
    if (uVar5 <= uVar8) {
      local_c0 = *(byte *)(*(long *)(param_1 + 0x10) + uVar7);
      *(ulong *)(param_1 + 0x18) = uVar5;
      uVar7 = uVar5;
    }
    if ((local_c0 & 1) != 0) {
      uVar5 = uVar7 + 4;
      if (uVar5 <= uVar8) {
        local_bc = *(int *)(*(long *)(param_1 + 0x10) + uVar7);
        *(ulong *)(param_1 + 0x18) = uVar5;
        uVar7 = uVar5;
      }
      if (uVar8 < uVar7 + 2) {
        uVar4 = 0;
        if (uStack_a4._3_1_ < '\0') goto LAB_10005ef90;
LAB_10005ef6c:
        uStack_b8 = uStack_b8 & 0xffffff00;
        uStack_a4._0_4_ = (uint)(uint3)uStack_a4;
        uVar2 = uStack_a4;
      }
      else {
        uVar4 = (uint)*(ushort *)(*(long *)(param_1 + 0x10) + uVar7);
        *(ulong *)(param_1 + 0x18) = uVar7 + 2;
        if (-1 < uStack_a4._3_1_) goto LAB_10005ef6c;
LAB_10005ef90:
        *(undefined1 *)CONCAT44(uStack_b4,uStack_b8) = 0;
        uStack_b0 = 0;
        uStack_ac = 0;
        uVar2 = uStack_a4;
      }
      uStack_a4 = uVar2;
      if ((uVar4 != 0) &&
         (uVar7 = (ulong)uVar4,
         uVar7 <= (ulong)(*(long *)(param_1 + 0x28) - *(long *)(param_1 + 0x18)))) {
        uStack_a4._3_1_ = (char)((ulong)uVar2 >> 0x18);
        if (uStack_a4._3_1_ < '\0') {
          *(undefined1 *)CONCAT44(uStack_b4,uStack_b8) = 0;
          uStack_b0 = 0;
          uStack_ac = 0;
        }
        else {
          uStack_b8 = uStack_b8 & 0xffffff00;
          uStack_a4._4_4_ = (undefined4)((ulong)uVar2 >> 0x20);
          uStack_a4._0_3_ = (uint3)uVar2;
          uStack_a4._0_4_ = (uint)(uint3)uStack_a4;
        }
        pvVar3 = operator_new__(uVar7);
        uVar5 = *(long *)(param_1 + 0x18) + uVar7;
        if (uVar5 <= *(ulong *)(param_1 + 0x28)) {
          _memcpy(pvVar3,(void *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),uVar7);
          *(ulong *)(param_1 + 0x18) = uVar5;
        }
        std::string::append((char *)&uStack_b8,(ulong)pvVar3);
        operator_delete__(pvVar3);
      }
      if (local_bc == unaff_w23) {
        uStack_a4._0_5_ = CONCAT14(1,(uint)uStack_a4);
        DlgFriendList::tag_ItemData::LoadExtendDataFromPacket((tag_ItemData *)&local_e0,param_1);
      }
    }
    Hero::SocialAddPlayer(*(Hero **)(this + 0x5c0),(tag_ItemData *)&local_e0,true);
    if (local_88 < 0) {
      operator_delete(local_98);
    }
    else {
    }
    if (uStack_a4._3_1_ < '\0') {
      operator_delete((void *)CONCAT44(uStack_b4,uStack_b8));
    }
    if (lStack_c8 < 0) {
      operator_delete(pvStack_d8);
    }
    uVar4 = (int)unaff_x24 - 1;
    unaff_x24 = (ulong)uVar4;
  } while (uVar4 != 0);
  uVar5 = *(ulong *)(param_1 + 0x18);
  uVar8 = *(ulong *)(param_1 + 0x28);
LAB_10005f0a4:
  if (uVar5 + 4 <= uVar8) {
    iVar1 = *(int *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar5 + 4;
    for (; iVar1 != 0; iVar1 = iVar1 + -1) {
      local_98 = (void *)0x0;
      uStack_90 = 0;
      local_88 = 0;
      local_e0 = 0;
      uStack_d0 = 0;
      local_c0 = 0;
      uStack_b4 = 0;
      uStack_b0 = 0;
      local_bc = 0;
      uStack_b8 = 0;
      uStack_a4 = 0;
      uStack_ac = 0;
      uStack_a8 = 0;
      local_9c = 0;
      uVar5 = *(ulong *)(param_1 + 0x18);
      uVar7 = uVar5 + 8;
      uVar8 = *(ulong *)(param_1 + 0x28);
      if (uVar7 <= uVar8) {
        local_e0 = *(undefined8 *)(*(long *)(param_1 + 0x10) + uVar5);
        *(ulong *)(param_1 + 0x18) = uVar7;
        uVar5 = uVar7;
      }
      uVar7 = uVar5 + 2;
      if (uVar8 < uVar7) {
        pvStack_d8 = (void *)0x0;
        lStack_c8 = 0;
      }
      else {
        uVar5 = (ulong)*(ushort *)(*(long *)(param_1 + 0x10) + uVar5);
        *(ulong *)(param_1 + 0x18) = uVar7;
        pvStack_d8 = (void *)0x0;
        lStack_c8 = 0;
        if ((uVar5 != 0) && (uVar5 <= uVar8 - uVar7)) {
          pvVar3 = operator_new__(uVar5);
          uVar7 = *(long *)(param_1 + 0x18) + uVar5;
          if (uVar7 <= *(ulong *)(param_1 + 0x28)) {
            _memcpy(pvVar3,(void *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),uVar5);
            *(ulong *)(param_1 + 0x18) = uVar7;
          }
          std::string::append((char *)&pvStack_d8,(ulong)pvVar3);
          operator_delete__(pvVar3);
        }
      }
      uStack_a4._0_6_ = CONCAT15(1,(undefined5)uStack_a4);
      Hero::SocialAddPlayer(*(Hero **)(this + 0x5c0),(tag_ItemData *)&local_e0,false);
      if (local_88 < 0) {
        operator_delete(local_98);
      }
      else {
      }
      if (uStack_a4._3_1_ < '\0') {
        operator_delete((void *)CONCAT44(uStack_b4,uStack_b8));
      }
      if (lStack_c8 < 0) {
        operator_delete(pvStack_d8);
      }
    }
  }
  lVar6 = *(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178);
  if (((lVar6 != 0) && (*(char *)(lVar6 + 0x7fc) == '\x01')) &&
     (this_00 = *(DlgFriendList **)(lVar6 + 0x410), this_00 != (DlgFriendList *)0x0)) {
    DlgFriendList::UpdateSocialInfo(this_00);
    DlgFriendList::UpdateItem(this_00);
  }
  if (local_68 < 0) {
    operator_delete(local_78);
  }
  return;
}

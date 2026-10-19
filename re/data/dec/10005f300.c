// ==== HandleSocialPlayerOnlineStatus @ 10005f300 ====

/* CGameSession::HandleSocialPlayerOnlineStatus(INetPacket&) */

void __thiscall CGameSession::HandleSocialPlayerOnlineStatus(CGameSession *this,INetPacket *param_1)

{
  char cVar1;
  undefined8 uVar2;
  void *pvVar3;
  uint uVar4;
  long lVar5;
  ulong uVar6;
  DlgFriendList *this_00;
  ulong uVar7;
  int iVar8;
  ulong uVar9;
  ulong uVar10;
  void *local_c8;
  undefined8 uStack_c0;
  long local_b8;
  undefined8 local_b0;
  void *pvStack_a8;
  undefined8 uStack_a0;
  long lStack_98;
  byte local_90;
  int local_8c;
  uint uStack_88;
  undefined4 uStack_84;
  undefined4 uStack_80;
  undefined4 uStack_7c;
  undefined4 uStack_78;
  undefined8 uStack_74;
  undefined2 local_6c;
  void *local_68;
  undefined8 uStack_60;
  long local_58;
  
  local_68 = (void *)0x0;
  uStack_60 = 0;
  local_58 = 0;
  local_b0 = 0;
  uStack_a0 = 0;
  local_90 = 0;
  uStack_84 = 0;
  uStack_80 = 0;
  local_8c = 0;
  uStack_88 = 0;
  uStack_74 = 0;
  uStack_7c = 0;
  uStack_78 = 0;
  local_6c = 0;
  uVar6 = *(ulong *)(param_1 + 0x18);
  uVar7 = uVar6 + 8;
  uVar9 = *(ulong *)(param_1 + 0x28);
  if (uVar7 <= uVar9) {
    local_b0 = *(undefined8 *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar7;
    uVar6 = uVar7;
  }
  uVar7 = uVar6 + 1;
  if (uVar9 < uVar7) {
    uVar10 = uVar6 + 2;
    if (uVar9 < uVar10) {
      pvStack_a8 = (void *)0x0;
      lStack_98 = 0;
      local_c8 = (void *)0x0;
      uStack_c0 = 0;
      local_b8 = 0;
      goto LAB_10005f62c;
    }
LAB_10005f3dc:
    uVar7 = (ulong)*(ushort *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar10;
    pvStack_a8 = (void *)0x0;
    lStack_98 = 0;
    if ((uVar7 != 0) && (uVar7 <= uVar9 - uVar10)) {
      pvStack_a8 = (void *)0x0;
      pvVar3 = operator_new__(uVar7);
      if (uVar10 + uVar7 <= uVar9) {
        _memcpy(pvVar3,(void *)(*(long *)(param_1 + 0x10) + uVar10),uVar7);
        *(ulong *)(param_1 + 0x18) = uVar10 + uVar7;
      }
      std::string::append((char *)((ulong)&local_b0 | 8),(ulong)pvVar3);
      operator_delete__(pvVar3);
    }
  }
  else {
    local_90 = *(byte *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar7;
    uVar10 = uVar6 + 3;
    uVar6 = uVar7;
    if (uVar10 <= uVar9) goto LAB_10005f3dc;
    pvStack_a8 = (void *)0x0;
    lStack_98 = 0;
  }
  local_c8 = (void *)0x0;
  uStack_c0 = 0;
  local_b8 = 0;
  if ((local_90 & 1) == 0) goto LAB_10005f62c;
  uVar6 = *(ulong *)(param_1 + 0x18);
  uVar7 = uVar6 + 4;
  uVar9 = *(ulong *)(param_1 + 0x28);
  if (uVar9 < uVar7) {
    iVar8 = 0;
    uVar7 = uVar6;
  }
  else {
    iVar8 = *(int *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar7;
  }
  uVar6 = uVar7 + 2;
  if (uVar9 < uVar6) {
    local_c8 = (void *)0x0;
    local_b8 = 0;
    uVar6 = uVar7;
  }
  else {
    uVar7 = (ulong)*(ushort *)(*(long *)(param_1 + 0x10) + uVar7);
    *(ulong *)(param_1 + 0x18) = uVar6;
    local_c8 = (void *)0x0;
    local_b8 = 0;
    if ((uVar7 != 0) && (uVar7 <= uVar9 - uVar6)) {
      pvVar3 = operator_new__(uVar7);
      if (uVar6 + uVar7 <= uVar9) {
        _memcpy(pvVar3,(void *)(*(long *)(param_1 + 0x10) + uVar6),uVar7);
        *(ulong *)(param_1 + 0x18) = uVar6 + uVar7;
      }
      std::string::append((char *)&local_c8,(ulong)pvVar3);
      operator_delete__(pvVar3);
      uVar6 = *(ulong *)(param_1 + 0x18);
      uVar9 = *(ulong *)(param_1 + 0x28);
    }
  }
  uVar7 = uVar6 + 4;
  if (uVar7 <= uVar9) {
    local_8c = *(int *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar7;
    uVar6 = uVar7;
  }
  if (uVar9 < uVar6 + 2) {
    uVar4 = 0;
    if (uStack_74._3_1_ < '\0') goto LAB_10005f570;
LAB_10005f54c:
    uStack_88 = uStack_88 & 0xffffff00;
    uStack_74._0_4_ = (uint)(uint3)uStack_74;
    uVar2 = uStack_74;
  }
  else {
    uVar4 = (uint)*(ushort *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar6 + 2;
    if (-1 < uStack_74._3_1_) goto LAB_10005f54c;
LAB_10005f570:
    *(undefined1 *)CONCAT44(uStack_84,uStack_88) = 0;
    uStack_80 = 0;
    uStack_7c = 0;
    uVar2 = uStack_74;
  }
  uStack_74 = uVar2;
  if ((uVar4 != 0) &&
     (uVar7 = (ulong)uVar4, uVar7 <= (ulong)(*(long *)(param_1 + 0x28) - *(long *)(param_1 + 0x18)))
     ) {
    uStack_74._3_1_ = (char)((ulong)uVar2 >> 0x18);
    if (uStack_74._3_1_ < '\0') {
      *(undefined1 *)CONCAT44(uStack_84,uStack_88) = 0;
      uStack_80 = 0;
      uStack_7c = 0;
    }
    else {
      uStack_88 = uStack_88 & 0xffffff00;
      uStack_74._4_4_ = (undefined4)((ulong)uVar2 >> 0x20);
      uStack_74._0_3_ = (uint3)uVar2;
      uStack_74._0_4_ = (uint)(uint3)uStack_74;
    }
    pvVar3 = operator_new__(uVar7);
    uVar6 = *(long *)(param_1 + 0x18) + uVar7;
    if (uVar6 <= *(ulong *)(param_1 + 0x28)) {
      _memcpy(pvVar3,(void *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),uVar7);
      *(ulong *)(param_1 + 0x18) = uVar6;
    }
    std::string::append((char *)&uStack_88,(ulong)pvVar3);
    operator_delete__(pvVar3);
  }
  if (local_8c == iVar8) {
    uStack_74._0_5_ = CONCAT14(1,(uint)uStack_74);
    DlgFriendList::tag_ItemData::LoadExtendDataFromPacket((tag_ItemData *)&local_b0,param_1);
  }
LAB_10005f62c:
  if (*(Hero **)(this + 0x5c0) != (Hero *)0x0) {
    Hero::SocialUpdateFriend(*(Hero **)(this + 0x5c0),(tag_ItemData *)&local_b0);
    lVar5 = *(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178);
    if (((lVar5 != 0) && (*(char *)(lVar5 + 0x7fc) == '\x01')) &&
       (this_00 = *(DlgFriendList **)(lVar5 + 0x410), this_00 != (DlgFriendList *)0x0)) {
      DlgFriendList::ModifyItem(this_00,&local_b0,0);
      DlgFriendList::UpdateItem(this_00);
    }
  }
  uVar2 = uStack_74;
  if (local_b8 < 0) {
    operator_delete(local_c8);
    uVar2 = uStack_74;
  }
  if (local_58 < 0) {
    uStack_74 = uVar2;
    operator_delete(local_68);
    uVar2 = uStack_74;
    cVar1 = uStack_74._3_1_;
  }
  else {
    uStack_74._3_1_ = (char)((ulong)uVar2 >> 0x18);
    cVar1 = uStack_74._3_1_;
  }
  uStack_74 = uVar2;
  if (cVar1 < '\0') {
    operator_delete((void *)CONCAT44(uStack_84,uStack_88));
  }
  if (lStack_98 < 0) {
    operator_delete(pvStack_a8);
  }
  return;
}

// ==== HandleSocialAddResp @ 10005f8ec ====

/* WARNING: Removing unreachable block (ram,0x00010005fde4) */
/* CGameSession::HandleSocialAddResp(INetPacket&) */

void __thiscall CGameSession::HandleSocialAddResp(CGameSession *this,INetPacket *param_1)

{
  byte bVar1;
  bool bVar2;
  void *pvVar3;
  ulong uVar4;
  uint uVar5;
  undefined4 uVar6;
  ulong uVar7;
  ulong uVar8;
  long lVar9;
  DlgFriendList *this_00;
  int iVar10;
  ulong uVar11;
  undefined8 local_150;
  void *local_148;
  undefined8 local_140;
  long lStack_138;
  byte local_130;
  int local_12c;
  void *local_128;
  undefined8 local_120;
  undefined6 uStack_118;
  undefined1 local_112;
  char cStack_111;
  undefined1 uStack_110;
  byte bStack_10f;
  undefined4 uStack_10e;
  void *local_108;
  undefined8 local_100;
  long lStack_f8;
  undefined8 local_f0;
  void *pvStack_e8;
  undefined8 uStack_e0;
  long lStack_d8;
  byte local_d0;
  int local_cc;
  uint uStack_c8;
  undefined4 uStack_c4;
  undefined4 uStack_c0;
  undefined4 uStack_bc;
  undefined4 uStack_b8;
  uint uStack_b4;
  undefined1 uStack_b0;
  byte bStack_af;
  undefined2 uStack_ae;
  undefined2 local_ac;
  void *local_a8;
  undefined8 uStack_a0;
  long local_98;
  undefined8 local_88;
  undefined8 uStack_80;
  undefined8 local_78;
  
  uVar7 = *(ulong *)(param_1 + 0x18);
  uVar4 = uVar7 + 1;
  uVar11 = *(ulong *)(param_1 + 0x28);
  if (uVar11 < uVar4) {
LAB_10005f950:
    uStack_80 = 0;
    uVar8 = uVar7 + 4;
    if (uVar11 < uVar8) {
      iVar10 = 0;
      uVar8 = uVar7;
    }
    else {
      iVar10 = *(int *)(*(long *)(param_1 + 0x10) + uVar7);
      *(ulong *)(param_1 + 0x18) = uVar8;
    }
    uVar4 = uVar8 + 2;
    if (uVar11 < uVar4) {
      local_88 = 0;
      local_78 = 0;
      bVar2 = true;
      uVar4 = uVar8;
    }
    else {
      uVar7 = (ulong)*(ushort *)(*(long *)(param_1 + 0x10) + uVar8);
      *(ulong *)(param_1 + 0x18) = uVar4;
      local_88 = 0;
      local_78 = 0;
      if ((uVar7 != 0) && (uVar7 <= uVar11 - uVar4)) {
        pvVar3 = operator_new__(uVar7);
        if (uVar4 + uVar7 <= uVar11) {
          _memcpy(pvVar3,(void *)(*(long *)(param_1 + 0x10) + uVar4),uVar7);
          *(ulong *)(param_1 + 0x18) = uVar4 + uVar7;
        }
        std::string::append((char *)&local_88,(ulong)pvVar3);
        operator_delete__(pvVar3);
        uVar4 = *(ulong *)(param_1 + 0x18);
        uVar11 = *(ulong *)(param_1 + 0x28);
      }
      bVar2 = true;
    }
  }
  else {
    bVar1 = *(byte *)(*(long *)(param_1 + 0x10) + uVar7);
    *(ulong *)(param_1 + 0x18) = uVar4;
    local_88 = 0;
    uStack_80 = 0;
    local_78 = 0;
    uVar7 = uVar4;
    if ((bVar1 & 1) != 0) goto LAB_10005f950;
    bVar2 = false;
    iVar10 = 0;
  }
  local_a8 = (void *)0x0;
  uStack_a0 = 0;
  local_98 = 0;
  local_f0 = 0;
  uStack_e0 = 0;
  local_d0 = 0;
  uStack_b4 = 0;
  uStack_b0 = 0;
  uStack_ae = 0;
  uStack_bc = 0;
  uStack_b8 = 0;
  uStack_c4 = 0;
  uStack_c0 = 0;
  local_cc = 0;
  uStack_c8 = 0;
  bStack_af = bVar2 ^ 1;
  uVar7 = uVar4 + 8;
  local_ac = 0;
  if (uVar7 <= uVar11) {
    local_f0 = *(undefined8 *)(*(long *)(param_1 + 0x10) + uVar4);
    *(ulong *)(param_1 + 0x18) = uVar7;
    uVar4 = uVar7;
  }
  uVar7 = uVar4 + 2;
  if (uVar11 < uVar7) {
    pvStack_e8 = (void *)0x0;
    lStack_d8 = 0;
  }
  else {
    uVar4 = (ulong)*(ushort *)(*(long *)(param_1 + 0x10) + uVar4);
    *(ulong *)(param_1 + 0x18) = uVar7;
    pvStack_e8 = (void *)0x0;
    lStack_d8 = 0;
    if ((uVar4 != 0) && (uVar4 <= uVar11 - uVar7)) {
      pvVar3 = operator_new__(uVar4);
      if (uVar7 + uVar4 <= uVar11) {
        _memcpy(pvVar3,(void *)(*(long *)(param_1 + 0x10) + uVar7),uVar4);
        *(ulong *)(param_1 + 0x18) = uVar7 + uVar4;
      }
      std::string::append((char *)((ulong)&local_f0 | 8),(ulong)pvVar3);
      operator_delete__(pvVar3);
    }
  }
  if (!bVar2) goto LAB_10005fc3c;
  uVar7 = *(ulong *)(param_1 + 0x18);
  uVar4 = uVar7 + 1;
  uVar11 = *(ulong *)(param_1 + 0x28);
  if (uVar4 <= uVar11) {
    local_d0 = *(byte *)(*(long *)(param_1 + 0x10) + uVar7);
    *(ulong *)(param_1 + 0x18) = uVar4;
    uVar7 = uVar4;
  }
  if ((local_d0 & 1) == 0) goto LAB_10005fc3c;
  uVar4 = uVar7 + 4;
  if (uVar4 <= uVar11) {
    local_cc = *(int *)(*(long *)(param_1 + 0x10) + uVar7);
    *(ulong *)(param_1 + 0x18) = uVar4;
    uVar7 = uVar4;
  }
  if (uVar11 < uVar7 + 2) {
    uVar5 = 0;
    if ((int)uStack_b4 < 0) goto LAB_10005fb80;
LAB_10005fb5c:
    uStack_c8 = uStack_c8 & 0xffffff00;
    uStack_b4 = uStack_b4 & 0xffffff;
  }
  else {
    uVar5 = (uint)*(ushort *)(*(long *)(param_1 + 0x10) + uVar7);
    *(ulong *)(param_1 + 0x18) = uVar7 + 2;
    if (-1 < (int)uStack_b4) goto LAB_10005fb5c;
LAB_10005fb80:
    *(undefined1 *)CONCAT44(uStack_c4,uStack_c8) = 0;
    uStack_c0 = 0;
    uStack_bc = 0;
  }
  if ((uVar5 != 0) &&
     (uVar4 = (ulong)uVar5, uVar4 <= (ulong)(*(long *)(param_1 + 0x28) - *(long *)(param_1 + 0x18)))
     ) {
    if ((int)uStack_b4 < 0) {
      *(undefined1 *)CONCAT44(uStack_c4,uStack_c8) = 0;
      uStack_c0 = 0;
      uStack_bc = 0;
    }
    else {
      uStack_c8 = uStack_c8 & 0xffffff00;
      uStack_b4 = uStack_b4 & 0xffffff;
    }
    pvVar3 = operator_new__(uVar4);
    uVar7 = *(long *)(param_1 + 0x18) + uVar4;
    if (uVar7 <= *(ulong *)(param_1 + 0x28)) {
      _memcpy(pvVar3,(void *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),uVar4);
      *(ulong *)(param_1 + 0x18) = uVar7;
    }
    std::string::append((char *)&uStack_c8,(ulong)pvVar3);
    operator_delete__(pvVar3);
  }
  if (iVar10 == local_cc) {
    uStack_b0 = 1;
    DlgFriendList::tag_ItemData::LoadExtendDataFromPacket((tag_ItemData *)&local_f0,param_1);
  }
LAB_10005fc3c:
  Hero::SocialAddPlayer(*(Hero **)(this + 0x5c0),(tag_ItemData *)&local_f0,bVar2);
  lVar9 = *(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178);
  if (((lVar9 != 0) && (*(char *)(lVar9 + 0x7fc) == '\x01')) &&
     (*(long **)(lVar9 + 0x410) != (long *)0x0)) {
    uVar4 = (**(code **)(**(long **)(lVar9 + 0x410) + 0xa0))();
    if ((uVar4 & 1) == 0) {
      IGM::SetNewFriendIndicator();
    }
    this_00 = *(DlgFriendList **)(lVar9 + 0x410);
    if (this_00 != (DlgFriendList *)0x0) {
      local_100 = 0;
      lStack_f8 = 0;
      local_140 = 0;
      lStack_138 = 0;
      local_108 = (void *)0x0;
      local_120 = 0;
      uStack_118 = 0;
      local_128 = (void *)0x0;
      local_112 = 0;
      cStack_111 = '\0';
      uStack_110 = 0;
      bStack_10f = 0;
      uStack_10e = 0;
      local_150 = local_f0;
      local_148 = (void *)0x0;
      local_130 = local_d0;
      local_12c = local_cc;
      std::string::operator=((string *)&local_148,(string *)((ulong)&local_f0 | 8));
      std::string::operator=((string *)&local_128,(string *)&uStack_c8);
      uStack_110 = uStack_b0;
      uStack_10e = CONCAT22(local_ac,uStack_ae);
      std::string::operator=((string *)&local_108,(string *)&local_a8);
      bStack_10f = bStack_af;
      uVar6 = 0;
      if (!bVar2) {
        uVar6 = 2;
      }
      DlgFriendList::AddItem(this_00,&local_150,uVar6,1);
      DlgFriendList::UpdateItem(this_00);
      if (lStack_f8 < 0) {
        operator_delete(local_108);
      }
      if (cStack_111 < '\0') {
        operator_delete(local_128);
      }
      if (lStack_138 < 0) {
        operator_delete(local_148);
      }
    }
  }
  if (local_98 < 0) {
    operator_delete(local_a8);
  }
  if ((int)uStack_b4 < 0) {
    operator_delete((void *)CONCAT44(uStack_c4,uStack_c8));
  }
  if (lStack_d8 < 0) {
    operator_delete(pvStack_e8);
  }
  return;
}

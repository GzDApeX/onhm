// ==== LoadFromPacketBidList @ 10018a254 ====

/* CBlackMarketData::LoadFromPacketBidList(INetPacket&) */

undefined8 __thiscall
CBlackMarketData::LoadFromPacketBidList(CBlackMarketData *this,INetPacket *param_1)

{
  ulong uVar1;
  ItemPrototype IVar2;
  char cVar3;
  uint uVar4;
  int iVar5;
  long *plVar6;
  CTableCache *pCVar7;
  ItemPrototype *this_00;
  void *pvVar8;
  Item *this_01;
  long lVar9;
  ulong uVar10;
  ulong uVar11;
  ulong uVar12;
  undefined8 *puVar13;
  char *pcVar14;
  long lVar15;
  ulong unaff_x21;
  char *pcVar16;
  CBlackMarketData *pCVar17;
  uint uVar18;
  uint local_d4;
  void *local_d0;
  undefined8 uStack_c8;
  long local_c0;
  void *local_b8;
  undefined8 uStack_b0;
  long local_a8;
  char local_a0;
  undefined7 uStack_9f;
  Item *pIStack_98;
  uint local_90;
  uint local_8c;
  undefined4 uStack_88;
  uint local_84;
  undefined8 **local_80;
  char *local_78;
  CBlackMarketData *pCStack_70;
  undefined8 *local_68;
  
  pCVar17 = this + 0x40;
  lVar9 = *(long *)pCVar17;
  lVar15 = *(long *)(this + 0x48);
  if (lVar15 != lVar9) {
    unaff_x21 = 1;
    uVar11 = 0;
    do {
      uVar10 = unaff_x21;
      plVar6 = *(long **)(lVar9 + uVar11 * 0x20 + 8);
      if (plVar6 != (long *)0x0) {
        (**(code **)(*plVar6 + 8))();
        lVar9 = *(long *)(this + 0x40);
        lVar15 = *(long *)(this + 0x48);
        *(undefined8 *)(lVar9 + uVar11 * 0x20 + 8) = 0;
      }
      unaff_x21 = (ulong)((int)uVar10 + 1);
      uVar11 = uVar10;
    } while (uVar10 < (ulong)(lVar15 - lVar9 >> 5));
  }
  *(long *)(this + 0x48) = lVar9;
  uVar10 = *(ulong *)(param_1 + 0x18);
  uVar11 = uVar10 + 1;
  if (*(ulong *)(param_1 + 0x28) < uVar11) {
    local_d4 = 0;
    uVar11 = uVar10;
  }
  else {
    local_d4 = (uint)*(byte *)(*(long *)(param_1 + 0x10) + uVar10);
    *(ulong *)(param_1 + 0x18) = uVar11;
  }
  if (uVar11 + 4 <= *(ulong *)(param_1 + 0x28)) {
    *(undefined4 *)(this + 0x38) = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar11);
    *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 4;
  }
  local_a0 = '\0';
  local_90 = local_90 & 0xffffff00;
  pIStack_98 = (Item *)0x0;
  local_8c = 0;
  uStack_88 = 0;
  local_84 = local_84 & 0xffffff00;
  if (local_d4 != 0) {
    uVar18 = 0;
    do {
      pCVar7 = DatabaseMgr::GetTable<ItemPrototype>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
      this_00 = operator_new(0x270);
      ItemPrototype::ItemPrototype(this_00);
      uVar10 = *(ulong *)(param_1 + 0x18);
      uVar11 = uVar10 + 1;
      uVar12 = *(ulong *)(param_1 + 0x28);
      if (uVar11 <= uVar12) {
        local_a0 = *(char *)(*(long *)(param_1 + 0x10) + uVar10);
        *(ulong *)(param_1 + 0x18) = uVar11;
        uVar10 = uVar11;
      }
      uVar11 = uVar10 + 4;
      if (uVar11 <= uVar12) {
        unaff_x21 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar10);
        *(ulong *)(param_1 + 0x18) = uVar11;
        uVar10 = uVar11;
      }
      uVar11 = uVar10 + 1;
      if (uVar11 <= uVar12) {
        local_90 = CONCAT31(local_90._1_3_,*(undefined1 *)(*(long *)(param_1 + 0x10) + uVar10));
        *(ulong *)(param_1 + 0x18) = uVar11;
        uVar1 = uVar10 + 2;
        uVar10 = uVar11;
        uVar11 = uVar1;
      }
      uVar1 = uVar11;
      if (uVar11 <= uVar12) {
        *(ulong *)(param_1 + 0x18) = uVar11;
        uVar1 = uVar11 + 1;
        uVar10 = uVar11;
      }
      if (uVar1 <= uVar12) {
        local_84 = CONCAT31(local_84._1_3_,*(undefined1 *)(*(long *)(param_1 + 0x10) + uVar10));
        *(ulong *)(param_1 + 0x18) = uVar1;
        uVar10 = uVar1;
      }
      uVar11 = uVar10 + 4;
      if (uVar11 <= uVar12) {
        uStack_88 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar10);
        *(ulong *)(param_1 + 0x18) = uVar11;
        uVar1 = uVar10 + 8;
        uVar10 = uVar11;
        uVar11 = uVar1;
      }
      if (uVar11 <= uVar12) {
        local_8c = *(uint *)(*(long *)(param_1 + 0x10) + uVar10);
        *(ulong *)(param_1 + 0x18) = uVar11;
        uVar10 = uVar11;
      }
      local_b8 = (void *)0x0;
      uStack_b0 = 0;
      local_a8 = 0;
      uVar11 = uVar10 + 2;
      if (uVar11 <= uVar12) {
        uVar10 = (ulong)*(ushort *)(*(long *)(param_1 + 0x10) + uVar10);
        *(ulong *)(param_1 + 0x18) = uVar11;
        local_b8 = (void *)0x0;
        local_a8 = 0;
        if ((uVar10 != 0) && (uVar10 <= uVar12 - uVar11)) {
          pvVar8 = operator_new__(uVar10);
          uVar11 = *(long *)(param_1 + 0x18) + uVar10;
          if (uVar11 <= *(ulong *)(param_1 + 0x28)) {
            _memcpy(pvVar8,(void *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),uVar10);
            *(ulong *)(param_1 + 0x18) = uVar11;
          }
          std::string::append((char *)&local_b8,(ulong)pvVar8);
          operator_delete__(pvVar8);
        }
      }
      iVar5 = (**(code **)(*(long *)pCVar7 + 0x18))(pCVar7,unaff_x21,this_00);
      if (iVar5 == 0) {
LAB_10018a634:
        pvVar8 = *(void **)(this_00 + 0x230);
      }
      else {
        this_01 = operator_new(0x100);
        Item::Item(this_01);
        Item::LoadFromItemProto(this_01,this_00);
        local_68 = *(undefined8 **)(this + 0x48);
        local_80 = &local_68;
        local_78 = &local_a0;
        pIStack_98 = this_01;
        pCStack_70 = pCVar17;
        if (local_68 < *(undefined8 **)(this + 0x50)) {
          local_68[1] = this_01;
          *local_68 = CONCAT71(uStack_9f,local_a0);
          local_68[3] = CONCAT44(local_84,uStack_88);
          local_68[2] = CONCAT44(local_8c,local_90);
          puVar13 = local_68 + 4;
        }
        else {
          FUN_10018b378(&local_80);
          puVar13 = local_68;
        }
        uVar4 = local_8c;
        cVar3 = local_a0;
        *(undefined8 **)(this + 0x48) = puVar13;
        if (local_a8 < 0) {
          FUN_10000f614(&local_d0,local_b8,uStack_b0);
        }
        else {
          uStack_c8 = uStack_b0;
          local_d0 = local_b8;
          local_c0 = local_a8;
        }
        pcVar14 = *(char **)(this + 0x10);
        for (pcVar16 = *(char **)(this + 8); pcVar16 != pcVar14; pcVar16 = pcVar16 + 0x30) {
          if ((cVar3 == *pcVar16) && (*(uint *)(pcVar16 + 0x14) <= uVar4)) {
            *(uint *)(pcVar16 + 0x14) = uVar4;
            std::string::operator=((string *)(pcVar16 + 0x18),(string *)&local_d0);
            pcVar14 = *(char **)(this + 0x10);
          }
        }
        pcVar14 = *(char **)(this + 0x28);
        for (pcVar16 = *(char **)(this + 0x20); pcVar16 != pcVar14; pcVar16 = pcVar16 + 0x30) {
          if ((cVar3 == *pcVar16) && (*(uint *)(pcVar16 + 0x14) <= uVar4)) {
            *(uint *)(pcVar16 + 0x14) = uVar4;
            std::string::operator=((string *)(pcVar16 + 0x18),(string *)&local_d0);
            pcVar14 = *(char **)(this + 0x28);
          }
        }
        if (-1 < local_c0) goto LAB_10018a634;
        operator_delete(local_d0);
        pvVar8 = *(void **)(this_00 + 0x230);
      }
      if (pvVar8 != (void *)0x0) {
        *(void **)(this_00 + 0x238) = pvVar8;
        operator_delete(pvVar8);
      }
      if ((char)this_00[0x22f] < '\0') {
        operator_delete(*(void **)(this_00 + 0x218));
        if (-1 < (char)this_00[0x207]) goto LAB_10018a654;
LAB_10018a690:
        operator_delete(*(void **)(this_00 + 0x1f0));
        if (-1 < (char)this_00[0x1c7]) goto LAB_10018a65c;
LAB_10018a6a0:
        operator_delete(*(void **)(this_00 + 0x1b0));
        IVar2 = this_00[0x19f];
      }
      else {
        if ((char)this_00[0x207] < '\0') goto LAB_10018a690;
LAB_10018a654:
        if ((char)this_00[0x1c7] < '\0') goto LAB_10018a6a0;
LAB_10018a65c:
        IVar2 = this_00[0x19f];
      }
      if ((char)IVar2 < '\0') {
        operator_delete(*(void **)(this_00 + 0x188));
      }
      operator_delete(this_00);
      if (local_a8 < 0) {
        operator_delete(local_b8);
      }
      uVar18 = uVar18 + 1;
    } while (uVar18 < local_d4);
  }
  return 0;
}

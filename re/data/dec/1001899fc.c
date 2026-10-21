// ==== LoadGoodsFromPacket @ 1001899fc ====

/* CBlackMarketData::LoadGoodsFromPacket(INetPacket&) */

undefined8 __thiscall
CBlackMarketData::LoadGoodsFromPacket(CBlackMarketData *this,INetPacket *param_1)

{
  ulong uVar1;
  char *pcVar2;
  char *pcVar3;
  ItemPrototype IVar4;
  int iVar5;
  CTableCache *pCVar6;
  ItemPrototype *this_00;
  Item *this_01;
  void *pvVar7;
  undefined8 *puVar8;
  uint uVar9;
  ulong uVar10;
  ulong uVar11;
  char cVar12;
  ulong uVar13;
  int iVar14;
  undefined4 local_94;
  char local_90;
  undefined7 uStack_8f;
  Item *pIStack_88;
  undefined4 local_80;
  undefined4 uStack_7c;
  undefined1 *local_78;
  undefined8 uStack_70;
  ulong local_68;
  
  _ResetGoods(this);
  iVar14 = 0;
  cVar12 = '\0';
  do {
    local_78 = (undefined1 *)0x0;
    uStack_70 = 0;
    local_68 = 0;
    pCVar6 = DatabaseMgr::GetTable<ItemPrototype>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
    this_00 = operator_new(0x270);
    ItemPrototype::ItemPrototype(this_00);
    uVar11 = *(ulong *)(param_1 + 0x18);
    uVar13 = uVar11 + 1;
    uVar10 = *(ulong *)(param_1 + 0x28);
    if (uVar13 <= uVar10) {
      local_90 = *(char *)(*(long *)(param_1 + 0x10) + uVar11);
      *(ulong *)(param_1 + 0x18) = uVar13;
      uVar11 = uVar13;
    }
    uVar13 = uVar11 + 4;
    if (uVar13 <= uVar10) {
      local_94 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar11);
      *(ulong *)(param_1 + 0x18) = uVar13;
      uVar11 = uVar13;
    }
    uVar13 = uVar11 + 1;
    if (uVar13 <= uVar10) {
      local_80 = CONCAT31(local_80._1_3_,*(undefined1 *)(*(long *)(param_1 + 0x10) + uVar11));
      *(ulong *)(param_1 + 0x18) = uVar13;
      uVar1 = uVar11 + 2;
      uVar11 = uVar13;
      uVar13 = uVar1;
    }
    uVar1 = uVar13;
    if (uVar13 <= uVar10) {
      *(ulong *)(param_1 + 0x18) = uVar13;
      uVar1 = uVar13 + 1;
      uVar11 = uVar13;
    }
    if (uVar1 <= uVar10) {
      cVar12 = *(char *)(*(long *)(param_1 + 0x10) + uVar11);
      *(ulong *)(param_1 + 0x18) = uVar1;
      uVar11 = uVar1;
    }
    uVar13 = uVar11 + 4;
    if (uVar13 <= uVar10) {
      uStack_7c = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar11);
      *(ulong *)(param_1 + 0x18) = uVar13;
      uVar11 = uVar13;
    }
    if (uVar10 < uVar11 + 2) {
      uVar9 = 0;
      if ((long)local_68 < 0) goto LAB_100189b80;
LAB_100189b5c:
      local_78 = (undefined1 *)((ulong)local_78 & 0xffffffffffffff00);
      local_68 = local_68 & 0xffffffffffffff;
    }
    else {
      uVar9 = (uint)*(ushort *)(*(long *)(param_1 + 0x10) + uVar11);
      *(ulong *)(param_1 + 0x18) = uVar11 + 2;
      if (-1 < (long)local_68) goto LAB_100189b5c;
LAB_100189b80:
      *local_78 = 0;
      uStack_70 = 0;
    }
    if ((uVar9 != 0) &&
       (uVar13 = (ulong)uVar9,
       uVar13 <= (ulong)(*(long *)(param_1 + 0x28) - *(long *)(param_1 + 0x18)))) {
      if ((long)local_68 < 0) {
        *local_78 = 0;
        uStack_70 = 0;
      }
      else {
        local_78 = (undefined1 *)((ulong)local_78 & 0xffffffffffffff00);
        local_68 = local_68 & 0xffffffffffffff;
      }
      pvVar7 = operator_new__(uVar13);
      uVar11 = *(long *)(param_1 + 0x18) + uVar13;
      if (uVar11 <= *(ulong *)(param_1 + 0x28)) {
        _memcpy(pvVar7,(void *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),uVar13);
        *(ulong *)(param_1 + 0x18) = uVar11;
      }
      std::string::append((char *)&local_78,(ulong)pvVar7);
      operator_delete__(pvVar7);
    }
    iVar5 = (**(code **)(*(long *)pCVar6 + 0x18))(pCVar6,local_94,this_00);
    if (iVar5 != 0) {
      this_01 = operator_new(0x100);
      Item::Item(this_01);
      Item::LoadFromItemProto(this_01,this_00);
      pIStack_88 = this_01;
      if (cVar12 == '\0') {
        puVar8 = *(undefined8 **)(this + 0x28);
        if (puVar8 < *(undefined8 **)(this + 0x30)) {
          puVar8[2] = CONCAT44(uStack_7c,local_80);
          puVar8[1] = this_01;
          *puVar8 = CONCAT71(uStack_8f,local_90);
          if ((long)local_68 < 0) {
            FUN_10000f614(puVar8 + 3,local_78,uStack_70);
          }
          else {
            puVar8[5] = local_68;
            puVar8[4] = uStack_70;
            puVar8[3] = local_78;
          }
          puVar8 = puVar8 + 6;
          *(undefined8 **)(this + 0x28) = puVar8;
        }
        else {
          puVar8 = (undefined8 *)FUN_10018aff8(this + 0x20,&local_90);
        }
        *(undefined8 **)(this + 0x28) = puVar8;
      }
      else {
        puVar8 = *(undefined8 **)(this + 0x10);
        if (puVar8 < *(undefined8 **)(this + 0x18)) {
          puVar8[2] = CONCAT44(uStack_7c,local_80);
          puVar8[1] = this_01;
          *puVar8 = CONCAT71(uStack_8f,local_90);
          if ((long)local_68 < 0) {
            FUN_10000f614(puVar8 + 3,local_78,uStack_70);
          }
          else {
            puVar8[5] = local_68;
            puVar8[4] = uStack_70;
            puVar8[3] = local_78;
          }
          puVar8 = puVar8 + 6;
          *(undefined8 **)(this + 0x10) = puVar8;
        }
        else {
          puVar8 = (undefined8 *)FUN_10018aff8(this + 8,&local_90);
        }
        *(undefined8 **)(this + 0x10) = puVar8;
      }
      pcVar3 = *(char **)(this + 0x48);
      for (pcVar2 = *(char **)(this + 0x40); pcVar2 != pcVar3; pcVar2 = pcVar2 + 0x20) {
        if (local_90 == *pcVar2) {
          *(undefined4 *)(pcVar2 + 0x14) = uStack_7c;
        }
      }
    }
    pvVar7 = *(void **)(this_00 + 0x230);
    if (pvVar7 != (void *)0x0) {
      *(void **)(this_00 + 0x238) = pvVar7;
      operator_delete(pvVar7);
    }
    if ((char)this_00[0x22f] < '\0') {
      operator_delete(*(void **)(this_00 + 0x218));
      if (-1 < (char)this_00[0x207]) goto LAB_100189d54;
LAB_100189d90:
      operator_delete(*(void **)(this_00 + 0x1f0));
      if (-1 < (char)this_00[0x1c7]) goto LAB_100189d5c;
LAB_100189da0:
      operator_delete(*(void **)(this_00 + 0x1b0));
      IVar4 = this_00[0x19f];
    }
    else {
      if ((char)this_00[0x207] < '\0') goto LAB_100189d90;
LAB_100189d54:
      if ((char)this_00[0x1c7] < '\0') goto LAB_100189da0;
LAB_100189d5c:
      IVar4 = this_00[0x19f];
    }
    if ((char)IVar4 < '\0') {
      operator_delete(*(void **)(this_00 + 0x188));
    }
    operator_delete(this_00);
    if ((long)local_68 < 0) {
      operator_delete(local_78);
    }
    iVar14 = iVar14 + 1;
    if (iVar14 == 8) {
      if (*(long *)(param_1 + 0x18) + 4U <= *(ulong *)(param_1 + 0x28)) {
        *(undefined4 *)(this + 0x38) =
             *(undefined4 *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
        *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 4;
      }
      return 0;
    }
  } while( true );
}

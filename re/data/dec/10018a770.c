// ==== LoadFromPacketBidderList @ 10018a770 ====

/* WARNING: Removing unreachable block (ram,0x00010018aa0c) */
/* WARNING: Removing unreachable block (ram,0x00010018a874) */
/* CBlackMarketData::LoadFromPacketBidderList(INetPacket&) */

undefined8 __thiscall
CBlackMarketData::LoadFromPacketBidderList(CBlackMarketData *this,INetPacket *param_1)

{
  undefined1 *puVar1;
  CBlackMarketData *pCVar2;
  void *pvVar3;
  undefined8 *puVar4;
  ulong uVar5;
  CBlackMarketData *pCVar6;
  long lVar7;
  ulong uVar8;
  byte *pbVar9;
  byte *pbVar10;
  ulong uVar11;
  uint uVar12;
  ulong uVar13;
  CBlackMarketData *pCVar14;
  uint uVar15;
  uint uVar16;
  uint uVar17;
  CBlackMarketData *pCVar18;
  CBlackMarketData *pCVar19;
  undefined1 *local_a0;
  undefined8 uStack_98;
  ulong local_90;
  undefined1 *local_80;
  undefined1 *puStack_78;
  ulong local_70;
  undefined8 local_68;
  
  uVar5 = *(ulong *)(param_1 + 0x18);
  uVar8 = uVar5 + 1;
  uVar11 = *(ulong *)(param_1 + 0x28);
  if (uVar11 < uVar8) {
    uVar15 = 0;
    uVar13 = uVar8;
    if (uVar11 < uVar8) goto LAB_10018a7e8;
LAB_10018a7bc:
    uVar16 = (uint)*(byte *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar13;
  }
  else {
    uVar15 = (uint)*(byte *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar8;
    uVar13 = uVar5 + 2;
    uVar5 = uVar8;
    if (uVar13 <= uVar11) goto LAB_10018a7bc;
LAB_10018a7e8:
    uVar16 = 0;
  }
  pCVar14 = this + 0x60;
  pCVar6 = *(CBlackMarketData **)pCVar14;
  pCVar2 = pCVar6;
  pCVar18 = pCVar14;
  pCVar19 = pCVar14;
  if (pCVar6 != (CBlackMarketData *)0x0) {
LAB_10018a808:
    do {
      if (uVar15 < *(uint *)(pCVar2 + 0x20)) goto LAB_10018a800;
      if (uVar15 <= *(uint *)(pCVar2 + 0x20)) {
        if (pCVar2 != pCVar14) {
          pCVar6 = pCVar2 + 0x28;
          for (lVar7 = *(long *)(pCVar2 + 0x30); *(long *)(pCVar2 + 0x28) != lVar7;
              lVar7 = lVar7 + -0x20) {
          }
          *(long *)(pCVar2 + 0x30) = *(long *)(pCVar2 + 0x28);
          goto LAB_10018a9e4;
        }
        break;
      }
      pCVar18 = pCVar2 + 8;
      pCVar2 = *(CBlackMarketData **)pCVar18;
    } while (*(CBlackMarketData **)pCVar18 != (CBlackMarketData *)0x0);
    goto LAB_10018a880;
  }
LAB_10018a8c4:
  local_70 = 0;
  puStack_78 = (undefined1 *)0x0;
  local_80 = (undefined1 *)0x0;
  pCVar2 = operator_new(0x40);
  *(uint *)(pCVar2 + 0x20) = uVar15;
  *(undefined8 *)(pCVar2 + 0x30) = 0;
  *(undefined8 *)(pCVar2 + 0x38) = 0;
  *(undefined8 *)(pCVar2 + 0x28) = 0;
  *(undefined8 *)pCVar2 = 0;
  *(undefined8 *)(pCVar2 + 8) = 0;
  *(CBlackMarketData **)(pCVar2 + 0x10) = pCVar18;
  *(CBlackMarketData **)pCVar19 = pCVar2;
  lVar7 = **(long **)(this + 0x58);
  if (lVar7 != 0) {
    *(long *)(this + 0x58) = lVar7;
  }
  FUN_10000b484(*(undefined8 *)(this + 0x60),pCVar2);
  *(long *)(this + 0x68) = *(long *)(this + 0x68) + 1;
LAB_10018a910:
  if (pCVar2 + 0x28 != (CBlackMarketData *)&local_80) {
    FUN_10018b7b0(pCVar2 + 0x28,0,0,0);
  }
  pCVar2 = *(CBlackMarketData **)pCVar14;
  while (pCVar18 = pCVar14, pCVar2 != (CBlackMarketData *)0x0) {
    while (pCVar6 = pCVar2, *(uint *)(pCVar6 + 0x20) <= uVar15) {
      if (uVar15 <= *(uint *)(pCVar6 + 0x20)) goto LAB_10018a9c4;
      pCVar2 = *(CBlackMarketData **)(pCVar6 + 8);
      if (*(CBlackMarketData **)(pCVar6 + 8) == (CBlackMarketData *)0x0) {
        pCVar14 = pCVar6 + 8;
        pCVar18 = pCVar6;
        goto LAB_10018a970;
      }
    }
    pCVar14 = pCVar6;
    pCVar2 = *(CBlackMarketData **)pCVar6;
  }
LAB_10018a970:
  pCVar6 = operator_new(0x40);
  *(uint *)(pCVar6 + 0x20) = uVar15;
  *(undefined8 *)(pCVar6 + 0x30) = 0;
  *(undefined8 *)(pCVar6 + 0x38) = 0;
  *(undefined8 *)(pCVar6 + 0x28) = 0;
  *(undefined8 *)pCVar6 = 0;
  *(undefined8 *)(pCVar6 + 8) = 0;
  *(CBlackMarketData **)(pCVar6 + 0x10) = pCVar18;
  *(CBlackMarketData **)pCVar14 = pCVar6;
  lVar7 = **(long **)(this + 0x58);
  if (lVar7 != 0) {
    *(long *)(this + 0x58) = lVar7;
  }
  FUN_10000b484(*(undefined8 *)(this + 0x60),pCVar6);
  *(long *)(this + 0x68) = *(long *)(this + 0x68) + 1;
LAB_10018a9c4:
  pCVar6 = pCVar6 + 0x28;
  puVar1 = puStack_78;
  if (local_80 != (undefined1 *)0x0) {
    for (; local_80 != puVar1; puVar1 = puVar1 + -0x20) {
    }
    operator_delete(local_80);
  }
LAB_10018a9e4:
  puStack_78 = (undefined1 *)0x0;
  local_80 = (undefined1 *)0x0;
  local_68 = 0;
  local_70 = 0;
  if (uVar16 != 0) {
    uVar17 = 0;
    do {
      uVar11 = *(ulong *)(param_1 + 0x18);
      uVar8 = uVar11 + 2;
      uVar5 = *(ulong *)(param_1 + 0x28);
      if (uVar5 < uVar8) {
        uVar12 = 0;
        uVar8 = uVar11;
        if ((long)local_70 < 0) goto LAB_10018aa74;
LAB_10018aa4c:
        local_80 = (undefined1 *)((ulong)local_80 & 0xffffffffffffff00);
        local_70 = local_70 & 0xffffffffffffff;
      }
      else {
        uVar12 = (uint)*(ushort *)(*(long *)(param_1 + 0x10) + uVar11);
        *(ulong *)(param_1 + 0x18) = uVar8;
        if (-1 < (long)local_70) goto LAB_10018aa4c;
LAB_10018aa74:
        *local_80 = 0;
        puStack_78 = (undefined1 *)0x0;
        uVar8 = *(ulong *)(param_1 + 0x18);
        uVar5 = *(ulong *)(param_1 + 0x28);
      }
      if ((uVar12 != 0) && (uVar11 = (ulong)uVar12, uVar11 <= uVar5 - uVar8)) {
        if ((long)local_70 < 0) {
          *local_80 = 0;
          puStack_78 = (undefined1 *)0x0;
        }
        else {
          local_80 = (undefined1 *)((ulong)local_80 & 0xffffffffffffff00);
          local_70 = local_70 & 0xffffffffffffff;
        }
        pvVar3 = operator_new__(uVar11);
        uVar8 = *(long *)(param_1 + 0x18) + uVar11;
        if (uVar8 <= *(ulong *)(param_1 + 0x28)) {
          _memcpy(pvVar3,(void *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),uVar11);
          *(ulong *)(param_1 + 0x18) = uVar8;
        }
        std::string::append((char *)&local_80,(ulong)pvVar3);
        operator_delete__(pvVar3);
        uVar8 = *(ulong *)(param_1 + 0x18);
        uVar5 = *(ulong *)(param_1 + 0x28);
      }
      if (uVar8 + 4 <= uVar5) {
        local_68 = CONCAT44(*(undefined4 *)(*(long *)(param_1 + 0x10) + uVar8),(undefined4)local_68)
        ;
        *(ulong *)(param_1 + 0x18) = uVar8 + 4;
      }
      puVar4 = *(undefined8 **)(pCVar6 + 8);
      if (puVar4 < *(undefined8 **)(pCVar6 + 0x10)) {
        if ((long)local_70 < 0) {
          FUN_10000f614(puVar4,local_80,puStack_78);
        }
        else {
          puVar4[2] = local_70;
          puVar4[1] = puStack_78;
          *puVar4 = local_80;
        }
        puVar4[3] = local_68;
        puVar4 = puVar4 + 4;
        *(undefined8 **)(pCVar6 + 8) = puVar4;
      }
      else {
        puVar4 = (undefined8 *)FUN_10018b460(pCVar6,&local_80);
      }
      *(undefined8 **)(pCVar6 + 8) = puVar4;
      if (uVar17 == 0) {
        uVar12 = local_68._4_4_;
        pbVar10 = *(byte **)(this + 0x48);
        for (pbVar9 = *(byte **)(this + 0x40); pbVar9 != pbVar10; pbVar9 = pbVar9 + 0x20) {
          if (uVar15 == *pbVar9) {
            *(uint *)(pbVar9 + 0x14) = local_68._4_4_;
          }
        }
        if ((long)local_70 < 0) {
          FUN_10000f614(&local_a0,local_80,puStack_78);
        }
        else {
          uStack_98 = puStack_78;
          local_a0 = local_80;
          local_90 = local_70;
        }
        pbVar10 = *(byte **)(this + 0x10);
        for (pbVar9 = *(byte **)(this + 8); pbVar9 != pbVar10; pbVar9 = pbVar9 + 0x30) {
          if ((uVar15 == *pbVar9) && (*(uint *)(pbVar9 + 0x14) <= uVar12)) {
            *(uint *)(pbVar9 + 0x14) = uVar12;
            std::string::operator=((string *)(pbVar9 + 0x18),(string *)&local_a0);
            pbVar10 = *(byte **)(this + 0x10);
          }
        }
        pbVar10 = *(byte **)(this + 0x28);
        for (pbVar9 = *(byte **)(this + 0x20); pbVar9 != pbVar10; pbVar9 = pbVar9 + 0x30) {
          if ((uVar15 == *pbVar9) && (*(uint *)(pbVar9 + 0x14) <= uVar12)) {
            *(uint *)(pbVar9 + 0x14) = uVar12;
            std::string::operator=((string *)(pbVar9 + 0x18),(string *)&local_a0);
            pbVar10 = *(byte **)(this + 0x28);
          }
        }
        if ((long)local_90 < 0) {
          operator_delete(local_a0);
        }
      }
      uVar17 = uVar17 + 1;
    } while (uVar17 < uVar16);
    if ((long)local_70 < 0) {
      operator_delete(local_80);
    }
  }
  return 0;
LAB_10018a800:
  pCVar2 = *(CBlackMarketData **)pCVar2;
  if (pCVar2 == (CBlackMarketData *)0x0) goto LAB_10018a880;
  goto LAB_10018a808;
LAB_10018a880:
  local_80 = (undefined1 *)0x0;
  puStack_78 = (undefined1 *)0x0;
  local_70 = 0;
  do {
    while (pCVar2 = pCVar6, pCVar18 = pCVar2, uVar15 < *(uint *)(pCVar2 + 0x20)) {
      pCVar6 = *(CBlackMarketData **)pCVar2;
      pCVar19 = pCVar2;
      if (*(CBlackMarketData **)pCVar2 == (CBlackMarketData *)0x0) goto LAB_10018a8c4;
    }
    if (uVar15 <= *(uint *)(pCVar2 + 0x20)) goto LAB_10018a910;
    pCVar6 = *(CBlackMarketData **)(pCVar2 + 8);
  } while (*(CBlackMarketData **)(pCVar2 + 8) != (CBlackMarketData *)0x0);
  pCVar19 = pCVar2 + 8;
  goto LAB_10018a8c4;
}

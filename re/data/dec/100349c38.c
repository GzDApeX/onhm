// ==== LoadInfoFromPacket @ 100349c38 ====

/* WARNING: Removing unreachable block (ram,0x00010034a338) */
/* WARNING: Removing unreachable block (ram,0x00010034a364) */
/* WARNING: Removing unreachable block (ram,0x00010034a448) */
/* WARNING: Removing unreachable block (ram,0x00010034a474) */
/* WARNING: Type propagation algorithm not settling */
/* CLeaderBoard::LoadInfoFromPacket(INetPacket&) */

ushort __thiscall CLeaderBoard::LoadInfoFromPacket(CLeaderBoard *this,INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  long lVar3;
  ushort uVar4;
  ItemPrototype IVar5;
  undefined *puVar6;
  undefined4 uVar7;
  bool bVar8;
  int iVar9;
  CLeaderBoard *pCVar10;
  undefined8 uVar11;
  CTableCache *pCVar12;
  ItemPrototype *this_00;
  Item *this_01;
  void *pvVar13;
  CLeaderBoard *pCVar14;
  void *pvVar15;
  CLeaderBoard *pCVar16;
  CLeaderBoard *pCVar17;
  CLeaderBoard *pCVar18;
  undefined8 *******pppppppuVar19;
  ulong uVar20;
  long lVar21;
  long lVar22;
  CLeaderBoard *pCVar23;
  void *pvVar24;
  uint uVar25;
  CLeaderBoard *pCVar26;
  uint local_1ac;
  uint local_19c;
  undefined8 *******local_190;
  Item **local_188;
  CLeaderBoard *local_180;
  undefined8 uStack_178;
  long local_170;
  void *local_160;
  undefined8 uStack_158;
  long local_150;
  undefined4 local_148;
  undefined8 local_140;
  undefined8 uStack_138;
  undefined8 local_130;
  undefined4 uStack_128;
  undefined4 local_124;
  undefined4 uStack_120;
  undefined4 uStack_11c;
  undefined4 uStack_118;
  undefined4 local_114;
  undefined4 uStack_110;
  undefined4 uStack_10c;
  undefined4 uStack_108;
  undefined4 local_104;
  undefined4 uStack_100;
  undefined4 uStack_fc;
  undefined4 uStack_f8;
  undefined4 local_f4;
  int aiStack_f0 [17];
  undefined8 uStack_ac;
  Item *local_a0;
  undefined8 *******pppppppuStack_98;
  CLeaderBoard *local_90;
  undefined8 *******local_88;
  CLeaderBoard *pCStack_80;
  Item *local_78;
  ulong local_70 [2];
  
  local_140 = 0;
  uStack_138 = 0;
  local_130 = 0;
  uStack_11c = 0;
  uStack_118 = 0;
  local_124 = 0;
  uStack_120 = 0;
  uStack_10c = 0;
  uStack_108 = 0;
  local_114 = 0;
  uStack_110 = 0;
  uStack_fc = 0;
  uStack_f8 = 0;
  local_104 = 0;
  uStack_100 = 0;
  aiStack_f0[1] = 0;
  aiStack_f0[2] = 0;
  local_f4 = 0;
  aiStack_f0[0] = 0;
  aiStack_f0[5] = 0;
  aiStack_f0[6] = 0;
  aiStack_f0[3] = 0;
  aiStack_f0[4] = 0;
  aiStack_f0[9] = 0;
  aiStack_f0[10] = 0;
  aiStack_f0[7] = 0;
  aiStack_f0[8] = 0;
  aiStack_f0[0xd] = 0;
  aiStack_f0[0xe] = 0;
  aiStack_f0[0xb] = 0;
  aiStack_f0[0xc] = 0;
  uStack_ac = 0;
  aiStack_f0[0xf] = 0;
  aiStack_f0[0x10] = 0;
  FUN_100349100(&local_140);
  pCVar17 = *(CLeaderBoard **)(this + 0x10);
  uVar4 = (ushort)local_140;
  pCVar23 = this + 0x10;
  while (pCVar18 = pCVar23, pCVar17 != (CLeaderBoard *)0x0) {
    while (pCVar10 = pCVar17, pCVar23 = pCVar10, *(ushort *)(pCVar10 + 0x1c) <= (ushort)local_140) {
      if ((ushort)local_140 <= *(ushort *)(pCVar10 + 0x1c)) goto LAB_100349d58;
      pCVar17 = *(CLeaderBoard **)(pCVar10 + 8);
      if (*(CLeaderBoard **)(pCVar10 + 8) == (CLeaderBoard *)0x0) {
        pCVar18 = pCVar10 + 8;
        goto LAB_100349ce0;
      }
    }
    pCVar17 = *(CLeaderBoard **)pCVar10;
  }
LAB_100349ce0:
  pCVar10 = operator_new(0xc0);
  *(ushort *)(pCVar10 + 0x1c) = uVar4;
  *(undefined8 *)(pCVar10 + 0x28) = 0;
  *(undefined8 *)(pCVar10 + 0x30) = 0;
  *(undefined8 *)(pCVar10 + 0x20) = 0;
  *(undefined8 *)(pCVar10 + 0x44) = 0;
  *(undefined8 *)(pCVar10 + 0x3c) = 0;
  *(undefined8 *)(pCVar10 + 0x54) = 0;
  *(undefined8 *)(pCVar10 + 0x4c) = 0;
  *(undefined8 *)(pCVar10 + 100) = 0;
  *(undefined8 *)(pCVar10 + 0x5c) = 0;
  *(undefined8 *)(pCVar10 + 0x74) = 0;
  *(undefined8 *)(pCVar10 + 0x6c) = 0;
  *(undefined8 *)(pCVar10 + 0x84) = 0;
  *(undefined8 *)(pCVar10 + 0x7c) = 0;
  *(undefined8 *)(pCVar10 + 0x94) = 0;
  *(undefined8 *)(pCVar10 + 0x8c) = 0;
  *(undefined8 *)(pCVar10 + 0xa4) = 0;
  *(undefined8 *)(pCVar10 + 0x9c) = 0;
  *(undefined8 *)(pCVar10 + 0xb4) = 0;
  *(undefined8 *)(pCVar10 + 0xac) = 0;
  *(undefined8 *)pCVar10 = 0;
  *(undefined8 *)(pCVar10 + 8) = 0;
  *(CLeaderBoard **)(pCVar10 + 0x10) = pCVar23;
  *(CLeaderBoard **)pCVar18 = pCVar10;
  if (**(long **)(this + 8) != 0) {
    *(long *)(this + 8) = **(long **)(this + 8);
  }
  FUN_10000b484(*(undefined8 *)(this + 0x10),pCVar10);
  *(long *)(this + 0x18) = *(long *)(this + 0x18) + 1;
  uVar4 = (ushort)local_140;
LAB_100349d58:
  *(ulong *)(pCVar10 + 0x68) = CONCAT44(local_f4,uStack_f8);
  *(ulong *)(pCVar10 + 0x60) = CONCAT44(uStack_fc,uStack_100);
  *(ulong *)(pCVar10 + 0x78) = CONCAT44(aiStack_f0[3],aiStack_f0[2]);
  *(ulong *)(pCVar10 + 0x70) = CONCAT44(aiStack_f0[1],aiStack_f0[0]);
  *(ulong *)(pCVar10 + 0x48) = CONCAT44(local_114,uStack_118);
  *(ulong *)(pCVar10 + 0x40) = CONCAT44(uStack_11c,uStack_120);
  *(ulong *)(pCVar10 + 0x58) = CONCAT44(local_104,uStack_108);
  *(ulong *)(pCVar10 + 0x50) = CONCAT44(uStack_10c,uStack_110);
  *(undefined8 *)(pCVar10 + 0xb4) = uStack_ac;
  *(ulong *)(pCVar10 + 0xac) = CONCAT44(aiStack_f0[0x10],aiStack_f0[0xf]);
  *(ulong *)(pCVar10 + 0x98) = CONCAT44(aiStack_f0[0xb],aiStack_f0[10]);
  *(ulong *)(pCVar10 + 0x90) = CONCAT44(aiStack_f0[9],aiStack_f0[8]);
  *(ulong *)(pCVar10 + 0xa8) = CONCAT44(aiStack_f0[0xf],aiStack_f0[0xe]);
  *(ulong *)(pCVar10 + 0xa0) = CONCAT44(aiStack_f0[0xd],aiStack_f0[0xc]);
  *(ulong *)(pCVar10 + 0x88) = CONCAT44(aiStack_f0[7],aiStack_f0[6]);
  *(ulong *)(pCVar10 + 0x80) = CONCAT44(aiStack_f0[5],aiStack_f0[4]);
  *(undefined8 *)(pCVar10 + 0x28) = uStack_138;
  *(undefined8 *)(pCVar10 + 0x20) = local_140;
  *(ulong *)(pCVar10 + 0x38) = CONCAT44(local_124,uStack_128);
  *(undefined8 *)(pCVar10 + 0x30) = local_130;
  uVar1 = *(long *)(param_1 + 0x18) + 4;
  if (*(ulong *)(param_1 + 0x28) < uVar1) {
    uVar20 = 0;
  }
  else {
    uVar20 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  if (uVar4 < 8) {
    *(ushort *)(this + 0xb0) = uVar4;
  }
  pCVar17 = *(CLeaderBoard **)(this + 0x70);
  pCVar23 = this + 0x70;
  while (pCVar18 = pCVar23, pCVar17 != (CLeaderBoard *)0x0) {
    while (pCVar10 = pCVar17, pCVar23 = pCVar10, *(ushort *)(pCVar10 + 0x20) <= uVar4) {
      if (uVar4 <= *(ushort *)(pCVar10 + 0x20)) goto LAB_100349e54;
      pCVar17 = *(CLeaderBoard **)(pCVar10 + 8);
      if (*(CLeaderBoard **)(pCVar10 + 8) == (CLeaderBoard *)0x0) {
        pCVar18 = pCVar10 + 8;
        goto LAB_100349e08;
      }
    }
    pCVar17 = *(CLeaderBoard **)pCVar10;
  }
LAB_100349e08:
  pCVar10 = operator_new(0x30);
  *(ushort *)(pCVar10 + 0x20) = uVar4;
  *(undefined8 *)(pCVar10 + 0x28) = 0;
  *(undefined8 *)pCVar10 = 0;
  *(undefined8 *)(pCVar10 + 8) = 0;
  *(CLeaderBoard **)(pCVar10 + 0x10) = pCVar23;
  *(CLeaderBoard **)pCVar18 = pCVar10;
  if (**(long **)(this + 0x68) != 0) {
    *(long *)(this + 0x68) = **(long **)(this + 0x68);
  }
  FUN_10000b484(*(undefined8 *)(this + 0x70),pCVar10);
  *(long *)(this + 0x78) = *(long *)(this + 0x78) + 1;
LAB_100349e54:
  *(ulong *)(pCVar10 + 0x28) = uVar20;
  uVar11 = gameswf::tu_timer::get_systime();
  pCVar17 = *(CLeaderBoard **)(this + 0x58);
  pCVar23 = this + 0x58;
  while (pCVar18 = pCVar23, pCVar17 != (CLeaderBoard *)0x0) {
    while (pCVar10 = pCVar17, *(ushort *)(pCVar10 + 0x20) <= uVar4) {
      if (uVar4 <= *(ushort *)(pCVar10 + 0x20)) goto LAB_100349ef4;
      pCVar17 = *(CLeaderBoard **)(pCVar10 + 8);
      if (*(CLeaderBoard **)(pCVar10 + 8) == (CLeaderBoard *)0x0) {
        pCVar23 = pCVar10 + 8;
        pCVar18 = pCVar10;
        goto LAB_100349ea8;
      }
    }
    pCVar23 = pCVar10;
    pCVar17 = *(CLeaderBoard **)pCVar10;
  }
LAB_100349ea8:
  pCVar10 = operator_new(0x30);
  *(ushort *)(pCVar10 + 0x20) = uVar4;
  *(undefined8 *)(pCVar10 + 0x28) = 0;
  *(undefined8 *)pCVar10 = 0;
  *(undefined8 *)(pCVar10 + 8) = 0;
  *(CLeaderBoard **)(pCVar10 + 0x10) = pCVar18;
  *(CLeaderBoard **)pCVar23 = pCVar10;
  if (**(long **)(this + 0x50) != 0) {
    *(long *)(this + 0x50) = **(long **)(this + 0x50);
  }
  FUN_10000b484(*(undefined8 *)(this + 0x58),pCVar10);
  *(long *)(this + 0x60) = *(long *)(this + 0x60) + 1;
LAB_100349ef4:
  lVar21 = 0;
  *(undefined8 *)(pCVar10 + 0x28) = uVar11;
  puVar6 = PTR_s_instance_100f7da60;
  pCVar23 = this + 0x28;
  do {
    if (aiStack_f0[lVar21 * 4] != 0) {
      pCVar12 = DatabaseMgr::GetTable<ItemPrototype>(*(DatabaseMgr **)puVar6);
      this_00 = operator_new(0x270);
      ItemPrototype::ItemPrototype(this_00);
      iVar9 = (**(code **)(*(long *)pCVar12 + 0x18))(pCVar12,aiStack_f0[lVar21 * 4],this_00);
      if (iVar9 != 0) {
        this_01 = operator_new(0x100);
        Item::Item(this_01);
        local_a0 = this_01;
        Item::LoadFromItemProto(this_01,this_00);
        pCVar18 = *(CLeaderBoard **)pCVar23;
        pCVar10 = pCVar18;
        pCVar14 = pCVar23;
        pCVar26 = pCVar23;
        pCVar17 = pCVar23;
        if (pCVar18 != (CLeaderBoard *)0x0) {
          do {
            while (uVar4 < *(ushort *)(pCVar10 + 0x20)) {
              pCVar10 = *(CLeaderBoard **)pCVar10;
              if (pCVar10 == (CLeaderBoard *)0x0) goto LAB_100349ff4;
            }
            if (uVar4 <= *(ushort *)(pCVar10 + 0x20)) {
              if (pCVar10 != pCVar23) goto joined_r0x00010034a094;
              break;
            }
            pCVar14 = pCVar10 + 8;
            pCVar10 = *(CLeaderBoard **)pCVar14;
          } while (*(CLeaderBoard **)pCVar14 != (CLeaderBoard *)0x0);
LAB_100349ff4:
          do {
            pCVar10 = pCVar18;
            pCVar14 = pCVar10;
            if (uVar4 < *(ushort *)(pCVar10 + 0x20)) {
              pCVar18 = *(CLeaderBoard **)pCVar10;
              pCVar26 = pCVar10;
              if (*(CLeaderBoard **)pCVar10 == (CLeaderBoard *)0x0) goto LAB_10034a018;
              goto LAB_100349ff4;
            }
            if (uVar4 <= *(ushort *)(pCVar10 + 0x20)) goto LAB_10034a064;
            pCVar18 = *(CLeaderBoard **)(pCVar10 + 8);
          } while (*(CLeaderBoard **)(pCVar10 + 8) != (CLeaderBoard *)0x0);
          pCVar26 = pCVar10 + 8;
        }
LAB_10034a018:
        pCVar10 = operator_new(0x40);
        *(ushort *)(pCVar10 + 0x20) = uVar4;
        *(undefined8 *)(pCVar10 + 0x30) = 0;
        *(undefined8 *)(pCVar10 + 0x38) = 0;
        *(undefined8 *)(pCVar10 + 0x28) = 0;
        *(undefined8 *)pCVar10 = 0;
        *(undefined8 *)(pCVar10 + 8) = 0;
        *(CLeaderBoard **)(pCVar10 + 0x10) = pCVar14;
        *(CLeaderBoard **)pCVar26 = pCVar10;
        if (**(long **)(this + 0x20) != 0) {
          *(long *)(this + 0x20) = **(long **)(this + 0x20);
        }
        FUN_10000b484(*(undefined8 *)(this + 0x28),pCVar10);
        *(long *)(this + 0x30) = *(long *)(this + 0x30) + 1;
LAB_10034a064:
        pCVar18 = pCVar10 + 0x28;
        pvVar13 = *(void **)pCVar18;
        if (pvVar13 != (void *)0x0) {
          *(void **)(pCVar10 + 0x30) = pvVar13;
          operator_delete(pvVar13);
          *(undefined8 *)pCVar18 = 0;
          *(undefined8 *)(pCVar10 + 0x30) = 0;
          *(undefined8 *)(pCVar10 + 0x38) = 0;
        }
        *(undefined8 *)pCVar18 = 0;
        *(undefined8 *)(pCVar10 + 0x30) = 0;
        *(undefined8 *)(pCVar10 + 0x38) = 0;
        pCVar18 = *(CLeaderBoard **)pCVar23;
joined_r0x00010034a094:
        while (pCVar10 = pCVar17, pCVar18 != (CLeaderBoard *)0x0) {
          while (pCVar14 = pCVar18, pCVar17 = pCVar14, *(ushort *)(pCVar14 + 0x20) <= uVar4) {
            if (uVar4 <= *(ushort *)(pCVar14 + 0x20)) goto LAB_10034a11c;
            pCVar18 = *(CLeaderBoard **)(pCVar14 + 8);
            if (*(CLeaderBoard **)(pCVar14 + 8) == (CLeaderBoard *)0x0) {
              pCVar10 = pCVar14 + 8;
              goto LAB_10034a0cc;
            }
          }
          pCVar18 = *(CLeaderBoard **)pCVar14;
        }
LAB_10034a0cc:
        pCVar14 = operator_new(0x40);
        *(ushort *)(pCVar14 + 0x20) = uVar4;
        *(undefined8 *)(pCVar14 + 0x30) = 0;
        *(undefined8 *)(pCVar14 + 0x38) = 0;
        *(undefined8 *)(pCVar14 + 0x28) = 0;
        *(undefined8 *)pCVar14 = 0;
        *(undefined8 *)(pCVar14 + 8) = 0;
        *(CLeaderBoard **)(pCVar14 + 0x10) = pCVar17;
        *(CLeaderBoard **)pCVar10 = pCVar14;
        if (**(long **)(this + 0x20) != 0) {
          *(long *)(this + 0x20) = **(long **)(this + 0x20);
        }
        FUN_10000b484(*(undefined8 *)(this + 0x28),pCVar14);
        *(long *)(this + 0x30) = *(long *)(this + 0x30) + 1;
LAB_10034a11c:
        local_180 = pCVar14 + 0x28;
        local_88 = *(undefined8 ********)(pCVar14 + 0x30);
        local_190 = &local_88;
        local_188 = &local_a0;
        if (local_88 < *(undefined8 ********)(pCVar14 + 0x38)) {
          *local_88 = (undefined8 ******)local_a0;
          pppppppuVar19 = local_88 + 1;
        }
        else {
          FUN_100015a00(&local_190);
          pppppppuVar19 = local_88;
        }
        *(undefined8 ********)(pCVar14 + 0x30) = pppppppuVar19;
      }
      pvVar13 = *(void **)(this_00 + 0x230);
      if (pvVar13 != (void *)0x0) {
        *(void **)(this_00 + 0x238) = pvVar13;
        operator_delete(pvVar13);
      }
      if ((char)this_00[0x22f] < '\0') {
        operator_delete(*(void **)(this_00 + 0x218));
        if (-1 < (char)this_00[0x207]) goto LAB_10034a16c;
LAB_10034a188:
        operator_delete(*(void **)(this_00 + 0x1f0));
        if ((char)this_00[0x1c7] < '\0') goto LAB_100349f14;
LAB_10034a198:
        IVar5 = this_00[0x19f];
      }
      else {
        if ((char)this_00[0x207] < '\0') goto LAB_10034a188;
LAB_10034a16c:
        if (-1 < (char)this_00[0x1c7]) goto LAB_10034a198;
LAB_100349f14:
        operator_delete(*(void **)(this_00 + 0x1b0));
        IVar5 = this_00[0x19f];
      }
      if ((char)IVar5 < '\0') {
        operator_delete(*(void **)(this_00 + 0x188));
      }
      operator_delete(this_00);
    }
    lVar21 = lVar21 + 1;
  } while (lVar21 != 5);
  uVar20 = *(ulong *)(param_1 + 0x18);
  uVar1 = uVar20 + 2;
  if (*(ulong *)(param_1 + 0x28) < uVar1) {
    local_19c = 0;
  }
  else {
    local_19c = (uint)*(ushort *)(*(long *)(param_1 + 0x10) + uVar20);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar2 = uVar20 + 4;
    uVar20 = uVar1;
    uVar1 = uVar2;
  }
  if (*(ulong *)(param_1 + 0x28) < uVar1) {
    local_1ac = 0;
  }
  else {
    local_1ac = (uint)*(ushort *)(*(long *)(param_1 + 0x10) + uVar20);
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  lVar21 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  pCVar26 = this + 0x40;
  pCVar17 = *(CLeaderBoard **)pCVar26;
  pCVar18 = pCVar17;
  pCVar10 = pCVar26;
  pCVar14 = pCVar26;
  pCVar23 = pCVar26;
  if (pCVar17 != (CLeaderBoard *)0x0) {
    do {
      while (uVar4 < *(ushort *)(pCVar18 + 0x20)) {
        pCVar18 = *(CLeaderBoard **)pCVar18;
        if (pCVar18 == (CLeaderBoard *)0x0) goto LAB_10034a290;
      }
      if (uVar4 <= *(ushort *)(pCVar18 + 0x20)) {
        if (pCVar18 != pCVar26) goto joined_r0x00010034a398;
        break;
      }
      pCVar10 = pCVar18 + 8;
      pCVar18 = *(CLeaderBoard **)pCVar10;
    } while (*(CLeaderBoard **)pCVar10 != (CLeaderBoard *)0x0);
LAB_10034a290:
    local_190 = (undefined8 *******)0x0;
    local_188 = (Item **)0x0;
    local_180 = (CLeaderBoard *)0x0;
    do {
      while (pCVar18 = pCVar17, pCVar10 = pCVar18, uVar4 < *(ushort *)(pCVar18 + 0x20)) {
        pCVar17 = *(CLeaderBoard **)pCVar18;
        pCVar14 = pCVar18;
        if (*(CLeaderBoard **)pCVar18 == (CLeaderBoard *)0x0) goto LAB_10034a2cc;
      }
      if (uVar4 <= *(ushort *)(pCVar18 + 0x20)) goto LAB_10034a318;
      pCVar17 = *(CLeaderBoard **)(pCVar18 + 8);
    } while (*(CLeaderBoard **)(pCVar18 + 8) != (CLeaderBoard *)0x0);
    pCVar14 = pCVar18 + 8;
  }
LAB_10034a2cc:
  local_180 = (CLeaderBoard *)0x0;
  local_188 = (Item **)0x0;
  local_190 = (undefined8 *******)0x0;
  pCVar18 = operator_new(0x40);
  *(ushort *)(pCVar18 + 0x20) = uVar4;
  *(undefined8 *)(pCVar18 + 0x30) = 0;
  *(undefined8 *)(pCVar18 + 0x38) = 0;
  *(undefined8 *)(pCVar18 + 0x28) = 0;
  *(undefined8 *)pCVar18 = 0;
  *(undefined8 *)(pCVar18 + 8) = 0;
  *(CLeaderBoard **)(pCVar18 + 0x10) = pCVar10;
  *(CLeaderBoard **)pCVar14 = pCVar18;
  if (**(long **)(this + 0x38) != 0) {
    *(long *)(this + 0x38) = **(long **)(this + 0x38);
  }
  FUN_10000b484(*(undefined8 *)(this + 0x40),pCVar18);
  *(long *)(this + 0x48) = *(long *)(this + 0x48) + 1;
LAB_10034a318:
  pCVar17 = pCVar18 + 0x28;
  pvVar13 = *(void **)pCVar17;
  if (pvVar13 != (void *)0x0) {
    pvVar24 = *(void **)(pCVar18 + 0x30);
    pvVar15 = pvVar13;
    if (pvVar13 != pvVar24) {
      do {
        pvVar24 = (void *)((long)pvVar24 + -0x50);
      } while (pvVar24 != pvVar13);
      pvVar15 = *(void **)pCVar17;
    }
    *(void **)(pCVar18 + 0x30) = pvVar13;
    operator_delete(pvVar15);
    *(undefined8 *)pCVar17 = 0;
    *(undefined8 *)(pCVar18 + 0x30) = 0;
    *(undefined8 *)(pCVar18 + 0x38) = 0;
  }
  *(undefined8 *)pCVar17 = 0;
  *(undefined8 *)(pCVar18 + 0x30) = 0;
  *(undefined8 *)(pCVar18 + 0x38) = 0;
  pCVar17 = *(CLeaderBoard **)pCVar26;
joined_r0x00010034a398:
  while (pCVar18 = pCVar23, pCVar17 != (CLeaderBoard *)0x0) {
    while (pCVar10 = pCVar17, *(ushort *)(pCVar10 + 0x20) <= uVar4) {
      if (uVar4 <= *(ushort *)(pCVar10 + 0x20)) goto LAB_10034a420;
      pCVar17 = *(CLeaderBoard **)(pCVar10 + 8);
      if (*(CLeaderBoard **)(pCVar10 + 8) == (CLeaderBoard *)0x0) {
        pCVar23 = pCVar10 + 8;
        pCVar18 = pCVar10;
        goto LAB_10034a3d0;
      }
    }
    pCVar23 = pCVar10;
    pCVar17 = *(CLeaderBoard **)pCVar10;
  }
LAB_10034a3d0:
  pCVar10 = operator_new(0x40);
  *(ushort *)(pCVar10 + 0x20) = uVar4;
  *(undefined8 *)(pCVar10 + 0x30) = 0;
  *(undefined8 *)(pCVar10 + 0x38) = 0;
  *(undefined8 *)(pCVar10 + 0x28) = 0;
  *(undefined8 *)pCVar10 = 0;
  *(undefined8 *)(pCVar10 + 8) = 0;
  *(CLeaderBoard **)(pCVar10 + 0x10) = pCVar18;
  *(CLeaderBoard **)pCVar23 = pCVar10;
  if (**(long **)(this + 0x38) != 0) {
    *(long *)(this + 0x38) = **(long **)(this + 0x38);
  }
  FUN_10000b484(*(undefined8 *)(this + 0x40),pCVar10);
  *(long *)(this + 0x48) = *(long *)(this + 0x48) + 1;
LAB_10034a420:
  for (lVar22 = *(long *)(pCVar10 + 0x30); *(long *)(pCVar10 + 0x28) != lVar22;
      lVar22 = lVar22 + -0x50) {
  }
  *(long *)(pCVar10 + 0x30) = *(long *)(pCVar10 + 0x28);
  pCVar17 = this + 0x88;
  pCVar23 = *(CLeaderBoard **)pCVar17;
  while (pCVar23 != (CLeaderBoard *)0x0) {
    if (uVar4 < *(ushort *)((long)pCVar23 + 0x1c)) {
      pCVar23 = *(CLeaderBoard **)pCVar23;
    }
    else {
      if (uVar4 <= *(ushort *)((long)pCVar23 + 0x1c)) {
        if (pCVar23 != pCVar17) {
          pCVar18 = pCVar23;
          pCVar10 = *(CLeaderBoard **)((long)pCVar23 + 8);
          if (*(CLeaderBoard **)((long)pCVar23 + 8) == (CLeaderBoard *)0x0) {
            do {
              pCVar14 = *(CLeaderBoard **)(pCVar18 + 0x10);
              bVar8 = pCVar18 != *(CLeaderBoard **)pCVar14;
              pCVar18 = pCVar14;
            } while (bVar8);
          }
          else {
            do {
              pCVar14 = pCVar10;
              pCVar10 = *(CLeaderBoard **)pCVar14;
            } while (*(CLeaderBoard **)pCVar14 != (CLeaderBoard *)0x0);
          }
          if (*(CLeaderBoard **)(this + 0x80) == pCVar23) {
            *(CLeaderBoard **)(this + 0x80) = pCVar14;
          }
          *(long *)(this + 0x90) = *(long *)(this + 0x90) + -1;
          FUN_100054440(*(CLeaderBoard **)pCVar17,pCVar23);
          operator_delete(pCVar23);
        }
        break;
      }
      pCVar23 = *(CLeaderBoard **)((long)pCVar23 + 8);
    }
  }
  pCVar18 = this + 0xa0;
  pCVar23 = *(CLeaderBoard **)pCVar18;
joined_r0x00010034a524:
  do {
    if (pCVar23 == (CLeaderBoard *)0x0) {
LAB_10034a5c0:
      local_180 = (CLeaderBoard *)0x0;
      uStack_178 = 0;
      local_170 = 0;
      local_160 = (void *)0x0;
      uStack_158 = 0;
      local_150 = 0;
      if (local_19c != 0) {
        uVar25 = 0;
        do {
          FUN_10034acac(&local_190,param_1);
          pCVar10 = *(CLeaderBoard **)pCVar26;
          pCVar23 = pCVar26;
          while (pCVar14 = pCVar23, pCVar10 != (CLeaderBoard *)0x0) {
            while (pCVar16 = pCVar10, *(ushort *)(pCVar16 + 0x20) <= uVar4) {
              if (uVar4 <= *(ushort *)(pCVar16 + 0x20)) goto LAB_10034a6c0;
              pCVar10 = *(CLeaderBoard **)(pCVar16 + 8);
              if (*(CLeaderBoard **)(pCVar16 + 8) == (CLeaderBoard *)0x0) {
                pCVar23 = pCVar16 + 8;
                pCVar14 = pCVar16;
                goto LAB_10034a66c;
              }
            }
            pCVar23 = pCVar16;
            pCVar10 = *(CLeaderBoard **)pCVar16;
          }
LAB_10034a66c:
          pCVar16 = operator_new(0x40);
          *(ushort *)(pCVar16 + 0x20) = uVar4;
          *(undefined8 *)(pCVar16 + 0x30) = 0;
          *(undefined8 *)(pCVar16 + 0x38) = 0;
          *(undefined8 *)(pCVar16 + 0x28) = 0;
          *(undefined8 *)pCVar16 = 0;
          *(undefined8 *)(pCVar16 + 8) = 0;
          *(CLeaderBoard **)(pCVar16 + 0x10) = pCVar14;
          *(CLeaderBoard **)pCVar23 = pCVar16;
          if (**(long **)(this + 0x38) != 0) {
            *(long *)(this + 0x38) = **(long **)(this + 0x38);
          }
          FUN_10000b484(*(undefined8 *)(this + 0x40),pCVar16);
          *(long *)(this + 0x48) = *(long *)(this + 0x48) + 1;
LAB_10034a6c0:
          local_90 = pCVar16 + 0x28;
          local_70[0] = *(ulong *)(pCVar16 + 0x30);
          local_a0 = (Item *)local_70;
          pppppppuStack_98 = &local_190;
          local_88 = &local_190;
          pCStack_80 = local_90;
          local_78 = (Item *)local_70;
          FUN_10034c050(local_70[0] < *(ulong *)(pCVar16 + 0x38),&local_88,&local_a0);
          *(ulong *)(pCVar16 + 0x30) = local_70[0];
          if (lVar21 != 0) {
            pCVar23 = local_180;
            if (-1 < local_170) {
              pCVar23 = (CLeaderBoard *)&local_180;
            }
            if (*(char *)(lVar21 + 0x1ef) < '\0') {
              iVar9 = _strcmp((char *)pCVar23,*(char **)(lVar21 + 0x1d8));
            }
            else {
              iVar9 = _strcmp((char *)pCVar23,(char *)(lVar21 + 0x1d8));
            }
            pCVar23 = pCVar17;
            if (iVar9 == 0) {
              while (pCVar14 = *(CLeaderBoard **)pCVar23, pCVar10 = pCVar23,
                    *(CLeaderBoard **)pCVar23 != (CLeaderBoard *)0x0) {
                while (pCVar23 = pCVar14, *(ushort *)(pCVar23 + 0x1c) <= uVar4) {
                  if (uVar4 <= *(ushort *)(pCVar23 + 0x1c)) goto LAB_10034a7a8;
                  pCVar14 = *(CLeaderBoard **)(pCVar23 + 8);
                  if (*(CLeaderBoard **)(pCVar23 + 8) == (CLeaderBoard *)0x0) {
                    pCVar10 = pCVar23 + 8;
                    goto LAB_10034a758;
                  }
                }
              }
LAB_10034a758:
              pCVar14 = operator_new(0x28);
              *(ushort *)(pCVar14 + 0x1c) = uVar4;
              *(undefined4 *)(pCVar14 + 0x20) = 0;
              *(undefined8 *)pCVar14 = 0;
              *(undefined8 *)(pCVar14 + 8) = 0;
              *(CLeaderBoard **)(pCVar14 + 0x10) = pCVar23;
              *(CLeaderBoard **)pCVar10 = pCVar14;
              if (**(long **)(this + 0x80) != 0) {
                *(long *)(this + 0x80) = **(long **)(this + 0x80);
              }
              FUN_10000b484(*(undefined8 *)(this + 0x88),pCVar14);
              *(long *)(this + 0x90) = *(long *)(this + 0x90) + 1;
              pCVar23 = pCVar14;
LAB_10034a7a8:
              uVar7 = local_148;
              *(uint *)(pCVar23 + 0x20) = uVar25;
              pCVar23 = pCVar18;
              while (pCVar14 = *(CLeaderBoard **)pCVar23, pCVar16 = pCVar23, pCVar10 = pCVar23,
                    *(CLeaderBoard **)pCVar23 != (CLeaderBoard *)0x0) {
                while (pCVar23 = pCVar14, *(ushort *)(pCVar23 + 0x1c) <= uVar4) {
                  if (uVar4 <= *(ushort *)(pCVar23 + 0x1c)) goto LAB_10034a834;
                  pCVar14 = *(CLeaderBoard **)(pCVar23 + 8);
                  if (*(CLeaderBoard **)(pCVar23 + 8) == (CLeaderBoard *)0x0) {
                    pCVar10 = pCVar23 + 8;
                    pCVar16 = pCVar23;
                    goto LAB_10034a7e4;
                  }
                }
              }
LAB_10034a7e4:
              pCVar23 = operator_new(0x28);
              *(ushort *)(pCVar23 + 0x1c) = uVar4;
              *(undefined4 *)(pCVar23 + 0x20) = 0;
              *(undefined8 *)pCVar23 = 0;
              *(undefined8 *)(pCVar23 + 8) = 0;
              *(CLeaderBoard **)(pCVar23 + 0x10) = pCVar16;
              *(CLeaderBoard **)pCVar10 = pCVar23;
              if (**(long **)(this + 0x98) != 0) {
                *(long *)(this + 0x98) = **(long **)(this + 0x98);
              }
              FUN_10000b484(*(undefined8 *)(this + 0xa0),pCVar23);
              *(long *)(this + 0xa8) = *(long *)(this + 0xa8) + 1;
LAB_10034a834:
              *(undefined4 *)(pCVar23 + 0x20) = uVar7;
            }
          }
          uVar25 = uVar25 + 1;
        } while (uVar25 != local_19c);
      }
      if (local_1ac != 0) {
        uVar25 = 0;
        do {
          FUN_10034acac(&local_190,param_1);
          if (local_19c < (uint)local_188) {
            pCVar10 = *(CLeaderBoard **)pCVar26;
            pCVar23 = pCVar26;
            while (pCVar14 = pCVar23, pCVar10 != (CLeaderBoard *)0x0) {
              while (pCVar16 = pCVar10, *(ushort *)(pCVar16 + 0x20) <= uVar4) {
                if (uVar4 <= *(ushort *)(pCVar16 + 0x20)) goto LAB_10034a930;
                pCVar10 = *(CLeaderBoard **)(pCVar16 + 8);
                if (*(CLeaderBoard **)(pCVar16 + 8) == (CLeaderBoard *)0x0) {
                  pCVar23 = pCVar16 + 8;
                  pCVar14 = pCVar16;
                  goto LAB_10034a8dc;
                }
              }
              pCVar23 = pCVar16;
              pCVar10 = *(CLeaderBoard **)pCVar16;
            }
LAB_10034a8dc:
            pCVar16 = operator_new(0x40);
            *(ushort *)(pCVar16 + 0x20) = uVar4;
            *(undefined8 *)(pCVar16 + 0x30) = 0;
            *(undefined8 *)(pCVar16 + 0x38) = 0;
            *(undefined8 *)(pCVar16 + 0x28) = 0;
            *(undefined8 *)pCVar16 = 0;
            *(undefined8 *)(pCVar16 + 8) = 0;
            *(CLeaderBoard **)(pCVar16 + 0x10) = pCVar14;
            *(CLeaderBoard **)pCVar23 = pCVar16;
            if (**(long **)(this + 0x38) != 0) {
              *(long *)(this + 0x38) = **(long **)(this + 0x38);
            }
            FUN_10000b484(*(undefined8 *)(this + 0x40),pCVar16);
            *(long *)(this + 0x48) = *(long *)(this + 0x48) + 1;
LAB_10034a930:
            local_90 = pCVar16 + 0x28;
            local_70[0] = *(ulong *)(pCVar16 + 0x30);
            pppppppuStack_98 = &local_190;
            local_a0 = (Item *)local_70;
            local_88 = pppppppuStack_98;
            pCStack_80 = local_90;
            local_78 = local_a0;
            FUN_10034c050(local_70[0] < *(ulong *)(pCVar16 + 0x38),&local_88,&local_a0);
            *(ulong *)(pCVar16 + 0x30) = local_70[0];
            if (lVar21 != 0) {
              pCVar23 = local_180;
              if (-1 < local_170) {
                pCVar23 = (CLeaderBoard *)&local_180;
              }
              if (*(char *)(lVar21 + 0x1ef) < '\0') {
                iVar9 = _strcmp((char *)pCVar23,*(char **)(lVar21 + 0x1d8));
              }
              else {
                iVar9 = _strcmp((char *)pCVar23,(char *)(lVar21 + 0x1d8));
              }
              if (iVar9 == 0) {
                pCVar10 = *(CLeaderBoard **)pCVar26;
                pCVar23 = pCVar26;
                while (pCVar14 = pCVar23, pCVar10 != (CLeaderBoard *)0x0) {
                  while (pCVar16 = pCVar10, *(ushort *)(pCVar16 + 0x20) <= uVar4) {
                    if (uVar4 <= *(ushort *)(pCVar16 + 0x20)) goto LAB_10034aa38;
                    pCVar10 = *(CLeaderBoard **)(pCVar16 + 8);
                    if (*(CLeaderBoard **)(pCVar16 + 8) == (CLeaderBoard *)0x0) {
                      pCVar23 = pCVar16 + 8;
                      pCVar14 = pCVar16;
                      goto LAB_10034a9e4;
                    }
                  }
                  pCVar23 = pCVar16;
                  pCVar10 = *(CLeaderBoard **)pCVar16;
                }
LAB_10034a9e4:
                pCVar16 = operator_new(0x40);
                *(ushort *)(pCVar16 + 0x20) = uVar4;
                *(undefined8 *)(pCVar16 + 0x30) = 0;
                *(undefined8 *)(pCVar16 + 0x38) = 0;
                *(undefined8 *)(pCVar16 + 0x28) = 0;
                *(undefined8 *)pCVar16 = 0;
                *(undefined8 *)(pCVar16 + 8) = 0;
                *(CLeaderBoard **)(pCVar16 + 0x10) = pCVar14;
                *(CLeaderBoard **)pCVar23 = pCVar16;
                if (**(long **)(this + 0x38) != 0) {
                  *(long *)(this + 0x38) = **(long **)(this + 0x38);
                }
                FUN_10000b484(*(undefined8 *)(this + 0x40),pCVar16);
                *(long *)(this + 0x48) = *(long *)(this + 0x48) + 1;
LAB_10034aa38:
                lVar22 = *(long *)(pCVar16 + 0x28);
                lVar3 = *(long *)(pCVar16 + 0x30);
                pCVar10 = *(CLeaderBoard **)pCVar17;
                pCVar23 = pCVar17;
                while (pCVar14 = pCVar23, pCVar10 != (CLeaderBoard *)0x0) {
                  while (pCVar23 = pCVar10, *(ushort *)(pCVar23 + 0x1c) <= uVar4) {
                    if (uVar4 <= *(ushort *)(pCVar23 + 0x1c)) goto LAB_10034aad4;
                    pCVar10 = *(CLeaderBoard **)(pCVar23 + 8);
                    if (*(CLeaderBoard **)(pCVar23 + 8) == (CLeaderBoard *)0x0) {
                      pCVar14 = pCVar23 + 8;
                      goto LAB_10034aa84;
                    }
                  }
                  pCVar10 = *(CLeaderBoard **)pCVar23;
                }
LAB_10034aa84:
                pCVar10 = operator_new(0x28);
                *(ushort *)(pCVar10 + 0x1c) = uVar4;
                *(undefined4 *)(pCVar10 + 0x20) = 0;
                *(undefined8 *)pCVar10 = 0;
                *(undefined8 *)(pCVar10 + 8) = 0;
                *(CLeaderBoard **)(pCVar10 + 0x10) = pCVar23;
                *(CLeaderBoard **)pCVar14 = pCVar10;
                if (**(long **)(this + 0x80) != 0) {
                  *(long *)(this + 0x80) = **(long **)(this + 0x80);
                }
                FUN_10000b484(*(undefined8 *)(this + 0x88),pCVar10);
                *(long *)(this + 0x90) = *(long *)(this + 0x90) + 1;
                pCVar23 = pCVar10;
LAB_10034aad4:
                uVar7 = local_148;
                *(int *)(pCVar23 + 0x20) = (int)(lVar3 - lVar22 >> 4) * -0x33333333 + -1;
                pCVar23 = pCVar18;
                while (pCVar10 = *(CLeaderBoard **)pCVar23, pCVar14 = pCVar23,
                      *(CLeaderBoard **)pCVar23 != (CLeaderBoard *)0x0) {
                  while (pCVar16 = pCVar10, pCVar23 = pCVar16, *(ushort *)(pCVar16 + 0x1c) <= uVar4)
                  {
                    if (uVar4 <= *(ushort *)(pCVar16 + 0x1c)) goto LAB_10034ab78;
                    pCVar10 = *(CLeaderBoard **)(pCVar16 + 8);
                    if (*(CLeaderBoard **)(pCVar16 + 8) == (CLeaderBoard *)0x0) {
                      pCVar23 = pCVar16 + 8;
                      pCVar14 = pCVar16;
                      goto LAB_10034ab28;
                    }
                  }
                }
LAB_10034ab28:
                pCVar16 = operator_new(0x28);
                *(ushort *)(pCVar16 + 0x1c) = uVar4;
                *(undefined4 *)(pCVar16 + 0x20) = 0;
                *(undefined8 *)pCVar16 = 0;
                *(undefined8 *)(pCVar16 + 8) = 0;
                *(CLeaderBoard **)(pCVar16 + 0x10) = pCVar14;
                *(CLeaderBoard **)pCVar23 = pCVar16;
                if (**(long **)(this + 0x98) != 0) {
                  *(long *)(this + 0x98) = **(long **)(this + 0x98);
                }
                FUN_10000b484(*(undefined8 *)(this + 0xa0),pCVar16);
                *(long *)(this + 0xa8) = *(long *)(this + 0xa8) + 1;
LAB_10034ab78:
                *(undefined4 *)(pCVar16 + 0x20) = uVar7;
              }
            }
          }
          uVar25 = uVar25 + 1;
        } while (uVar25 != local_1ac);
      }
      if (local_150 < 0) {
        operator_delete(local_160);
      }
      if (local_170 < 0) {
        operator_delete(local_180);
      }
      return uVar4;
    }
    if (uVar4 < *(ushort *)(pCVar23 + 0x1c)) {
      pCVar23 = *(CLeaderBoard **)pCVar23;
      goto joined_r0x00010034a524;
    }
    if (uVar4 <= *(ushort *)(pCVar23 + 0x1c)) {
      if (pCVar23 != pCVar18) {
        pCVar10 = pCVar23;
        pCVar14 = *(CLeaderBoard **)(pCVar23 + 8);
        if (*(CLeaderBoard **)(pCVar23 + 8) == (CLeaderBoard *)0x0) {
          do {
            pCVar16 = *(CLeaderBoard **)(pCVar10 + 0x10);
            bVar8 = pCVar10 != *(CLeaderBoard **)pCVar16;
            pCVar10 = pCVar16;
          } while (bVar8);
        }
        else {
          do {
            pCVar16 = pCVar14;
            pCVar14 = *(CLeaderBoard **)pCVar16;
          } while (*(CLeaderBoard **)pCVar16 != (CLeaderBoard *)0x0);
        }
        if (*(CLeaderBoard **)(this + 0x98) == pCVar23) {
          *(CLeaderBoard **)(this + 0x98) = pCVar16;
        }
        *(long *)(this + 0xa8) = *(long *)(this + 0xa8) + -1;
        FUN_100054440(*(CLeaderBoard **)pCVar18,pCVar23);
        operator_delete(pCVar23);
      }
      goto LAB_10034a5c0;
    }
    pCVar23 = *(CLeaderBoard **)(pCVar23 + 8);
  } while( true );
}

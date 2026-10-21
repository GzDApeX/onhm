// ==== HandleShowMerchandises @ 10004eb6c ====

/* CGameSession::HandleShowMerchandises(INetPacket&) */

void __thiscall CGameSession::HandleShowMerchandises(CGameSession *this,INetPacket *param_1)

{
  uint uVar1;
  undefined *puVar2;
  void *pvVar3;
  void *pvVar4;
  undefined8 *puVar5;
  int iVar6;
  IGM *this_00;
  Object *pOVar7;
  char *pcVar8;
  uint uVar9;
  long lVar10;
  ulong uVar11;
  ulong uVar12;
  long lVar13;
  int *piVar14;
  ulong uVar15;
  uint *puVar16;
  undefined8 *puVar17;
  DlgBuy *this_01;
  ulong uVar18;
  vector *pvVar19;
  ulong uVar20;
  ulong uVar21;
  undefined8 uVar22;
  undefined8 uVar23;
  undefined8 uVar24;
  undefined8 uVar25;
  undefined8 uVar26;
  void *local_210;
  void *pvStack_208;
  undefined8 local_200;
  Item aIStack_1f0 [32];
  int local_1d0;
  undefined4 uStack_1cc;
  undefined8 uStack_1c8;
  undefined8 local_1c0;
  undefined8 local_1b8;
  undefined8 uStack_1b0;
  undefined7 local_1a8;
  char cStack_1a1;
  undefined8 local_1a0;
  undefined8 uStack_198;
  undefined8 uStack_190;
  undefined8 uStack_188;
  undefined8 local_180;
  undefined8 uStack_178;
  undefined8 local_170;
  undefined8 uStack_168;
  undefined8 uStack_160;
  undefined8 uStack_158;
  undefined8 local_150;
  undefined8 uStack_148;
  undefined8 uStack_140;
  undefined8 uStack_138;
  undefined8 local_130;
  undefined8 uStack_128;
  undefined8 uStack_120;
  undefined8 uStack_118;
  undefined8 local_110;
  undefined4 uStack_108;
  undefined4 uStack_104;
  undefined4 uStack_100;
  undefined8 uStack_fc;
  undefined8 local_f0;
  undefined8 uStack_e8;
  undefined8 local_e0;
  undefined8 uStack_d8;
  undefined8 *local_d0;
  long alStack_c8 [2];
  undefined8 *local_b8;
  undefined8 *local_b0;
  undefined8 uStack_a8;
  undefined8 *local_a0;
  undefined8 *local_98;
  undefined8 local_90;
  undefined8 *puStack_88;
  undefined8 *local_80;
  undefined8 uStack_78;
  long local_70;
  
  puVar2 = PTR_s_instance_100f7db78;
  local_70 = *(long *)PTR____stack_chk_guard_100f7c500;
  this_00 = *(IGM **)PTR_s_instance_100f7db78;
  if ((this_00 == (IGM *)0x0) || (this_01 = *(DlgBuy **)(this_00 + 0x380), this_01 == (DlgBuy *)0x0)
     ) goto LAB_10004f1c4;
  this_01[0x260] = (DlgBuy)0x0;
  IGM::ClearAllGoodsTab(this_00);
  DAT_100fdb528 = DAT_100fdb520;
  puStack_88 = (undefined8 *)0x0;
  local_90 = 0;
  uStack_78 = 0;
  local_80 = (undefined8 *)0x0;
  uStack_a8 = 0;
  local_b0 = (undefined8 *)0x0;
  local_98 = (undefined8 *)0x0;
  local_a0 = (undefined8 *)0x0;
  alStack_c8[0] = 0;
  local_d0 = (undefined8 *)0x0;
  local_b8 = (undefined8 *)0x0;
  alStack_c8[1] = 0;
  local_e0 = 0;
  uStack_d8 = 0;
  local_f0 = 0;
  uStack_e8 = 0;
  local_210 = (void *)0x0;
  pvStack_208 = (void *)0x0;
  lVar10 = *(long *)(param_1 + 0x18);
  local_200 = 0;
  if (*(ulong *)(param_1 + 0x28) - lVar10 < 4) {
LAB_10004f01c:
    DAT_100fdb528 = DAT_100fdb520;
    DlgBuy::ClearItem(this_01);
    (**(code **)(*(long *)this_01 + 0x88))(this_01,0,1);
    DlgGoodsDesc::_Close(SUB81(*(undefined8 *)(*(long *)puVar2 + 0x398),0));
    puVar2 = PTR_s_instance_100f7dbe0;
    if ((DAT_100fdb538 == 1) &&
       (lVar10 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0), lVar10 != 0)) {
      ObjectMgr::GetHero(*(ObjectMgr **)puVar2);
      pcVar8 = (char *)CStringManager::GetString(0x8b6);
      Hero::ReportError(pcVar8,0);
    }
  }
  else {
    if (*(ulong *)(param_1 + 0x28) < lVar10 + 4U) {
      uVar9 = 0;
    }
    else {
      uVar9 = *(uint *)(*(long *)(param_1 + 0x10) + lVar10);
      *(ulong *)(param_1 + 0x18) = lVar10 + 4U;
    }
    if (uVar9 == 0 && (DAT_100fdb538 & 1) == 0) {
      uVar9 = 1;
    }
    if ((uVar9 - 5 < 0xfffffffc) || ((uVar9 != 4 & DAT_100fdb538) != 0)) goto LAB_10004f01c;
    uVar21 = 0;
    uVar20 = 0;
    do {
      uVar11 = *(ulong *)(param_1 + 0x28);
      uVar15 = *(ulong *)(param_1 + 0x18);
      if (uVar11 - uVar15 < 0xc) goto LAB_10004f01c;
      uVar18 = uVar15 + 4;
      if (uVar11 < uVar18) {
        uVar12 = uVar18;
        if (uVar11 < uVar18) goto LAB_10004ecec;
LAB_10004ecac:
        uVar18 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar15);
        *(ulong *)(param_1 + 0x18) = uVar12;
        uVar15 = uVar12;
        uVar12 = uVar12 + 4;
      }
      else {
        *(undefined4 *)((long)&local_e0 + uVar21 * 4) =
             *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar15);
        *(ulong *)(param_1 + 0x18) = uVar18;
        uVar12 = uVar15 + 8;
        uVar15 = uVar18;
        if (uVar12 <= uVar11) goto LAB_10004ecac;
LAB_10004ecec:
        uVar18 = 0;
      }
      if (uVar12 <= uVar11) {
        *(undefined4 *)((long)&local_f0 + uVar21 * 4) =
             *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar15);
        *(ulong *)(param_1 + 0x18) = uVar15 + 4;
      }
      if ((0x400 < uVar18) || (uVar20 = uVar20 + uVar18, 0x400 < uVar20)) goto LAB_10004f01c;
      if (uVar18 != 0) {
        uVar15 = 0;
        do {
          uVar11 = *(long *)(param_1 + 0x28) - *(long *)(param_1 + 0x18);
          if (uVar11 < 0x44) goto LAB_10004f01c;
          lVar10 = *(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18);
          uVar1 = *(uint *)(lVar10 + 0x40);
          lVar13 = (ulong)uVar1 * 8;
          if ((9 < uVar1 || uVar11 < lVar13 + 0x60U) || (3 < *(uint *)(lVar10 + lVar13 + 0x44)))
          goto LAB_10004f01c;
          Item::Item(aIStack_1f0);
          if (*(long *)(param_1 + 0x18) + 8U <= *(ulong *)(param_1 + 0x28)) {
            *(ulong *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 8U;
          }
          Item::LoadFromCreatePacket((INetPacket *)aIStack_1f0);
          puVar17 = (&local_d0)[uVar21 * 3];
          pOVar7 = (Object *)alStack_c8[uVar21 * 3];
          lVar10 = (long)pOVar7 - (long)puVar17;
          if (lVar10 != 0) {
            lVar10 = lVar10 >> 8;
            piVar14 = (int *)(puVar17 + 4);
            do {
              if (*piVar14 == local_1d0) {
                Item::~Item(aIStack_1f0);
                goto LAB_10004f01c;
              }
              piVar14 = piVar14 + 0x40;
              lVar10 = lVar10 + -1;
            } while (lVar10 != 0);
          }
          if (pOVar7 < (Object *)alStack_c8[uVar21 * 3 + 1]) {
            Object::Object(pOVar7,(Object *)aIStack_1f0);
            *(undefined ***)pOVar7 = &PTR__Item_100e776c8;
            *(undefined8 *)(pOVar7 + 0x30) = local_1c0;
            *(undefined8 *)(pOVar7 + 0x28) = uStack_1c8;
            *(ulong *)(pOVar7 + 0x20) = CONCAT44(uStack_1cc,local_1d0);
            if (cStack_1a1 < '\0') {
              FUN_10000f614(pOVar7 + 0x38,local_1b8,uStack_1b0);
            }
            else {
              *(ulong *)(pOVar7 + 0x48) = CONCAT17(cStack_1a1,local_1a8);
              *(undefined8 *)(pOVar7 + 0x40) = uStack_1b0;
              *(undefined8 *)(pOVar7 + 0x38) = local_1b8;
            }
            *(undefined8 *)(pOVar7 + 0x68) = uStack_188;
            *(undefined8 *)(pOVar7 + 0x60) = uStack_190;
            *(undefined8 *)(pOVar7 + 0x78) = uStack_178;
            *(undefined8 *)(pOVar7 + 0x70) = local_180;
            *(undefined8 *)(pOVar7 + 0x58) = uStack_198;
            *(undefined8 *)(pOVar7 + 0x50) = local_1a0;
            *(undefined8 *)(pOVar7 + 0xa8) = uStack_148;
            *(undefined8 *)(pOVar7 + 0xa0) = local_150;
            *(undefined8 *)(pOVar7 + 0xb8) = uStack_138;
            *(undefined8 *)(pOVar7 + 0xb0) = uStack_140;
            *(undefined8 *)(pOVar7 + 0x88) = uStack_168;
            *(undefined8 *)(pOVar7 + 0x80) = local_170;
            *(undefined8 *)(pOVar7 + 0x98) = uStack_158;
            *(undefined8 *)(pOVar7 + 0x90) = uStack_160;
            *(undefined8 *)(pOVar7 + 0xf4) = uStack_fc;
            *(ulong *)(pOVar7 + 0xec) = CONCAT44(uStack_100,uStack_104);
            *(undefined8 *)(pOVar7 + 0xd8) = uStack_118;
            *(undefined8 *)(pOVar7 + 0xd0) = uStack_120;
            *(ulong *)(pOVar7 + 0xe8) = CONCAT44(uStack_104,uStack_108);
            *(undefined8 *)(pOVar7 + 0xe0) = local_110;
            *(undefined8 *)(pOVar7 + 200) = uStack_128;
            *(undefined8 *)(pOVar7 + 0xc0) = local_130;
            pOVar7 = pOVar7 + 0x100;
          }
          else {
            pOVar7 = (Object *)FUN_100054c84(&local_d0 + uVar21 * 3,aIStack_1f0);
          }
          alStack_c8[uVar21 * 3] = (long)pOVar7;
          Item::~Item(aIStack_1f0);
          uVar15 = uVar15 + 1;
        } while (uVar15 != uVar18);
      }
      uVar22 = DAT_100fdb530;
      pvVar4 = DAT_100fdb528;
      pvVar3 = DAT_100fdb520;
      uVar21 = uVar21 + 1;
    } while (uVar21 != uVar9);
    lVar10 = *(long *)(param_1 + 0x18);
    if (DAT_100fdb538 == 1) {
      iVar6 = FUN_100054a18(*(long *)(param_1 + 0x10) + lVar10,*(long *)(param_1 + 0x28) - lVar10,
                            &local_210);
      if ((iVar6 == 0) ||
         (((long)pvStack_208 - (long)local_210 >> 4) * -0x5555555555555555 - uVar20 != 0))
      goto LAB_10004f01c;
      if (pvStack_208 != local_210) {
        uVar21 = 0;
        if (uVar20 < 2) {
          uVar20 = 1;
        }
        do {
          puVar16 = (uint *)((long)local_210 + uVar21 * 0x30);
          uVar1 = *puVar16;
          if ((uVar9 <= uVar1) || (puVar16[3] != *(uint *)((long)&local_f0 + (ulong)uVar1 * 4)))
          goto LAB_10004f01c;
          lVar10 = alStack_c8[(ulong)uVar1 * 3] - (long)(&local_d0)[(ulong)uVar1 * 3];
          if (lVar10 == 0) goto LAB_10004f01c;
          lVar10 = lVar10 >> 8;
          puVar17 = (undefined8 *)((long)(&local_d0)[(ulong)uVar1 * 3] + 0xc4);
          while (*(uint *)((long)puVar17 + -0xa4) != puVar16[1]) {
            puVar17 = puVar17 + 0x20;
            lVar10 = lVar10 + -1;
            if (lVar10 == 0) goto LAB_10004f01c;
          }
          if ((*(uint *)(puVar17 + -0x14) != puVar16[2]) ||
             (*(uint *)(*(long *)((long)puVar17 + -0xac) + 0xc) != puVar16[4])) goto LAB_10004f01c;
          uVar23 = *(undefined8 *)(puVar16 + 2);
          uVar22 = *(undefined8 *)puVar16;
          uVar24 = *(undefined8 *)(puVar16 + 4);
          uVar26 = *(undefined8 *)(puVar16 + 10);
          uVar25 = *(undefined8 *)(puVar16 + 8);
          puVar17[3] = *(undefined8 *)(puVar16 + 6);
          puVar17[2] = uVar24;
          puVar17[5] = uVar26;
          puVar17[4] = uVar25;
          puVar17[1] = uVar23;
          *puVar17 = uVar22;
          uVar21 = uVar21 + 1;
        } while (uVar21 != uVar20);
      }
      *(undefined8 *)(param_1 + 0x18) = *(undefined8 *)(param_1 + 0x28);
      uVar22 = DAT_100fdb530;
      pvVar4 = DAT_100fdb528;
      pvVar3 = DAT_100fdb520;
      DAT_100fdb528 = pvStack_208;
      DAT_100fdb520 = local_210;
      pvStack_208 = pvVar4;
      local_210 = pvVar3;
      DAT_100fdb530 = local_200;
      local_200 = uVar22;
      if ((DAT_100fdb538 & 1) != 0) {
        DlgGoodsDesc::_Close(SUB81(*(undefined8 *)(*(long *)puVar2 + 0x398),0));
      }
    }
    else {
      if (*(long *)(param_1 + 0x28) != lVar10) goto LAB_10004f01c;
      DAT_100fdb528 = pvStack_208;
      DAT_100fdb520 = local_210;
      pvStack_208 = pvVar4;
      local_210 = pvVar3;
      DAT_100fdb530 = local_200;
      local_200 = uVar22;
    }
    if (uVar9 != 0) {
      uVar21 = 0;
      pvVar19 = (vector *)&local_d0;
      do {
        IGM::UpdateGoodsTab(*(IGM **)puVar2,pvVar19,*(int *)((long)&local_e0 + uVar21 * 4),
                            *(int *)((long)&local_f0 + uVar21 * 4),(int)uVar21);
        uVar21 = uVar21 + 1;
        pvVar19 = pvVar19 + 0x18;
      } while (uVar9 != uVar21);
    }
    IGM::FinishGoodsTabAdded(*(IGM **)puVar2,uVar9);
    if (DAT_100fdb538 == 1) {
      DlgBuy::SetListType(this_01,1);
    }
  }
  if (local_210 != (void *)0x0) {
    pvStack_208 = local_210;
    operator_delete(local_210);
  }
  puVar5 = puStack_88;
  puVar17 = local_80;
  if (puStack_88 != (undefined8 *)0x0) {
    while (puVar5 != puVar17) {
      puVar17 = puVar17 + -0x20;
      (**(code **)*puVar17)(puVar17);
    }
    local_80 = puVar5;
    operator_delete(puStack_88);
  }
  puVar5 = local_a0;
  puVar17 = local_98;
  if (local_a0 != (undefined8 *)0x0) {
    while (puVar5 != puVar17) {
      puVar17 = puVar17 + -0x20;
      (**(code **)*puVar17)(puVar17);
    }
    local_98 = puVar5;
    operator_delete(local_a0);
  }
  puVar5 = local_b8;
  puVar17 = local_b0;
  if (local_b8 != (undefined8 *)0x0) {
    while (puVar5 != puVar17) {
      puVar17 = puVar17 + -0x20;
      (**(code **)*puVar17)(puVar17);
    }
    local_b0 = puVar5;
    operator_delete(local_b8);
  }
  puVar5 = local_d0;
  puVar17 = (undefined8 *)alStack_c8[0];
  if (local_d0 != (undefined8 *)0x0) {
    while (puVar5 != puVar17) {
      puVar17 = puVar17 + -0x20;
      (**(code **)*puVar17)(puVar17);
    }
    alStack_c8[0] = (long)puVar5;
    operator_delete(local_d0);
  }
LAB_10004f1c4:
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_70) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}

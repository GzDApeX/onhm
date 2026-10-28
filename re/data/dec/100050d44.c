// ==== FUN_100050d44 @ 100050d44 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_100050d44(void)

{
  uint uVar1;
  ulong uVar2;
  int iVar3;
  long lVar4;
  long lVar5;
  undefined8 *puVar6;
  long lVar7;
  long lVar8;
  bool bVar9;
  undefined8 *puVar10;
  long lVar11;
  ulong uVar12;
  undefined6 local_d8;
  undefined2 uStack_d2;
  undefined6 local_d0;
  undefined2 uStack_ca;
  void *local_c8;
  undefined8 uStack_c0;
  long lStack_b8;
  undefined6 local_b0;
  undefined2 uStack_aa;
  undefined6 uStack_a8;
  undefined2 uStack_a2;
  long lStack_a0;
  void *local_98;
  undefined8 uStack_90;
  long local_88;
  void *pvStack_80;
  undefined8 uStack_78;
  long lStack_70;
  undefined6 *local_68;
  
  for (puVar6 = DAT_100fdb550; puVar6 != (undefined8 *)0x0; puVar6 = (undefined8 *)*puVar6) {
    while ((ulong)puVar6[4] <= DAT_100fdb5d8) {
      if (DAT_100fdb5d8 <= (ulong)puVar6[4]) {
        puVar10 = (undefined8 *)0x0;
        if ((undefined8 **)puVar6 != &DAT_100fdb550) {
          puVar10 = puVar6 + 5;
        }
        goto LAB_100050dbc;
      }
      puVar6 = (undefined8 *)puVar6[1];
      if (puVar6 == (undefined8 *)0x0) goto LAB_100050da0;
    }
  }
LAB_100050da0:
  puVar10 = (undefined8 *)0x0;
LAB_100050dbc:
  lVar4 = ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,DAT_100fdb5d8);
  if (lVar4 == 0) {
    lVar4 = 0;
  }
  else if (((**(uint **)(lVar4 + 0x18) ^ 0xffffffff) & 0x40a) != 0) {
    lVar4 = 0;
  }
  lVar5 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  uStack_c0 = 0;
  lStack_b8 = 0;
  uStack_a8 = 0;
  local_b0 = 0;
  uStack_aa = 0;
  FUN_100055aac(&DAT_100fdb580);
  _DAT_100fdb580 = 0;
  _DAT_100fdb588 = 0;
  DAT_100fdb590 = 0;
  DAT_100fdb598 = 0;
  local_d0 = 0;
  uStack_ca = 0;
  local_c8 = (void *)0x0;
  local_d8 = 0;
  uStack_d2 = 0;
  DAT_100fdb5a0 = 0;
  DAT_100fdb5a8._0_6_ = 0;
  DAT_100fdb5a8._6_2_ = 0;
  uRam0000000100fdb5b0 = 0;
  DAT_100fdb5b2 = 0;
  uRam0000000100fdb5b4 = 0;
  DAT_100fdb5b5 = 0;
  local_68 = &local_d8;
  FUN_10005511c(&local_68);
  DAT_100fdb598 = DAT_100fdb5d8;
  if (puVar10 == (undefined8 *)0x0) {
    DAT_100fdb5a0 = 0;
    DAT_100fdb5b5 = 0xc;
  }
  else {
    DAT_100fdb5a0 = puVar10[1];
    DAT_100fdb5b5 = 0xc;
    if (((lVar4 != 0) && (lVar5 != 0)) && (iVar3 = FUN_1000506b4(), iVar3 != 0)) {
      if (DAT_100fdb5c8 == DAT_100fdb5c0) {
        DAT_100fdb5b5 = 0xc;
      }
      else {
        lVar11 = 0;
        bVar9 = false;
        uVar12 = 0;
        lVar7 = DAT_100fdb5c0;
        lVar8 = DAT_100fdb5c8;
        do {
          if ((*(int *)(lVar7 + lVar11 + 4) == *(int *)(lVar4 + 0x760)) &&
             (uVar1 = *(int *)(*(long *)(lVar5 + 0x18) + 0x84) - 1,
             uVar1 < 4 && (1 << (ulong)(uVar1 & 0x1f) & *(uint *)(lVar7 + lVar11 + 8)) != 0)) {
            local_d0 = 0;
            local_d8 = 0;
            uStack_d2 = 0;
            uStack_c0 = 0;
            local_c8 = (void *)0x0;
            local_b0 = 0;
            uStack_aa = 0;
            lStack_b8 = 0;
            lStack_a0 = 0;
            uStack_a8 = 0;
            uStack_a2 = 0;
            uStack_90 = 0;
            local_98 = (void *)0x0;
            pvStack_80 = (void *)0x0;
            local_88 = 0;
            lStack_70 = 0;
            uStack_78 = 0;
            iVar3 = FUN_100050864(lVar5,*(undefined4 *)(lVar7 + lVar11 + 0xc),&local_d8,1);
            uVar2 = _DAT_100fdb588;
            if (iVar3 != 0) {
              if (_DAT_100fdb588 < DAT_100fdb590) {
                FUN_100055564(_DAT_100fdb588,&local_d8);
                _DAT_100fdb588 = uVar2 + 0x70;
              }
              else {
                _DAT_100fdb588 = FUN_1000556b0(&DAT_100fdb580,&local_d8);
              }
            }
            if (lStack_70 < 0) {
              operator_delete(pvStack_80);
            }
            if (local_88 < 0) {
              operator_delete(local_98);
            }
            if (lStack_a0 < 0) {
              operator_delete((void *)CONCAT26(uStack_aa,local_b0));
            }
            if (lStack_b8 < 0) {
              operator_delete(local_c8);
            }
            bVar9 = true;
            lVar7 = DAT_100fdb5c0;
            lVar8 = DAT_100fdb5c8;
          }
          uVar12 = uVar12 + 1;
          lVar11 = lVar11 + 0x14;
        } while (uVar12 < (ulong)((lVar8 - lVar7 >> 2) * -0x3333333333333333));
        DAT_100fdb5b5 = 0;
        if (!bVar9) {
          DAT_100fdb5b5 = 0xc;
        }
      }
      DAT_100fdb5b2 = (short)((uint)(DAT_100fdb588 - DAT_100fdb580) >> 4) * 0x6db7;
    }
  }
  return;
}

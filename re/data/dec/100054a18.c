// ==== FUN_100054a18 @ 100054a18 ====

undefined8 FUN_100054a18(int *param_1,ulong param_2,long *param_3)

{
  int iVar1;
  uint uVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  void *pvVar6;
  undefined8 *puVar7;
  long lVar8;
  uint *puVar9;
  uint *puVar10;
  ulong uVar11;
  undefined8 uVar12;
  uint local_c8;
  uint uStack_c4;
  uint uStack_c0;
  uint uStack_bc;
  uint local_b8;
  uint uStack_b4;
  uint uStack_b0;
  uint uStack_ac;
  int local_a8;
  uint uStack_a4;
  uint uStack_a0;
  uint uStack_9c;
  void *local_98;
  undefined8 *local_90;
  undefined8 *local_88;
  undefined8 **local_80;
  uint *puStack_78;
  void **local_70;
  undefined8 *local_68;
  
  pvVar6 = (void *)*param_3;
  param_3[1] = (long)pvVar6;
  if (param_1 == (int *)0x0) {
    return 0;
  }
  if (param_2 < 0x10) {
    return 0;
  }
  if ((*param_1 == 0x4e4b5031) && (param_1[1] == 3)) {
    iVar1 = param_1[3];
    if (iVar1 < 1) {
      return 0;
    }
    uVar2 = param_1[2];
    if (0x400 < uVar2) {
      return 0;
    }
    if (param_2 == (ulong)uVar2 * 0x2c + 0x10) {
      local_98 = (void *)0x0;
      local_90 = (undefined8 *)0x0;
      local_88 = (undefined8 *)0x0;
      if (uVar2 == 0) {
        local_88 = (undefined8 *)0x0;
        puVar7 = (undefined8 *)0x0;
        local_98 = (void *)0x0;
      }
      else {
        uVar11 = 0;
        do {
          puVar10 = (uint *)(param_1 + uVar11 * 0xb + 4);
          local_c8 = *puVar10;
          uStack_c4 = puVar10[1];
          uVar12 = *(undefined8 *)puVar10;
          uStack_c0 = puVar10[2];
          uStack_bc = puVar10[3];
          uVar3 = *(undefined8 *)(puVar10 + 2);
          local_b8 = puVar10[4];
          uStack_b4 = puVar10[5];
          uVar4 = *(undefined8 *)(puVar10 + 4);
          uStack_b0 = puVar10[6];
          uStack_ac = puVar10[7];
          uStack_a4 = puVar10[8];
          uStack_a0 = puVar10[9];
          uStack_9c = puVar10[10];
          uVar5 = *(undefined8 *)(puVar10 + 9);
          local_a8 = iVar1;
          if (((((((3 < local_c8 || uStack_c0 == 0) || (int)local_b8 < 1) || (int)uStack_b4 < 1) ||
                uStack_b0 != 1) || uStack_bc != 5) || 1 < uStack_ac) || (0x270 < uStack_9c >> 4)) {
LAB_100054c44:
            uVar12 = 0;
            goto LAB_100054c48;
          }
          if (uStack_a4 != 0) {
            if ((-1 < (int)uStack_a4) && (0 < (int)uStack_a0)) goto LAB_100054b54;
            goto LAB_100054c44;
          }
          if (uStack_9c != 0 || uStack_a0 != 0) goto LAB_100054c44;
LAB_100054b54:
          if ((long)local_90 - (long)local_98 != 0) {
            lVar8 = ((long)local_90 - (long)local_98 >> 4) * -0x5555555555555555;
            puVar9 = (uint *)((long)local_98 + 4);
            do {
              if ((puVar9[-1] == local_c8) && (*puVar9 == uStack_c4)) goto LAB_100054c44;
              puVar9 = puVar9 + 0xc;
              lVar8 = lVar8 + -1;
            } while (lVar8 != 0);
          }
          local_80 = &local_68;
          puStack_78 = &local_c8;
          local_70 = &local_98;
          if (local_90 < local_88) {
            local_90[3] = *(undefined8 *)(puVar10 + 6);
            local_90[2] = uVar4;
            local_90[5] = uVar5;
            local_90[4] = CONCAT44(uStack_a4,iVar1);
            local_90[1] = uVar3;
            *local_90 = uVar12;
            local_68 = local_90 + 6;
          }
          else {
            local_68 = local_90;
            FUN_100055020(&local_80);
          }
          local_90 = local_68;
          uVar11 = uVar11 + 1;
        } while (uVar11 != uVar2);
        pvVar6 = (void *)*param_3;
        puVar7 = local_68;
      }
      *param_3 = (long)local_98;
      param_3[1] = (long)puVar7;
      puVar7 = (undefined8 *)param_3[2];
      param_3[2] = (long)local_88;
      uVar12 = 1;
      local_98 = pvVar6;
      local_88 = puVar7;
LAB_100054c48:
      if (local_98 == (void *)0x0) {
        return uVar12;
      }
      local_90 = local_98;
      operator_delete(local_98);
      return uVar12;
    }
  }
  return 0;
}

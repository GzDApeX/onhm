// ==== FUN_100053110 @ 100053110 ====

/* WARNING: Type propagation algorithm not settling */

bool FUN_100053110(long *param_1,undefined8 *param_2,byte *param_3,undefined4 *param_4)

{
  int iVar1;
  void *pvVar2;
  ulong uVar3;
  byte bVar4;
  ulong uVar5;
  ulong uVar6;
  byte bVar7;
  byte bVar8;
  ulong uVar9;
  byte bVar10;
  undefined1 uVar11;
  byte bVar12;
  undefined8 uVar13;
  ulong uVar14;
  int *piVar15;
  char cVar16;
  undefined4 uVar17;
  long lVar18;
  undefined8 *puVar19;
  uint uVar20;
  int local_c4;
  int iStack_c0;
  int iStack_bc;
  undefined4 uStack_b8;
  undefined4 local_b4;
  undefined8 **local_b0;
  int *piStack_a8;
  undefined8 *local_a0;
  undefined1 uStack_98;
  undefined7 local_97;
  undefined1 uStack_90;
  undefined7 uStack_8f;
  uint uStack_88;
  undefined4 local_84;
  undefined3 uStack_80;
  long *local_70;
  ulong local_68;
  byte local_60;
  undefined8 *local_58;
  
  if ((param_1[1] - *param_1) - 0xaceU < 0xfffffffffffff55f) {
    return false;
  }
  local_60 = 1;
  local_68 = 1;
  uVar20 = (uint)*(byte *)*param_1;
  if (uVar20 - 6 < 0xfffffffe) {
    return false;
  }
  uStack_8f = 0;
  uStack_88 = uStack_88 & 0xffffff00;
  uStack_90 = 0;
  piStack_a8 = (int *)0x0;
  local_b0 = (undefined8 **)0x0;
  uStack_98 = 0;
  local_97 = 0;
  local_a0 = (undefined8 *)0x0;
  local_84 = 0;
  uStack_80 = 0;
  param_2[1] = 0;
  *param_2 = 0;
  param_2[3] = 0;
  param_2[2] = 0;
  param_2[5] = (ulong)uStack_88;
  param_2[4] = 0;
  *(undefined4 *)((long)param_2 + 0x2f) = 0;
  puVar19 = param_2 + 7;
  pvVar2 = (void *)*puVar19;
  local_70 = param_1;
  if (pvVar2 != (void *)0x0) {
    param_2[8] = pvVar2;
    operator_delete(pvVar2);
  }
  param_2[0xb] = 0;
  *puVar19 = 0;
  param_2[8] = 0;
  *(undefined2 *)(param_2 + 10) = 0;
  param_2[9] = 0;
  *(undefined8 *)((long)param_2 + 0x5e) = 0;
  if (*(char *)((long)param_2 + 0x7f) < '\0') {
    operator_delete((void *)param_2[0xd]);
  }
  param_2[0xd] = 0;
  param_2[0xe] = 0;
  param_2[0xf] = 0;
  if (*(char *)((long)param_2 + 0x97) < '\0') {
    operator_delete((void *)param_2[0x10]);
  }
  param_2[0x10] = 0;
  param_2[0x11] = 0;
  param_2[0x12] = 0;
  if (*(char *)((long)param_2 + 0xaf) < '\0') {
    operator_delete((void *)param_2[0x13]);
  }
  param_2[0x13] = 0;
  param_2[0x14] = 0;
  param_2[0x15] = 0;
  if (*(char *)((long)param_2 + 199) < '\0') {
    operator_delete((void *)param_2[0x16]);
  }
  param_2[0x16] = 0;
  param_2[0x17] = 0;
  *(undefined2 *)(param_2 + 0x19) = 0;
  param_2[0x18] = 0;
  *(undefined2 *)((long)param_2 + 0xca) = 5;
  *(undefined1 *)((long)param_2 + 0xcc) = 0;
  *(undefined4 *)(param_2 + 0x1a) = 0;
  *(bool *)(param_2 + 0x19) = uVar20 == 5;
  if ((ulong)(param_1[1] - *param_1) < 2) {
    bVar4 = 0;
    local_60 = 0;
    uVar9 = 1;
  }
  else {
    uVar9 = 2;
    local_68 = 2;
    bVar4 = *(byte *)(*param_1 + 1);
  }
  *param_3 = bVar4;
  uVar6 = uVar9 + 1;
  lVar18 = *param_1;
  uVar5 = param_1[1] - lVar18;
  if (uVar9 < uVar5) {
    uVar11 = *(undefined1 *)(lVar18 + uVar9);
    uVar14 = uVar9 + 2;
    uVar9 = uVar6;
    local_68 = uVar6;
  }
  else {
    uVar11 = 0;
    local_60 = 0;
    uVar14 = uVar6;
  }
  *(undefined1 *)((long)param_2 + 0x22) = uVar11;
  if (uVar5 < uVar14) {
    bVar4 = 0;
    local_60 = 0;
    uVar6 = uVar14;
  }
  else {
    bVar4 = *(byte *)(lVar18 + uVar9);
    uVar6 = uVar14 + 1;
    uVar9 = uVar14;
    local_68 = uVar14;
  }
  if (uVar5 < uVar6) {
    uVar11 = 0;
    local_60 = 0;
  }
  else {
    uVar11 = *(undefined1 *)(lVar18 + uVar9);
    uVar9 = uVar6;
    local_68 = uVar6;
  }
  *(undefined1 *)(param_2 + 4) = uVar11;
  uVar6 = uVar9 + 8;
  if (uVar5 < uVar6) {
    uVar13 = 0;
    local_60 = 0;
    uVar14 = uVar6;
    uVar6 = uVar9;
  }
  else {
    uVar13 = CONCAT17(*(undefined1 *)(lVar18 + uVar9 + 7),
                      CONCAT16(*(undefined1 *)(lVar18 + uVar9 + 6),
                               CONCAT15(*(undefined1 *)(lVar18 + uVar9 + 5),
                                        CONCAT14(*(undefined1 *)(lVar18 + uVar9 + 4),
                                                 CONCAT13(*(undefined1 *)(lVar18 + uVar9 + 3),
                                                          CONCAT12(*(undefined1 *)
                                                                    (lVar18 + uVar9 + 2),
                                                                   CONCAT11(*(undefined1 *)
                                                                             (lVar18 + uVar9 + 1),
                                                                            *(undefined1 *)
                                                                             (lVar18 + uVar9))))))))
    ;
    uVar14 = uVar9 | 0x10;
    local_68 = uVar6;
  }
  *param_2 = uVar13;
  if (uVar5 < uVar14) {
    uVar13 = 0;
    local_60 = 0;
    uVar14 = uVar6;
  }
  else {
    uVar13 = CONCAT17(*(undefined1 *)(lVar18 + uVar6 + 7),
                      CONCAT16(*(undefined1 *)(lVar18 + uVar6 + 6),
                               CONCAT15(*(undefined1 *)(lVar18 + uVar6 + 5),
                                        CONCAT14(*(undefined1 *)(lVar18 + uVar6 + 4),
                                                 CONCAT13(*(undefined1 *)(lVar18 + uVar6 + 3),
                                                          CONCAT12(*(undefined1 *)
                                                                    (lVar18 + uVar6 + 2),
                                                                   CONCAT11(*(undefined1 *)
                                                                             (lVar18 + uVar6 + 1),
                                                                            *(undefined1 *)
                                                                             (lVar18 + uVar6))))))))
    ;
    local_68 = uVar14;
  }
  param_2[1] = uVar13;
  uVar9 = uVar14 + 1;
  if (uVar14 < uVar5) {
    uVar11 = *(undefined1 *)(lVar18 + uVar14);
    uVar6 = uVar14 + 2;
    uVar14 = uVar9;
    local_68 = uVar9;
  }
  else {
    uVar11 = 0;
    local_60 = 0;
    uVar6 = uVar9;
  }
  *(undefined1 *)((long)param_2 + 0x21) = uVar11;
  if (uVar5 < uVar6) {
    bVar8 = 0;
    local_60 = 0;
    uVar6 = uVar14;
  }
  else {
    bVar8 = *(byte *)(lVar18 + uVar14);
    local_68 = uVar6;
  }
  uVar9 = uVar6 + 4;
  if (uVar5 < uVar9) {
    uVar17 = 0;
    local_60 = 0;
    uVar14 = uVar9;
  }
  else {
    uVar17 = CONCAT13(*(undefined1 *)(lVar18 + uVar6 + 3),
                      CONCAT12(*(undefined1 *)(lVar18 + uVar6 + 2),
                               CONCAT11(*(undefined1 *)(lVar18 + uVar6 + 1),
                                        *(undefined1 *)(lVar18 + uVar6))));
    uVar14 = uVar6 + 8;
    uVar6 = uVar9;
    local_68 = uVar9;
  }
  *param_4 = uVar17;
  if (uVar5 < uVar14) {
    uVar17 = 0;
    local_60 = 0;
    uVar14 = uVar6;
  }
  else {
    uVar17 = CONCAT13(*(undefined1 *)(lVar18 + uVar6 + 3),
                      CONCAT12(*(undefined1 *)(lVar18 + uVar6 + 2),
                               CONCAT11(*(undefined1 *)(lVar18 + uVar6 + 1),
                                        *(undefined1 *)(lVar18 + uVar6))));
    local_68 = uVar14;
  }
  *(undefined4 *)((long)param_2 + 0x2c) = uVar17;
  uVar9 = uVar14 + 1;
  if (uVar14 < uVar5) {
    bVar10 = *(byte *)(lVar18 + uVar14);
    uVar6 = uVar14 + 2;
    uVar14 = uVar9;
    local_68 = uVar9;
  }
  else {
    bVar10 = 0;
    local_60 = 0;
    uVar6 = uVar9;
  }
  *(byte *)(param_2 + 6) = bVar10;
  if (uVar5 < uVar6) {
    bVar12 = 0;
    local_60 = 0;
    uVar9 = uVar6;
  }
  else {
    bVar12 = *(byte *)(lVar18 + uVar14);
    uVar9 = uVar6 + 1;
    uVar14 = uVar6;
    local_68 = uVar6;
  }
  if (uVar5 < uVar9) {
    uVar11 = 0;
    local_60 = 0;
    uVar6 = uVar9;
  }
  else {
    uVar11 = *(undefined1 *)(lVar18 + uVar14);
    uVar14 = uVar9;
    uVar6 = uVar9 + 1;
    local_68 = uVar9;
  }
  *(undefined1 *)((long)param_2 + 0x31) = uVar11;
  if (uVar5 < uVar6) {
    uVar11 = 0;
    local_60 = 0;
    uVar6 = uVar14;
  }
  else {
    uVar11 = *(undefined1 *)(lVar18 + uVar14);
    local_68 = uVar6;
  }
  *(undefined1 *)((long)param_2 + 0x32) = uVar11;
  uVar9 = uVar6 + 4;
  if (uVar5 < uVar9) {
    uVar17 = 0;
    local_60 = 0;
    uVar14 = uVar9;
  }
  else {
    uVar17 = CONCAT13(*(undefined1 *)(lVar18 + uVar6 + 3),
                      CONCAT12(*(undefined1 *)(lVar18 + uVar6 + 2),
                               CONCAT11(*(undefined1 *)(lVar18 + uVar6 + 1),
                                        *(undefined1 *)(lVar18 + uVar6))));
    uVar14 = uVar6 + 8;
    uVar6 = uVar9;
    local_68 = uVar9;
  }
  *(undefined4 *)(param_2 + 2) = uVar17;
  if (uVar5 < uVar14) {
    uVar17 = 0;
    local_60 = 0;
    uVar14 = uVar6;
  }
  else {
    uVar17 = CONCAT13(*(undefined1 *)(lVar18 + uVar6 + 3),
                      CONCAT12(*(undefined1 *)(lVar18 + uVar6 + 2),
                               CONCAT11(*(undefined1 *)(lVar18 + uVar6 + 1),
                                        *(undefined1 *)(lVar18 + uVar6))));
    local_68 = uVar14;
  }
  *(undefined4 *)((long)param_2 + 0x1c) = uVar17;
  if (uVar5 < uVar14 + 2) {
    uVar9 = 0;
    local_60 = 0;
  }
  else {
    uVar9 = (ulong)CONCAT11(*(undefined1 *)(lVar18 + uVar14 + 1),*(undefined1 *)(lVar18 + uVar14));
    local_68 = uVar14 + 2;
  }
  if (*param_3 < 6) {
    if (1 < bVar4) {
      return false;
    }
  }
  else {
    if (*(char *)(param_2 + 0x19) != '\x01') {
      return false;
    }
    if (*param_3 != 7) {
      return false;
    }
    if (1 < bVar4) {
      return false;
    }
  }
  if (1 < bVar8) {
    return false;
  }
  if (1 < bVar12) {
    return false;
  }
  if (2 < *(byte *)(param_2 + 4)) {
    return false;
  }
  if (2 < *(byte *)((long)param_2 + 0x21)) {
    return false;
  }
  if (3 < bVar10) {
    return false;
  }
  if (uVar9 < 0x41) {
    bVar10 = *(byte *)(param_2 + 0x19);
    if (((bVar10 & 1) == 0) && (uVar5 != uVar9 * 0x11 + 0x2d)) {
      return false;
    }
    *(undefined1 *)((long)param_2 + 0x27) = 1;
    *(bool *)((long)param_2 + 0x23) = bVar4 != 0;
    *(byte *)((long)param_2 + 0x24) = bVar8;
    *(byte *)(param_2 + 5) = bVar12;
    if (uVar9 != 0) {
      uVar6 = 0;
      do {
        local_b0 = &local_58;
        piStack_a8 = &local_c4;
        uVar5 = local_68 + 4;
        lVar18 = *local_70;
        uVar14 = local_70[1] - lVar18;
        if (uVar14 < uVar5) {
          local_c4 = 0;
          local_60 = 0;
          uVar3 = uVar5;
        }
        else {
          local_c4 = CONCAT13(*(undefined1 *)(lVar18 + local_68 + 3),
                              CONCAT12(*(undefined1 *)(lVar18 + local_68 + 2),
                                       CONCAT11(*(undefined1 *)(lVar18 + local_68 + 1),
                                                *(undefined1 *)(lVar18 + local_68))));
          uVar3 = local_68 + 8;
          local_68 = uVar5;
        }
        if (uVar14 < uVar3) {
          iStack_c0 = 0;
          local_60 = 0;
          uVar5 = uVar3;
        }
        else {
          iStack_c0 = CONCAT13(*(undefined1 *)(lVar18 + local_68 + 3),
                               CONCAT12(*(undefined1 *)(lVar18 + local_68 + 2),
                                        CONCAT11(*(undefined1 *)(lVar18 + local_68 + 1),
                                                 *(undefined1 *)(lVar18 + local_68))));
          uVar5 = uVar3 + 4;
          local_68 = uVar3;
        }
        if (uVar14 < uVar5) {
          iStack_bc = 0;
          local_60 = 0;
          uVar3 = uVar5;
        }
        else {
          iStack_bc = CONCAT13(*(undefined1 *)(lVar18 + local_68 + 3),
                               CONCAT12(*(undefined1 *)(lVar18 + local_68 + 2),
                                        CONCAT11(*(undefined1 *)(lVar18 + local_68 + 1),
                                                 *(undefined1 *)(lVar18 + local_68))));
          uVar3 = uVar5 + 4;
          local_68 = uVar5;
        }
        if (uVar14 < uVar3) {
          uStack_b8 = 0;
          local_60 = 0;
        }
        else {
          uStack_b8 = CONCAT13(*(undefined1 *)(lVar18 + local_68 + 3),
                               CONCAT12(*(undefined1 *)(lVar18 + local_68 + 2),
                                        CONCAT11(*(undefined1 *)(lVar18 + local_68 + 1),
                                                 *(undefined1 *)(lVar18 + local_68))));
          local_68 = uVar3;
        }
        if (uVar14 < local_68 + 1) {
          uVar11 = 0;
          local_60 = 0;
        }
        else {
          uVar11 = *(undefined1 *)(lVar18 + local_68);
          local_68 = local_68 + 1;
        }
        local_b4 = CONCAT31(local_b4._1_3_,uVar11);
        if (local_c4 == 0) {
          return false;
        }
        if (iStack_c0 == 0) {
          return false;
        }
        if (iStack_bc == 0) {
          return false;
        }
        local_58 = (undefined8 *)param_2[8];
        lVar18 = (long)local_58 - (long)param_2[7];
        if (lVar18 != 0) {
          lVar18 = (lVar18 >> 2) * -0x3333333333333333;
          piVar15 = (int *)param_2[7];
          do {
            if (*piVar15 == local_c4) {
              return false;
            }
            lVar18 = lVar18 + -1;
            piVar15 = piVar15 + 5;
          } while (lVar18 != 0);
        }
        local_a0 = puVar19;
        if (local_58 < (undefined8 *)param_2[9]) {
          *(undefined4 *)(local_58 + 2) = local_b4;
          local_58[1] = CONCAT44(uStack_b8,iStack_bc);
          *local_58 = CONCAT44(iStack_c0,local_c4);
          local_58 = (undefined8 *)((long)local_58 + 0x14);
        }
        else {
          FUN_1000496c0(&local_b0);
        }
        param_2[8] = local_58;
        uVar6 = uVar6 + 1;
      } while (uVar6 != uVar9);
      bVar10 = *(byte *)(param_2 + 0x19) & 1;
    }
    if (bVar10 != 0) {
      uVar6 = local_68 + 1;
      lVar18 = *local_70;
      uVar5 = local_70[1] - lVar18;
      if (uVar5 < uVar6) {
        bVar4 = 0;
        local_60 = 0;
        uVar14 = uVar6;
      }
      else {
        bVar4 = *(byte *)(lVar18 + local_68);
        uVar14 = local_68 + 2;
        local_68 = uVar6;
      }
      if (uVar5 < uVar14) {
        bVar8 = 0;
        local_60 = 0;
        uVar6 = uVar14;
      }
      else {
        bVar8 = *(byte *)(lVar18 + local_68);
        uVar6 = uVar14 + 1;
        local_68 = uVar14;
      }
      *(byte *)((long)param_2 + 0xc9) = bVar8;
      if (uVar5 < uVar6) {
        bVar10 = 0;
        local_60 = 0;
        uVar14 = uVar6;
      }
      else {
        bVar10 = *(byte *)(lVar18 + local_68);
        uVar14 = uVar6 + 1;
        local_68 = uVar6;
      }
      *(byte *)((long)param_2 + 0xca) = bVar10;
      if (uVar5 < uVar14) {
        bVar12 = 0;
        local_60 = 0;
        uVar6 = uVar14;
      }
      else {
        bVar12 = *(byte *)(lVar18 + local_68);
        uVar6 = uVar14 + 1;
        local_68 = uVar14;
      }
      *(byte *)((long)param_2 + 0xcb) = bVar12;
      if (uVar5 < uVar6) {
        cVar16 = '\0';
        local_60 = 0;
      }
      else {
        cVar16 = *(char *)(lVar18 + local_68);
        local_68 = uVar6;
      }
      *(char *)((long)param_2 + 0xcc) = cVar16;
      if (uVar5 < local_68 + 4) {
        iVar1 = 0;
        local_60 = 0;
      }
      else {
        iVar1 = CONCAT13(*(undefined1 *)(lVar18 + local_68 + 3),
                         CONCAT12(*(undefined1 *)(lVar18 + local_68 + 2),
                                  CONCAT11(*(undefined1 *)(lVar18 + local_68 + 1),
                                           *(undefined1 *)(lVar18 + local_68))));
        local_68 = local_68 + 4;
      }
      *(int *)(param_2 + 0x1a) = iVar1;
      if (uVar5 < local_68 + 1) {
        bVar7 = 0;
        local_60 = 0;
      }
      else {
        bVar7 = *(byte *)(lVar18 + local_68);
        local_68 = local_68 + 1;
      }
      if (1 < bVar4) {
        return false;
      }
      if (1 < bVar7) {
        return false;
      }
      if (1 < bVar8) {
        return false;
      }
      if (5 < bVar10) {
        return false;
      }
      if (2 < bVar12) {
        return false;
      }
      if (cVar16 != '\x01') {
        return false;
      }
      if (iVar1 != 0x1e) {
        return false;
      }
      if (0xf < *(byte *)((long)param_2 + 0x22)) {
        return false;
      }
      *(byte *)(param_2 + 10) = bVar4;
      *(byte *)((long)param_2 + 0x51) = bVar7;
      if (bVar7 != 0) {
        if (*param_3 == 0) {
          return false;
        }
        if (*param_3 == 3) {
          return false;
        }
        iVar1 = FUN_100055d8c(&local_70,param_2 + 0xb);
        if (iVar1 == 0) {
          return false;
        }
        if (*(char *)(param_2 + 0xc) != '\0') {
          return false;
        }
      }
    }
    if ((*(char *)(param_2 + 5) == '\x01') && (*(char *)(param_2 + 4) == '\x02')) {
      if (*(char *)(param_2 + 6) != '\x03') {
        return false;
      }
      if (uVar9 != 0) {
        return false;
      }
      if (*(int *)((long)param_2 + 0x1c) != 0) {
        return false;
      }
      if ((local_60 & 1) == 0) {
        return false;
      }
    }
    else if (local_60 != 1) {
      return false;
    }
    return local_68 == param_1[1] - *param_1;
  }
  return false;
}

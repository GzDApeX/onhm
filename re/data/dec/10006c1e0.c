// ==== FUN_10006c1e0 @ 10006c1e0 ====

/* WARNING: Removing unreachable block (ram,0x00010006c5c8) */
/* WARNING: Type propagation algorithm not settling */

undefined8 FUN_10006c1e0(char *param_1,long param_2,ulong *param_3)

{
  long lVar1;
  ulong uVar2;
  ulong uVar3;
  byte bVar4;
  byte bVar5;
  byte bVar6;
  byte bVar7;
  char cVar8;
  bool bVar9;
  bool bVar10;
  bool bVar11;
  int iVar12;
  undefined8 uVar13;
  undefined8 *******pppppppuVar14;
  char *pcVar15;
  char cVar16;
  size_t sVar17;
  uint uVar18;
  uint uVar19;
  uint uVar20;
  uint uVar21;
  long lVar22;
  byte bVar23;
  uint local_114;
  undefined8 *******local_100;
  ulong uStack_f8;
  undefined8 local_f0;
  ulong local_e8;
  bool local_e0;
  undefined8 *******local_d8;
  ulong uStack_d0;
  ulong local_c8;
  undefined8 local_c0;
  undefined8 uStack_b8;
  ulong local_b0;
  undefined8 uStack_a8;
  undefined8 local_a0;
  ulong uStack_98;
  ulong local_90;
  int *piStack_88;
  int *local_80;
  undefined8 uStack_78;
  
  if (param_2 - 0x149U < 0xfffffffffffffedf) {
    return 0;
  }
  piStack_88 = (int *)0x0;
  local_90 = 0;
  uStack_78 = 0;
  local_80 = (int *)0x0;
  uStack_a8 = 0;
  local_b0 = 0;
  uStack_98 = 0;
  local_a0 = 0;
  uStack_b8 = 0;
  local_c0 = 0;
  if (*param_1 != '\x01') goto LAB_10006c590;
  uVar13 = 0;
  bVar23 = param_1[1];
  local_90 = *(ulong *)(param_1 + 6);
  uStack_a8 = CONCAT44(*(int *)(param_1 + 0xe),*(undefined4 *)(param_1 + 2));
  bVar4 = param_1[0x16];
  local_c0 = (ulong)CONCAT14(bVar4,(uint)bVar23);
  bVar5 = param_1[0x17];
  uStack_b8 = (ulong)CONCAT14(param_1[0x18],(uint)bVar5);
  uVar21 = *(uint *)(param_1 + 0x1a);
  local_a0 = CONCAT44(uVar21,*(undefined4 *)(param_1 + 0x12));
  iVar12 = (int)*(ulong *)(param_1 + 0x1e);
  uVar19 = *(uint *)(param_1 + 0x22);
  uStack_98 = *(ulong *)(param_1 + 0x1e);
  bVar6 = param_1[0x26];
  local_b0 = (ulong)CONCAT14(bVar6,(uint)(byte)param_1[0x19]);
  if ((((4 < bVar23) || (*(int *)(param_1 + 0xe) == 0)) || (8 < bVar4)) ||
     (((uVar13 = 0, 1 < bVar5 - 1 || (2 < (byte)param_1[0x18])) || (3 < (byte)param_1[0x19]))))
  goto LAB_10006c594;
  bVar7 = param_1[0x27];
  uVar20 = (uint)bVar7;
  if ((8 < bVar7) || (uVar19 >> 0x14 != 0)) goto LAB_10006c594;
  uVar18 = 0;
  if (uVar19 != 0) {
    do {
      uVar18 = (uVar19 & 1) + uVar18;
      bVar10 = 1 < uVar19;
      uVar19 = uVar19 >> 1;
    } while (bVar10);
  }
  if (((uVar18 == bVar6) && ((iVar12 == 0x7d1 || (iVar12 == 0)))) && ((iVar12 != 0 || (bVar6 == 0)))
     ) {
    if ((iVar12 == 0x7d1) &&
       ((((uVar13 = 0, bVar6 == 0 || (uVar21 != 0)) || (bVar5 != 2)) || (bVar23 != 3))))
    goto LAB_10006c594;
    if (local_90 == 0) {
      uVar13 = 0;
      if ((bVar5 != 2) || (uVar21 < 1000)) goto LAB_10006c594;
      if ((bVar23 != 0) && (uVar21 != 0x4c0)) goto LAB_10006c590;
    }
    if (((1 < bVar23) || (bVar4 == 0)) && ((bVar23 < 2 || (bVar4 != 0)))) {
      bVar10 = true;
      bVar11 = true;
      if (bVar7 == 0) {
        lVar22 = 0x28;
      }
      else {
        local_114 = 0;
        lVar22 = 0x28;
        bVar10 = true;
        uVar21 = uVar20;
        do {
          uVar18 = 0;
          local_d8 = (undefined8 *******)0x0;
          uStack_d0 = 0;
          local_c8 = 0;
          uVar19 = 0;
          if (param_2 == lVar22) {
LAB_10006c3ac:
            bVar23 = 0;
            cVar8 = '\0';
            local_e8 = (ulong)uVar19;
LAB_10006c3b8:
            bVar10 = false;
            sVar17 = 0;
            local_e0 = bVar23 == 1;
            pcVar15 = param_1 + param_2;
            lVar22 = param_2;
LAB_10006c3d4:
            local_f0 = CONCAT17((char)sVar17,(undefined7)local_f0);
            pppppppuVar14 = &local_100;
LAB_10006c3dc:
            _memcpy(pppppppuVar14,pcVar15,sVar17);
            *(undefined1 *)((long)pppppppuVar14 + sVar17) = 0;
            lVar22 = sVar17 + lVar22;
          }
          else {
            uVar18 = (uint)(byte)param_1[lVar22];
            uVar19 = (uint)(byte)param_1[lVar22];
            if (param_2 == lVar22 + 1) goto LAB_10006c3ac;
            cVar8 = param_1[lVar22 + 1];
            local_e8 = (ulong)CONCAT14(cVar8,uVar19);
            if (param_2 == lVar22 + 2) {
              bVar23 = 0;
              goto LAB_10006c3b8;
            }
            lVar1 = lVar22 + 3;
            bVar23 = param_1[lVar22 + 2];
            if (param_2 == lVar1) goto LAB_10006c3b8;
            sVar17 = (size_t)(byte)param_1[lVar1];
            lVar22 = lVar22 + 4;
            local_e0 = bVar23 == 1;
            if (sVar17 <= (ulong)(param_2 - lVar22)) {
              pcVar15 = param_1 + lVar22;
              if ((byte)param_1[lVar1] < 0x17) goto LAB_10006c3d4;
              uVar2 = (sVar17 & 0xf8) + 8;
              uVar3 = 0x19;
              if (uVar2 != 0x18) {
                uVar3 = uVar2;
              }
              pppppppuVar14 = operator_new(uVar3);
              local_f0 = uVar3 | 0x8000000000000000;
              local_100 = pppppppuVar14;
              uStack_f8 = sVar17;
              goto LAB_10006c3dc;
            }
            bVar10 = false;
            local_100 = (undefined8 *******)0x0;
            uStack_f8 = 0;
            local_f0 = 0;
          }
          uStack_d0 = uStack_f8;
          local_d8 = local_100;
          local_c8 = local_f0;
          if ((bVar10) && (uVar18 - 1 < 8)) {
            cVar16 = '\x01';
            if (4 < uVar18) {
              cVar16 = '\x02';
            }
            if (((cVar8 != cVar16) || (1 < bVar23)) ||
               ((local_114 >> (ulong)(uVar18 & 0x1f) & 1) != 0)) goto LAB_10006c450;
            if (bVar23 == 0) {
              uVar2 = uStack_f8;
              if (-1 < (long)local_f0) {
                uVar2 = local_f0 >> 0x38;
              }
              if (uVar2 != 0) goto LAB_10006c450;
            }
            else {
              iVar12 = FUN_10006dbe0(&local_d8);
              if (iVar12 == 0) goto LAB_10006c450;
              uVar18 = (uint)local_e8;
            }
            FUN_10006f644(&piStack_88,&local_e8);
            bVar9 = true;
            bVar11 = true;
            local_114 = 1 << (ulong)(uVar18 & 0x1f) | local_114;
          }
          else {
LAB_10006c450:
            bVar9 = false;
            bVar11 = false;
          }
          if ((long)local_c8 < 0) {
            operator_delete(local_d8);
            bVar11 = bVar9;
          }
          if (!bVar11) goto LAB_10006c590;
          uVar21 = uVar21 - 1;
        } while (uVar21 != 0);
        bVar11 = local_114 != 0x1fe;
      }
      uVar13 = 0;
      if ((!bVar10) || (lVar22 != param_2)) goto LAB_10006c594;
      if ((int)uStack_b8 == 1) {
        uVar13 = 0;
        if (((local_a0._4_4_ != 4) || (uVar20 != 0)) ||
           (((int)uStack_98 != 0 || ((1 < uStack_b8._4_4_ || ((uint)local_b0 != uStack_b8._4_4_)))))
           ) goto LAB_10006c594;
        uVar21 = 4;
        if ((uStack_b8._4_4_ != 1) || ((uint)local_c0 == 3)) goto LAB_10006c748;
      }
      else {
        uVar21 = local_a0._4_4_;
        if (local_a0._4_4_ < 1000) {
          if ((local_a0._4_4_ == *(uint *)(&DAT_100d09958 + (local_c0 & 0xffffffff) * 4)) &&
             (uStack_b8._4_4_ == ((uint)local_c0 == 3))) {
            uVar19 = (uint)local_c0 & 0xfffffffe;
            if (uVar19 != 2) {
              uVar19 = 0;
            }
            if ((uint)local_b0 == uVar19) {
              if ((uint)local_c0 == 2) {
                if (((bVar7 == 1) && (*piStack_88 == local_c0._4_4_)) &&
                   ((*(byte *)(piStack_88 + 2) & 1) != 0)) goto LAB_10006c748;
              }
              else if ((uint)local_c0 == 1) {
                if (uVar20 == 8 && !bVar11) {
LAB_10006c748:
                  if (((int)uStack_a8 != 0) ||
                     (((uVar13 = 0, (int)uStack_b8 == 2 && ((uint)local_c0 == 0)) && (uVar21 == 7)))
                     ) {
                    param_3[1] = uStack_b8;
                    *param_3 = local_c0;
                    param_3[3] = uStack_a8;
                    param_3[2] = local_b0;
                    param_3[5] = uStack_98;
                    param_3[4] = local_a0;
                    param_3[6] = local_90;
                    if (param_3 != &local_c0) {
                      FUN_10006f8e8(param_3 + 7,piStack_88,local_80,
                                    ((long)local_80 - (long)piStack_88 >> 3) * -0x3333333333333333);
                    }
                    uVar13 = 1;
                  }
                  goto LAB_10006c594;
                }
              }
              else if (bVar7 == 0) goto LAB_10006c748;
            }
          }
        }
        else {
          uVar13 = 0;
          if (((bVar7 != 0) || ((int)uStack_98 != 0)) || (uStack_b8._4_4_ == 1)) goto LAB_10006c594;
          if ((uStack_b8._4_4_ != 0) || ((uint)local_b0 == 0)) {
            if ((uStack_b8._4_4_ == 2) &&
               ((uVar13 = 0, (uint)local_c0 != 3 || ((uint)local_b0 != 3)))) goto LAB_10006c594;
            goto LAB_10006c748;
          }
        }
      }
    }
  }
LAB_10006c590:
  uVar13 = 0;
LAB_10006c594:
  if (piStack_88 != (int *)0x0) {
    for (; piStack_88 != local_80; local_80 = local_80 + -10) {
    }
    local_80 = piStack_88;
    operator_delete(piStack_88);
  }
  return uVar13;
}

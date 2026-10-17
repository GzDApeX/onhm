// ==== FUN_1007cff70 @ 1007cff70 ====

/* WARNING: Type propagation algorithm not settling */

undefined8
FUN_1007cff70(undefined8 *param_1,undefined8 *param_2,long param_3,undefined8 ****param_4)

{
  string *psVar1;
  size_t sVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  byte bVar5;
  string sVar6;
  char cVar7;
  char cVar8;
  bool bVar9;
  int iVar10;
  ulong uVar11;
  long *plVar12;
  long lVar13;
  long lVar14;
  string *psVar15;
  long *plVar16;
  undefined8 ****ppppuVar17;
  long *plVar18;
  ulong uVar19;
  long *plVar20;
  undefined8 ****local_a8 [2];
  char local_91;
  undefined8 ****local_90;
  undefined8 uStack_88;
  undefined7 local_80;
  char cStack_79;
  undefined1 uStack_71;
  undefined8 ****local_70;
  undefined8 ****local_68;
  
  ppppuVar17 = param_4 + 1;
  local_90 = ppppuVar17;
  FUN_1000807f0(&local_90,*ppppuVar17);
  param_4[1] = (undefined8 ***)0x0;
  param_4[2] = (undefined8 ***)0x0;
  *param_4 = ppppuVar17;
  cVar8 = *(char *)((long)param_1 + 0x17);
  uVar19 = (ulong)cVar8;
  uVar11 = uVar19;
  if ((long)uVar19 < 0) {
    uVar11 = param_1[1];
  }
  if (uVar11 == 0) {
    return 1;
  }
  cStack_79 = 6;
  local_90 = (undefined8 ****)CONCAT17(local_90._7_1_,0x6e6f69746361);
  plVar16 = (long *)(param_3 + 8);
  plVar18 = (long *)*plVar16;
  plVar20 = plVar18;
  do {
    if (plVar20 == (long *)0x0) {
      return 0;
    }
    while( true ) {
      plVar12 = (long *)plVar20[4];
      uVar11 = plVar20[5];
      if (-1 < (char)*(byte *)((long)plVar20 + 0x37)) {
        plVar12 = plVar20 + 4;
        uVar11 = (ulong)*(byte *)((long)plVar20 + 0x37);
      }
      sVar2 = uVar11;
      if (5 < uVar11) {
        sVar2 = 6;
      }
      iVar10 = _memcmp(&local_90,plVar12,sVar2);
      bVar9 = 6 < uVar11;
      if (iVar10 != 0) {
        bVar9 = iVar10 < 0;
      }
      if (bVar9) break;
      iVar10 = _memcmp(plVar12,&local_90,sVar2);
      bVar9 = uVar11 < 6;
      if (iVar10 != 0) {
        bVar9 = iVar10 < 0;
      }
      if (!bVar9) {
        if (plVar20 == plVar16) {
          return 0;
        }
        plVar12 = plVar20 + 7;
        cVar7 = *(char *)((long)plVar20 + 0x4f);
        if (cVar7 < '\0') {
          if (((plVar20[8] != 0xf) ||
              (*(long *)*plVar12 != 0x75736e6f63746567 ||
               *(long *)(*plVar12 + 7) != 0x6f666e6964656d75)) &&
             ((plVar20[8] != 0x10 ||
              (*(long *)*plVar12 != 0x6372657375746567 ||
               ((long *)*plVar12)[1] != 0x7265746361726168)))) {
            if (plVar20[8] != 0x10) {
              return 0;
            }
            plVar12 = (long *)*plVar12;
LAB_1007d0190:
            lVar13 = plVar12[1];
            bVar9 = *plVar12 == 0x6372657375746567;
            lVar14 = 0x726f746361726168;
            goto LAB_1007d01e8;
          }
        }
        else if (cVar7 == '\x0f') {
          lVar13 = *(long *)((long)plVar20 + 0x3f);
          bVar9 = *plVar12 == 0x75736e6f63746567;
          lVar14 = 0x6f666e6964656d75;
LAB_1007d01e8:
          if (!bVar9 || lVar13 != lVar14) {
            return 0;
          }
        }
        else {
          if (cVar7 != '\x10') {
            return 0;
          }
          if (*plVar12 != 0x6372657375746567 || plVar20[8] != 0x7265746361726168)
          goto LAB_1007d0190;
        }
        cStack_79 = 4;
        local_90 = (undefined8 ****)CONCAT35(local_90._5_3_,0x72657375);
        plVar20 = plVar18;
        goto LAB_1007d0218;
      }
      plVar20 = (long *)plVar20[1];
      if (plVar20 == (long *)0x0) {
        return 0;
      }
    }
    plVar20 = (long *)*plVar20;
  } while( true );
LAB_1007d0218:
  do {
    plVar12 = (long *)plVar20[4];
    uVar11 = plVar20[5];
    if (-1 < (char)*(byte *)((long)plVar20 + 0x37)) {
      plVar12 = plVar20 + 4;
      uVar11 = (ulong)*(byte *)((long)plVar20 + 0x37);
    }
    sVar2 = uVar11;
    if (3 < uVar11) {
      sVar2 = 4;
    }
    iVar10 = _memcmp(&local_90,plVar12,sVar2);
    bVar9 = 4 < uVar11;
    if (iVar10 != 0) {
      bVar9 = iVar10 < 0;
    }
    if (bVar9) {
      plVar20 = (long *)*plVar20;
    }
    else {
      iVar10 = _memcmp(plVar12,&local_90,sVar2);
      bVar9 = uVar11 < 4;
      if (iVar10 != 0) {
        bVar9 = iVar10 < 0;
      }
      plVar12 = plVar20;
      if (!bVar9) break;
      plVar20 = (long *)plVar20[1];
    }
    plVar12 = plVar16;
  } while (plVar20 != (long *)0x0);
  cStack_79 = 3;
  local_90 = (undefined8 ****)CONCAT44(local_90._4_4_,0x696767);
  do {
    while( true ) {
      plVar20 = (long *)plVar18[4];
      uVar11 = plVar18[5];
      if (-1 < (char)*(byte *)((long)plVar18 + 0x37)) {
        plVar20 = plVar18 + 4;
        uVar11 = (ulong)*(byte *)((long)plVar18 + 0x37);
      }
      sVar2 = uVar11;
      if (2 < uVar11) {
        sVar2 = 3;
      }
      iVar10 = _memcmp(&local_90,plVar20,sVar2);
      bVar9 = 3 < uVar11;
      if (iVar10 != 0) {
        bVar9 = iVar10 < 0;
      }
      if (bVar9) break;
      iVar10 = _memcmp(plVar20,&local_90,sVar2);
      bVar9 = uVar11 < 3;
      if (iVar10 != 0) {
        bVar9 = iVar10 < 0;
      }
      plVar20 = plVar18;
      if ((!bVar9) || (plVar18 = (long *)plVar18[1], plVar20 = plVar16, plVar18 == (long *)0x0))
      goto LAB_1007d0348;
    }
    plVar18 = (long *)*plVar18;
    plVar20 = plVar16;
  } while (plVar18 != (long *)0x0);
LAB_1007d0348:
  bVar5 = *(byte *)((long)param_2 + 0x17);
  sVar2 = param_2[1];
  if (-1 < (char)bVar5) {
    sVar2 = (ulong)bVar5;
  }
  uVar11 = param_1[1];
  if (-1 < cVar8) {
    uVar11 = uVar19;
  }
  if (sVar2 != uVar11) {
    return 0;
  }
  puVar3 = (void *)*param_2;
  if (-1 < (char)bVar5) {
    puVar3 = param_2;
  }
  puVar4 = (void *)*param_1;
  if (-1 < cVar8) {
    puVar4 = param_1;
  }
  iVar10 = _memcmp(puVar3,puVar4,sVar2);
  if (iVar10 != 0) {
    return 0;
  }
  sVar2 = uVar11;
  if (7 < uVar11) {
    sVar2 = 8;
  }
  iVar10 = _memcmp(puVar4,"https://",sVar2);
  if (plVar12 == plVar16) {
    return 0;
  }
  if (uVar11 < 8) {
    return 0;
  }
  if (iVar10 != 0) {
    return 0;
  }
  lVar13 = (long)*(char *)((long)param_1 + 0x2f);
  if (lVar13 < 0) {
    lVar13 = param_1[4];
  }
  if (lVar13 == 0) {
    return 0;
  }
  uVar11 = FUN_100032acc(plVar12 + 7,param_1 + 3);
  if (plVar20 == plVar16) {
    return 0;
  }
  if ((uVar11 & 1) == 0) {
    uVar11 = FUN_10007e9b0(plVar20 + 7,"51141");
    if ((uVar11 & 1) != 0) {
      return 0;
    }
    cVar8 = *(char *)((long)param_1 + 0x47);
    if ((long)cVar8 < 0) {
      if (param_1[7] - 0x801 < 0xfffffffffffff800) {
        return 0;
      }
    }
    else if (cVar8 == '\0') {
      return 0;
    }
    uVar11 = 0;
    psVar1 = (string *)(param_1 + 6);
    while( true ) {
      uVar19 = (long)cVar8;
      if (cVar8 < '\0') {
        uVar19 = param_1[7];
      }
      if (uVar19 <= uVar11) break;
      psVar15 = psVar1;
      if (cVar8 < '\0') {
        psVar15 = *(string **)psVar1;
      }
      sVar6 = psVar15[uVar11];
      if (((9 < (byte)((char)sVar6 - 0x30U) && 0x19 < (byte)(((byte)sVar6 & 0xdf) + 0xbf)) &&
          (sVar6 != (string)0x5f)) && (sVar6 != (string)0x2d)) {
        return 0;
      }
      uVar11 = uVar11 + 1;
    }
    std::operator+("Bearer ",psVar1);
    FUN_10001e3dc(local_a8,"Authorization");
    local_70 = local_a8;
    local_68 = param_4;
    lVar13 = FUN_100083160(&local_68,local_a8,&DAT_100d484b0,&local_70,&uStack_71);
    if (*(char *)(lVar13 + 0x4f) < '\0') {
      operator_delete(*(void **)(lVar13 + 0x38));
      *(undefined8 *)(lVar13 + 0x38) = 0;
      *(undefined8 *)(lVar13 + 0x40) = 0;
      *(undefined8 *)(lVar13 + 0x48) = 0;
    }
    *(undefined8 *)(lVar13 + 0x40) = uStack_88;
    *(undefined8 *****)(lVar13 + 0x38) = local_90;
    *(ulong *)(lVar13 + 0x48) = CONCAT17(cStack_79,local_80);
    cStack_79 = '\0';
    local_90 = (undefined8 ****)((ulong)local_90 & 0xffffffffffffff00);
    if ((local_91 < '\0') && (operator_delete(local_a8[0]), cStack_79 < '\0')) {
      operator_delete(local_90);
    }
    FUN_10001e3dc(&local_90,"Cache-Control");
    local_a8[0] = param_4;
    local_68 = &local_90;
    lVar13 = FUN_100083160(local_a8,&local_90,&DAT_100d484b0,&local_68,&local_70);
    std::string::assign((char *)(lVar13 + 0x38));
    if (-1 < cStack_79) {
      return 1;
    }
    operator_delete(local_90);
    return 1;
  }
  return 0;
}




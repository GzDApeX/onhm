// ==== FUN_100080b84 @ 100080b84 ====

/* WARNING: Removing unreachable block (ram,0x000100081ef4) */
/* WARNING: Removing unreachable block (ram,0x000100082520) */
/* WARNING: Removing unreachable block (ram,0x000100082560) */
/* WARNING: Removing unreachable block (ram,0x000100081d94) */
/* WARNING: Removing unreachable block (ram,0x000100081da0) */
/* WARNING: Removing unreachable block (ram,0x000100081e64) */
/* WARNING: Removing unreachable block (ram,0x000100081f1c) */
/* WARNING: Removing unreachable block (ram,0x000100081f08) */
/* WARNING: Removing unreachable block (ram,0x0001000824bc) */
/* WARNING: Type propagation algorithm not settling */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_100080b84(long param_1)

{
  size_t sVar1;
  ulong uVar2;
  undefined8 *******pppppppuVar3;
  char *pcVar4;
  uchar *d;
  undefined6 uVar5;
  undefined6 uVar6;
  undefined2 uVar7;
  undefined2 uVar8;
  undefined6 uVar9;
  undefined6 uVar10;
  undefined5 uVar11;
  undefined3 uVar12;
  undefined3 uVar13;
  undefined5 uVar14;
  undefined5 uVar15;
  char cVar16;
  bool bVar17;
  int iVar18;
  time_t tVar19;
  undefined8 *puVar20;
  EVP_PKEY *pkey;
  ec_key_st *eckey;
  long *plVar21;
  long lVar22;
  long *******ppppppplVar23;
  undefined8 uVar24;
  long *plVar25;
  long *plVar26;
  long *plVar27;
  undefined8 uVar28;
  long lVar29;
  undefined8 uVar30;
  void *local_3a8 [2];
  char local_391;
  void *local_390;
  undefined8 uStack_388;
  long local_380;
  void *local_370;
  undefined8 uStack_368;
  long local_360;
  void *local_350;
  undefined8 uStack_348;
  long local_340;
  void *local_330;
  undefined8 uStack_328;
  long local_320;
  void *local_310;
  undefined8 uStack_308;
  long local_300;
  void *local_2f0;
  undefined8 uStack_2e8;
  long local_2e0;
  void *local_2d0;
  undefined8 uStack_2c8;
  long local_2c0;
  void *local_2b0;
  undefined8 uStack_2a8;
  long local_2a0;
  void *local_290;
  undefined8 uStack_288;
  long local_280;
  uchar *local_270;
  long lStack_268;
  long local_260;
  uchar *local_250;
  uchar *puStack_248;
  long local_240;
  uchar *local_230;
  uchar *puStack_228;
  long local_220;
  long local_210;
  long lStack_208;
  uchar local_200 [6];
  char acStack_1fa [2];
  char acStack_1f8 [6];
  undefined1 uStack_1f2;
  undefined1 uStack_1f1;
  undefined8 local_1f0;
  undefined8 *******local_1e0;
  undefined7 uStack_1d8;
  undefined4 uStack_1d1;
  uint uStack_1cd;
  byte bStack_1c9;
  undefined8 *******local_1c0;
  ulong uStack_1b8;
  undefined8 local_1b0;
  undefined8 *******local_1a0;
  ulong uStack_198;
  undefined8 local_190;
  long *******local_180;
  long lStack_178;
  undefined8 local_170;
  char local_160;
  undefined5 uStack_15f;
  char acStack_15a [2];
  char acStack_158 [6];
  undefined1 uStack_152;
  undefined1 uStack_151;
  undefined8 local_150;
  undefined8 local_140;
  char acStack_138 [5];
  undefined1 uStack_133;
  undefined2 uStack_132;
  undefined8 local_130;
  long *******local_120;
  long lStack_118;
  undefined8 local_110;
  undefined8 *******local_100;
  long lStack_f8;
  undefined8 local_f0;
  char local_e0;
  undefined4 uStack_df;
  char acStack_db [3];
  char acStack_d8 [5];
  undefined1 uStack_d3;
  undefined2 uStack_d2;
  undefined8 local_d0;
  ulong local_c0;
  long lStack_b8;
  undefined8 local_b0;
  undefined5 local_a0;
  char cStack_9b;
  char cStack_9a;
  undefined4 uStack_99;
  char cStack_95;
  char cStack_94;
  char cStack_93;
  char cStack_92;
  char cStack_91;
  undefined1 uStack_90;
  undefined1 uStack_8f;
  undefined1 uStack_8e;
  uint local_8d;
  undefined1 local_89;
  long local_78;
  
  local_78 = *(long *)PTR____stack_chk_guard_100f7c500;
  local_89 = 0xb;
  local_a0 = (undefined5)s_environment_100c91bf4._0_8_;
  cStack_9b = SUB81(s_environment_100c91bf4._0_8_,5);
  cStack_9a = SUB81(s_environment_100c91bf4._0_8_,6);
  uStack_99._0_1_ = SUB81(s_environment_100c91bf4._0_8_,7);
  uStack_99 = CONCAT31(0x746e65,(char)uStack_99);
  cStack_95 = '\0';
  plVar26 = (long *)(param_1 + 8);
  plVar25 = (long *)*plVar26;
  for (plVar27 = plVar25; plVar27 != (long *)0x0; plVar27 = (long *)*plVar27) {
    while( true ) {
      plVar21 = (long *)plVar27[4];
      uVar2 = plVar27[5];
      if (-1 < (char)*(byte *)((long)plVar27 + 0x37)) {
        plVar21 = plVar27 + 4;
        uVar2 = (ulong)*(byte *)((long)plVar27 + 0x37);
      }
      sVar1 = uVar2;
      if (10 < uVar2) {
        sVar1 = 0xb;
      }
      iVar18 = _memcmp(&local_a0,plVar21,sVar1);
      bVar17 = 0xb < uVar2;
      if (iVar18 != 0) {
        bVar17 = iVar18 < 0;
      }
      if (bVar17) break;
      iVar18 = _memcmp(plVar21,&local_a0,sVar1);
      uVar14 = s_policy_schema_100c91c00._8_5_;
      uVar12 = s_policy_schema_100c91c00._5_3_;
      uVar11 = s_policy_schema_100c91c00._0_5_;
      bVar17 = uVar2 < 0xb;
      if (iVar18 != 0) {
        bVar17 = iVar18 < 0;
      }
      if (!bVar17) {
        if (plVar27 == plVar26) goto LAB_100080cd8;
        plVar21 = plVar27 + 7;
        if (*(char *)((long)plVar27 + 0x4f) < '\0') {
          if (plVar27[8] != 5) goto LAB_100080cd8;
          plVar21 = (long *)*plVar21;
        }
        else if (*(char *)((long)plVar27 + 0x4f) != '\x05') goto LAB_100080cd8;
        if ((int)*plVar21 != 0x61636f6c || *(char *)((long)plVar21 + 4) != 'l') goto LAB_100080cd8;
        local_89 = 0xd;
        local_a0._0_1_ = s_policy_schema_100c91c00[0];
        local_a0._1_1_ = s_policy_schema_100c91c00[1];
        local_a0._2_1_ = s_policy_schema_100c91c00[2];
        local_a0._3_1_ = s_policy_schema_100c91c00[3];
        local_a0._4_1_ = s_policy_schema_100c91c00[4];
        cStack_9b = (char)s_policy_schema_100c91c00._5_3_;
        cStack_9a = SUB31(s_policy_schema_100c91c00._5_3_,1);
        uStack_99 = (undefined4)
                    (CONCAT53(s_policy_schema_100c91c00._8_5_,s_policy_schema_100c91c00._5_3_) >>
                    0x10);
        cStack_95 = SUB51(s_policy_schema_100c91c00._8_5_,3);
        cStack_94 = SUB51(s_policy_schema_100c91c00._8_5_,4);
        cStack_93 = 0;
        plVar27 = plVar25;
        goto LAB_100080d4c;
      }
      plVar27 = (long *)plVar27[1];
      if (plVar27 == (long *)0x0) goto LAB_100080cd8;
    }
  }
LAB_100080cd8:
  bVar17 = false;
  goto LAB_100080cdc;
LAB_100080d4c:
  do {
    plVar21 = (long *)plVar27[4];
    uVar2 = plVar27[5];
    if (-1 < (char)*(byte *)((long)plVar27 + 0x37)) {
      plVar21 = plVar27 + 4;
      uVar2 = (ulong)*(byte *)((long)plVar27 + 0x37);
    }
    sVar1 = uVar2;
    if (0xc < uVar2) {
      sVar1 = 0xd;
    }
    iVar18 = _memcmp(&local_a0,plVar21,sVar1);
    bVar17 = 0xd < uVar2;
    if (iVar18 != 0) {
      bVar17 = iVar18 < 0;
    }
    if (bVar17) {
      plVar27 = (long *)*plVar27;
    }
    else {
      iVar18 = _memcmp(plVar21,&local_a0,sVar1);
      uVar15 = s_policy_schema_100c91c00._8_5_;
      uVar13 = s_policy_schema_100c91c00._5_3_;
      bVar17 = uVar2 < 0xd;
      if (iVar18 != 0) {
        bVar17 = iVar18 < 0;
      }
      if (!bVar17) {
        if (plVar27 != plVar26) {
          local_d0 = CONCAT17(0xd,(undefined7)local_d0);
          local_e0 = (char)uVar11;
          uStack_df = SUB54(uVar11,1);
          s_policy_schema_100c91c00[5] = (char)uVar12;
          s_policy_schema_100c91c00[6] = SUB31(uVar12,1);
          s_policy_schema_100c91c00[7] = SUB31(uVar12,2);
          acStack_db[0] = s_policy_schema_100c91c00[5];
          acStack_db[1] = s_policy_schema_100c91c00[6];
          acStack_db[2] = s_policy_schema_100c91c00[7];
          s_policy_schema_100c91c00[8] = (char)uVar14;
          s_policy_schema_100c91c00[9] = SUB51(uVar14,1);
          s_policy_schema_100c91c00[10] = SUB51(uVar14,2);
          s_policy_schema_100c91c00[0xb] = SUB51(uVar14,3);
          s_policy_schema_100c91c00[0xc] = SUB51(uVar14,4);
          acStack_d8[0] = s_policy_schema_100c91c00[8];
          acStack_d8[1] = s_policy_schema_100c91c00[9];
          acStack_d8[2] = s_policy_schema_100c91c00[10];
          acStack_d8[3] = s_policy_schema_100c91c00[0xb];
          acStack_d8[4] = s_policy_schema_100c91c00[0xc];
          uStack_d3 = 0;
          s_policy_schema_100c91c00._5_3_ = uVar13;
          s_policy_schema_100c91c00._8_5_ = uVar15;
          goto LAB_100080e00;
        }
        break;
      }
      plVar27 = (long *)plVar27[1];
    }
  } while (plVar27 != (long *)0x0);
  local_b0 = local_b0 & 0xffffffffffffff;
  local_c0 = local_c0 & 0xffffffffffffff00;
  goto LAB_100080eb4;
LAB_100080fa4:
  do {
    plVar27 = (long *)plVar25[4];
    uVar2 = plVar25[5];
    if (-1 < (char)*(byte *)((long)plVar25 + 0x37)) {
      plVar27 = plVar25 + 4;
      uVar2 = (ulong)*(byte *)((long)plVar25 + 0x37);
    }
    sVar1 = uVar2;
    if (0xf < uVar2) {
      sVar1 = 0x10;
    }
    iVar18 = _memcmp(&local_100,plVar27,sVar1);
    bVar17 = 0x10 < uVar2;
    if (iVar18 != 0) {
      bVar17 = iVar18 < 0;
    }
    if (bVar17) {
      plVar25 = (long *)*plVar25;
    }
    else {
      iVar18 = _memcmp(plVar27,&local_100,sVar1);
      bVar17 = uVar2 < 0x10;
      if (iVar18 != 0) {
        bVar17 = iVar18 < 0;
      }
      plVar27 = plVar25;
      if (!bVar17) break;
      plVar25 = (long *)plVar25[1];
    }
    plVar27 = plVar26;
  } while (plVar25 != (long *)0x0);
  if (*(char *)((long)plVar27 + 0x4f) < '\0') {
    FUN_10000f614(&local_e0,plVar27[7],plVar27[8]);
  }
  else {
    lVar29 = plVar27[8];
    lVar22 = plVar27[7];
    acStack_d8 = SUB85(lVar29,0);
    uStack_d3 = (undefined1)((ulong)lVar29 >> 0x28);
    uStack_d2 = (undefined2)((ulong)lVar29 >> 0x30);
    local_e0 = (char)lVar22;
    uStack_df = (undefined4)((ulong)lVar22 >> 8);
    acStack_db = SUB83((ulong)lVar22 >> 0x28,0);
    local_d0 = plVar27[9];
  }
  goto LAB_100081050;
LAB_100081148:
  do {
    plVar27 = (long *)plVar25[4];
    uVar2 = plVar25[5];
    if (-1 < (char)*(byte *)((long)plVar25 + 0x37)) {
      plVar27 = plVar25 + 4;
      uVar2 = (ulong)*(byte *)((long)plVar25 + 0x37);
    }
    sVar1 = uVar2;
    if (0x10 < uVar2) {
      sVar1 = 0x11;
    }
    iVar18 = _memcmp(&local_120,plVar27,sVar1);
    bVar17 = 0x11 < uVar2;
    if (iVar18 != 0) {
      bVar17 = iVar18 < 0;
    }
    if (bVar17) {
      plVar25 = (long *)*plVar25;
    }
    else {
      iVar18 = _memcmp(plVar27,&local_120,sVar1);
      bVar17 = uVar2 < 0x11;
      if (iVar18 != 0) {
        bVar17 = iVar18 < 0;
      }
      plVar27 = plVar25;
      if (!bVar17) break;
      plVar25 = (long *)plVar25[1];
    }
    plVar27 = plVar26;
  } while (plVar25 != (long *)0x0);
  if (*(char *)((long)plVar27 + 0x4f) < '\0') {
    FUN_10000f614(&local_100,plVar27[7],plVar27[8]);
  }
  else {
    lStack_f8 = plVar27[8];
    local_100 = (undefined8 *******)plVar27[7];
    local_f0 = plVar27[9];
  }
  goto LAB_1000811f4;
LAB_1000812e8:
  do {
    plVar27 = (long *)plVar25[4];
    uVar2 = plVar25[5];
    if (-1 < (char)*(byte *)((long)plVar25 + 0x37)) {
      plVar27 = plVar25 + 4;
      uVar2 = (ulong)*(byte *)((long)plVar25 + 0x37);
    }
    sVar1 = uVar2;
    if (0xc < uVar2) {
      sVar1 = 0xd;
    }
    iVar18 = _memcmp(&local_140,plVar27,sVar1);
    bVar17 = 0xd < uVar2;
    if (iVar18 != 0) {
      bVar17 = iVar18 < 0;
    }
    if (bVar17) {
      plVar25 = (long *)*plVar25;
    }
    else {
      iVar18 = _memcmp(plVar27,&local_140,sVar1);
      bVar17 = uVar2 < 0xd;
      if (iVar18 != 0) {
        bVar17 = iVar18 < 0;
      }
      plVar27 = plVar25;
      if (!bVar17) break;
      plVar25 = (long *)plVar25[1];
    }
    plVar27 = plVar26;
  } while (plVar25 != (long *)0x0);
  if (*(char *)((long)plVar27 + 0x4f) < '\0') {
    FUN_10000f614(&local_120,plVar27[7],plVar27[8]);
  }
  else {
    lStack_118 = plVar27[8];
    local_120 = (long *******)plVar27[7];
    local_110 = plVar27[9];
  }
  goto LAB_10008139c;
LAB_100081490:
  do {
    plVar27 = (long *)plVar25[4];
    uVar2 = plVar25[5];
    if (-1 < (char)*(byte *)((long)plVar25 + 0x37)) {
      plVar27 = plVar25 + 4;
      uVar2 = (ulong)*(byte *)((long)plVar25 + 0x37);
    }
    sVar1 = uVar2;
    if (0xd < uVar2) {
      sVar1 = 0xe;
    }
    iVar18 = _memcmp(&local_160,plVar27,sVar1);
    bVar17 = 0xe < uVar2;
    if (iVar18 != 0) {
      bVar17 = iVar18 < 0;
    }
    if (bVar17) {
      plVar25 = (long *)*plVar25;
    }
    else {
      iVar18 = _memcmp(plVar27,&local_160,sVar1);
      bVar17 = uVar2 < 0xe;
      if (iVar18 != 0) {
        bVar17 = iVar18 < 0;
      }
      plVar27 = plVar25;
      if (!bVar17) break;
      plVar25 = (long *)plVar25[1];
    }
    plVar27 = plVar26;
  } while (plVar25 != (long *)0x0);
  if (*(char *)((long)plVar27 + 0x4f) < '\0') {
    FUN_10000f614(&local_140,plVar27[7],plVar27[8]);
  }
  else {
    lVar29 = plVar27[8];
    lVar22 = plVar27[7];
    acStack_138 = SUB85(lVar29,0);
    uStack_133 = (undefined1)((ulong)lVar29 >> 0x28);
    uStack_132 = (undefined2)((ulong)lVar29 >> 0x30);
    local_140._0_1_ = (char)lVar22;
    local_140._1_4_ = (undefined4)((ulong)lVar22 >> 8);
    local_140._5_3_ = (undefined3)((ulong)lVar22 >> 0x28);
    local_130 = plVar27[9];
  }
  goto LAB_100081544;
LAB_100081634:
  do {
    plVar27 = (long *)plVar25[4];
    uVar2 = plVar25[5];
    if (-1 < (char)*(byte *)((long)plVar25 + 0x37)) {
      plVar27 = plVar25 + 4;
      uVar2 = (ulong)*(byte *)((long)plVar25 + 0x37);
    }
    sVar1 = uVar2;
    if (0xf < uVar2) {
      sVar1 = 0x10;
    }
    iVar18 = _memcmp(&local_180,plVar27,sVar1);
    bVar17 = 0x10 < uVar2;
    if (iVar18 != 0) {
      bVar17 = iVar18 < 0;
    }
    if (bVar17) {
      plVar25 = (long *)*plVar25;
    }
    else {
      iVar18 = _memcmp(plVar27,&local_180,sVar1);
      bVar17 = uVar2 < 0x10;
      if (iVar18 != 0) {
        bVar17 = iVar18 < 0;
      }
      plVar27 = plVar25;
      if (!bVar17) break;
      plVar25 = (long *)plVar25[1];
    }
    plVar27 = plVar26;
  } while (plVar25 != (long *)0x0);
  if (*(char *)((long)plVar27 + 0x4f) < '\0') {
    FUN_10000f614(&local_160,plVar27[7],plVar27[8]);
  }
  else {
    lVar29 = plVar27[8];
    lVar22 = plVar27[7];
    acStack_158 = SUB86(lVar29,0);
    uStack_152 = (undefined1)((ulong)lVar29 >> 0x30);
    uStack_151 = (undefined1)((ulong)lVar29 >> 0x38);
    local_160 = (char)lVar22;
    uStack_15f = (undefined5)((ulong)lVar22 >> 8);
    acStack_15a = SUB82((ulong)lVar22 >> 0x30,0);
    local_150 = plVar27[9];
  }
  goto LAB_1000816e0;
LAB_1000817e0:
  do {
    plVar27 = (long *)plVar25[4];
    uVar2 = plVar25[5];
    if (-1 < (char)*(byte *)((long)plVar25 + 0x37)) {
      plVar27 = plVar25 + 4;
      uVar2 = (ulong)*(byte *)((long)plVar25 + 0x37);
    }
    sVar1 = uVar2;
    if (0xb < uVar2) {
      sVar1 = 0xc;
    }
    iVar18 = _memcmp(&local_1a0,plVar27,sVar1);
    bVar17 = 0xc < uVar2;
    if (iVar18 != 0) {
      bVar17 = iVar18 < 0;
    }
    if (bVar17) {
      plVar25 = (long *)*plVar25;
    }
    else {
      iVar18 = _memcmp(plVar27,&local_1a0,sVar1);
      bVar17 = uVar2 < 0xc;
      if (iVar18 != 0) {
        bVar17 = iVar18 < 0;
      }
      plVar27 = plVar25;
      if (!bVar17) break;
      plVar25 = (long *)plVar25[1];
    }
    plVar27 = plVar26;
  } while (plVar25 != (long *)0x0);
  if (*(char *)((long)plVar27 + 0x4f) < '\0') {
    FUN_10000f614(&local_180,plVar27[7],plVar27[8]);
  }
  else {
    lStack_178 = plVar27[8];
    local_180 = (long *******)plVar27[7];
    local_170 = plVar27[9];
  }
  goto LAB_10008188c;
LAB_10008197c:
  do {
    plVar27 = (long *)plVar25[4];
    uVar2 = plVar25[5];
    if (-1 < (char)*(byte *)((long)plVar25 + 0x37)) {
      plVar27 = plVar25 + 4;
      uVar2 = (ulong)*(byte *)((long)plVar25 + 0x37);
    }
    sVar1 = uVar2;
    if (0xf < uVar2) {
      sVar1 = 0x10;
    }
    iVar18 = _memcmp(&local_1c0,plVar27,sVar1);
    bVar17 = 0x10 < uVar2;
    if (iVar18 != 0) {
      bVar17 = iVar18 < 0;
    }
    if (bVar17) {
      plVar25 = (long *)*plVar25;
    }
    else {
      iVar18 = _memcmp(plVar27,&local_1c0,sVar1);
      bVar17 = uVar2 < 0x10;
      if (iVar18 != 0) {
        bVar17 = iVar18 < 0;
      }
      plVar27 = plVar25;
      if (!bVar17) break;
      plVar25 = (long *)plVar25[1];
    }
    plVar27 = plVar26;
  } while (plVar25 != (long *)0x0);
  if (*(char *)((long)plVar27 + 0x4f) < '\0') {
    FUN_10000f614(&local_1a0,plVar27[7],plVar27[8]);
  }
  else {
    uStack_198 = plVar27[8];
    local_1a0 = (undefined8 *******)plVar27[7];
    local_190 = plVar27[9];
  }
  goto LAB_100081a28;
LAB_100081b30:
  do {
    plVar27 = (long *)plVar25[4];
    uVar2 = plVar25[5];
    if (-1 < (char)*(byte *)((long)plVar25 + 0x37)) {
      plVar27 = plVar25 + 4;
      uVar2 = (ulong)*(byte *)((long)plVar25 + 0x37);
    }
    sVar1 = uVar2;
    if (0x12 < uVar2) {
      sVar1 = 0x13;
    }
    iVar18 = _memcmp(&local_1e0,plVar27,sVar1);
    bVar17 = 0x13 < uVar2;
    if (iVar18 != 0) {
      bVar17 = iVar18 < 0;
    }
    if (bVar17) {
      plVar25 = (long *)*plVar25;
    }
    else {
      iVar18 = _memcmp(plVar27,&local_1e0,sVar1);
      bVar17 = uVar2 < 0x13;
      if (iVar18 != 0) {
        bVar17 = iVar18 < 0;
      }
      plVar27 = plVar25;
      if (!bVar17) break;
      plVar25 = (long *)plVar25[1];
    }
    plVar27 = plVar26;
  } while (plVar25 != (long *)0x0);
  if (*(char *)((long)plVar27 + 0x4f) < '\0') {
    FUN_10000f614(&local_1c0,plVar27[7],plVar27[8]);
  }
  else {
    uStack_1b8 = plVar27[8];
    local_1c0 = (undefined8 *******)plVar27[7];
    local_1b0 = plVar27[9];
  }
  goto LAB_100081bdc;
LAB_100081cd0:
  do {
    plVar27 = (long *)plVar25[4];
    uVar2 = plVar25[5];
    if (-1 < (char)*(byte *)((long)plVar25 + 0x37)) {
      plVar27 = plVar25 + 4;
      uVar2 = (ulong)*(byte *)((long)plVar25 + 0x37);
    }
    sVar1 = uVar2;
    if (0xd < uVar2) {
      sVar1 = 0xe;
    }
    iVar18 = _memcmp(local_200,plVar27,sVar1);
    bVar17 = 0xe < uVar2;
    if (iVar18 != 0) {
      bVar17 = iVar18 < 0;
    }
    if (bVar17) {
      plVar25 = (long *)*plVar25;
    }
    else {
      iVar18 = _memcmp(plVar27,local_200,sVar1);
      bVar17 = uVar2 < 0xe;
      if (iVar18 != 0) {
        bVar17 = iVar18 < 0;
      }
      plVar27 = plVar25;
      if (!bVar17) break;
      plVar25 = (long *)plVar25[1];
    }
    plVar27 = plVar26;
  } while (plVar25 != (long *)0x0);
  if (*(char *)((long)plVar27 + 0x4f) < '\0') {
    FUN_10000f614(&local_1e0,plVar27[7],plVar27[8]);
  }
  else {
    local_1e0 = (undefined8 *******)plVar27[7];
    uStack_1d8 = (undefined7)plVar27[8];
    uStack_1d1._0_1_ = (undefined1)((ulong)plVar27[8] >> 0x38);
    lVar22 = plVar27[9];
    uStack_1d1._1_3_ = (undefined3)lVar22;
    uStack_1cd = (uint)((ulong)lVar22 >> 0x18);
    bStack_1c9 = (byte)((ulong)lVar22 >> 0x38);
  }
  goto LAB_100081d7c;
LAB_100080e00:
  do {
    plVar27 = (long *)plVar25[4];
    uVar2 = plVar25[5];
    if (-1 < (char)*(byte *)((long)plVar25 + 0x37)) {
      plVar27 = plVar25 + 4;
      uVar2 = (ulong)*(byte *)((long)plVar25 + 0x37);
    }
    sVar1 = uVar2;
    if (0xc < uVar2) {
      sVar1 = 0xd;
    }
    iVar18 = _memcmp(&local_e0,plVar27,sVar1);
    bVar17 = 0xd < uVar2;
    if (iVar18 != 0) {
      bVar17 = iVar18 < 0;
    }
    if (bVar17) {
      plVar25 = (long *)*plVar25;
    }
    else {
      iVar18 = _memcmp(plVar27,&local_e0,sVar1);
      bVar17 = uVar2 < 0xd;
      if (iVar18 != 0) {
        bVar17 = iVar18 < 0;
      }
      plVar27 = plVar25;
      if (!bVar17) break;
      plVar25 = (long *)plVar25[1];
    }
    plVar27 = plVar26;
  } while (plVar25 != (long *)0x0);
  if (*(char *)((long)plVar27 + 0x4f) < '\0') {
    FUN_10000f614(&local_c0,plVar27[7],plVar27[8]);
  }
  else {
    lStack_b8 = plVar27[8];
    local_c0 = plVar27[7];
    local_b0 = plVar27[9];
  }
LAB_100080eb4:
  uVar28 = s_policy_issued_at_100c91c0e._8_8_;
  uVar24 = s_policy_issued_at_100c91c0e._0_8_;
  plVar25 = (long *)*plVar26;
  local_89 = 0x10;
  uStack_99._1_3_ = (undefined3)s_policy_issued_at_100c91c0e._8_8_;
  cStack_95 = SUB81(s_policy_issued_at_100c91c0e._8_8_,3);
  cStack_94 = SUB81(s_policy_issued_at_100c91c0e._8_8_,4);
  cStack_93 = SUB81(s_policy_issued_at_100c91c0e._8_8_,5);
  cStack_92 = SUB81(s_policy_issued_at_100c91c0e._8_8_,6);
  cStack_91 = SUB81(s_policy_issued_at_100c91c0e._8_8_,7);
  local_a0 = (undefined5)s_policy_issued_at_100c91c0e._0_8_;
  cStack_9b = SUB81(s_policy_issued_at_100c91c0e._0_8_,5);
  cStack_9a = SUB81(s_policy_issued_at_100c91c0e._0_8_,6);
  uStack_99._0_1_ = SUB81(s_policy_issued_at_100c91c0e._0_8_,7);
  uStack_90 = 0;
  for (plVar27 = plVar25; plVar27 != (long *)0x0; plVar27 = (long *)*plVar27) {
    while( true ) {
      plVar21 = (long *)plVar27[4];
      uVar2 = plVar27[5];
      if (-1 < (char)*(byte *)((long)plVar27 + 0x37)) {
        plVar21 = plVar27 + 4;
        uVar2 = (ulong)*(byte *)((long)plVar27 + 0x37);
      }
      sVar1 = uVar2;
      if (0xf < uVar2) {
        sVar1 = 0x10;
      }
      iVar18 = _memcmp(&local_a0,plVar21,sVar1);
      bVar17 = 0x10 < uVar2;
      if (iVar18 != 0) {
        bVar17 = iVar18 < 0;
      }
      if (bVar17) break;
      iVar18 = _memcmp(plVar21,&local_a0,sVar1);
      uVar30 = s_policy_issued_at_100c91c0e._8_8_;
      bVar17 = uVar2 < 0x10;
      if (iVar18 != 0) {
        bVar17 = iVar18 < 0;
      }
      if (!bVar17) {
        if (plVar27 == plVar26) goto LAB_100081048;
        local_f0 = CONCAT17(0x10,(undefined7)local_f0);
        s_policy_issued_at_100c91c0e[8] = (char)uVar28;
        s_policy_issued_at_100c91c0e[9] = SUB81(uVar28,1);
        s_policy_issued_at_100c91c0e[10] = SUB81(uVar28,2);
        s_policy_issued_at_100c91c0e[0xb] = SUB81(uVar28,3);
        s_policy_issued_at_100c91c0e[0xc] = SUB81(uVar28,4);
        s_policy_issued_at_100c91c0e[0xd] = SUB81(uVar28,5);
        s_policy_issued_at_100c91c0e[0xe] = SUB81(uVar28,6);
        s_policy_issued_at_100c91c0e[0xf] = SUB81(uVar28,7);
        lStack_f8._0_1_ = s_policy_issued_at_100c91c0e[8];
        lStack_f8._1_1_ = s_policy_issued_at_100c91c0e[9];
        lStack_f8._2_1_ = s_policy_issued_at_100c91c0e[10];
        lStack_f8._3_1_ = s_policy_issued_at_100c91c0e[0xb];
        lStack_f8._4_1_ = s_policy_issued_at_100c91c0e[0xc];
        lStack_f8._5_1_ = s_policy_issued_at_100c91c0e[0xd];
        lStack_f8._6_1_ = s_policy_issued_at_100c91c0e[0xe];
        lStack_f8._7_1_ = s_policy_issued_at_100c91c0e[0xf];
        local_100 = (undefined8 *******)uVar24;
        local_f0 = local_f0 & 0xffffffffffffff00;
        s_policy_issued_at_100c91c0e._8_8_ = uVar30;
        goto LAB_100080fa4;
      }
      plVar27 = (long *)plVar27[1];
      if (plVar27 == (long *)0x0) goto LAB_100081048;
    }
  }
LAB_100081048:
  local_d0 = local_d0 & 0xffffffffffffff;
  local_e0 = '\0';
LAB_100081050:
  uVar28 = s_policy_expires_at_100c91c1f._8_8_;
  uVar24 = s_policy_expires_at_100c91c1f._0_8_;
  plVar25 = (long *)*plVar26;
  local_89 = 0x11;
  uStack_99._1_3_ = (undefined3)s_policy_expires_at_100c91c1f._8_8_;
  cStack_95 = SUB81(s_policy_expires_at_100c91c1f._8_8_,3);
  cStack_94 = SUB81(s_policy_expires_at_100c91c1f._8_8_,4);
  cStack_93 = SUB81(s_policy_expires_at_100c91c1f._8_8_,5);
  cStack_92 = SUB81(s_policy_expires_at_100c91c1f._8_8_,6);
  cStack_91 = SUB81(s_policy_expires_at_100c91c1f._8_8_,7);
  local_a0 = (undefined5)s_policy_expires_at_100c91c1f._0_8_;
  cStack_9b = SUB81(s_policy_expires_at_100c91c1f._0_8_,5);
  cStack_9a = SUB81(s_policy_expires_at_100c91c1f._0_8_,6);
  uStack_99._0_1_ = SUB81(s_policy_expires_at_100c91c1f._0_8_,7);
  uStack_90 = 0x74;
  uStack_8f = 0;
  for (plVar27 = plVar25; plVar27 != (long *)0x0; plVar27 = (long *)*plVar27) {
    while( true ) {
      plVar21 = (long *)plVar27[4];
      uVar2 = plVar27[5];
      if (-1 < (char)*(byte *)((long)plVar27 + 0x37)) {
        plVar21 = plVar27 + 4;
        uVar2 = (ulong)*(byte *)((long)plVar27 + 0x37);
      }
      sVar1 = uVar2;
      if (0x10 < uVar2) {
        sVar1 = 0x11;
      }
      iVar18 = _memcmp(&local_a0,plVar21,sVar1);
      bVar17 = 0x11 < uVar2;
      if (iVar18 != 0) {
        bVar17 = iVar18 < 0;
      }
      if (bVar17) break;
      iVar18 = _memcmp(plVar21,&local_a0,sVar1);
      uVar30 = s_policy_expires_at_100c91c1f._8_8_;
      bVar17 = uVar2 < 0x11;
      if (iVar18 != 0) {
        bVar17 = iVar18 < 0;
      }
      if (!bVar17) {
        if (plVar27 == plVar26) goto LAB_1000811ec;
        local_110 = CONCAT17(0x11,(undefined7)local_110);
        local_110 = CONCAT62(local_110._2_6_,0x74);
        s_policy_expires_at_100c91c1f[8] = (char)uVar28;
        s_policy_expires_at_100c91c1f[9] = SUB81(uVar28,1);
        s_policy_expires_at_100c91c1f[10] = SUB81(uVar28,2);
        s_policy_expires_at_100c91c1f[0xb] = SUB81(uVar28,3);
        s_policy_expires_at_100c91c1f[0xc] = SUB81(uVar28,4);
        s_policy_expires_at_100c91c1f[0xd] = SUB81(uVar28,5);
        s_policy_expires_at_100c91c1f[0xe] = SUB81(uVar28,6);
        s_policy_expires_at_100c91c1f[0xf] = SUB81(uVar28,7);
        lStack_118._0_1_ = s_policy_expires_at_100c91c1f[8];
        lStack_118._1_1_ = s_policy_expires_at_100c91c1f[9];
        lStack_118._2_1_ = s_policy_expires_at_100c91c1f[10];
        lStack_118._3_1_ = s_policy_expires_at_100c91c1f[0xb];
        lStack_118._4_1_ = s_policy_expires_at_100c91c1f[0xc];
        lStack_118._5_1_ = s_policy_expires_at_100c91c1f[0xd];
        lStack_118._6_1_ = s_policy_expires_at_100c91c1f[0xe];
        lStack_118._7_1_ = s_policy_expires_at_100c91c1f[0xf];
        local_120 = (long *******)uVar24;
        s_policy_expires_at_100c91c1f._8_8_ = uVar30;
        goto LAB_100081148;
      }
      plVar27 = (long *)plVar27[1];
      if (plVar27 == (long *)0x0) goto LAB_1000811ec;
    }
  }
LAB_1000811ec:
  local_f0 = local_f0 & 0xffffffffffffff;
  local_100 = (undefined8 *******)((ulong)local_100 & 0xffffffffffffff00);
LAB_1000811f4:
  uVar14 = s_policy_key_id_100c91c31._8_5_;
  uVar12 = s_policy_key_id_100c91c31._5_3_;
  uVar11 = s_policy_key_id_100c91c31._0_5_;
  plVar25 = (long *)*plVar26;
  local_89 = 0xd;
  cStack_9b = (char)s_policy_key_id_100c91c31._5_3_;
  cStack_9a = SUB31(s_policy_key_id_100c91c31._5_3_,1);
  uStack_99 = (undefined4)
              (CONCAT53(s_policy_key_id_100c91c31._8_5_,s_policy_key_id_100c91c31._5_3_) >> 0x10);
  cStack_95 = SUB51(s_policy_key_id_100c91c31._8_5_,3);
  cStack_94 = SUB51(s_policy_key_id_100c91c31._8_5_,4);
  cStack_93 = 0;
  local_a0 = s_policy_key_id_100c91c31._0_5_;
  for (plVar27 = plVar25; plVar27 != (long *)0x0; plVar27 = (long *)*plVar27) {
    while( true ) {
      plVar21 = (long *)plVar27[4];
      uVar2 = plVar27[5];
      if (-1 < (char)*(byte *)((long)plVar27 + 0x37)) {
        plVar21 = plVar27 + 4;
        uVar2 = (ulong)*(byte *)((long)plVar27 + 0x37);
      }
      sVar1 = uVar2;
      if (0xc < uVar2) {
        sVar1 = 0xd;
      }
      iVar18 = _memcmp(&local_a0,plVar21,sVar1);
      bVar17 = 0xd < uVar2;
      if (iVar18 != 0) {
        bVar17 = iVar18 < 0;
      }
      if (bVar17) break;
      iVar18 = _memcmp(plVar21,&local_a0,sVar1);
      uVar15 = s_policy_key_id_100c91c31._8_5_;
      uVar13 = s_policy_key_id_100c91c31._5_3_;
      bVar17 = uVar2 < 0xd;
      if (iVar18 != 0) {
        bVar17 = iVar18 < 0;
      }
      if (!bVar17) {
        if (plVar27 == plVar26) goto LAB_100081390;
        local_130 = CONCAT17(0xd,(undefined7)local_130);
        local_140._0_1_ = (char)uVar11;
        local_140._1_4_ = SUB54(uVar11,1);
        s_policy_key_id_100c91c31[5] = (char)uVar12;
        s_policy_key_id_100c91c31[6] = SUB31(uVar12,1);
        s_policy_key_id_100c91c31[7] = SUB31(uVar12,2);
        local_140._5_1_ = s_policy_key_id_100c91c31[5];
        local_140._6_1_ = s_policy_key_id_100c91c31[6];
        local_140._7_1_ = s_policy_key_id_100c91c31[7];
        s_policy_key_id_100c91c31[8] = (char)uVar14;
        s_policy_key_id_100c91c31[9] = SUB51(uVar14,1);
        s_policy_key_id_100c91c31[10] = SUB51(uVar14,2);
        s_policy_key_id_100c91c31[0xb] = SUB51(uVar14,3);
        s_policy_key_id_100c91c31[0xc] = SUB51(uVar14,4);
        acStack_138[0] = s_policy_key_id_100c91c31[8];
        acStack_138[1] = s_policy_key_id_100c91c31[9];
        acStack_138[2] = s_policy_key_id_100c91c31[10];
        acStack_138[3] = s_policy_key_id_100c91c31[0xb];
        acStack_138[4] = s_policy_key_id_100c91c31[0xc];
        uStack_133 = 0;
        s_policy_key_id_100c91c31._5_3_ = uVar13;
        s_policy_key_id_100c91c31._8_5_ = uVar15;
        goto LAB_1000812e8;
      }
      plVar27 = (long *)plVar27[1];
      if (plVar27 == (long *)0x0) goto LAB_100081390;
    }
  }
LAB_100081390:
  local_110 = local_110 & 0xffffffffffffff;
  local_120 = (long *******)((ulong)local_120 & 0xffffffffffffff00);
LAB_10008139c:
  uVar9 = s_policy_sig_alg_100c91c3f._8_6_;
  uVar7 = s_policy_sig_alg_100c91c3f._6_2_;
  uVar5 = s_policy_sig_alg_100c91c3f._0_6_;
  plVar25 = (long *)*plVar26;
  local_89 = 0xe;
  local_a0 = (undefined5)s_policy_sig_alg_100c91c3f._0_6_;
  cStack_9b = SUB61(s_policy_sig_alg_100c91c3f._0_6_,5);
  cStack_9a = (char)s_policy_sig_alg_100c91c3f._6_2_;
  uStack_99 = (undefined4)
              (CONCAT62(s_policy_sig_alg_100c91c3f._8_6_,s_policy_sig_alg_100c91c3f._6_2_) >> 8);
  cStack_95 = SUB61(s_policy_sig_alg_100c91c3f._8_6_,3);
  cStack_94 = SUB61(s_policy_sig_alg_100c91c3f._8_6_,4);
  cStack_93 = SUB61(s_policy_sig_alg_100c91c3f._8_6_,5);
  cStack_92 = 0;
  for (plVar27 = plVar25; plVar27 != (long *)0x0; plVar27 = (long *)*plVar27) {
    while( true ) {
      plVar21 = (long *)plVar27[4];
      uVar2 = plVar27[5];
      if (-1 < (char)*(byte *)((long)plVar27 + 0x37)) {
        plVar21 = plVar27 + 4;
        uVar2 = (ulong)*(byte *)((long)plVar27 + 0x37);
      }
      sVar1 = uVar2;
      if (0xd < uVar2) {
        sVar1 = 0xe;
      }
      iVar18 = _memcmp(&local_a0,plVar21,sVar1);
      bVar17 = 0xe < uVar2;
      if (iVar18 != 0) {
        bVar17 = iVar18 < 0;
      }
      if (bVar17) break;
      iVar18 = _memcmp(plVar21,&local_a0,sVar1);
      uVar6 = s_policy_sig_alg_100c91c3f._8_6_;
      uVar8 = s_policy_sig_alg_100c91c3f._6_2_;
      bVar17 = uVar2 < 0xe;
      if (iVar18 != 0) {
        bVar17 = iVar18 < 0;
      }
      if (!bVar17) {
        if (plVar27 == plVar26) goto LAB_100081538;
        local_150 = CONCAT17(0xe,(undefined7)local_150);
        local_160 = (char)uVar5;
        uStack_15f = SUB65(uVar5,1);
        s_policy_sig_alg_100c91c3f[6] = (char)uVar7;
        s_policy_sig_alg_100c91c3f[7] = SUB21(uVar7,1);
        acStack_15a[0] = s_policy_sig_alg_100c91c3f[6];
        acStack_15a[1] = s_policy_sig_alg_100c91c3f[7];
        s_policy_sig_alg_100c91c3f[8] = (char)uVar9;
        s_policy_sig_alg_100c91c3f[9] = SUB61(uVar9,1);
        s_policy_sig_alg_100c91c3f[10] = SUB61(uVar9,2);
        s_policy_sig_alg_100c91c3f[0xb] = SUB61(uVar9,3);
        s_policy_sig_alg_100c91c3f[0xc] = SUB61(uVar9,4);
        s_policy_sig_alg_100c91c3f[0xd] = SUB61(uVar9,5);
        acStack_158[0] = s_policy_sig_alg_100c91c3f[8];
        acStack_158[1] = s_policy_sig_alg_100c91c3f[9];
        acStack_158[2] = s_policy_sig_alg_100c91c3f[10];
        acStack_158[3] = s_policy_sig_alg_100c91c3f[0xb];
        acStack_158[4] = s_policy_sig_alg_100c91c3f[0xc];
        acStack_158[5] = s_policy_sig_alg_100c91c3f[0xd];
        uStack_152 = 0;
        s_policy_sig_alg_100c91c3f._6_2_ = uVar8;
        s_policy_sig_alg_100c91c3f._8_6_ = uVar6;
        goto LAB_100081490;
      }
      plVar27 = (long *)plVar27[1];
      if (plVar27 == (long *)0x0) goto LAB_100081538;
    }
  }
LAB_100081538:
  local_130 = local_130 & 0xffffffffffffff;
  local_140._0_1_ = '\0';
LAB_100081544:
  uVar28 = s_policy_signature_100c91c4e._8_8_;
  uVar24 = s_policy_signature_100c91c4e._0_8_;
  plVar25 = (long *)*plVar26;
  local_89 = 0x10;
  uStack_99._1_3_ = (undefined3)s_policy_signature_100c91c4e._8_8_;
  cStack_95 = SUB81(s_policy_signature_100c91c4e._8_8_,3);
  cStack_94 = SUB81(s_policy_signature_100c91c4e._8_8_,4);
  cStack_93 = SUB81(s_policy_signature_100c91c4e._8_8_,5);
  cStack_92 = SUB81(s_policy_signature_100c91c4e._8_8_,6);
  cStack_91 = SUB81(s_policy_signature_100c91c4e._8_8_,7);
  local_a0 = (undefined5)s_policy_signature_100c91c4e._0_8_;
  cStack_9b = SUB81(s_policy_signature_100c91c4e._0_8_,5);
  cStack_9a = SUB81(s_policy_signature_100c91c4e._0_8_,6);
  uStack_99._0_1_ = SUB81(s_policy_signature_100c91c4e._0_8_,7);
  uStack_90 = 0;
  for (plVar27 = plVar25; plVar27 != (long *)0x0; plVar27 = (long *)*plVar27) {
    while( true ) {
      plVar21 = (long *)plVar27[4];
      uVar2 = plVar27[5];
      if (-1 < (char)*(byte *)((long)plVar27 + 0x37)) {
        plVar21 = plVar27 + 4;
        uVar2 = (ulong)*(byte *)((long)plVar27 + 0x37);
      }
      sVar1 = uVar2;
      if (0xf < uVar2) {
        sVar1 = 0x10;
      }
      iVar18 = _memcmp(&local_a0,plVar21,sVar1);
      bVar17 = 0x10 < uVar2;
      if (iVar18 != 0) {
        bVar17 = iVar18 < 0;
      }
      if (bVar17) break;
      iVar18 = _memcmp(plVar21,&local_a0,sVar1);
      uVar30 = s_policy_signature_100c91c4e._8_8_;
      bVar17 = uVar2 < 0x10;
      if (iVar18 != 0) {
        bVar17 = iVar18 < 0;
      }
      if (!bVar17) {
        if (plVar27 == plVar26) goto LAB_1000816d8;
        local_170 = CONCAT17(0x10,(undefined7)local_170);
        s_policy_signature_100c91c4e[8] = (char)uVar28;
        s_policy_signature_100c91c4e[9] = SUB81(uVar28,1);
        s_policy_signature_100c91c4e[10] = SUB81(uVar28,2);
        s_policy_signature_100c91c4e[0xb] = SUB81(uVar28,3);
        s_policy_signature_100c91c4e[0xc] = SUB81(uVar28,4);
        s_policy_signature_100c91c4e[0xd] = SUB81(uVar28,5);
        s_policy_signature_100c91c4e[0xe] = SUB81(uVar28,6);
        s_policy_signature_100c91c4e[0xf] = SUB81(uVar28,7);
        lStack_178._0_1_ = s_policy_signature_100c91c4e[8];
        lStack_178._1_1_ = s_policy_signature_100c91c4e[9];
        lStack_178._2_1_ = s_policy_signature_100c91c4e[10];
        lStack_178._3_1_ = s_policy_signature_100c91c4e[0xb];
        lStack_178._4_1_ = s_policy_signature_100c91c4e[0xc];
        lStack_178._5_1_ = s_policy_signature_100c91c4e[0xd];
        lStack_178._6_1_ = s_policy_signature_100c91c4e[0xe];
        lStack_178._7_1_ = s_policy_signature_100c91c4e[0xf];
        local_180 = (long *******)uVar24;
        local_170 = local_170 & 0xffffffffffffff00;
        s_policy_signature_100c91c4e._8_8_ = uVar30;
        goto LAB_100081634;
      }
      plVar27 = (long *)plVar27[1];
      if (plVar27 == (long *)0x0) goto LAB_1000816d8;
    }
  }
LAB_1000816d8:
  local_150 = local_150 & 0xffffffffffffff;
  local_160 = '\0';
LAB_1000816e0:
  uVar24 = s_package_name_100c91c5f._0_8_;
  plVar25 = (long *)*plVar26;
  local_89 = 0xc;
  cStack_95 = 0x65;
  local_a0 = (undefined5)s_package_name_100c91c5f._0_8_;
  cStack_9b = SUB81(s_package_name_100c91c5f._0_8_,5);
  cStack_9a = SUB81(s_package_name_100c91c5f._0_8_,6);
  uStack_99._0_1_ = SUB81(s_package_name_100c91c5f._0_8_,7);
  uStack_99 = CONCAT31(0x6d616e,(char)uStack_99);
  cStack_94 = 0;
  for (plVar27 = plVar25; plVar27 != (long *)0x0; plVar27 = (long *)*plVar27) {
    while( true ) {
      plVar21 = (long *)plVar27[4];
      uVar2 = plVar27[5];
      if (-1 < (char)*(byte *)((long)plVar27 + 0x37)) {
        plVar21 = plVar27 + 4;
        uVar2 = (ulong)*(byte *)((long)plVar27 + 0x37);
      }
      sVar1 = uVar2;
      if (0xb < uVar2) {
        sVar1 = 0xc;
      }
      iVar18 = _memcmp(&local_a0,plVar21,sVar1);
      bVar17 = 0xc < uVar2;
      if (iVar18 != 0) {
        bVar17 = iVar18 < 0;
      }
      if (bVar17) break;
      iVar18 = _memcmp(plVar21,&local_a0,sVar1);
      bVar17 = uVar2 < 0xc;
      if (iVar18 != 0) {
        bVar17 = iVar18 < 0;
      }
      if (!bVar17) {
        if (plVar27 == plVar26) goto LAB_100081884;
        local_190 = CONCAT17(0xc,(undefined7)local_190);
        local_1a0 = (undefined8 *******)uVar24;
        uStack_198 = CONCAT35(uStack_198._5_3_,0x656d616e);
        goto LAB_1000817e0;
      }
      plVar27 = (long *)plVar27[1];
      if (plVar27 == (long *)0x0) goto LAB_100081884;
    }
  }
LAB_100081884:
  local_170 = local_170 & 0xffffffffffffff;
  local_180 = (long *******)((ulong)local_180 & 0xffffffffffffff00);
LAB_10008188c:
  uVar28 = s_min_version_code_100c91bc0._8_8_;
  uVar24 = s_min_version_code_100c91bc0._0_8_;
  plVar25 = (long *)*plVar26;
  local_89 = 0x10;
  uStack_99._1_3_ = (undefined3)s_min_version_code_100c91bc0._8_8_;
  cStack_95 = SUB81(s_min_version_code_100c91bc0._8_8_,3);
  cStack_94 = SUB81(s_min_version_code_100c91bc0._8_8_,4);
  cStack_93 = SUB81(s_min_version_code_100c91bc0._8_8_,5);
  cStack_92 = SUB81(s_min_version_code_100c91bc0._8_8_,6);
  cStack_91 = SUB81(s_min_version_code_100c91bc0._8_8_,7);
  local_a0 = (undefined5)s_min_version_code_100c91bc0._0_8_;
  cStack_9b = SUB81(s_min_version_code_100c91bc0._0_8_,5);
  cStack_9a = SUB81(s_min_version_code_100c91bc0._0_8_,6);
  uStack_99._0_1_ = SUB81(s_min_version_code_100c91bc0._0_8_,7);
  uStack_90 = 0;
  for (plVar27 = plVar25; plVar27 != (long *)0x0; plVar27 = (long *)*plVar27) {
    while( true ) {
      plVar21 = (long *)plVar27[4];
      uVar2 = plVar27[5];
      if (-1 < (char)*(byte *)((long)plVar27 + 0x37)) {
        plVar21 = plVar27 + 4;
        uVar2 = (ulong)*(byte *)((long)plVar27 + 0x37);
      }
      sVar1 = uVar2;
      if (0xf < uVar2) {
        sVar1 = 0x10;
      }
      iVar18 = _memcmp(&local_a0,plVar21,sVar1);
      bVar17 = 0x10 < uVar2;
      if (iVar18 != 0) {
        bVar17 = iVar18 < 0;
      }
      if (bVar17) break;
      iVar18 = _memcmp(plVar21,&local_a0,sVar1);
      uVar30 = s_min_version_code_100c91bc0._8_8_;
      bVar17 = uVar2 < 0x10;
      if (iVar18 != 0) {
        bVar17 = iVar18 < 0;
      }
      if (!bVar17) {
        if (plVar27 == plVar26) goto LAB_100081a20;
        local_1b0 = CONCAT17(0x10,(undefined7)local_1b0);
        s_min_version_code_100c91bc0[8] = (char)uVar28;
        s_min_version_code_100c91bc0[9] = SUB81(uVar28,1);
        s_min_version_code_100c91bc0[10] = SUB81(uVar28,2);
        s_min_version_code_100c91bc0[0xb] = SUB81(uVar28,3);
        s_min_version_code_100c91bc0[0xc] = SUB81(uVar28,4);
        s_min_version_code_100c91bc0[0xd] = SUB81(uVar28,5);
        s_min_version_code_100c91bc0[0xe] = SUB81(uVar28,6);
        s_min_version_code_100c91bc0[0xf] = SUB81(uVar28,7);
        uStack_1b8._0_1_ = s_min_version_code_100c91bc0[8];
        uStack_1b8._1_1_ = s_min_version_code_100c91bc0[9];
        uStack_1b8._2_1_ = s_min_version_code_100c91bc0[10];
        uStack_1b8._3_1_ = s_min_version_code_100c91bc0[0xb];
        uStack_1b8._4_1_ = s_min_version_code_100c91bc0[0xc];
        uStack_1b8._5_1_ = s_min_version_code_100c91bc0[0xd];
        uStack_1b8._6_1_ = s_min_version_code_100c91bc0[0xe];
        uStack_1b8._7_1_ = s_min_version_code_100c91bc0[0xf];
        local_1c0 = (undefined8 *******)uVar24;
        local_1b0 = local_1b0 & 0xffffffffffffff00;
        s_min_version_code_100c91bc0._8_8_ = uVar30;
        goto LAB_10008197c;
      }
      plVar27 = (long *)plVar27[1];
      if (plVar27 == (long *)0x0) goto LAB_100081a20;
    }
  }
LAB_100081a20:
  local_190 = local_190 & 0xffffffffffffff;
  local_1a0 = (undefined8 *******)((ulong)local_1a0 & 0xffffffffffffff00);
LAB_100081a28:
  uVar28 = s_latest_version_code_100c91bd1._8_8_;
  uVar24 = s_latest_version_code_100c91bd1._0_8_;
  plVar25 = (long *)*plVar26;
  local_89 = 0x13;
  uStack_90 = 0x6f;
  uStack_8f = 100;
  uStack_8e = 0x65;
  uStack_99._1_3_ = (undefined3)s_latest_version_code_100c91bd1._8_8_;
  cStack_95 = SUB81(s_latest_version_code_100c91bd1._8_8_,3);
  cStack_94 = SUB81(s_latest_version_code_100c91bd1._8_8_,4);
  cStack_93 = SUB81(s_latest_version_code_100c91bd1._8_8_,5);
  cStack_92 = SUB81(s_latest_version_code_100c91bd1._8_8_,6);
  cStack_91 = SUB81(s_latest_version_code_100c91bd1._8_8_,7);
  cVar16 = cStack_91;
  local_a0 = (undefined5)s_latest_version_code_100c91bd1._0_8_;
  cStack_9b = SUB81(s_latest_version_code_100c91bd1._0_8_,5);
  cStack_9a = SUB81(s_latest_version_code_100c91bd1._0_8_,6);
  uStack_99._0_1_ = SUB81(s_latest_version_code_100c91bd1._0_8_,7);
  local_8d = local_8d & 0xffffff00;
  for (plVar27 = plVar25; plVar27 != (long *)0x0; plVar27 = (long *)*plVar27) {
    while( true ) {
      plVar21 = (long *)plVar27[4];
      uVar2 = plVar27[5];
      if (-1 < (char)*(byte *)((long)plVar27 + 0x37)) {
        plVar21 = plVar27 + 4;
        uVar2 = (ulong)*(byte *)((long)plVar27 + 0x37);
      }
      sVar1 = uVar2;
      if (0x12 < uVar2) {
        sVar1 = 0x13;
      }
      iVar18 = _memcmp(&local_a0,plVar21,sVar1);
      bVar17 = 0x13 < uVar2;
      if (iVar18 != 0) {
        bVar17 = iVar18 < 0;
      }
      if (bVar17) break;
      iVar18 = _memcmp(plVar21,&local_a0,sVar1);
      bVar17 = uVar2 < 0x13;
      if (iVar18 != 0) {
        bVar17 = iVar18 < 0;
      }
      if (!bVar17) {
        if (plVar27 == plVar26) goto LAB_100081bd4;
        bStack_1c9 = 0x13;
        uStack_1d8 = (undefined7)uVar28;
        uStack_1d1 = CONCAT31(0x65646f,cVar16);
        local_1e0 = (undefined8 *******)uVar24;
        uStack_1cd = uStack_1cd & 0xffffff00;
        goto LAB_100081b30;
      }
      plVar27 = (long *)plVar27[1];
      if (plVar27 == (long *)0x0) goto LAB_100081bd4;
    }
  }
LAB_100081bd4:
  local_1b0 = local_1b0 & 0xffffffffffffff;
  local_1c0 = (undefined8 *******)((ulong)local_1c0 & 0xffffffffffffff00);
LAB_100081bdc:
  uVar9 = s_security_epoch_100c91be5._8_6_;
  uVar7 = s_security_epoch_100c91be5._6_2_;
  uVar5 = s_security_epoch_100c91be5._0_6_;
  plVar25 = (long *)*plVar26;
  local_89 = 0xe;
  local_a0 = (undefined5)s_security_epoch_100c91be5._0_6_;
  cStack_9b = SUB61(s_security_epoch_100c91be5._0_6_,5);
  cStack_9a = (char)s_security_epoch_100c91be5._6_2_;
  uStack_99 = (undefined4)
              (CONCAT62(s_security_epoch_100c91be5._8_6_,s_security_epoch_100c91be5._6_2_) >> 8);
  cStack_95 = SUB61(s_security_epoch_100c91be5._8_6_,3);
  cStack_94 = SUB61(s_security_epoch_100c91be5._8_6_,4);
  cStack_93 = SUB61(s_security_epoch_100c91be5._8_6_,5);
  cStack_92 = 0;
  for (plVar27 = plVar25; plVar27 != (long *)0x0; plVar27 = (long *)*plVar27) {
    while( true ) {
      plVar21 = (long *)plVar27[4];
      uVar2 = plVar27[5];
      if (-1 < (char)*(byte *)((long)plVar27 + 0x37)) {
        plVar21 = plVar27 + 4;
        uVar2 = (ulong)*(byte *)((long)plVar27 + 0x37);
      }
      sVar1 = uVar2;
      if (0xd < uVar2) {
        sVar1 = 0xe;
      }
      iVar18 = _memcmp(&local_a0,plVar21,sVar1);
      bVar17 = 0xe < uVar2;
      if (iVar18 != 0) {
        bVar17 = iVar18 < 0;
      }
      if (bVar17) break;
      iVar18 = _memcmp(plVar21,&local_a0,sVar1);
      uVar10 = s_security_epoch_100c91be5._8_6_;
      uVar8 = s_security_epoch_100c91be5._6_2_;
      uVar6 = s_security_epoch_100c91be5._0_6_;
      bVar17 = uVar2 < 0xe;
      if (iVar18 != 0) {
        bVar17 = iVar18 < 0;
      }
      if (!bVar17) {
        if (plVar27 == plVar26) goto LAB_100081d74;
        local_1f0 = CONCAT17(0xe,(undefined7)local_1f0);
        s_security_epoch_100c91be5[0] = (char)uVar5;
        s_security_epoch_100c91be5[1] = SUB61(uVar5,1);
        s_security_epoch_100c91be5[2] = SUB61(uVar5,2);
        s_security_epoch_100c91be5[3] = SUB61(uVar5,3);
        s_security_epoch_100c91be5[4] = SUB61(uVar5,4);
        s_security_epoch_100c91be5[5] = SUB61(uVar5,5);
        local_200[0] = s_security_epoch_100c91be5[0];
        local_200[1] = s_security_epoch_100c91be5[1];
        local_200[2] = s_security_epoch_100c91be5[2];
        local_200[3] = s_security_epoch_100c91be5[3];
        local_200[4] = s_security_epoch_100c91be5[4];
        local_200[5] = s_security_epoch_100c91be5[5];
        s_security_epoch_100c91be5[6] = (char)uVar7;
        s_security_epoch_100c91be5[7] = SUB21(uVar7,1);
        acStack_1fa[0] = s_security_epoch_100c91be5[6];
        acStack_1fa[1] = s_security_epoch_100c91be5[7];
        s_security_epoch_100c91be5[8] = (char)uVar9;
        s_security_epoch_100c91be5[9] = SUB61(uVar9,1);
        s_security_epoch_100c91be5[10] = SUB61(uVar9,2);
        s_security_epoch_100c91be5[0xb] = SUB61(uVar9,3);
        s_security_epoch_100c91be5[0xc] = SUB61(uVar9,4);
        s_security_epoch_100c91be5[0xd] = SUB61(uVar9,5);
        acStack_1f8[0] = s_security_epoch_100c91be5[8];
        acStack_1f8[1] = s_security_epoch_100c91be5[9];
        acStack_1f8[2] = s_security_epoch_100c91be5[10];
        acStack_1f8[3] = s_security_epoch_100c91be5[0xb];
        acStack_1f8[4] = s_security_epoch_100c91be5[0xc];
        acStack_1f8[5] = s_security_epoch_100c91be5[0xd];
        uStack_1f2 = 0;
        s_security_epoch_100c91be5._0_6_ = uVar6;
        s_security_epoch_100c91be5._6_2_ = uVar8;
        s_security_epoch_100c91be5._8_6_ = uVar10;
        goto LAB_100081cd0;
      }
      plVar27 = (long *)plVar27[1];
      if (plVar27 == (long *)0x0) goto LAB_100081d74;
    }
  }
LAB_100081d74:
  bStack_1c9 = 0;
  local_1e0 = (undefined8 *******)((ulong)local_1e0 & 0xffffffffffffff00);
LAB_100081d7c:
  if ((local_b0._7_1_ == '\x01') && ((char)local_c0 == '1')) {
    if ((long)local_110 < 0) {
      ppppppplVar23 = local_120;
      if (lStack_118 == 0xd) goto LAB_100081dd8;
      goto LAB_100081e0c;
    }
    if (local_110._7_1_ != '\r') goto LAB_100081e0c;
    ppppppplVar23 = (long *******)&local_120;
LAB_100081dd8:
    if (*ppppppplVar23 != (long ******)0x30322d6c61636f6c ||
        *(long *)((long)ppppppplVar23 + 5) != 0x31302d363230322d) goto LAB_100081e0c;
    if ((long)local_130 < 0) {
      if (CONCAT26(uStack_132,CONCAT15(uStack_133,acStack_138)) == 0x11) {
        plVar27 = (long *)CONCAT35(local_140._5_3_,CONCAT41(local_140._1_4_,(char)local_140));
        goto LAB_100081ff4;
      }
      goto LAB_100081e0c;
    }
    if (local_130._7_1_ != '\x11') goto LAB_100081e0c;
    plVar27 = &local_140;
LAB_100081ff4:
    if ((*plVar27 != 0x32702d6173646365 || plVar27[1] != 0x35326168732d3635) ||
        (char)plVar27[2] != '6') goto LAB_100081e0c;
    if ((long)local_170 < 0) {
      ppppppplVar23 = local_180;
      if (lStack_178 == 0xe) goto LAB_100082058;
      goto LAB_100081e0c;
    }
    if (local_170._7_1_ != '\x0e') goto LAB_100081e0c;
    ppppppplVar23 = (long *******)&local_180;
LAB_100082058:
    if (*ppppppplVar23 != (long ******)0x762e636f2e6d6f63 ||
        *(long *)((long)ppppppplVar23 + 6) != 0x747365623037762e) goto LAB_100081e0c;
    uVar2 = uStack_198;
    if (-1 < (long)local_190) {
      uVar2 = local_190 >> 0x38;
    }
    if (uVar2 == 0) goto LAB_100081e0c;
    uVar2 = uStack_1b8;
    if (-1 < (long)local_1b0) {
      uVar2 = local_1b0 >> 0x38;
    }
    if (uVar2 == 0) goto LAB_100081e0c;
    uVar2 = CONCAT17((undefined1)uStack_1d1,uStack_1d8);
    if (-1 < (char)bStack_1c9) {
      uVar2 = (ulong)bStack_1c9;
    }
    if (uVar2 == 0) goto LAB_100081e0c;
    local_210 = 0;
    lStack_208 = 0;
    tVar19 = _time((time_t *)0x0);
    iVar18 = FUN_100080aa4(&local_e0,&lStack_208);
    if (iVar18 == 0) {
      bVar17 = false;
    }
    else {
      iVar18 = FUN_100080aa4(&local_100,&local_210);
      bVar17 = false;
      if ((((iVar18 != 0) && (lStack_208 < local_210)) && (local_210 - lStack_208 < 0x385)) &&
         ((tVar19 <= local_210 && (lStack_208 <= tVar19 + 0x3c)))) {
        FUN_10001e3dc(local_3a8,"policy_schema=1\nenvironment=local\npackage_name=com.oc.v70best\n")
        ;
        puVar20 = (undefined8 *)std::string::append((char *)local_3a8);
        uStack_388 = puVar20[1];
        local_390 = (void *)*puVar20;
        local_380 = puVar20[2];
        puVar20[1] = 0;
        puVar20[2] = 0;
        *puVar20 = 0;
        pppppppuVar3 = local_1a0;
        if (-1 < (long)local_190) {
          pppppppuVar3 = &local_1a0;
        }
        puVar20 = (undefined8 *)std::string::append((char *)&local_390,(ulong)pppppppuVar3);
        uStack_368 = puVar20[1];
        local_370 = (void *)*puVar20;
        local_360 = puVar20[2];
        puVar20[1] = 0;
        puVar20[2] = 0;
        *puVar20 = 0;
        puVar20 = (undefined8 *)std::string::append((char *)&local_370);
        uStack_348 = puVar20[1];
        local_350 = (void *)*puVar20;
        local_340 = puVar20[2];
        puVar20[1] = 0;
        puVar20[2] = 0;
        *puVar20 = 0;
        puVar20 = (undefined8 *)std::string::append((char *)&local_350);
        uStack_328 = puVar20[1];
        local_330 = (void *)*puVar20;
        local_320 = puVar20[2];
        puVar20[1] = 0;
        puVar20[2] = 0;
        *puVar20 = 0;
        pppppppuVar3 = local_1c0;
        if (-1 < (long)local_1b0) {
          pppppppuVar3 = &local_1c0;
        }
        puVar20 = (undefined8 *)std::string::append((char *)&local_330,(ulong)pppppppuVar3);
        uStack_308 = puVar20[1];
        local_310 = (void *)*puVar20;
        local_300 = puVar20[2];
        puVar20[1] = 0;
        puVar20[2] = 0;
        *puVar20 = 0;
        puVar20 = (undefined8 *)std::string::append((char *)&local_310);
        uStack_2e8 = puVar20[1];
        local_2f0 = (void *)*puVar20;
        local_2e0 = puVar20[2];
        puVar20[1] = 0;
        puVar20[2] = 0;
        *puVar20 = 0;
        puVar20 = (undefined8 *)std::string::append((char *)&local_2f0);
        uStack_2c8 = puVar20[1];
        local_2d0 = (void *)*puVar20;
        local_2c0 = puVar20[2];
        puVar20[1] = 0;
        puVar20[2] = 0;
        *puVar20 = 0;
        pppppppuVar3 = local_1e0;
        if (-1 < (char)bStack_1c9) {
          pppppppuVar3 = &local_1e0;
        }
        puVar20 = (undefined8 *)std::string::append((char *)&local_2d0,(ulong)pppppppuVar3);
        uStack_2a8 = puVar20[1];
        local_2b0 = (void *)*puVar20;
        local_2a0 = puVar20[2];
        puVar20[1] = 0;
        puVar20[2] = 0;
        *puVar20 = 0;
        puVar20 = (undefined8 *)std::string::append((char *)&local_2b0);
        uStack_288 = puVar20[1];
        local_290 = (void *)*puVar20;
        local_280 = puVar20[2];
        puVar20[1] = 0;
        puVar20[2] = 0;
        *puVar20 = 0;
        plVar27 = (long *)std::string::append((char *)&local_290);
        lStack_268 = plVar27[1];
        local_270 = (uchar *)*plVar27;
        local_260 = plVar27[2];
        plVar27[1] = 0;
        plVar27[2] = 0;
        *plVar27 = 0;
        pcVar4 = (char *)CONCAT35(acStack_db,CONCAT41(uStack_df,local_e0));
        if (-1 < (long)local_d0) {
          pcVar4 = &local_e0;
        }
        puVar20 = (undefined8 *)std::string::append((char *)&local_270,(ulong)pcVar4);
        puStack_248 = (uchar *)puVar20[1];
        local_250 = (uchar *)*puVar20;
        local_240 = puVar20[2];
        puVar20[1] = 0;
        puVar20[2] = 0;
        *puVar20 = 0;
        puVar20 = (undefined8 *)std::string::append((char *)&local_250);
        puStack_228 = (uchar *)puVar20[1];
        local_230 = (uchar *)*puVar20;
        local_220 = puVar20[2];
        puVar20[1] = 0;
        puVar20[2] = 0;
        *puVar20 = 0;
        puVar20 = (undefined8 *)std::string::append((char *)&local_230);
        uVar30 = puVar20[1];
        uVar28 = *puVar20;
        uVar24 = puVar20[2];
        uStack_90 = (undefined1)uVar24;
        uStack_8f = (undefined1)((ulong)uVar24 >> 8);
        uStack_8e = (undefined1)((ulong)uVar24 >> 0x10);
        local_8d = (uint)((ulong)uVar24 >> 0x18);
        local_89 = (undefined1)((ulong)uVar24 >> 0x38);
        uStack_99._1_3_ = (undefined3)uVar30;
        cStack_95 = (char)((ulong)uVar30 >> 0x18);
        cStack_94 = (char)((ulong)uVar30 >> 0x20);
        cStack_93 = (char)((ulong)uVar30 >> 0x28);
        cStack_92 = (char)((ulong)uVar30 >> 0x30);
        cStack_91 = (char)((ulong)uVar30 >> 0x38);
        local_a0 = (undefined5)uVar28;
        cStack_9b = (char)((ulong)uVar28 >> 0x28);
        cStack_9a = (char)((ulong)uVar28 >> 0x30);
        uStack_99._0_1_ = (char)((ulong)uVar28 >> 0x38);
        puVar20[1] = 0;
        puVar20[2] = 0;
        *puVar20 = 0;
        pppppppuVar3 = local_100;
        if (-1 < (long)local_f0) {
          pppppppuVar3 = &local_100;
        }
        puVar20 = (undefined8 *)std::string::append((char *)&local_a0,(ulong)pppppppuVar3);
        uVar24 = puVar20[1];
        local_1f0 = puVar20[2];
        acStack_1f8 = SUB86(uVar24,0);
        uStack_1f2 = (undefined1)((ulong)uVar24 >> 0x30);
        uStack_1f1 = (undefined1)((ulong)uVar24 >> 0x38);
        local_200 = SUB86(*puVar20,0);
        acStack_1fa = SUB82((ulong)*puVar20 >> 0x30,0);
        puVar20[1] = 0;
        puVar20[2] = 0;
        *puVar20 = 0;
        if (local_220 < 0) {
          operator_delete(local_230);
        }
        if (local_240 < 0) {
          operator_delete(local_250);
        }
        if (local_260 < 0) {
          operator_delete(local_270);
        }
        if (local_280 < 0) {
          operator_delete(local_290);
        }
        if (local_2a0 < 0) {
          operator_delete(local_2b0);
        }
        if (local_2c0 < 0) {
          operator_delete(local_2d0);
        }
        if (local_2e0 < 0) {
          operator_delete(local_2f0);
        }
        if (local_300 < 0) {
          operator_delete(local_310);
        }
        if (local_320 < 0) {
          operator_delete(local_330);
        }
        if (local_340 < 0) {
          operator_delete(local_350);
        }
        if (local_360 < 0) {
          operator_delete(local_370);
        }
        if (local_380 < 0) {
          operator_delete(local_390);
        }
        if (local_391 < '\0') {
          operator_delete(local_3a8[0]);
        }
        local_230 = (uchar *)0x0;
        puStack_228 = (uchar *)0x0;
        local_220 = 0;
        local_250 = (uchar *)0x0;
        puStack_248 = (uchar *)0x0;
        local_240 = 0;
        uVar24 = FUN_10001e3dc(&local_a0,
                               "MFkwEwYHKoZIzj0CAQYIKoZIzj0DAQcDQgAEYVF8O/jXdcoKWBXDGHeVmYdTQKrf5MNBysebk3PAmHXmq5H+C+89RtgDdBo5NReeoxB+9GsXjGle3l/D3urKMQ=="
                              );
        iVar18 = FUN_100082af8(uVar24,&local_230);
        if (((iVar18 == 0) || (iVar18 = FUN_100082af8(&local_160,&local_250), iVar18 == 0)) ||
           (local_250 == puStack_248)) {
LAB_10008252c:
          bVar17 = false;
        }
        else {
          local_270 = local_230;
          pkey = _d2i_PUBKEY((EVP_PKEY **)0x0,&local_270,(long)puStack_228 - (long)local_230);
          if (pkey == (EVP_PKEY *)0x0) goto LAB_10008252c;
          if (local_270 != puStack_228) {
            _EVP_PKEY_free(pkey);
            goto LAB_10008252c;
          }
          eckey = _EVP_PKEY_get1_EC_KEY(pkey);
          _EVP_PKEY_free(pkey);
          if (eckey == (ec_key_st *)0x0) goto LAB_10008252c;
          sVar1 = CONCAT17(uStack_1f1,CONCAT16(uStack_1f2,acStack_1f8));
          d = (uchar *)CONCAT26(acStack_1fa,local_200);
          if (-1 < (long)local_1f0) {
            sVar1 = local_1f0 >> 0x38;
            d = local_200;
          }
          _SHA256(d,sVar1,(uchar *)&local_a0);
          iVar18 = _ECDSA_verify(0,(uchar *)&local_a0,0x20,local_250,
                                 (int)puStack_248 - (int)local_250,eckey);
          _EC_KEY_free(eckey);
          bVar17 = iVar18 == 1;
        }
        if (local_250 != (uchar *)0x0) {
          puStack_248 = local_250;
          operator_delete(local_250);
        }
        if (local_230 != (uchar *)0x0) {
          puStack_228 = local_230;
          operator_delete(local_230);
        }
        if ((long)local_1f0 < 0) {
          operator_delete((void *)CONCAT26(acStack_1fa,local_200));
        }
      }
    }
  }
  else {
LAB_100081e0c:
    bVar17 = false;
  }
  if ((char)bStack_1c9 < '\0') {
    operator_delete(local_1e0);
  }
  if ((long)local_1b0 < 0) {
    operator_delete(local_1c0);
  }
  if ((long)local_190 < 0) {
    operator_delete(local_1a0);
  }
  if ((long)local_170 < 0) {
    operator_delete(local_180);
  }
  if ((long)local_150 < 0) {
    operator_delete((void *)CONCAT26(acStack_15a,CONCAT51(uStack_15f,local_160)));
  }
  if ((long)local_130 < 0) {
    operator_delete((void *)CONCAT35(local_140._5_3_,CONCAT41(local_140._1_4_,(char)local_140)));
  }
  if ((long)local_110 < 0) {
    operator_delete(local_120);
  }
LAB_100080cdc:
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_78) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail(bVar17);
  }
  return;
}




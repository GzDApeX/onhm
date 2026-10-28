// ==== FUN_100053c40 @ 100053c40 ====

/* WARNING: Type propagation algorithm not settling */

void FUN_100053c40(undefined8 *param_1,undefined8 *param_2,uint param_3)

{
  long lVar1;
  void *pvVar2;
  long lVar3;
  undefined4 uVar4;
  char cVar5;
  undefined1 auVar6 [5];
  undefined8 uVar7;
  undefined8 uVar8;
  bool bVar9;
  int *piVar10;
  ulong uVar11;
  long lVar12;
  ulong uVar13;
  uint uVar14;
  int *piVar15;
  undefined8 local_130;
  undefined8 uStack_128;
  undefined8 local_120;
  undefined8 uStack_118;
  undefined1 local_110 [5];
  undefined2 uStack_10b;
  undefined1 uStack_109;
  undefined4 uStack_108;
  undefined4 uStack_104;
  undefined1 uStack_100;
  undefined2 uStack_ff;
  void *local_f8;
  void *local_f0;
  long local_e8;
  undefined2 local_e0;
  undefined6 local_d8;
  undefined2 uStack_d2;
  undefined6 uStack_d0;
  void *local_c8 [2];
  char local_b1;
  void *local_b0 [2];
  char local_99;
  void *local_98 [2];
  char local_81;
  void *local_80 [2];
  char local_69;
  undefined8 local_68;
  undefined4 local_60;
  
  if (*(char *)((long)param_2 + 0x27) == '\x01') {
    if ((param_2[1] != 0 && param_1[1] == param_2[1]) &&
       (*(uint *)((long)param_2 + 0x2c) < *(uint *)((long)param_1 + 0x2c))) {
      return;
    }
    uStack_128 = param_2[1];
    local_130 = *param_2;
    uStack_118 = param_2[3];
    local_120 = param_2[2];
    _local_110 = param_2[4];
    uStack_108 = (undefined4)param_2[5];
    uVar4 = *(undefined4 *)((long)param_2 + 0x2f);
    uStack_104._0_3_ = (undefined3)((ulong)param_2[5] >> 0x20);
    uStack_104._3_1_ = (undefined1)uVar4;
    uStack_100 = (undefined1)((uint)uVar4 >> 8);
    uStack_ff = (undefined2)((uint)uVar4 >> 0x10);
    local_f0 = (void *)0x0;
    local_e8 = 0;
    local_f8 = (void *)0x0;
    pvVar2 = (void *)param_2[7];
    uVar13 = param_2[8] - (long)pvVar2;
    if (uVar13 != 0) {
      if (0xccccccccccccccc < (ulong)(((long)uVar13 >> 2) * -0x3333333333333333)) {
                    /* WARNING: Subroutine does not return */
        FUN_10000b98c();
      }
      local_f8 = operator_new(uVar13);
      lVar1 = (long)local_f8 + uVar13;
      local_e8 = lVar1;
      _memcpy(local_f8,pvVar2,uVar13);
      local_f0 = (void *)lVar1;
    }
    local_e0 = *(undefined2 *)(param_2 + 10);
    FUN_100055564(&local_d8,param_2 + 0xb);
    local_68 = param_2[0x19];
    local_60 = *(undefined4 *)(param_2 + 0x1a);
    if ((((*(byte *)(param_2 + 0x19) & 1) == 0) && (param_1[1] != 0)) && (param_1[1] == param_2[1]))
    {
      bVar9 = true;
      if ((((*(byte *)(param_1 + 10) & 1) == 0) && ((*(byte *)(param_2 + 10) & 1) == 0)) &&
         ((bVar9 = false, *(char *)(param_1 + 5) == '\x01' && ((*(byte *)(param_2 + 5) & 1) != 0))))
      {
        if (*(uint *)((long)param_2 + 0x1c) < *(uint *)((long)param_1 + 0x1c)) {
          bVar9 = true;
        }
        else {
          lVar1 = param_1[7];
          if (param_1[8] - lVar1 == 0) {
            bVar9 = false;
          }
          else {
            lVar12 = 0;
            lVar3 = param_2[7];
            uVar13 = (param_2[8] - lVar3 >> 2) * -0x3333333333333333;
            if (uVar13 < 2) {
              uVar13 = 1;
            }
            do {
              if (param_2[8] == lVar3) {
                uVar14 = 0;
              }
              else {
                uVar14 = 0;
                piVar15 = (int *)(lVar1 + lVar12 * 0x14);
                piVar10 = (int *)(lVar3 + 8);
                uVar11 = uVar13;
                do {
                  if ((piVar10[-2] == *piVar15) && (piVar10[-1] == piVar15[1])) {
                    uVar14 = *piVar10 + uVar14;
                  }
                  piVar10 = piVar10 + 5;
                  uVar11 = uVar11 - 1;
                } while (uVar11 != 0);
              }
              bVar9 = uVar14 < *(uint *)(lVar1 + lVar12 * 0x14 + 8);
              lVar12 = lVar12 + 1;
            } while (!bVar9 && lVar12 != (param_1[8] - lVar1 >> 2) * -0x3333333333333333);
          }
        }
      }
      local_e0 = CONCAT11(*(undefined1 *)((long)param_1 + 0x51),bVar9);
      local_d8 = (undefined6)param_1[0xb];
      uStack_d2 = (undefined2)*(undefined8 *)((long)param_1 + 0x5e);
      uStack_d0 = (undefined6)((ulong)*(undefined8 *)((long)param_1 + 0x5e) >> 0x10);
      std::string::operator=((string *)local_c8,(string *)(param_1 + 0xd));
      std::string::operator=((string *)local_b0,(string *)(param_1 + 0x10));
      std::string::operator=((string *)local_98,(string *)(param_1 + 0x13));
      std::string::operator=((string *)local_80,(string *)(param_1 + 0x16));
    }
    uVar7 = _local_110;
    if ((*(byte *)(param_2 + 5) & 1) == 0) {
      if (&local_130 != param_1) {
        FUN_10005633c(&local_f8,param_1[7],param_1[8],
                      ((long)(param_1[8] - param_1[7]) >> 2) * -0x3333333333333333);
      }
      uStack_118 = param_1[3];
      local_120 = param_1[2];
      uStack_108 = CONCAT31(uStack_108._1_3_,*(undefined1 *)(param_1 + 5));
      uStack_104 = *(undefined4 *)((long)param_1 + 0x2c);
      uStack_100 = *(undefined1 *)(param_1 + 6);
      _local_110 = CONCAT25(*(undefined2 *)((long)param_1 + 0x25),local_110);
      local_e0 = *(undefined2 *)(param_1 + 10);
      uStack_d0 = (undefined6)((ulong)*(undefined8 *)((long)param_1 + 0x5e) >> 0x10);
      local_d8 = (undefined6)param_1[0xb];
      uStack_d2 = (undefined2)((ulong)param_1[0xb] >> 0x30);
      std::string::operator=((string *)local_c8,(string *)(param_1 + 0xd));
      std::string::operator=((string *)local_b0,(string *)(param_1 + 0x10));
      std::string::operator=((string *)local_98,(string *)(param_1 + 0x13));
      std::string::operator=((string *)local_80,(string *)(param_1 + 0x16));
      local_68._0_5_ = CONCAT41(*(undefined4 *)((long)param_1 + 0xc9),(undefined1)local_68);
      local_60 = *(undefined4 *)(param_1 + 0x1a);
    }
    else {
      cVar5 = *(char *)(param_2 + 6);
      _local_110 = CONCAT15(cVar5 == '\x01',local_110);
      uStack_109 = SUB81(uVar7,7);
      _local_110 = CONCAT16(cVar5 == '\x02',_local_110);
      if ((((param_3 & 0xfffffffd) != 5) &&
          (*(uint *)((long)param_2 + 0x2c) <= *(uint *)((long)param_1 + 0x2c))) && (cVar5 == '\0'))
      {
        _local_110 = CONCAT25(*(undefined2 *)((long)param_1 + 0x25),local_110);
        local_68._0_4_ = CONCAT13(*(undefined1 *)((long)param_1 + 0xcb),(undefined3)local_68);
      }
    }
    param_1[1] = uStack_128;
    *param_1 = local_130;
    param_1[3] = uStack_118;
    param_1[2] = local_120;
    param_1[5] = CONCAT44(uStack_104,uStack_108);
    param_1[4] = _local_110;
    *(uint *)((long)param_1 + 0x2f) = CONCAT22(uStack_ff,CONCAT11(uStack_100,uStack_104._3_1_));
    if (param_1 != &local_130) {
      FUN_10005633c(param_1 + 7,local_f8,local_f0,
                    ((long)local_f0 - (long)local_f8 >> 2) * -0x3333333333333333);
    }
    *(undefined2 *)(param_1 + 10) = local_e0;
    param_1[0xb] = CONCAT26(uStack_d2,local_d8);
    *(ulong *)((long)param_1 + 0x5e) = CONCAT62(uStack_d0,uStack_d2);
    std::string::operator=((string *)(param_1 + 0xd),(string *)local_c8);
    std::string::operator=((string *)(param_1 + 0x10),(string *)local_b0);
    std::string::operator=((string *)(param_1 + 0x13),(string *)local_98);
    std::string::operator=((string *)(param_1 + 0x16),(string *)local_80);
    param_1[0x19] = local_68;
    goto LAB_1000541fc;
  }
  uStack_128 = param_2[1];
  local_130 = *param_2;
  uStack_118 = param_2[3];
  local_120 = param_2[2];
  _local_110 = param_2[4];
  uStack_108 = (undefined4)param_2[5];
  uVar4 = *(undefined4 *)((long)param_2 + 0x2f);
  uStack_104._0_3_ = (undefined3)((ulong)param_2[5] >> 0x20);
  uStack_104._3_1_ = (undefined1)uVar4;
  uStack_100 = (undefined1)((uint)uVar4 >> 8);
  uStack_ff = (undefined2)((uint)uVar4 >> 0x10);
  local_f0 = (void *)0x0;
  local_e8 = 0;
  local_f8 = (void *)0x0;
  pvVar2 = (void *)param_2[7];
  uVar13 = param_2[8] - (long)pvVar2;
  if (uVar13 != 0) {
    if (0xccccccccccccccc < (ulong)(((long)uVar13 >> 2) * -0x3333333333333333)) {
                    /* WARNING: Subroutine does not return */
      FUN_10000b98c();
    }
    local_f8 = operator_new(uVar13);
    lVar1 = (long)local_f8 + uVar13;
    local_e8 = lVar1;
    _memcpy(local_f8,pvVar2,uVar13);
    local_f0 = (void *)lVar1;
  }
  local_e0 = *(undefined2 *)(param_2 + 10);
  FUN_100055564(&local_d8,param_2 + 0xb);
  uVar7 = _local_110;
  local_68 = param_2[0x19];
  local_60 = *(undefined4 *)(param_2 + 0x1a);
  auVar6 = local_110;
  _local_110 = CONCAT25(*(undefined2 *)((long)param_1 + 0x25),local_110);
  uVar8 = _local_110;
  local_110[0] = (char)uVar7;
  if (param_3 == 3) {
    uStack_118 = param_1[3];
    local_120 = param_1[2];
    if (local_110[0] == '\x02') {
LAB_100053e5c:
      uVar8 = CONCAT17(uStack_109,(uint7)(uint5)auVar6);
    }
  }
  else {
    if (local_110[0] == '\x02') goto LAB_100053e5c;
    if ((param_3 == 5) && (local_110[2] = SUB81(uVar7,2), local_110[2] != '\0')) {
      if (local_110[2] == '\a') {
        _local_110 = CONCAT25(0x100,auVar6);
        uVar8 = _local_110;
      }
      else {
        if (local_110[2] != '\x05') goto LAB_100053e5c;
        stack0xfffffffffffffef6 = SUB82(uVar8,6);
        _local_110 = CONCAT15(1,auVar6);
        uVar8 = _local_110;
      }
    }
  }
  _local_110 = uVar8;
  param_1[1] = uStack_128;
  *param_1 = local_130;
  param_1[3] = uStack_118;
  param_1[2] = local_120;
  param_1[5] = CONCAT44(uStack_104,uStack_108);
  param_1[4] = _local_110;
  *(uint *)((long)param_1 + 0x2f) = CONCAT22(uStack_ff,CONCAT11(uStack_100,uStack_104._3_1_));
  if (param_1 != &local_130) {
    FUN_10005633c(param_1 + 7,local_f8,local_f0,
                  ((long)local_f0 - (long)local_f8 >> 2) * -0x3333333333333333);
  }
  *(undefined2 *)(param_1 + 10) = local_e0;
  param_1[0xb] = CONCAT26(uStack_d2,local_d8);
  *(ulong *)((long)param_1 + 0x5e) = CONCAT62(uStack_d0,uStack_d2);
  std::string::operator=((string *)(param_1 + 0xd),(string *)local_c8);
  std::string::operator=((string *)(param_1 + 0x10),(string *)local_b0);
  std::string::operator=((string *)(param_1 + 0x13),(string *)local_98);
  std::string::operator=((string *)(param_1 + 0x16),(string *)local_80);
  param_1[0x19] = local_68;
LAB_1000541fc:
  *(undefined4 *)(param_1 + 0x1a) = local_60;
  if (local_69 < '\0') {
    operator_delete(local_80[0]);
  }
  if (local_81 < '\0') {
    operator_delete(local_98[0]);
  }
  if (local_99 < '\0') {
    operator_delete(local_b0[0]);
  }
  if (local_b1 < '\0') {
    operator_delete(local_c8[0]);
  }
  if (local_f8 != (void *)0x0) {
    local_f0 = local_f8;
    operator_delete(local_f8);
  }
  return;
}

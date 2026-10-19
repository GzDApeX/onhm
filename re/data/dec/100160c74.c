// ==== FUN_100160c74 @ 100160c74 ====

void FUN_100160c74(undefined4 *param_1,long *param_2)

{
  ulong uVar1;
  ulong uVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  long lVar5;
  
  uVar4 = *param_1;
  uVar1 = param_2[4] + 4;
  if ((ulong)param_2[1] < uVar1) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar1);
  }
  if ((ulong)param_2[5] < uVar1) {
    param_2[5] = uVar1;
  }
  *(undefined4 *)(param_2[2] + param_2[4]) = uVar4;
  lVar5 = param_2[4];
  param_2[4] = lVar5 + 4;
  uVar4 = param_1[1];
  uVar1 = lVar5 + 8;
  if ((ulong)param_2[1] < uVar1) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar1);
  }
  if ((ulong)param_2[5] < uVar1) {
    param_2[5] = uVar1;
  }
  *(undefined4 *)(param_2[2] + param_2[4]) = uVar4;
  lVar5 = param_2[4];
  param_2[4] = lVar5 + 4;
  uVar4 = param_1[0x1c];
  uVar1 = lVar5 + 8;
  if ((ulong)param_2[1] < uVar1) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar1);
  }
  if ((ulong)param_2[5] < uVar1) {
    param_2[5] = uVar1;
  }
  *(undefined4 *)(param_2[2] + param_2[4]) = uVar4;
  lVar5 = param_2[4];
  param_2[4] = lVar5 + 4;
  uVar4 = param_1[2];
  uVar1 = lVar5 + 8;
  if ((ulong)param_2[1] < uVar1) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar1);
  }
  if ((ulong)param_2[5] < uVar1) {
    param_2[5] = uVar1;
  }
  *(undefined4 *)(param_2[2] + param_2[4]) = uVar4;
  lVar5 = param_2[4];
  param_2[4] = lVar5 + 4;
  uVar1 = *(ulong *)(param_1 + 6);
  if (-1 < (char)*(byte *)((long)param_1 + 0x27)) {
    uVar1 = (ulong)*(byte *)((long)param_1 + 0x27);
  }
  uVar2 = lVar5 + 6;
  if ((ulong)param_2[1] < uVar2) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar2);
  }
  if ((ulong)param_2[5] < uVar2) {
    param_2[5] = uVar2;
  }
  *(short *)(param_2[2] + param_2[4]) = (short)uVar1;
  lVar5 = param_2[4] + 2;
  param_2[4] = lVar5;
  uVar1 = uVar1 & 0xffff;
  if (uVar1 != 0) {
    puVar3 = *(undefined4 **)(param_1 + 4);
    if (-1 < *(char *)((long)param_1 + 0x27)) {
      puVar3 = param_1 + 4;
    }
    uVar2 = lVar5 + uVar1;
    if ((ulong)param_2[1] < uVar2) {
      (**(code **)(*param_2 + 0x18))(param_2,uVar2);
    }
    if ((ulong)param_2[5] < uVar2) {
      param_2[5] = uVar2;
    }
    _memcpy((void *)(param_2[2] + param_2[4]),puVar3,uVar1);
    lVar5 = param_2[4] + uVar1;
    param_2[4] = lVar5;
  }
  uVar1 = *(ulong *)(param_1 + 0xc);
  if (-1 < (char)*(byte *)((long)param_1 + 0x3f)) {
    uVar1 = (ulong)*(byte *)((long)param_1 + 0x3f);
  }
  uVar2 = lVar5 + 2;
  if ((ulong)param_2[1] < uVar2) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar2);
  }
  if ((ulong)param_2[5] < uVar2) {
    param_2[5] = uVar2;
  }
  *(short *)(param_2[2] + param_2[4]) = (short)uVar1;
  lVar5 = param_2[4] + 2;
  param_2[4] = lVar5;
  uVar1 = uVar1 & 0xffff;
  if (uVar1 != 0) {
    puVar3 = *(undefined4 **)(param_1 + 10);
    if (-1 < *(char *)((long)param_1 + 0x3f)) {
      puVar3 = param_1 + 10;
    }
    uVar2 = lVar5 + uVar1;
    if ((ulong)param_2[1] < uVar2) {
      (**(code **)(*param_2 + 0x18))(param_2,uVar2);
    }
    if ((ulong)param_2[5] < uVar2) {
      param_2[5] = uVar2;
    }
    _memcpy((void *)(param_2[2] + param_2[4]),puVar3,uVar1);
    lVar5 = param_2[4] + uVar1;
    param_2[4] = lVar5;
  }
  uVar1 = *(ulong *)(param_1 + 0x12);
  if (-1 < (char)*(byte *)((long)param_1 + 0x57)) {
    uVar1 = (ulong)*(byte *)((long)param_1 + 0x57);
  }
  uVar2 = lVar5 + 2;
  if ((ulong)param_2[1] < uVar2) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar2);
  }
  if ((ulong)param_2[5] < uVar2) {
    param_2[5] = uVar2;
  }
  *(short *)(param_2[2] + param_2[4]) = (short)uVar1;
  lVar5 = param_2[4] + 2;
  param_2[4] = lVar5;
  uVar1 = uVar1 & 0xffff;
  if (uVar1 != 0) {
    puVar3 = *(undefined4 **)(param_1 + 0x10);
    if (-1 < *(char *)((long)param_1 + 0x57)) {
      puVar3 = param_1 + 0x10;
    }
    uVar2 = lVar5 + uVar1;
    if ((ulong)param_2[1] < uVar2) {
      (**(code **)(*param_2 + 0x18))(param_2,uVar2);
    }
    if ((ulong)param_2[5] < uVar2) {
      param_2[5] = uVar2;
    }
    _memcpy((void *)(param_2[2] + param_2[4]),puVar3,uVar1);
    lVar5 = param_2[4] + uVar1;
    param_2[4] = lVar5;
  }
  uVar4 = param_1[0x16];
  uVar1 = lVar5 + 4;
  if ((ulong)param_2[1] < uVar1) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar1);
  }
  if ((ulong)param_2[5] < uVar1) {
    param_2[5] = uVar1;
  }
  *(undefined4 *)(param_2[2] + param_2[4]) = uVar4;
  lVar5 = param_2[4];
  param_2[4] = lVar5 + 4;
  uVar4 = param_1[0x17];
  uVar1 = lVar5 + 8;
  if ((ulong)param_2[1] < uVar1) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar1);
  }
  if ((ulong)param_2[5] < uVar1) {
    param_2[5] = uVar1;
  }
  *(undefined4 *)(param_2[2] + param_2[4]) = uVar4;
  lVar5 = param_2[4];
  param_2[4] = lVar5 + 4;
  uVar4 = param_1[0x18];
  uVar1 = lVar5 + 8;
  if ((ulong)param_2[1] < uVar1) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar1);
  }
  if ((ulong)param_2[5] < uVar1) {
    param_2[5] = uVar1;
  }
  *(undefined4 *)(param_2[2] + param_2[4]) = uVar4;
  lVar5 = param_2[4];
  param_2[4] = lVar5 + 4;
  uVar4 = param_1[0x19];
  uVar1 = lVar5 + 8;
  if ((ulong)param_2[1] < uVar1) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar1);
  }
  if ((ulong)param_2[5] < uVar1) {
    param_2[5] = uVar1;
  }
  *(undefined4 *)(param_2[2] + param_2[4]) = uVar4;
  lVar5 = param_2[4];
  param_2[4] = lVar5 + 4;
  uVar4 = param_1[0x1a];
  uVar1 = lVar5 + 8;
  if ((ulong)param_2[1] < uVar1) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar1);
  }
  if ((ulong)param_2[5] < uVar1) {
    param_2[5] = uVar1;
  }
  *(undefined4 *)(param_2[2] + param_2[4]) = uVar4;
  lVar5 = param_2[4];
  param_2[4] = lVar5 + 4;
  uVar4 = param_1[0x1b];
  uVar1 = lVar5 + 8;
  if ((ulong)param_2[1] < uVar1) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar1);
  }
  if ((ulong)param_2[5] < uVar1) {
    param_2[5] = uVar1;
  }
  *(undefined4 *)(param_2[2] + param_2[4]) = uVar4;
  lVar5 = param_2[4];
  param_2[4] = lVar5 + 4;
  uVar4 = param_1[0x1d];
  uVar1 = lVar5 + 8;
  if ((ulong)param_2[1] < uVar1) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar1);
  }
  if ((ulong)param_2[5] < uVar1) {
    param_2[5] = uVar1;
  }
  *(undefined4 *)(param_2[2] + param_2[4]) = uVar4;
  lVar5 = param_2[4];
  param_2[4] = lVar5 + 4;
  uVar4 = param_1[0x1e];
  uVar1 = lVar5 + 8;
  if ((ulong)param_2[1] < uVar1) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar1);
  }
  if ((ulong)param_2[5] < uVar1) {
    param_2[5] = uVar1;
  }
  *(undefined4 *)(param_2[2] + param_2[4]) = uVar4;
  lVar5 = param_2[4];
  param_2[4] = lVar5 + 4;
  uVar4 = param_1[0x1f];
  uVar1 = lVar5 + 8;
  if ((ulong)param_2[1] < uVar1) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar1);
  }
  if ((ulong)param_2[5] < uVar1) {
    param_2[5] = uVar1;
  }
  *(undefined4 *)(param_2[2] + param_2[4]) = uVar4;
  lVar5 = param_2[4];
  param_2[4] = lVar5 + 4;
  uVar4 = param_1[0x20];
  uVar1 = lVar5 + 8;
  if ((ulong)param_2[1] < uVar1) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar1);
  }
  if ((ulong)param_2[5] < uVar1) {
    param_2[5] = uVar1;
  }
  *(undefined4 *)(param_2[2] + param_2[4]) = uVar4;
  lVar5 = param_2[4];
  param_2[4] = lVar5 + 4;
  uVar4 = param_1[0x21];
  uVar1 = lVar5 + 8;
  if ((ulong)param_2[1] < uVar1) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar1);
  }
  if ((ulong)param_2[5] < uVar1) {
    param_2[5] = uVar1;
  }
  *(undefined4 *)(param_2[2] + param_2[4]) = uVar4;
  lVar5 = param_2[4];
  param_2[4] = lVar5 + 4;
  uVar4 = param_1[0x22];
  uVar1 = lVar5 + 8;
  if ((ulong)param_2[1] < uVar1) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar1);
  }
  if ((ulong)param_2[5] < uVar1) {
    param_2[5] = uVar1;
  }
  *(undefined4 *)(param_2[2] + param_2[4]) = uVar4;
  lVar5 = param_2[4];
  param_2[4] = lVar5 + 4;
  uVar4 = param_1[0x23];
  uVar1 = lVar5 + 8;
  if ((ulong)param_2[1] < uVar1) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar1);
  }
  if ((ulong)param_2[5] < uVar1) {
    param_2[5] = uVar1;
  }
  *(undefined4 *)(param_2[2] + param_2[4]) = uVar4;
  lVar5 = param_2[4];
  param_2[4] = lVar5 + 4;
  uVar4 = param_1[0x24];
  uVar1 = lVar5 + 8;
  if ((ulong)param_2[1] < uVar1) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar1);
  }
  if ((ulong)param_2[5] < uVar1) {
    param_2[5] = uVar1;
  }
  *(undefined4 *)(param_2[2] + param_2[4]) = uVar4;
  lVar5 = param_2[4];
  param_2[4] = lVar5 + 4;
  uVar4 = param_1[0x25];
  uVar1 = lVar5 + 8;
  if ((ulong)param_2[1] < uVar1) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar1);
  }
  if ((ulong)param_2[5] < uVar1) {
    param_2[5] = uVar1;
  }
  *(undefined4 *)(param_2[2] + param_2[4]) = uVar4;
  lVar5 = param_2[4];
  param_2[4] = lVar5 + 4;
  uVar4 = param_1[0x26];
  uVar1 = lVar5 + 8;
  if ((ulong)param_2[1] < uVar1) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar1);
  }
  if ((ulong)param_2[5] < uVar1) {
    param_2[5] = uVar1;
  }
  *(undefined4 *)(param_2[2] + param_2[4]) = uVar4;
  lVar5 = param_2[4];
  param_2[4] = lVar5 + 4;
  uVar4 = param_1[0x27];
  uVar1 = lVar5 + 8;
  if ((ulong)param_2[1] < uVar1) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar1);
  }
  if ((ulong)param_2[5] < uVar1) {
    param_2[5] = uVar1;
  }
  *(undefined4 *)(param_2[2] + param_2[4]) = uVar4;
  lVar5 = param_2[4];
  param_2[4] = lVar5 + 4;
  uVar4 = param_1[0x28];
  uVar1 = lVar5 + 8;
  if ((ulong)param_2[1] < uVar1) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar1);
  }
  if ((ulong)param_2[5] < uVar1) {
    param_2[5] = uVar1;
  }
  *(undefined4 *)(param_2[2] + param_2[4]) = uVar4;
  lVar5 = param_2[4];
  param_2[4] = lVar5 + 4;
  uVar4 = param_1[0x29];
  uVar1 = lVar5 + 8;
  if ((ulong)param_2[1] < uVar1) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar1);
  }
  if ((ulong)param_2[5] < uVar1) {
    param_2[5] = uVar1;
  }
  *(undefined4 *)(param_2[2] + param_2[4]) = uVar4;
  lVar5 = param_2[4];
  param_2[4] = lVar5 + 4;
  uVar4 = param_1[0x2a];
  uVar1 = lVar5 + 8;
  if ((ulong)param_2[1] < uVar1) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar1);
  }
  if ((ulong)param_2[5] < uVar1) {
    param_2[5] = uVar1;
  }
  *(undefined4 *)(param_2[2] + param_2[4]) = uVar4;
  lVar5 = param_2[4];
  param_2[4] = lVar5 + 4;
  uVar4 = param_1[0x2b];
  uVar1 = lVar5 + 8;
  if ((ulong)param_2[1] < uVar1) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar1);
  }
  if ((ulong)param_2[5] < uVar1) {
    param_2[5] = uVar1;
  }
  *(undefined4 *)(param_2[2] + param_2[4]) = uVar4;
  lVar5 = param_2[4];
  param_2[4] = lVar5 + 4;
  uVar4 = param_1[0x2c];
  uVar1 = lVar5 + 8;
  if ((ulong)param_2[1] < uVar1) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar1);
  }
  if ((ulong)param_2[5] < uVar1) {
    param_2[5] = uVar1;
  }
  *(undefined4 *)(param_2[2] + param_2[4]) = uVar4;
  lVar5 = param_2[4];
  param_2[4] = lVar5 + 4;
  uVar4 = param_1[0x2d];
  uVar1 = lVar5 + 8;
  if ((ulong)param_2[1] < uVar1) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar1);
  }
  if ((ulong)param_2[5] < uVar1) {
    param_2[5] = uVar1;
  }
  *(undefined4 *)(param_2[2] + param_2[4]) = uVar4;
  lVar5 = param_2[4];
  param_2[4] = lVar5 + 4;
  uVar4 = param_1[0x2e];
  uVar1 = lVar5 + 8;
  if ((ulong)param_2[1] < uVar1) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar1);
  }
  if ((ulong)param_2[5] < uVar1) {
    param_2[5] = uVar1;
  }
  *(undefined4 *)(param_2[2] + param_2[4]) = uVar4;
  lVar5 = param_2[4];
  param_2[4] = lVar5 + 4;
  uVar4 = param_1[0x2f];
  uVar1 = lVar5 + 8;
  if ((ulong)param_2[1] < uVar1) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar1);
  }
  if ((ulong)param_2[5] < uVar1) {
    param_2[5] = uVar1;
  }
  *(undefined4 *)(param_2[2] + param_2[4]) = uVar4;
  lVar5 = param_2[4];
  param_2[4] = lVar5 + 4;
  uVar4 = param_1[0x30];
  uVar1 = lVar5 + 8;
  if ((ulong)param_2[1] < uVar1) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar1);
  }
  if ((ulong)param_2[5] < uVar1) {
    param_2[5] = uVar1;
  }
  *(undefined4 *)(param_2[2] + param_2[4]) = uVar4;
  param_2[4] = param_2[4] + 4;
  return;
}

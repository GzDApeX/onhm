// ==== FUN_100071940 @ 100071940 ====

void FUN_100071940(undefined8 *param_1,long *param_2)

{
  ulong uVar1;
  undefined4 uVar2;
  undefined1 uVar3;
  long lVar4;
  undefined8 uVar5;
  
  uVar5 = *param_1;
  uVar1 = param_2[4] + 8;
  if ((ulong)param_2[1] < uVar1) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar1);
  }
  if ((ulong)param_2[5] < uVar1) {
    param_2[5] = uVar1;
  }
  *(undefined8 *)(param_2[2] + param_2[4]) = uVar5;
  lVar4 = param_2[4];
  param_2[4] = lVar4 + 8;
  uVar2 = *(undefined4 *)(param_1 + 1);
  uVar1 = lVar4 + 0xc;
  if ((ulong)param_2[1] < uVar1) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar1);
  }
  if ((ulong)param_2[5] < uVar1) {
    param_2[5] = uVar1;
  }
  *(undefined4 *)(param_2[2] + param_2[4]) = uVar2;
  lVar4 = param_2[4];
  param_2[4] = lVar4 + 4;
  uVar2 = *(undefined4 *)((long)param_1 + 0xc);
  uVar1 = lVar4 + 8;
  if ((ulong)param_2[1] < uVar1) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar1);
  }
  if ((ulong)param_2[5] < uVar1) {
    param_2[5] = uVar1;
  }
  *(undefined4 *)(param_2[2] + param_2[4]) = uVar2;
  lVar4 = param_2[4];
  param_2[4] = lVar4 + 4;
  uVar2 = *(undefined4 *)(param_1 + 2);
  uVar1 = lVar4 + 8;
  if ((ulong)param_2[1] < uVar1) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar1);
  }
  if ((ulong)param_2[5] < uVar1) {
    param_2[5] = uVar1;
  }
  *(undefined4 *)(param_2[2] + param_2[4]) = uVar2;
  lVar4 = param_2[4];
  param_2[4] = lVar4 + 4;
  uVar2 = *(undefined4 *)((long)param_1 + 0x14);
  uVar1 = lVar4 + 8;
  if ((ulong)param_2[1] < uVar1) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar1);
  }
  if ((ulong)param_2[5] < uVar1) {
    param_2[5] = uVar1;
  }
  *(undefined4 *)(param_2[2] + param_2[4]) = uVar2;
  lVar4 = param_2[4];
  param_2[4] = lVar4 + 4;
  uVar2 = *(undefined4 *)(param_1 + 3);
  uVar1 = lVar4 + 8;
  if ((ulong)param_2[1] < uVar1) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar1);
  }
  if ((ulong)param_2[5] < uVar1) {
    param_2[5] = uVar1;
  }
  *(undefined4 *)(param_2[2] + param_2[4]) = uVar2;
  lVar4 = param_2[4];
  param_2[4] = lVar4 + 4;
  uVar2 = *(undefined4 *)((long)param_1 + 0x1c);
  uVar1 = lVar4 + 8;
  if ((ulong)param_2[1] < uVar1) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar1);
  }
  if ((ulong)param_2[5] < uVar1) {
    param_2[5] = uVar1;
  }
  *(undefined4 *)(param_2[2] + param_2[4]) = uVar2;
  lVar4 = param_2[4];
  param_2[4] = lVar4 + 4;
  uVar2 = *(undefined4 *)(param_1 + 4);
  uVar1 = lVar4 + 8;
  if ((ulong)param_2[1] < uVar1) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar1);
  }
  if ((ulong)param_2[5] < uVar1) {
    param_2[5] = uVar1;
  }
  *(undefined4 *)(param_2[2] + param_2[4]) = uVar2;
  lVar4 = param_2[4];
  param_2[4] = lVar4 + 4;
  uVar3 = *(undefined1 *)(param_1 + 0xe);
  uVar1 = lVar4 + 5;
  if ((ulong)param_2[1] < uVar1) {
    (**(code **)(*param_2 + 0x18))(param_2,uVar1);
  }
  if ((ulong)param_2[5] < uVar1) {
    param_2[5] = uVar1;
  }
  *(undefined1 *)(param_2[2] + param_2[4]) = uVar3;
  param_2[4] = param_2[4] + 1;
  return;
}

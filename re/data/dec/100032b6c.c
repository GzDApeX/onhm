// ==== FUN_100032b6c @ 100032b6c ====

void FUN_100032b6c(long *param_1,undefined4 param_2)

{
  ulong uVar1;
  
  uVar1 = param_1[4] + 4;
  if ((ulong)param_1[1] < uVar1) {
    (**(code **)(*param_1 + 0x18))(param_1,uVar1);
  }
  if ((ulong)param_1[5] < uVar1) {
    param_1[5] = uVar1;
  }
  *(undefined4 *)(param_1[2] + param_1[4]) = param_2;
  param_1[4] = param_1[4] + 4;
  return;
}

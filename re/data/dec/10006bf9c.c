// ==== FUN_10006bf9c @ 10006bf9c ====

void FUN_10006bf9c(long *param_1,void *param_2,uint param_3)

{
  ulong uVar1;
  ulong uVar2;
  
  if (param_3 != 0) {
    uVar2 = (ulong)param_3;
    uVar1 = param_1[4] + uVar2;
    if ((ulong)param_1[1] < uVar1) {
      (**(code **)(*param_1 + 0x18))(param_1,uVar1);
    }
    if ((ulong)param_1[5] < uVar1) {
      param_1[5] = uVar1;
    }
    _memcpy((void *)(param_1[2] + param_1[4]),param_2,uVar2);
    param_1[4] = param_1[4] + uVar2;
  }
  return;
}

// ==== FUN_100176228 @ 100176228 ====

void FUN_100176228(undefined8 *param_1,long param_2)

{
  long lVar1;
  ulong uVar2;
  long lVar3;
  ulong uVar4;
  
  lVar1 = *(long *)(param_2 + 0x18);
  uVar2 = *(ulong *)(param_2 + 0x28);
  if (lVar1 + 8U <= uVar2) {
    *param_1 = *(undefined8 *)(*(long *)(param_2 + 0x10) + lVar1);
    lVar1 = *(long *)(param_2 + 0x18) + 8;
    *(long *)(param_2 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_2 + 0x28);
  }
  uVar4 = lVar1 + 1;
  if (uVar4 <= uVar2) {
    *(undefined1 *)(param_1 + 1) = *(undefined1 *)(*(long *)(param_2 + 0x10) + lVar1);
    lVar3 = *(long *)(param_2 + 0x18);
    lVar1 = lVar3 + 1;
    *(long *)(param_2 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_2 + 0x28);
    uVar4 = lVar3 + 2;
  }
  if (uVar4 <= uVar2) {
    *(undefined1 *)((long)param_1 + 9) = *(undefined1 *)(*(long *)(param_2 + 0x10) + lVar1);
    lVar1 = *(long *)(param_2 + 0x18) + 1;
    *(long *)(param_2 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_2 + 0x28);
  }
  uVar4 = lVar1 + 4;
  if (uVar4 <= uVar2) {
    *(undefined4 *)((long)param_1 + 0xc) = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar1);
    lVar3 = *(long *)(param_2 + 0x18);
    lVar1 = lVar3 + 4;
    *(long *)(param_2 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_2 + 0x28);
    uVar4 = lVar3 + 8;
  }
  if (uVar4 <= uVar2) {
    *(undefined4 *)(param_1 + 2) = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar1);
    lVar1 = *(long *)(param_2 + 0x18) + 4;
    *(long *)(param_2 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_2 + 0x28);
  }
  uVar4 = lVar1 + 2;
  if (uVar2 < uVar4) {
    if (uVar4 <= uVar2) goto LAB_100176370;
LAB_10017630c:
    if (uVar4 <= uVar2) goto LAB_100176314;
  }
  else {
    *(undefined2 *)((long)param_1 + 0x14) = *(undefined2 *)(*(long *)(param_2 + 0x10) + lVar1);
    lVar3 = *(long *)(param_2 + 0x18);
    lVar1 = lVar3 + 2;
    *(long *)(param_2 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_2 + 0x28);
    uVar4 = lVar3 + 4;
    if (uVar2 < uVar4) goto LAB_10017630c;
LAB_100176370:
    *(undefined2 *)((long)param_1 + 0x16) = *(undefined2 *)(*(long *)(param_2 + 0x10) + lVar1);
    lVar3 = *(long *)(param_2 + 0x18);
    lVar1 = lVar3 + 2;
    *(long *)(param_2 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_2 + 0x28);
    if (lVar3 + 4U <= uVar2) {
LAB_100176314:
      *(undefined2 *)(param_1 + 3) = *(undefined2 *)(*(long *)(param_2 + 0x10) + lVar1);
      lVar1 = *(long *)(param_2 + 0x18) + 2;
      *(long *)(param_2 + 0x18) = lVar1;
      uVar2 = *(ulong *)(param_2 + 0x28);
    }
  }
  if (uVar2 < lVar1 + 4U) {
    if (lVar1 + 4U <= uVar2) {
LAB_1001763c4:
      *(undefined4 *)(param_1 + 4) = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar1);
      *(long *)(param_2 + 0x18) = *(long *)(param_2 + 0x18) + 4;
      return;
    }
  }
  else {
    *(undefined4 *)((long)param_1 + 0x1c) = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar1);
    lVar3 = *(long *)(param_2 + 0x18);
    lVar1 = lVar3 + 4;
    *(long *)(param_2 + 0x18) = lVar1;
    if (lVar3 + 8U <= *(ulong *)(param_2 + 0x28)) goto LAB_1001763c4;
  }
  return;
}

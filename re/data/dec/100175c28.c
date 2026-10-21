// ==== FUN_100175c28 @ 100175c28 ====

void FUN_100175c28(undefined8 *param_1,long param_2)

{
  void *pvVar1;
  long lVar2;
  ulong uVar3;
  uint uVar4;
  long lVar5;
  ulong uVar6;
  
  lVar2 = *(long *)(param_2 + 0x18);
  uVar3 = *(ulong *)(param_2 + 0x28);
  if (lVar2 + 8U <= uVar3) {
    *param_1 = *(undefined8 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar2 = *(long *)(param_2 + 0x18) + 8;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
  }
  if (uVar3 < lVar2 + 2U) {
    uVar4 = 0;
    if (-1 < *(char *)((long)param_1 + 0x1f)) goto LAB_100175c8c;
LAB_100175cac:
    *(undefined1 *)param_1[1] = 0;
    param_1[2] = 0;
  }
  else {
    uVar4 = (uint)*(ushort *)(*(long *)(param_2 + 0x10) + lVar2);
    *(ulong *)(param_2 + 0x18) = lVar2 + 2U;
    if (*(char *)((long)param_1 + 0x1f) < '\0') goto LAB_100175cac;
LAB_100175c8c:
    *(undefined1 *)(param_1 + 1) = 0;
    *(undefined1 *)((long)param_1 + 0x1f) = 0;
  }
  lVar2 = *(long *)(param_2 + 0x18);
  uVar3 = *(ulong *)(param_2 + 0x28);
  if ((uVar4 != 0) && (uVar6 = (ulong)uVar4, uVar6 <= uVar3 - lVar2)) {
    if (*(char *)((long)param_1 + 0x1f) < '\0') {
      *(undefined1 *)param_1[1] = 0;
      param_1[2] = 0;
    }
    else {
      *(undefined1 *)(param_1 + 1) = 0;
      *(undefined1 *)((long)param_1 + 0x1f) = 0;
    }
    pvVar1 = operator_new__(uVar6);
    uVar3 = *(long *)(param_2 + 0x18) + uVar6;
    if (uVar3 <= *(ulong *)(param_2 + 0x28)) {
      _memcpy(pvVar1,(void *)(*(long *)(param_2 + 0x10) + *(long *)(param_2 + 0x18)),uVar6);
      *(ulong *)(param_2 + 0x18) = uVar3;
    }
    std::string::append((char *)(param_1 + 1),(ulong)pvVar1);
    operator_delete__(pvVar1);
    lVar2 = *(long *)(param_2 + 0x18);
    uVar3 = *(ulong *)(param_2 + 0x28);
  }
  uVar6 = lVar2 + 1;
  if (uVar6 <= uVar3) {
    *(undefined1 *)(param_1 + 4) = *(undefined1 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar5 = *(long *)(param_2 + 0x18);
    lVar2 = lVar5 + 1;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
    uVar6 = lVar5 + 2;
  }
  if (uVar6 <= uVar3) {
    *(undefined1 *)((long)param_1 + 0x21) = *(undefined1 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar2 = *(long *)(param_2 + 0x18) + 1;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
  }
  if (lVar2 + 4U <= uVar3) {
    *(undefined4 *)((long)param_1 + 0x24) = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar2 = *(long *)(param_2 + 0x18) + 4;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
  }
  if (lVar2 + 2U <= uVar3) {
    *(undefined2 *)(param_1 + 5) = *(undefined2 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar2 = *(long *)(param_2 + 0x18) + 2;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
  }
  if (lVar2 + 4U <= uVar3) {
    *(undefined4 *)((long)param_1 + 0x2c) = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar2 = *(long *)(param_2 + 0x18) + 4;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
  }
  uVar6 = lVar2 + 2;
  if (uVar3 < uVar6) {
    if (uVar3 < uVar6) goto LAB_100175e28;
LAB_100175e8c:
    *(undefined2 *)((long)param_1 + 0x32) = *(undefined2 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar5 = *(long *)(param_2 + 0x18);
    lVar2 = lVar5 + 2;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
    uVar6 = lVar5 + 4;
    if (uVar6 <= uVar3) goto LAB_100175eb4;
  }
  else {
    *(undefined2 *)(param_1 + 6) = *(undefined2 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar5 = *(long *)(param_2 + 0x18);
    lVar2 = lVar5 + 2;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
    uVar6 = lVar5 + 4;
    if (uVar6 <= uVar3) goto LAB_100175e8c;
LAB_100175e28:
    if (uVar6 <= uVar3) {
LAB_100175eb4:
      *(undefined2 *)((long)param_1 + 0x34) = *(undefined2 *)(*(long *)(param_2 + 0x10) + lVar2);
      lVar5 = *(long *)(param_2 + 0x18);
      lVar2 = lVar5 + 2;
      *(long *)(param_2 + 0x18) = lVar2;
      if (*(ulong *)(param_2 + 0x28) < lVar5 + 4U) {
        return;
      }
      goto LAB_100175e38;
    }
  }
  if (uVar3 < uVar6) {
    return;
  }
LAB_100175e38:
  *(undefined2 *)((long)param_1 + 0x36) = *(undefined2 *)(*(long *)(param_2 + 0x10) + lVar2);
  *(long *)(param_2 + 0x18) = *(long *)(param_2 + 0x18) + 2;
  return;
}

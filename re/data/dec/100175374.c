// ==== FUN_100175374 @ 100175374 ====

void FUN_100175374(undefined8 *param_1,long param_2)

{
  char cVar1;
  void *pvVar2;
  long lVar3;
  ulong uVar4;
  uint uVar5;
  ulong uVar6;
  
  lVar3 = *(long *)(param_2 + 0x18);
  uVar4 = *(ulong *)(param_2 + 0x28);
  if (lVar3 + 8U <= uVar4) {
    *param_1 = *(undefined8 *)(*(long *)(param_2 + 0x10) + lVar3);
    lVar3 = *(long *)(param_2 + 0x18) + 8;
    *(long *)(param_2 + 0x18) = lVar3;
    uVar4 = *(ulong *)(param_2 + 0x28);
  }
  if (uVar4 < lVar3 + 2U) {
    uVar5 = 0;
    cVar1 = *(char *)((long)param_1 + 0x1f);
  }
  else {
    uVar5 = (uint)*(ushort *)(*(long *)(param_2 + 0x10) + lVar3);
    *(ulong *)(param_2 + 0x18) = lVar3 + 2U;
    cVar1 = *(char *)((long)param_1 + 0x1f);
  }
  if (cVar1 < '\0') {
    *(undefined1 *)param_1[1] = 0;
    param_1[2] = 0;
  }
  else {
    *(undefined1 *)(param_1 + 1) = 0;
    *(undefined1 *)((long)param_1 + 0x1f) = 0;
  }
  lVar3 = *(long *)(param_2 + 0x18);
  uVar4 = *(ulong *)(param_2 + 0x28);
  if ((uVar5 != 0) && (uVar6 = (ulong)uVar5, uVar6 <= uVar4 - lVar3)) {
    if (*(char *)((long)param_1 + 0x1f) < '\0') {
      *(undefined1 *)param_1[1] = 0;
      param_1[2] = 0;
    }
    else {
      *(undefined1 *)(param_1 + 1) = 0;
      *(undefined1 *)((long)param_1 + 0x1f) = 0;
    }
    pvVar2 = operator_new__(uVar6);
    uVar4 = *(long *)(param_2 + 0x18) + uVar6;
    if (uVar4 <= *(ulong *)(param_2 + 0x28)) {
      _memcpy(pvVar2,(void *)(*(long *)(param_2 + 0x10) + *(long *)(param_2 + 0x18)),uVar6);
      *(ulong *)(param_2 + 0x18) = uVar4;
    }
    std::string::append((char *)(param_1 + 1),(ulong)pvVar2);
    operator_delete__(pvVar2);
    lVar3 = *(long *)(param_2 + 0x18);
    uVar4 = *(ulong *)(param_2 + 0x28);
  }
  if (lVar3 + 1U <= uVar4) {
    *(undefined1 *)(param_1 + 4) = *(undefined1 *)(*(long *)(param_2 + 0x10) + lVar3);
    lVar3 = *(long *)(param_2 + 0x18) + 1;
    *(long *)(param_2 + 0x18) = lVar3;
    uVar4 = *(ulong *)(param_2 + 0x28);
  }
  if (lVar3 + 4U <= uVar4) {
    *(undefined4 *)((long)param_1 + 0x24) = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar3);
    *(long *)(param_2 + 0x18) = *(long *)(param_2 + 0x18) + 4;
  }
  return;
}

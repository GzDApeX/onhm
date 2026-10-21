// ==== FUN_10034acac @ 10034acac ====

void FUN_10034acac(undefined8 *param_1,long param_2)

{
  char cVar1;
  void *pvVar2;
  long lVar3;
  uint uVar4;
  ulong uVar5;
  ulong uVar6;
  
  lVar3 = *(long *)(param_2 + 0x18);
  uVar5 = *(ulong *)(param_2 + 0x28);
  if (lVar3 + 8U <= uVar5) {
    *param_1 = *(undefined8 *)(*(long *)(param_2 + 0x10) + lVar3);
    lVar3 = *(long *)(param_2 + 0x18) + 8;
    *(long *)(param_2 + 0x18) = lVar3;
    uVar5 = *(ulong *)(param_2 + 0x28);
  }
  if (lVar3 + 4U <= uVar5) {
    *(undefined4 *)(param_1 + 1) = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar3);
    lVar3 = *(long *)(param_2 + 0x18) + 4;
    *(long *)(param_2 + 0x18) = lVar3;
    uVar5 = *(ulong *)(param_2 + 0x28);
  }
  if (uVar5 < lVar3 + 2U) {
    uVar4 = 0;
    cVar1 = *(char *)((long)param_1 + 0x27);
  }
  else {
    uVar4 = (uint)*(ushort *)(*(long *)(param_2 + 0x10) + lVar3);
    *(ulong *)(param_2 + 0x18) = lVar3 + 2U;
    cVar1 = *(char *)((long)param_1 + 0x27);
  }
  if (cVar1 < '\0') {
    *(undefined1 *)param_1[2] = 0;
    param_1[3] = 0;
  }
  else {
    *(undefined1 *)(param_1 + 2) = 0;
    *(undefined1 *)((long)param_1 + 0x27) = 0;
  }
  lVar3 = *(long *)(param_2 + 0x18);
  uVar5 = *(ulong *)(param_2 + 0x28);
  if ((uVar4 != 0) && (uVar6 = (ulong)uVar4, uVar6 <= uVar5 - lVar3)) {
    if (*(char *)((long)param_1 + 0x27) < '\0') {
      *(undefined1 *)param_1[2] = 0;
      param_1[3] = 0;
    }
    else {
      *(undefined1 *)(param_1 + 2) = 0;
      *(undefined1 *)((long)param_1 + 0x27) = 0;
    }
    pvVar2 = operator_new__(uVar6);
    uVar5 = *(long *)(param_2 + 0x18) + uVar6;
    if (uVar5 <= *(ulong *)(param_2 + 0x28)) {
      _memcpy(pvVar2,(void *)(*(long *)(param_2 + 0x10) + *(long *)(param_2 + 0x18)),uVar6);
      *(ulong *)(param_2 + 0x18) = uVar5;
    }
    std::string::append((char *)(param_1 + 2),(ulong)pvVar2);
    operator_delete__(pvVar2);
    lVar3 = *(long *)(param_2 + 0x18);
    uVar5 = *(ulong *)(param_2 + 0x28);
  }
  if (lVar3 + 1U <= uVar5) {
    *(undefined1 *)(param_1 + 5) = *(undefined1 *)(*(long *)(param_2 + 0x10) + lVar3);
    lVar3 = *(long *)(param_2 + 0x18) + 1;
    *(long *)(param_2 + 0x18) = lVar3;
    uVar5 = *(ulong *)(param_2 + 0x28);
  }
  if (uVar5 < lVar3 + 2U) {
    uVar4 = 0;
    cVar1 = *(char *)((long)param_1 + 0x47);
  }
  else {
    uVar4 = (uint)*(ushort *)(*(long *)(param_2 + 0x10) + lVar3);
    *(ulong *)(param_2 + 0x18) = lVar3 + 2U;
    cVar1 = *(char *)((long)param_1 + 0x47);
  }
  if (cVar1 < '\0') {
    *(undefined1 *)param_1[6] = 0;
    param_1[7] = 0;
  }
  else {
    *(undefined1 *)(param_1 + 6) = 0;
    *(undefined1 *)((long)param_1 + 0x47) = 0;
  }
  lVar3 = *(long *)(param_2 + 0x18);
  uVar5 = *(ulong *)(param_2 + 0x28);
  if ((uVar4 != 0) && (uVar6 = (ulong)uVar4, uVar6 <= uVar5 - lVar3)) {
    if (*(char *)((long)param_1 + 0x47) < '\0') {
      *(undefined1 *)param_1[6] = 0;
      param_1[7] = 0;
    }
    else {
      *(undefined1 *)(param_1 + 6) = 0;
      *(undefined1 *)((long)param_1 + 0x47) = 0;
    }
    pvVar2 = operator_new__(uVar6);
    uVar5 = *(long *)(param_2 + 0x18) + uVar6;
    if (uVar5 <= *(ulong *)(param_2 + 0x28)) {
      _memcpy(pvVar2,(void *)(*(long *)(param_2 + 0x10) + *(long *)(param_2 + 0x18)),uVar6);
      *(ulong *)(param_2 + 0x18) = uVar5;
    }
    std::string::append((char *)(param_1 + 6),(ulong)pvVar2);
    operator_delete__(pvVar2);
    lVar3 = *(long *)(param_2 + 0x18);
    uVar5 = *(ulong *)(param_2 + 0x28);
  }
  if (lVar3 + 4U <= uVar5) {
    *(undefined4 *)(param_1 + 9) = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar3);
    *(long *)(param_2 + 0x18) = *(long *)(param_2 + 0x18) + 4;
  }
  return;
}

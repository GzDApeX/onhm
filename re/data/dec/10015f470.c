// ==== FUN_10015f470 @ 10015f470 ====

void FUN_10015f470(undefined4 *param_1,long param_2)

{
  char cVar1;
  void *pvVar2;
  long lVar3;
  ulong uVar4;
  uint uVar5;
  long lVar6;
  ulong uVar7;
  
  lVar3 = *(long *)(param_2 + 0x18);
  uVar7 = lVar3 + 4;
  uVar4 = *(ulong *)(param_2 + 0x28);
  if (uVar7 <= uVar4) {
    *param_1 = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar3);
    lVar6 = *(long *)(param_2 + 0x18);
    lVar3 = lVar6 + 4;
    *(long *)(param_2 + 0x18) = lVar3;
    uVar4 = *(ulong *)(param_2 + 0x28);
    uVar7 = lVar6 + 8;
  }
  if (uVar7 <= uVar4) {
    param_1[1] = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar3);
    lVar3 = *(long *)(param_2 + 0x18) + 4;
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
    **(undefined1 **)(param_1 + 2) = 0;
    *(undefined8 *)(param_1 + 4) = 0;
  }
  else {
    *(undefined1 *)(param_1 + 2) = 0;
    *(undefined1 *)((long)param_1 + 0x1f) = 0;
  }
  lVar3 = *(long *)(param_2 + 0x18);
  uVar7 = *(ulong *)(param_2 + 0x28);
  if ((uVar5 != 0) && (uVar4 = (ulong)uVar5, uVar4 <= uVar7 - lVar3)) {
    if (*(char *)((long)param_1 + 0x1f) < '\0') {
      **(undefined1 **)(param_1 + 2) = 0;
      *(undefined8 *)(param_1 + 4) = 0;
    }
    else {
      *(undefined1 *)(param_1 + 2) = 0;
      *(undefined1 *)((long)param_1 + 0x1f) = 0;
    }
    pvVar2 = operator_new__(uVar4);
    uVar7 = *(long *)(param_2 + 0x18) + uVar4;
    if (uVar7 <= *(ulong *)(param_2 + 0x28)) {
      _memcpy(pvVar2,(void *)(*(long *)(param_2 + 0x10) + *(long *)(param_2 + 0x18)),uVar4);
      *(ulong *)(param_2 + 0x18) = uVar7;
    }
    std::string::append((char *)(param_1 + 2),(ulong)pvVar2);
    operator_delete__(pvVar2);
    lVar3 = *(long *)(param_2 + 0x18);
    uVar7 = *(ulong *)(param_2 + 0x28);
  }
  if (uVar7 < lVar3 + 2U) {
    uVar5 = 0;
    cVar1 = *(char *)((long)param_1 + 0x37);
  }
  else {
    uVar5 = (uint)*(ushort *)(*(long *)(param_2 + 0x10) + lVar3);
    *(ulong *)(param_2 + 0x18) = lVar3 + 2U;
    cVar1 = *(char *)((long)param_1 + 0x37);
  }
  if (cVar1 < '\0') {
    **(undefined1 **)(param_1 + 8) = 0;
    *(undefined8 *)(param_1 + 10) = 0;
  }
  else {
    *(undefined1 *)(param_1 + 8) = 0;
    *(undefined1 *)((long)param_1 + 0x37) = 0;
  }
  lVar3 = *(long *)(param_2 + 0x18);
  uVar7 = *(ulong *)(param_2 + 0x28);
  if ((uVar5 != 0) && (uVar4 = (ulong)uVar5, uVar4 <= uVar7 - lVar3)) {
    if (*(char *)((long)param_1 + 0x37) < '\0') {
      **(undefined1 **)(param_1 + 8) = 0;
      *(undefined8 *)(param_1 + 10) = 0;
    }
    else {
      *(undefined1 *)(param_1 + 8) = 0;
      *(undefined1 *)((long)param_1 + 0x37) = 0;
    }
    pvVar2 = operator_new__(uVar4);
    uVar7 = *(long *)(param_2 + 0x18) + uVar4;
    if (uVar7 <= *(ulong *)(param_2 + 0x28)) {
      _memcpy(pvVar2,(void *)(*(long *)(param_2 + 0x10) + *(long *)(param_2 + 0x18)),uVar4);
      *(ulong *)(param_2 + 0x18) = uVar7;
    }
    std::string::append((char *)(param_1 + 8),(ulong)pvVar2);
    operator_delete__(pvVar2);
    lVar3 = *(long *)(param_2 + 0x18);
    uVar7 = *(ulong *)(param_2 + 0x28);
  }
  uVar4 = lVar3 + 4;
  if (uVar4 <= uVar7) {
    param_1[0xe] = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar3);
    lVar6 = *(long *)(param_2 + 0x18);
    lVar3 = lVar6 + 4;
    *(long *)(param_2 + 0x18) = lVar3;
    uVar7 = *(ulong *)(param_2 + 0x28);
    uVar4 = lVar6 + 8;
  }
  if (uVar4 <= uVar7) {
    param_1[0xf] = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar3);
    *(long *)(param_2 + 0x18) = *(long *)(param_2 + 0x18) + 4;
  }
  return;
}

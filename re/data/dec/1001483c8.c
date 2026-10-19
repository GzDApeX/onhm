// ==== FUN_1001483c8 @ 1001483c8 ====

void FUN_1001483c8(long param_1,long param_2)

{
  void *pvVar1;
  long lVar2;
  ulong uVar3;
  uint uVar4;
  long lVar5;
  ulong uVar6;
  
  uVar3 = *(long *)(param_2 + 0x18) + 2;
  if (*(ulong *)(param_2 + 0x28) < uVar3) {
    uVar4 = 0;
    if (-1 < *(char *)(param_1 + 0x37)) goto LAB_100148404;
LAB_100148424:
    **(undefined1 **)(param_1 + 0x20) = 0;
    *(undefined8 *)(param_1 + 0x28) = 0;
  }
  else {
    uVar4 = (uint)*(ushort *)(*(long *)(param_2 + 0x10) + *(long *)(param_2 + 0x18));
    *(ulong *)(param_2 + 0x18) = uVar3;
    if (*(char *)(param_1 + 0x37) < '\0') goto LAB_100148424;
LAB_100148404:
    *(undefined1 *)(param_1 + 0x20) = 0;
    *(undefined1 *)(param_1 + 0x37) = 0;
  }
  lVar2 = *(long *)(param_2 + 0x18);
  uVar3 = *(ulong *)(param_2 + 0x28);
  if ((uVar4 != 0) && (uVar6 = (ulong)uVar4, uVar6 <= uVar3 - lVar2)) {
    if (*(char *)(param_1 + 0x37) < '\0') {
      **(undefined1 **)(param_1 + 0x20) = 0;
      *(undefined8 *)(param_1 + 0x28) = 0;
    }
    else {
      *(undefined1 *)(param_1 + 0x20) = 0;
      *(undefined1 *)(param_1 + 0x37) = 0;
    }
    pvVar1 = operator_new__(uVar6);
    uVar3 = *(long *)(param_2 + 0x18) + uVar6;
    if (uVar3 <= *(ulong *)(param_2 + 0x28)) {
      _memcpy(pvVar1,(void *)(*(long *)(param_2 + 0x10) + *(long *)(param_2 + 0x18)),uVar6);
      *(ulong *)(param_2 + 0x18) = uVar3;
    }
    std::string::append((char *)(param_1 + 0x20),(ulong)pvVar1);
    operator_delete__(pvVar1);
    lVar2 = *(long *)(param_2 + 0x18);
    uVar3 = *(ulong *)(param_2 + 0x28);
  }
  if (lVar2 + 2U <= uVar3) {
    *(undefined2 *)(param_1 + 0x40) = *(undefined2 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar2 = *(long *)(param_2 + 0x18) + 2;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
  }
  if (lVar2 + 8U <= uVar3) {
    *(undefined8 *)(param_1 + 0x50) = *(undefined8 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar2 = *(long *)(param_2 + 0x18) + 8;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
  }
  uVar6 = lVar2 + 1;
  if (uVar3 < uVar6) {
    if (uVar3 < uVar6) goto LAB_100148528;
LAB_1001485cc:
    *(undefined1 *)(param_1 + 0x43) = *(undefined1 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar5 = *(long *)(param_2 + 0x18);
    lVar2 = lVar5 + 1;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
    uVar6 = lVar5 + 2;
    if (uVar6 <= uVar3) goto LAB_1001485f4;
LAB_100148530:
    if (uVar6 <= uVar3) {
LAB_100148538:
      *(undefined1 *)(param_1 + 0x45) = *(undefined1 *)(*(long *)(param_2 + 0x10) + lVar2);
      lVar2 = *(long *)(param_2 + 0x18) + 1;
      *(long *)(param_2 + 0x18) = lVar2;
      uVar3 = *(ulong *)(param_2 + 0x28);
    }
  }
  else {
    *(undefined1 *)(param_1 + 0x42) = *(undefined1 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar5 = *(long *)(param_2 + 0x18);
    lVar2 = lVar5 + 1;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
    uVar6 = lVar5 + 2;
    if (uVar6 <= uVar3) goto LAB_1001485cc;
LAB_100148528:
    if (uVar3 < uVar6) goto LAB_100148530;
LAB_1001485f4:
    *(undefined1 *)(param_1 + 0x44) = *(undefined1 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar5 = *(long *)(param_2 + 0x18);
    lVar2 = lVar5 + 1;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
    if (lVar5 + 2U <= uVar3) goto LAB_100148538;
  }
  uVar6 = lVar2 + 4;
  if (uVar3 < uVar6) {
    if (uVar3 < uVar6) goto LAB_100148568;
LAB_100148648:
    *(undefined4 *)(param_1 + 0x58) = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar5 = *(long *)(param_2 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
    uVar6 = lVar5 + 8;
    if (uVar6 <= uVar3) goto LAB_100148670;
  }
  else {
    *(undefined4 *)(param_1 + 0x48) = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar5 = *(long *)(param_2 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
    uVar6 = lVar5 + 8;
    if (uVar6 <= uVar3) goto LAB_100148648;
LAB_100148568:
    if (uVar6 <= uVar3) {
LAB_100148670:
      *(undefined4 *)(param_1 + 0x5c) = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
      lVar5 = *(long *)(param_2 + 0x18);
      lVar2 = lVar5 + 4;
      *(long *)(param_2 + 0x18) = lVar2;
      if (*(ulong *)(param_2 + 0x28) < lVar5 + 8U) {
        return;
      }
      goto LAB_100148578;
    }
  }
  if (uVar3 < uVar6) {
    return;
  }
LAB_100148578:
  *(undefined4 *)(param_1 + 0x60) = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
  *(long *)(param_2 + 0x18) = *(long *)(param_2 + 0x18) + 4;
  return;
}

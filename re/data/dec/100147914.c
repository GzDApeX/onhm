// ==== FUN_100147914 @ 100147914 ====

void FUN_100147914(undefined8 *param_1,long param_2)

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
    if (-1 < *(char *)((long)param_1 + 0x37)) goto LAB_100147978;
LAB_100147998:
    *(undefined1 *)param_1[4] = 0;
    param_1[5] = 0;
  }
  else {
    uVar4 = (uint)*(ushort *)(*(long *)(param_2 + 0x10) + lVar2);
    *(ulong *)(param_2 + 0x18) = lVar2 + 2U;
    if (*(char *)((long)param_1 + 0x37) < '\0') goto LAB_100147998;
LAB_100147978:
    *(undefined1 *)(param_1 + 4) = 0;
    *(undefined1 *)((long)param_1 + 0x37) = 0;
  }
  lVar2 = *(long *)(param_2 + 0x18);
  uVar3 = *(ulong *)(param_2 + 0x28);
  if ((uVar4 != 0) && (uVar6 = (ulong)uVar4, uVar6 <= uVar3 - lVar2)) {
    if (*(char *)((long)param_1 + 0x37) < '\0') {
      *(undefined1 *)param_1[4] = 0;
      param_1[5] = 0;
    }
    else {
      *(undefined1 *)(param_1 + 4) = 0;
      *(undefined1 *)((long)param_1 + 0x37) = 0;
    }
    pvVar1 = operator_new__(uVar6);
    uVar3 = *(long *)(param_2 + 0x18) + uVar6;
    if (uVar3 <= *(ulong *)(param_2 + 0x28)) {
      _memcpy(pvVar1,(void *)(*(long *)(param_2 + 0x10) + *(long *)(param_2 + 0x18)),uVar6);
      *(ulong *)(param_2 + 0x18) = uVar3;
    }
    std::string::append((char *)(param_1 + 4),(ulong)pvVar1);
    operator_delete__(pvVar1);
    lVar2 = *(long *)(param_2 + 0x18);
    uVar3 = *(ulong *)(param_2 + 0x28);
  }
  uVar6 = lVar2 + 1;
  if (uVar3 < uVar6) {
    if (uVar3 < uVar6) goto LAB_100147a4c;
LAB_100147bc8:
    *(undefined1 *)((long)param_1 + 0x39) = *(undefined1 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar5 = *(long *)(param_2 + 0x18);
    lVar2 = lVar5 + 1;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
    if (lVar5 + 2U <= uVar3) goto LAB_100147a54;
  }
  else {
    *(undefined1 *)(param_1 + 7) = *(undefined1 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar5 = *(long *)(param_2 + 0x18);
    lVar2 = lVar5 + 1;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
    uVar6 = lVar5 + 2;
    if (uVar6 <= uVar3) goto LAB_100147bc8;
LAB_100147a4c:
    if (uVar6 <= uVar3) {
LAB_100147a54:
      *(undefined1 *)((long)param_1 + 0x3a) = *(undefined1 *)(*(long *)(param_2 + 0x10) + lVar2);
      lVar2 = *(long *)(param_2 + 0x18) + 1;
      *(long *)(param_2 + 0x18) = lVar2;
      uVar3 = *(ulong *)(param_2 + 0x28);
    }
  }
  uVar6 = lVar2 + 4;
  if (uVar6 <= uVar3) {
    *(undefined4 *)(param_1 + 0xd) = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar5 = *(long *)(param_2 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
    uVar6 = lVar5 + 8;
  }
  if (uVar6 <= uVar3) {
    *(undefined4 *)((long)param_1 + 0x3c) = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar2 = *(long *)(param_2 + 0x18) + 4;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
  }
  if (lVar2 + 2U <= uVar3) {
    *(undefined2 *)(param_1 + 8) = *(undefined2 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar2 = *(long *)(param_2 + 0x18) + 2;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
  }
  if (lVar2 + 8U <= uVar3) {
    param_1[10] = *(undefined8 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar2 = *(long *)(param_2 + 0x18) + 8;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
  }
  uVar6 = lVar2 + 1;
  if (uVar3 < uVar6) {
    if (uVar3 < uVar6) goto LAB_100147b24;
LAB_100147c1c:
    *(undefined1 *)((long)param_1 + 0x43) = *(undefined1 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar5 = *(long *)(param_2 + 0x18);
    lVar2 = lVar5 + 1;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
    uVar6 = lVar5 + 2;
    if (uVar6 <= uVar3) goto LAB_100147c44;
LAB_100147b2c:
    if (uVar6 <= uVar3) {
LAB_100147b34:
      *(undefined1 *)((long)param_1 + 0x45) = *(undefined1 *)(*(long *)(param_2 + 0x10) + lVar2);
      lVar2 = *(long *)(param_2 + 0x18) + 1;
      *(long *)(param_2 + 0x18) = lVar2;
      uVar3 = *(ulong *)(param_2 + 0x28);
    }
  }
  else {
    *(undefined1 *)((long)param_1 + 0x42) = *(undefined1 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar5 = *(long *)(param_2 + 0x18);
    lVar2 = lVar5 + 1;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
    uVar6 = lVar5 + 2;
    if (uVar6 <= uVar3) goto LAB_100147c1c;
LAB_100147b24:
    if (uVar3 < uVar6) goto LAB_100147b2c;
LAB_100147c44:
    *(undefined1 *)((long)param_1 + 0x44) = *(undefined1 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar5 = *(long *)(param_2 + 0x18);
    lVar2 = lVar5 + 1;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
    if (lVar5 + 2U <= uVar3) goto LAB_100147b34;
  }
  uVar6 = lVar2 + 4;
  if (uVar3 < uVar6) {
    if (uVar3 < uVar6) goto LAB_100147b64;
LAB_100147c98:
    *(undefined4 *)(param_1 + 0xb) = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar5 = *(long *)(param_2 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
    uVar6 = lVar5 + 8;
    if (uVar6 <= uVar3) goto LAB_100147cc0;
  }
  else {
    *(undefined4 *)(param_1 + 9) = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar5 = *(long *)(param_2 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
    uVar6 = lVar5 + 8;
    if (uVar6 <= uVar3) goto LAB_100147c98;
LAB_100147b64:
    if (uVar6 <= uVar3) {
LAB_100147cc0:
      *(undefined4 *)((long)param_1 + 0x5c) = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
      lVar5 = *(long *)(param_2 + 0x18);
      lVar2 = lVar5 + 4;
      *(long *)(param_2 + 0x18) = lVar2;
      if (*(ulong *)(param_2 + 0x28) < lVar5 + 8U) {
        return;
      }
      goto LAB_100147b74;
    }
  }
  if (uVar3 < uVar6) {
    return;
  }
LAB_100147b74:
  *(undefined4 *)(param_1 + 0xc) = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
  *(long *)(param_2 + 0x18) = *(long *)(param_2 + 0x18) + 4;
  return;
}

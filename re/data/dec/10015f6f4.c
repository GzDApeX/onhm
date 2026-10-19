// ==== FUN_10015f6f4 @ 10015f6f4 ====

void FUN_10015f6f4(undefined4 *param_1,long param_2)

{
  void *pvVar1;
  long lVar2;
  ulong uVar3;
  uint uVar4;
  ulong uVar5;
  long lVar6;
  
  lVar2 = *(long *)(param_2 + 0x18);
  uVar5 = lVar2 + 4;
  uVar3 = *(ulong *)(param_2 + 0x28);
  if (uVar3 < uVar5) {
    if (uVar3 < uVar5) goto LAB_10015f72c;
LAB_10015f7a4:
    param_1[1] = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar6 = *(long *)(param_2 + 0x18);
    lVar2 = lVar6 + 4;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
    uVar5 = lVar6 + 8;
    if (uVar5 <= uVar3) goto LAB_10015f7cc;
LAB_10015f734:
    if (uVar5 <= uVar3) {
LAB_10015f73c:
      param_1[2] = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
      lVar2 = *(long *)(param_2 + 0x18) + 4;
      *(long *)(param_2 + 0x18) = lVar2;
      uVar3 = *(ulong *)(param_2 + 0x28);
    }
  }
  else {
    *param_1 = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar6 = *(long *)(param_2 + 0x18);
    lVar2 = lVar6 + 4;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
    uVar5 = lVar6 + 8;
    if (uVar5 <= uVar3) goto LAB_10015f7a4;
LAB_10015f72c:
    if (uVar3 < uVar5) goto LAB_10015f734;
LAB_10015f7cc:
    param_1[0x1c] = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar6 = *(long *)(param_2 + 0x18);
    lVar2 = lVar6 + 4;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
    if (lVar6 + 8U <= uVar3) goto LAB_10015f73c;
  }
  if (uVar3 < lVar2 + 2U) {
    uVar4 = 0;
    if (-1 < *(char *)((long)param_1 + 0x27)) goto LAB_10015f770;
LAB_10015f80c:
    **(undefined1 **)(param_1 + 4) = 0;
    *(undefined8 *)(param_1 + 6) = 0;
  }
  else {
    uVar4 = (uint)*(ushort *)(*(long *)(param_2 + 0x10) + lVar2);
    *(ulong *)(param_2 + 0x18) = lVar2 + 2U;
    if (*(char *)((long)param_1 + 0x27) < '\0') goto LAB_10015f80c;
LAB_10015f770:
    *(undefined1 *)(param_1 + 4) = 0;
    *(undefined1 *)((long)param_1 + 0x27) = 0;
  }
  lVar2 = *(long *)(param_2 + 0x18);
  uVar5 = *(ulong *)(param_2 + 0x28);
  if ((uVar4 != 0) && (uVar3 = (ulong)uVar4, uVar3 <= uVar5 - lVar2)) {
    if (*(char *)((long)param_1 + 0x27) < '\0') {
      **(undefined1 **)(param_1 + 4) = 0;
      *(undefined8 *)(param_1 + 6) = 0;
    }
    else {
      *(undefined1 *)(param_1 + 4) = 0;
      *(undefined1 *)((long)param_1 + 0x27) = 0;
    }
    pvVar1 = operator_new__(uVar3);
    uVar5 = *(long *)(param_2 + 0x18) + uVar3;
    if (uVar5 <= *(ulong *)(param_2 + 0x28)) {
      _memcpy(pvVar1,(void *)(*(long *)(param_2 + 0x10) + *(long *)(param_2 + 0x18)),uVar3);
      *(ulong *)(param_2 + 0x18) = uVar5;
    }
    std::string::append((char *)(param_1 + 4),(ulong)pvVar1);
    operator_delete__(pvVar1);
    lVar2 = *(long *)(param_2 + 0x18);
    uVar5 = *(ulong *)(param_2 + 0x28);
  }
  if (uVar5 < lVar2 + 2U) {
    uVar4 = 0;
    if (-1 < *(char *)((long)param_1 + 0x3f)) goto LAB_10015f8c4;
LAB_10015f8e4:
    **(undefined1 **)(param_1 + 10) = 0;
    *(undefined8 *)(param_1 + 0xc) = 0;
  }
  else {
    uVar4 = (uint)*(ushort *)(*(long *)(param_2 + 0x10) + lVar2);
    *(ulong *)(param_2 + 0x18) = lVar2 + 2U;
    if (*(char *)((long)param_1 + 0x3f) < '\0') goto LAB_10015f8e4;
LAB_10015f8c4:
    *(undefined1 *)(param_1 + 10) = 0;
    *(undefined1 *)((long)param_1 + 0x3f) = 0;
  }
  lVar2 = *(long *)(param_2 + 0x18);
  uVar5 = *(ulong *)(param_2 + 0x28);
  if ((uVar4 != 0) && (uVar3 = (ulong)uVar4, uVar3 <= uVar5 - lVar2)) {
    if (*(char *)((long)param_1 + 0x3f) < '\0') {
      **(undefined1 **)(param_1 + 10) = 0;
      *(undefined8 *)(param_1 + 0xc) = 0;
    }
    else {
      *(undefined1 *)(param_1 + 10) = 0;
      *(undefined1 *)((long)param_1 + 0x3f) = 0;
    }
    pvVar1 = operator_new__(uVar3);
    uVar5 = *(long *)(param_2 + 0x18) + uVar3;
    if (uVar5 <= *(ulong *)(param_2 + 0x28)) {
      _memcpy(pvVar1,(void *)(*(long *)(param_2 + 0x10) + *(long *)(param_2 + 0x18)),uVar3);
      *(ulong *)(param_2 + 0x18) = uVar5;
    }
    std::string::append((char *)(param_1 + 10),(ulong)pvVar1);
    operator_delete__(pvVar1);
    lVar2 = *(long *)(param_2 + 0x18);
    uVar5 = *(ulong *)(param_2 + 0x28);
  }
  if (uVar5 < lVar2 + 2U) {
    uVar4 = 0;
    if (-1 < *(char *)((long)param_1 + 0x57)) goto LAB_10015f99c;
LAB_10015f9bc:
    **(undefined1 **)(param_1 + 0x10) = 0;
    *(undefined8 *)(param_1 + 0x12) = 0;
  }
  else {
    uVar4 = (uint)*(ushort *)(*(long *)(param_2 + 0x10) + lVar2);
    *(ulong *)(param_2 + 0x18) = lVar2 + 2U;
    if (*(char *)((long)param_1 + 0x57) < '\0') goto LAB_10015f9bc;
LAB_10015f99c:
    *(undefined1 *)(param_1 + 0x10) = 0;
    *(undefined1 *)((long)param_1 + 0x57) = 0;
  }
  lVar2 = *(long *)(param_2 + 0x18);
  uVar5 = *(ulong *)(param_2 + 0x28);
  if ((uVar4 != 0) && (uVar3 = (ulong)uVar4, uVar3 <= uVar5 - lVar2)) {
    if (*(char *)((long)param_1 + 0x57) < '\0') {
      **(undefined1 **)(param_1 + 0x10) = 0;
      *(undefined8 *)(param_1 + 0x12) = 0;
    }
    else {
      *(undefined1 *)(param_1 + 0x10) = 0;
      *(undefined1 *)((long)param_1 + 0x57) = 0;
    }
    pvVar1 = operator_new__(uVar3);
    uVar5 = *(long *)(param_2 + 0x18) + uVar3;
    if (uVar5 <= *(ulong *)(param_2 + 0x28)) {
      _memcpy(pvVar1,(void *)(*(long *)(param_2 + 0x10) + *(long *)(param_2 + 0x18)),uVar3);
      *(ulong *)(param_2 + 0x18) = uVar5;
    }
    std::string::append((char *)(param_1 + 0x10),(ulong)pvVar1);
    operator_delete__(pvVar1);
    lVar2 = *(long *)(param_2 + 0x18);
    uVar5 = *(ulong *)(param_2 + 0x28);
  }
  uVar3 = lVar2 + 4;
  if (uVar5 < uVar3) {
    if (uVar5 < uVar3) goto LAB_10015fa70;
LAB_10015fb84:
    param_1[0x17] = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar6 = *(long *)(param_2 + 0x18);
    lVar2 = lVar6 + 4;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar5 = *(ulong *)(param_2 + 0x28);
    uVar3 = lVar6 + 8;
    if (uVar3 <= uVar5) goto LAB_10015fbac;
LAB_10015fa78:
    if (uVar5 < uVar3) goto LAB_10015fa80;
LAB_10015fbd4:
    param_1[0x19] = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar6 = *(long *)(param_2 + 0x18);
    lVar2 = lVar6 + 4;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar5 = *(ulong *)(param_2 + 0x28);
    uVar3 = lVar6 + 8;
    if (uVar3 <= uVar5) goto LAB_10015fbfc;
LAB_10015fa88:
    if (uVar5 < uVar3) goto LAB_10015fa90;
LAB_10015fc24:
    param_1[0x1b] = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar6 = *(long *)(param_2 + 0x18);
    lVar2 = lVar6 + 4;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar5 = *(ulong *)(param_2 + 0x28);
    uVar3 = lVar6 + 8;
    if (uVar3 <= uVar5) goto LAB_10015fc4c;
LAB_10015fa98:
    if (uVar5 < uVar3) goto LAB_10015faa0;
LAB_10015fc74:
    param_1[0x1e] = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar6 = *(long *)(param_2 + 0x18);
    lVar2 = lVar6 + 4;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar5 = *(ulong *)(param_2 + 0x28);
    uVar3 = lVar6 + 8;
    if (uVar3 <= uVar5) goto LAB_10015fc9c;
LAB_10015faa8:
    if (uVar5 < uVar3) goto LAB_10015fab0;
LAB_10015fcc4:
    param_1[0x20] = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar6 = *(long *)(param_2 + 0x18);
    lVar2 = lVar6 + 4;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar5 = *(ulong *)(param_2 + 0x28);
    uVar3 = lVar6 + 8;
    if (uVar3 <= uVar5) goto LAB_10015fcec;
LAB_10015fab8:
    if (uVar5 < uVar3) goto LAB_10015fac0;
LAB_10015fd14:
    param_1[0x22] = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar6 = *(long *)(param_2 + 0x18);
    lVar2 = lVar6 + 4;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar5 = *(ulong *)(param_2 + 0x28);
    uVar3 = lVar6 + 8;
    if (uVar3 <= uVar5) goto LAB_10015fd3c;
LAB_10015fac8:
    if (uVar5 < uVar3) goto LAB_10015fad0;
LAB_10015fd64:
    param_1[0x24] = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar6 = *(long *)(param_2 + 0x18);
    lVar2 = lVar6 + 4;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar5 = *(ulong *)(param_2 + 0x28);
    uVar3 = lVar6 + 8;
    if (uVar3 <= uVar5) goto LAB_10015fd8c;
LAB_10015fad8:
    if (uVar5 < uVar3) goto LAB_10015fae0;
LAB_10015fdb4:
    param_1[0x26] = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar6 = *(long *)(param_2 + 0x18);
    lVar2 = lVar6 + 4;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar5 = *(ulong *)(param_2 + 0x28);
    uVar3 = lVar6 + 8;
    if (uVar3 <= uVar5) goto LAB_10015fddc;
LAB_10015fae8:
    if (uVar5 < uVar3) goto LAB_10015faf0;
LAB_10015fe04:
    param_1[0x28] = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar6 = *(long *)(param_2 + 0x18);
    lVar2 = lVar6 + 4;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar5 = *(ulong *)(param_2 + 0x28);
    uVar3 = lVar6 + 8;
    if (uVar3 <= uVar5) goto LAB_10015fe2c;
LAB_10015faf8:
    if (uVar5 < uVar3) goto LAB_10015fb00;
LAB_10015fe54:
    param_1[0x2a] = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar6 = *(long *)(param_2 + 0x18);
    lVar2 = lVar6 + 4;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar5 = *(ulong *)(param_2 + 0x28);
    uVar3 = lVar6 + 8;
    if (uVar3 <= uVar5) goto LAB_10015fe7c;
LAB_10015fb08:
    if (uVar5 < uVar3) goto LAB_10015fb10;
LAB_10015fea4:
    param_1[0x2c] = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar6 = *(long *)(param_2 + 0x18);
    lVar2 = lVar6 + 4;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar5 = *(ulong *)(param_2 + 0x28);
    uVar3 = lVar6 + 8;
    if (uVar3 <= uVar5) goto LAB_10015fecc;
LAB_10015fb18:
    if (uVar5 < uVar3) goto LAB_10015fb20;
LAB_10015fef4:
    param_1[0x2e] = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar6 = *(long *)(param_2 + 0x18);
    lVar2 = lVar6 + 4;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar5 = *(ulong *)(param_2 + 0x28);
    uVar3 = lVar6 + 8;
    if (uVar3 <= uVar5) goto LAB_10015ff1c;
  }
  else {
    param_1[0x16] = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar6 = *(long *)(param_2 + 0x18);
    lVar2 = lVar6 + 4;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar5 = *(ulong *)(param_2 + 0x28);
    uVar3 = lVar6 + 8;
    if (uVar3 <= uVar5) goto LAB_10015fb84;
LAB_10015fa70:
    if (uVar5 < uVar3) goto LAB_10015fa78;
LAB_10015fbac:
    param_1[0x18] = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar6 = *(long *)(param_2 + 0x18);
    lVar2 = lVar6 + 4;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar5 = *(ulong *)(param_2 + 0x28);
    uVar3 = lVar6 + 8;
    if (uVar3 <= uVar5) goto LAB_10015fbd4;
LAB_10015fa80:
    if (uVar5 < uVar3) goto LAB_10015fa88;
LAB_10015fbfc:
    param_1[0x1a] = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar6 = *(long *)(param_2 + 0x18);
    lVar2 = lVar6 + 4;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar5 = *(ulong *)(param_2 + 0x28);
    uVar3 = lVar6 + 8;
    if (uVar3 <= uVar5) goto LAB_10015fc24;
LAB_10015fa90:
    if (uVar5 < uVar3) goto LAB_10015fa98;
LAB_10015fc4c:
    param_1[0x1d] = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar6 = *(long *)(param_2 + 0x18);
    lVar2 = lVar6 + 4;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar5 = *(ulong *)(param_2 + 0x28);
    uVar3 = lVar6 + 8;
    if (uVar3 <= uVar5) goto LAB_10015fc74;
LAB_10015faa0:
    if (uVar5 < uVar3) goto LAB_10015faa8;
LAB_10015fc9c:
    param_1[0x1f] = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar6 = *(long *)(param_2 + 0x18);
    lVar2 = lVar6 + 4;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar5 = *(ulong *)(param_2 + 0x28);
    uVar3 = lVar6 + 8;
    if (uVar3 <= uVar5) goto LAB_10015fcc4;
LAB_10015fab0:
    if (uVar5 < uVar3) goto LAB_10015fab8;
LAB_10015fcec:
    param_1[0x21] = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar6 = *(long *)(param_2 + 0x18);
    lVar2 = lVar6 + 4;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar5 = *(ulong *)(param_2 + 0x28);
    uVar3 = lVar6 + 8;
    if (uVar3 <= uVar5) goto LAB_10015fd14;
LAB_10015fac0:
    if (uVar5 < uVar3) goto LAB_10015fac8;
LAB_10015fd3c:
    param_1[0x23] = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar6 = *(long *)(param_2 + 0x18);
    lVar2 = lVar6 + 4;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar5 = *(ulong *)(param_2 + 0x28);
    uVar3 = lVar6 + 8;
    if (uVar3 <= uVar5) goto LAB_10015fd64;
LAB_10015fad0:
    if (uVar5 < uVar3) goto LAB_10015fad8;
LAB_10015fd8c:
    param_1[0x25] = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar6 = *(long *)(param_2 + 0x18);
    lVar2 = lVar6 + 4;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar5 = *(ulong *)(param_2 + 0x28);
    uVar3 = lVar6 + 8;
    if (uVar3 <= uVar5) goto LAB_10015fdb4;
LAB_10015fae0:
    if (uVar5 < uVar3) goto LAB_10015fae8;
LAB_10015fddc:
    param_1[0x27] = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar6 = *(long *)(param_2 + 0x18);
    lVar2 = lVar6 + 4;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar5 = *(ulong *)(param_2 + 0x28);
    uVar3 = lVar6 + 8;
    if (uVar3 <= uVar5) goto LAB_10015fe04;
LAB_10015faf0:
    if (uVar5 < uVar3) goto LAB_10015faf8;
LAB_10015fe2c:
    param_1[0x29] = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar6 = *(long *)(param_2 + 0x18);
    lVar2 = lVar6 + 4;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar5 = *(ulong *)(param_2 + 0x28);
    uVar3 = lVar6 + 8;
    if (uVar3 <= uVar5) goto LAB_10015fe54;
LAB_10015fb00:
    if (uVar5 < uVar3) goto LAB_10015fb08;
LAB_10015fe7c:
    param_1[0x2b] = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar6 = *(long *)(param_2 + 0x18);
    lVar2 = lVar6 + 4;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar5 = *(ulong *)(param_2 + 0x28);
    uVar3 = lVar6 + 8;
    if (uVar3 <= uVar5) goto LAB_10015fea4;
LAB_10015fb10:
    if (uVar5 < uVar3) goto LAB_10015fb18;
LAB_10015fecc:
    param_1[0x2d] = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar6 = *(long *)(param_2 + 0x18);
    lVar2 = lVar6 + 4;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar5 = *(ulong *)(param_2 + 0x28);
    uVar3 = lVar6 + 8;
    if (uVar3 <= uVar5) goto LAB_10015fef4;
LAB_10015fb20:
    if (uVar3 <= uVar5) {
LAB_10015ff1c:
      param_1[0x2f] = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
      lVar6 = *(long *)(param_2 + 0x18);
      lVar2 = lVar6 + 4;
      *(long *)(param_2 + 0x18) = lVar2;
      if (*(ulong *)(param_2 + 0x28) < lVar6 + 8U) {
        return;
      }
      goto LAB_10015fb30;
    }
  }
  if (uVar5 < uVar3) {
    return;
  }
LAB_10015fb30:
  param_1[0x30] = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
  *(long *)(param_2 + 0x18) = *(long *)(param_2 + 0x18) + 4;
  return;
}

// ==== FUN_10005e2a0 @ 10005e2a0 ====

bool FUN_10005e2a0(long param_1,char *param_2)

{
  ushort *puVar1;
  ulong uVar2;
  char cVar3;
  void *pvVar4;
  uint uVar5;
  long lVar6;
  long lVar7;
  ushort *puVar8;
  ulong uVar9;
  ulong uVar10;
  
  if (param_2[0x17] < '\0') {
    **(undefined1 **)param_2 = 0;
    param_2[8] = '\0';
    param_2[9] = '\0';
    param_2[10] = '\0';
    param_2[0xb] = '\0';
    param_2[0xc] = '\0';
    param_2[0xd] = '\0';
    param_2[0xe] = '\0';
    param_2[0xf] = '\0';
  }
  else {
    *param_2 = '\0';
    param_2[0x17] = '\0';
  }
  lVar7 = *(long *)(param_1 + 0x18);
  lVar6 = *(ulong *)(param_1 + 0x28) - lVar7;
  if (lVar6 == 0) {
    return true;
  }
  if (lVar6 == 1) {
    return false;
  }
  puVar1 = (ushort *)(*(long *)(param_1 + 0x10) + lVar7);
  uVar10 = (ulong)*puVar1;
  if (uVar10 == lVar6 - 2U) {
    if (uVar10 != 0) {
      puVar8 = puVar1 + 1;
      uVar9 = uVar10;
      do {
        if ((byte)*puVar8 < 0x20) {
          return false;
        }
        if ((byte)*puVar8 == 0x7f) {
          return false;
        }
        uVar9 = uVar9 - 1;
        puVar8 = (ushort *)((long)puVar8 + 1);
      } while (uVar9 != 0);
    }
    if (*(ulong *)(param_1 + 0x28) < lVar7 + 2U) {
      uVar5 = 0;
      cVar3 = param_2[0x17];
    }
    else {
      uVar5 = (uint)*puVar1;
      *(ulong *)(param_1 + 0x18) = lVar7 + 2U;
      cVar3 = param_2[0x17];
    }
    if (cVar3 < '\0') {
      **(undefined1 **)param_2 = 0;
      param_2[8] = '\0';
      param_2[9] = '\0';
      param_2[10] = '\0';
      param_2[0xb] = '\0';
      param_2[0xc] = '\0';
      param_2[0xd] = '\0';
      param_2[0xe] = '\0';
      param_2[0xf] = '\0';
    }
    else {
      *param_2 = '\0';
      param_2[0x17] = '\0';
    }
    lVar6 = *(long *)(param_1 + 0x28);
    lVar7 = *(long *)(param_1 + 0x18);
    if ((uVar5 != 0) && (uVar9 = (ulong)uVar5, uVar9 <= (ulong)(lVar6 - lVar7))) {
      if (param_2[0x17] < '\0') {
        **(undefined1 **)param_2 = 0;
        param_2[8] = '\0';
        param_2[9] = '\0';
        param_2[10] = '\0';
        param_2[0xb] = '\0';
        param_2[0xc] = '\0';
        param_2[0xd] = '\0';
        param_2[0xe] = '\0';
        param_2[0xf] = '\0';
      }
      else {
        *param_2 = '\0';
        param_2[0x17] = '\0';
      }
      pvVar4 = operator_new__(uVar9);
      uVar2 = *(long *)(param_1 + 0x18) + uVar9;
      if (uVar2 <= *(ulong *)(param_1 + 0x28)) {
        _memcpy(pvVar4,(void *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),uVar9);
        *(ulong *)(param_1 + 0x18) = uVar2;
      }
      std::string::append(param_2,(ulong)pvVar4);
      operator_delete__(pvVar4);
      lVar6 = *(long *)(param_1 + 0x28);
      lVar7 = *(long *)(param_1 + 0x18);
    }
    if (lVar6 == lVar7) {
      uVar9 = *(ulong *)(param_2 + 8);
      if (-1 < param_2[0x17]) {
        uVar9 = (ulong)(byte)param_2[0x17];
      }
      return uVar9 == uVar10;
    }
    return false;
  }
  return false;
}

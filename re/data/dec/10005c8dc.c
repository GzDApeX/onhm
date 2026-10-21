// ==== FUN_10005c8dc @ 10005c8dc ====

long FUN_10005c8dc(long param_1,char *param_2)

{
  ulong uVar1;
  char cVar2;
  void *pvVar3;
  uint uVar4;
  ulong uVar5;
  
  uVar5 = *(long *)(param_1 + 0x18) + 2;
  if (*(ulong *)(param_1 + 0x28) < uVar5) {
    uVar4 = 0;
    cVar2 = param_2[0x17];
  }
  else {
    uVar4 = (uint)*(ushort *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar5;
    cVar2 = param_2[0x17];
  }
  if (cVar2 < '\0') {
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
  if ((uVar4 != 0) &&
     (uVar5 = (ulong)uVar4, uVar5 <= (ulong)(*(long *)(param_1 + 0x28) - *(long *)(param_1 + 0x18)))
     ) {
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
    pvVar3 = operator_new__(uVar5);
    uVar1 = *(long *)(param_1 + 0x18) + uVar5;
    if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
      _memcpy(pvVar3,(void *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),uVar5);
      *(ulong *)(param_1 + 0x18) = uVar1;
    }
    std::string::append(param_2,(ulong)pvVar3);
    operator_delete__(pvVar3);
  }
  return param_1;
}

// ==== FUN_1000506b4 @ 1000506b4 ====

ulong FUN_1000506b4(void)

{
  int iVar1;
  int iVar2;
  long *plVar3;
  ulong uVar4;
  void *pvVar5;
  void *local_48;
  void *local_40;
  long local_38;
  
  if (DAT_100fdb5fb == '\x01') {
    return (ulong)(DAT_100fdb5c0 != DAT_100fdb5c8);
  }
  DAT_100fdb5fb = 1;
  plVar3 = (long *)(**(code **)(**(long **)(_s_irrDevice + 0x68) + 0x18))
                             (*(long **)(_s_irrDevice + 0x68),"tables/personal_loot_display.tbl");
  if (plVar3 == (long *)0x0) {
    return 0;
  }
  uVar4 = (**(code **)(*plVar3 + 0x40))();
  if (uVar4 - 0x100001 < 0xfffffffffff00031) {
    iVar1 = (int)plVar3[1] + -1;
    *(int *)(plVar3 + 1) = iVar1;
    if (iVar1 == 0) {
      (**(code **)(*plVar3 + 0x10))(plVar3);
      (**(code **)(*plVar3 + 8))(plVar3);
    }
    return 0;
  }
  pvVar5 = operator_new(uVar4);
  local_48 = pvVar5;
  local_38 = (long)pvVar5 + uVar4;
  _bzero(pvVar5,uVar4);
  local_40 = (void *)((long)pvVar5 + uVar4);
  iVar2 = (**(code **)(*plVar3 + 0x18))(plVar3,pvVar5,uVar4);
  iVar1 = (int)plVar3[1] + -1;
  *(int *)(plVar3 + 1) = iVar1;
  if (iVar1 == 0) {
    (**(code **)(*plVar3 + 0x10))(plVar3);
    (**(code **)(*plVar3 + 8))(plVar3);
  }
  if (uVar4 == (long)iVar2) {
    uVar4 = FUN_100055264(&local_48,&DAT_100fdb5c0);
    pvVar5 = local_48;
    if (local_48 == (void *)0x0) {
      return uVar4;
    }
  }
  else {
    uVar4 = 0;
  }
  local_40 = pvVar5;
  operator_delete(pvVar5);
  return uVar4;
}

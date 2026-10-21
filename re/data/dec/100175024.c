// ==== FUN_100175024 @ 100175024 ====

void FUN_100175024(undefined2 *param_1,long param_2)

{
  char cVar1;
  ulong uVar2;
  ulong uVar3;
  ulong uVar4;
  char cVar5;
  undefined8 local_78;
  void *local_70;
  undefined8 uStack_68;
  long local_60;
  undefined2 local_58;
  undefined4 local_54;
  undefined2 local_50;
  undefined4 local_4c;
  undefined8 local_48;
  
  *param_1 = 0;
  param_1[0x3c] = 0x5dc;
  *(undefined8 *)(param_1 + 4) = 0;
  std::string::assign((char *)(param_1 + 8));
  param_1[0x14] = 0xff00;
  *(undefined4 *)(param_1 + 0x16) = 0;
  param_1[0x18] = 0;
  *(undefined8 *)(param_1 + 0x1e) = 0;
  *(undefined8 *)(param_1 + 0x1a) = 0;
  *(undefined4 *)(param_1 + 0x22) = 0;
  std::string::assign((char *)(param_1 + 0x24));
  param_1[0x30] = 0xff00;
  *(undefined4 *)(param_1 + 0x32) = 0;
  param_1[0x34] = 0;
  *(undefined8 *)(param_1 + 0x36) = 0;
  *(undefined4 *)(param_1 + 0x3a) = 0;
  uVar2 = *(ulong *)(param_2 + 0x18);
  uVar4 = *(ulong *)(param_2 + 0x28);
  if (uVar2 + 2 <= uVar4) {
    *param_1 = *(undefined2 *)(*(long *)(param_2 + 0x10) + uVar2);
    uVar2 = *(long *)(param_2 + 0x18) + 2;
    *(ulong *)(param_2 + 0x18) = uVar2;
    uVar4 = *(ulong *)(param_2 + 0x28);
  }
  uVar3 = uVar2 + 1;
  if (uVar4 < uVar3) {
    local_70 = (void *)0x0;
    uStack_68 = 0;
    local_60 = 0;
    uVar3 = uVar2;
  }
  else {
    cVar1 = *(char *)(*(long *)(param_2 + 0x10) + uVar2);
    *(ulong *)(param_2 + 0x18) = uVar3;
    local_70 = (void *)0x0;
    uStack_68 = 0;
    local_60 = 0;
    if ('\0' < cVar1) {
      cVar5 = '\0';
      do {
        FUN_100175c28(&local_78,param_2);
        if (local_58._1_1_ == '\x02') {
          *(undefined8 *)(param_1 + 0x20) = local_78;
          std::string::operator=((string *)(param_1 + 0x24),(string *)&local_70);
          param_1[0x30] = local_58;
          *(undefined4 *)(param_1 + 0x32) = local_54;
          param_1[0x34] = local_50;
          *(undefined4 *)(param_1 + 0x36) = local_4c;
          *(undefined8 *)(param_1 + 0x38) = local_48;
        }
        else if (local_58._1_1_ == '\0') {
          *(undefined8 *)(param_1 + 4) = local_78;
          std::string::operator=((string *)(param_1 + 8),(string *)&local_70);
          param_1[0x14] = local_58;
          *(undefined4 *)(param_1 + 0x16) = local_54;
          param_1[0x18] = local_50;
          *(undefined4 *)(param_1 + 0x1a) = local_4c;
          *(undefined8 *)(param_1 + 0x1c) = local_48;
        }
        cVar5 = cVar5 + '\x01';
      } while (cVar5 < cVar1);
      uVar4 = *(ulong *)(param_2 + 0x28);
      uVar3 = *(ulong *)(param_2 + 0x18);
    }
  }
  if ((uVar4 != uVar3) && (uVar3 + 2 <= uVar4)) {
    param_1[0x3c] = *(undefined2 *)(*(long *)(param_2 + 0x10) + uVar3);
    *(long *)(param_2 + 0x18) = *(long *)(param_2 + 0x18) + 2;
  }
  if (local_60 < 0) {
    operator_delete(local_70);
  }
  return;
}

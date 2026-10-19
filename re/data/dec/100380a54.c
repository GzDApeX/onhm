// ==== MessageInputCallback @ 100380a54 ====

/* CPageBid::MessageInputCallback(void*, int) */

void __thiscall CPageBid::MessageInputCallback(CPageBid *this,void *param_1,int param_2)

{
  ulong uVar1;
  ulong uVar2;
  uint uVar3;
  size_t sVar4;
  char ****ppppcVar5;
  char ***local_58;
  size_t sStack_50;
  undefined8 local_48;
  
  if (param_1 != (void *)0x0) {
    sVar4 = _strlen(param_1);
    if (0x7ffffffffffffff6 < sVar4) {
                    /* WARNING: Subroutine does not return */
      FUN_100009bf0();
    }
    if (sVar4 < 0x17) {
      local_48 = CONCAT17((char)sVar4,(undefined7)local_48);
      ppppcVar5 = &local_58;
    }
    else {
      uVar1 = (sVar4 & 0x7ffffffffffffff8) + 8;
      uVar2 = 0x19;
      if (uVar1 != 0x18) {
        uVar2 = uVar1;
      }
      ppppcVar5 = operator_new(uVar2);
      local_48 = uVar2 | 0x8000000000000000;
      local_58 = (char ***)ppppcVar5;
      sStack_50 = sVar4;
    }
    _memcpy(ppppcVar5,param_1,sVar4);
    *(char *)((long)ppppcVar5 + sVar4) = '\0';
    if (param_2 == 2) {
      ppppcVar5 = (char ****)local_58;
      if (-1 < (long)local_48) {
        ppppcVar5 = &local_58;
      }
      uVar3 = _atoi((char *)ppppcVar5);
      uVar3 = uVar3 & ((int)uVar3 >> 0x1f ^ 0xffffffffU);
      if (0x62 < (int)uVar3) {
        uVar3 = 99;
      }
      *(uint *)(this + 0x7e4) = uVar3;
      if (uVar3 != *(uint *)(this + 0x11a0)) {
        *(undefined1 *)(*(long *)(this + 0x368) + 0x103) = 0;
        *(uint *)(this + 0x11a0) = uVar3;
      }
    }
    else if (param_2 == 1) {
      ppppcVar5 = (char ****)local_58;
      if (-1 < (long)local_48) {
        ppppcVar5 = &local_58;
      }
      uVar3 = _atoi((char *)ppppcVar5);
      uVar3 = uVar3 & ((int)uVar3 >> 0x1f ^ 0xffffffffU);
      if (0x62 < (int)uVar3) {
        uVar3 = 99;
      }
      *(uint *)(this + 0x7e0) = uVar3;
      if (uVar3 != *(uint *)(this + 0x119c)) {
        *(undefined1 *)(*(long *)(this + 0x368) + 0x103) = 0;
        *(uint *)(this + 0x119c) = uVar3;
      }
    }
    else if (param_2 == 0) {
      std::string::operator=((string *)(this + 0x7c8),(string *)&local_58);
    }
    _ShowQueryCondition(this);
    if ((long)local_48 < 0) {
      operator_delete(local_58);
    }
  }
  return;
}

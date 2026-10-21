// ==== LoadOWInfoFromNetpack @ 1000dd5bc ====

/* ChangeOutward::LoadOWInfoFromNetpack(INetPacket&) */

void __thiscall ChangeOutward::LoadOWInfoFromNetpack(ChangeOutward *this,INetPacket *param_1)

{
  ulong uVar1;
  int iVar2;
  ulong uVar3;
  long lVar4;
  uint uVar5;
  uint in_w10;
  ulong uVar6;
  ulong uVar7;
  
  *(undefined4 *)(this + 0x40) = 0xffffffff;
  *(undefined8 *)(this + 0x38) = 0xffffffffffffffff;
  uVar3 = *(ulong *)(param_1 + 0x28);
  uVar7 = *(ulong *)(param_1 + 0x18);
  if (7 < uVar3 - uVar7) {
    uVar1 = uVar7 + 4;
    if (uVar1 <= uVar3) {
      in_w10 = *(uint *)(*(long *)(param_1 + 0x10) + uVar7);
      *(ulong *)(param_1 + 0x18) = uVar1;
      uVar6 = uVar7 + 8;
      uVar7 = uVar1;
      uVar1 = uVar6;
    }
    uVar6 = uVar7;
    if (uVar1 <= uVar3) {
      uVar5 = *(uint *)(*(long *)(param_1 + 0x10) + uVar7);
      *(ulong *)(param_1 + 0x18) = uVar1;
      uVar7 = uVar1;
      uVar6 = (ulong)uVar5;
    }
    if (0x7fffffff < in_w10) {
      in_w10 = 0xffffffff;
    }
    uVar5 = (uint)uVar6;
    if (0x7fffffff < uVar5) {
      uVar5 = 0xffffffff;
    }
    *(uint *)(this + 0x3c) = in_w10;
    *(uint *)(this + 0x40) = uVar5;
    *(uint *)(this + 0x38) = in_w10;
    if (7 < uVar3 - uVar7) {
      uVar1 = uVar7 + 4;
      uVar6 = uVar7;
      if (uVar1 <= uVar3) {
        iVar2 = *(int *)(*(long *)(param_1 + 0x10) + uVar7);
        *(ulong *)(param_1 + 0x18) = uVar1;
        if (iVar2 != 0x3150574f) goto LAB_1000dd6b0;
        uVar6 = uVar1;
        uVar1 = uVar7 + 8;
      }
      if (uVar1 <= uVar3) {
        uVar7 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar6);
        *(ulong *)(param_1 + 0x18) = uVar1;
      }
      uVar5 = (uint)uVar7;
      if (0x7fffffff < uVar5) {
        uVar5 = 0xffffffff;
      }
      *(uint *)(this + 0x3c) = uVar5;
    }
  }
LAB_1000dd6b0:
  if (*(int *)this == *(int *)(this + 0x1c)) {
    if (*(int *)(this + 4) == *(int *)(this + 0x20)) {
      if ((((*(int *)(this + 8) == *(int *)(this + 0x24)) &&
           (*(int *)(this + 0xc) == *(int *)(this + 0x28))) &&
          (*(int *)(this + 0x10) == *(int *)(this + 0x2c))) &&
         ((*(int *)(this + 0x14) == *(int *)(this + 0x30) &&
          (*(int *)(this + 0x18) == *(int *)(this + 0x34))))) {
        *(undefined4 *)(this + 0x44) = 0;
        return;
      }
      lVar4 = 0x40;
    }
    else {
      lVar4 = 0x3c;
    }
  }
  else {
    lVar4 = 0x38;
  }
  *(undefined4 *)(this + 0x44) = *(undefined4 *)(this + lVar4);
  return;
}

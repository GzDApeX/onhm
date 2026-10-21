// ==== LoadPVPModeFromNetpack @ 100174e58 ====

/* CArena::LoadPVPModeFromNetpack(INetPacket&) */

ulong __thiscall CArena::LoadPVPModeFromNetpack(CArena *this,INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  undefined4 uVar3;
  ulong uVar4;
  long lVar5;
  ulong uVar6;
  int iVar7;
  ulong unaff_x20;
  int unaff_w21;
  undefined4 unaff_w22;
  
  uVar6 = *(ulong *)(param_1 + 0x18);
  uVar1 = uVar6 + 4;
  uVar4 = *(ulong *)(param_1 + 0x28);
  if (uVar1 <= uVar4) {
    unaff_x20 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar2 = uVar6 + 8;
    uVar6 = uVar1;
    uVar1 = uVar2;
  }
  uVar2 = uVar1;
  if (uVar1 <= uVar4) {
    unaff_w22 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar2 = uVar1 + 4;
    uVar6 = uVar1;
  }
  if (uVar2 <= uVar4) {
    unaff_w21 = *(int *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar2;
  }
  FUN_100175024(this + 0x78);
  *(undefined4 *)(this + 0x10) = unaff_w22;
  iVar7 = (int)unaff_x20;
  if (iVar7 < 2) {
    if (iVar7 == 0) {
      *(undefined4 *)(this + 0x30) = 0xffffffff;
      *(undefined8 *)(this + 0x28) = 0xffffffffffffffff;
      *(undefined8 *)(this + 8) = 0xffffffffffffffff;
      *(undefined8 *)(this + 0x10) = 0xffffffffffffffff;
      *(undefined8 *)(this + 0x18) = 0xffffffffffffffff;
      *(undefined4 *)(this + 0x20) = 0xffffffff;
      *(undefined4 *)(this + 0x178) = 0;
      *(undefined4 *)(this + 0x220) = 0;
      *(undefined4 *)this = 0;
    }
    else if (iVar7 == 1) {
      lVar5 = *(long *)(this + 0x18);
      *(undefined4 *)(this + 0x20) = 0xffffffff;
      *(undefined8 *)(this + 0x28) = 0xffffffffffffffff;
      *(undefined4 *)(this + 0x30) = 0xffffffff;
      *(undefined8 *)(this + 0x18) = 0;
      *(undefined4 *)this = 1;
      if (unaff_w21 < 1) {
        if (0 < lVar5) {
          *(long *)(this + 0x18) = lVar5;
        }
      }
      else {
        *(ulong *)(this + 0x18) = (ulong)(uint)(unaff_w21 * 1000);
      }
    }
  }
  else {
    if (iVar7 == 2) {
      if (*(int *)this == 2) {
        return unaff_x20;
      }
      *(undefined8 *)(this + 0x18) = 0xffffffffffffffff;
      *(undefined4 *)(this + 0x20) = 0xffffffff;
      *(undefined8 *)(this + 0x28) = 0xffffffffffffffff;
      *(undefined4 *)(this + 0x30) = 0xffffffff;
      uVar3 = 2;
    }
    else if (iVar7 == 3) {
      *(undefined8 *)(this + 0x18) = 0xffffffffffffffff;
      *(undefined4 *)(this + 0x20) = 0xffffffff;
      *(undefined8 *)(this + 0x28) = 0xffffffffffffffff;
      *(undefined4 *)(this + 0x30) = 0xffffffff;
      uVar3 = 3;
    }
    else {
      if (iVar7 != 4) {
        return unaff_x20;
      }
      if (4 < *(uint *)this) {
        return unaff_x20;
      }
      if (*(uint *)this == 3) {
        return unaff_x20;
      }
      *(undefined8 *)(this + 0x18) = 0xffffffffffffffff;
      *(undefined4 *)(this + 0x20) = 0xffffffff;
      *(undefined4 *)(this + 0x30) = 0xffffffff;
      *(undefined8 *)(this + 0x28) = 0;
      uVar3 = 5;
    }
    *(undefined4 *)this = uVar3;
  }
  return unaff_x20;
}

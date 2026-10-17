// ==== write @ 1003d96d4 ====

/* MoveInfo::write(INetPacket&) */

void __thiscall MoveInfo::write(MoveInfo *this,INetPacket *param_1)

{
  ulong uVar1;
  double dVar2;
  bool bVar3;
  long lVar4;
  undefined8 uVar5;
  float fVar6;
  
  dVar2 = DAT_100d091e0;
  fVar6 = *(float *)(this + 0x28);
  bVar3 = DAT_100d091e0 <= (double)ABS(fVar6);
  uVar5 = *(undefined8 *)this;
  uVar1 = *(long *)(param_1 + 0x20) + 8;
  if (*(ulong *)(param_1 + 8) < uVar1) {
    (**(code **)(*(long *)param_1 + 0x18))(param_1,uVar1);
  }
  if (*(ulong *)(param_1 + 0x28) < uVar1) {
    *(ulong *)(param_1 + 0x28) = uVar1;
  }
  *(undefined8 *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x20)) = uVar5;
  lVar4 = *(long *)(param_1 + 0x20);
  *(long *)(param_1 + 0x20) = lVar4 + 8;
  uVar1 = lVar4 + 0xc;
  if (*(ulong *)(param_1 + 8) < uVar1) {
    (**(code **)(*(long *)param_1 + 0x18))(param_1,uVar1);
  }
  if (*(ulong *)(param_1 + 0x28) < uVar1) {
    *(ulong *)(param_1 + 0x28) = uVar1;
  }
  *(undefined4 *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x20)) =
       *(undefined4 *)(this + 0xc);
  lVar4 = *(long *)(param_1 + 0x20);
  *(long *)(param_1 + 0x20) = lVar4 + 4;
  uVar1 = lVar4 + 8;
  if (*(ulong *)(param_1 + 8) < uVar1) {
    (**(code **)(*(long *)param_1 + 0x18))(param_1,uVar1);
  }
  if (*(ulong *)(param_1 + 0x28) < uVar1) {
    *(ulong *)(param_1 + 0x28) = uVar1;
  }
  *(undefined4 *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x20)) =
       *(undefined4 *)(this + 0x10);
  lVar4 = *(long *)(param_1 + 0x20);
  *(long *)(param_1 + 0x20) = lVar4 + 4;
  uVar1 = lVar4 + 8;
  if (*(ulong *)(param_1 + 8) < uVar1) {
    (**(code **)(*(long *)param_1 + 0x18))(param_1,uVar1);
  }
  if (*(ulong *)(param_1 + 0x28) < uVar1) {
    *(ulong *)(param_1 + 0x28) = uVar1;
  }
  *(undefined4 *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x20)) =
       *(undefined4 *)(this + 0x14);
  lVar4 = *(long *)(param_1 + 0x20);
  *(long *)(param_1 + 0x20) = lVar4 + 4;
  uVar1 = lVar4 + 8;
  if (*(ulong *)(param_1 + 8) < uVar1) {
    (**(code **)(*(long *)param_1 + 0x18))(param_1,uVar1);
  }
  if (*(ulong *)(param_1 + 0x28) < uVar1) {
    *(ulong *)(param_1 + 0x28) = uVar1;
  }
  *(undefined4 *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x20)) =
       *(undefined4 *)(this + 0x18);
  lVar4 = *(long *)(param_1 + 0x20);
  *(long *)(param_1 + 0x20) = lVar4 + 4;
  uVar1 = lVar4 + 8;
  if (*(ulong *)(param_1 + 8) < uVar1) {
    (**(code **)(*(long *)param_1 + 0x18))(param_1,uVar1);
  }
  if (*(ulong *)(param_1 + 0x28) < uVar1) {
    *(ulong *)(param_1 + 0x28) = uVar1;
  }
  *(undefined4 *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x20)) =
       *(undefined4 *)(this + 0x1c);
  lVar4 = *(long *)(param_1 + 0x20);
  *(long *)(param_1 + 0x20) = lVar4 + 4;
  uVar1 = lVar4 + 5;
  if (*(ulong *)(param_1 + 8) < uVar1) {
    (**(code **)(*(long *)param_1 + 0x18))(param_1,uVar1);
  }
  if (*(ulong *)(param_1 + 0x28) < uVar1) {
    *(ulong *)(param_1 + 0x28) = uVar1;
  }
  *(bool *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x20)) = bVar3;
  lVar4 = *(long *)(param_1 + 0x20);
  *(long *)(param_1 + 0x20) = lVar4 + 1;
  if (dVar2 <= (double)ABS(fVar6)) {
    uVar1 = lVar4 + 5;
    if (*(ulong *)(param_1 + 8) < uVar1) {
      (**(code **)(*(long *)param_1 + 0x18))(param_1,uVar1);
    }
    if (*(ulong *)(param_1 + 0x28) < uVar1) {
      *(ulong *)(param_1 + 0x28) = uVar1;
    }
    *(undefined4 *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x20)) =
         *(undefined4 *)(this + 0x28);
    lVar4 = *(long *)(param_1 + 0x20);
    *(long *)(param_1 + 0x20) = lVar4 + 4;
    uVar1 = lVar4 + 8;
    if (*(ulong *)(param_1 + 8) < uVar1) {
      (**(code **)(*(long *)param_1 + 0x18))(param_1,uVar1);
    }
    if (*(ulong *)(param_1 + 0x28) < uVar1) {
      *(ulong *)(param_1 + 0x28) = uVar1;
    }
    *(undefined4 *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x20)) =
         *(undefined4 *)(this + 0x2c);
    lVar4 = *(long *)(param_1 + 0x20);
    *(long *)(param_1 + 0x20) = lVar4 + 4;
    uVar1 = lVar4 + 8;
    if (*(ulong *)(param_1 + 8) < uVar1) {
      (**(code **)(*(long *)param_1 + 0x18))(param_1,uVar1);
    }
    if (*(ulong *)(param_1 + 0x28) < uVar1) {
      *(ulong *)(param_1 + 0x28) = uVar1;
    }
    *(undefined4 *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x20)) =
         *(undefined4 *)(this + 0x30);
    lVar4 = *(long *)(param_1 + 0x20);
    *(long *)(param_1 + 0x20) = lVar4 + 4;
    uVar1 = lVar4 + 8;
    if (*(ulong *)(param_1 + 8) < uVar1) {
      (**(code **)(*(long *)param_1 + 0x18))(param_1,uVar1);
    }
    if (*(ulong *)(param_1 + 0x28) < uVar1) {
      *(ulong *)(param_1 + 0x28) = uVar1;
    }
    *(undefined4 *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x20)) =
         *(undefined4 *)(this + 0x34);
    *(long *)(param_1 + 0x20) = *(long *)(param_1 + 0x20) + 4;
  }
  return;
}




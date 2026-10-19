// ==== Write @ 1000f9cb8 ====

/* SpellCastTarget::Write(INetPacket&) */

void __thiscall SpellCastTarget::Write(SpellCastTarget *this,INetPacket *param_1)

{
  ulong uVar1;
  undefined4 uVar2;
  long lVar3;
  undefined8 uVar4;
  
  uVar2 = *(undefined4 *)(this + 8);
  uVar1 = *(long *)(param_1 + 0x20) + 4;
  if (*(ulong *)(param_1 + 8) < uVar1) {
    (**(code **)(*(long *)param_1 + 0x18))(param_1,uVar1);
  }
  if (*(ulong *)(param_1 + 0x28) < uVar1) {
    *(ulong *)(param_1 + 0x28) = uVar1;
  }
  *(undefined4 *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x20)) = uVar2;
  lVar3 = *(long *)(param_1 + 0x20);
  *(long *)(param_1 + 0x20) = lVar3 + 4;
  uVar4 = *(undefined8 *)this;
  uVar1 = lVar3 + 0xc;
  if (*(ulong *)(param_1 + 8) < uVar1) {
    (**(code **)(*(long *)param_1 + 0x18))(param_1,uVar1);
  }
  if (*(ulong *)(param_1 + 0x28) < uVar1) {
    *(ulong *)(param_1 + 0x28) = uVar1;
  }
  *(undefined8 *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x20)) = uVar4;
  lVar3 = *(long *)(param_1 + 0x20);
  *(long *)(param_1 + 0x20) = lVar3 + 8;
  uVar1 = lVar3 + 0xc;
  if (*(ulong *)(param_1 + 8) < uVar1) {
    (**(code **)(*(long *)param_1 + 0x18))(param_1,uVar1);
  }
  if (*(ulong *)(param_1 + 0x28) < uVar1) {
    *(ulong *)(param_1 + 0x28) = uVar1;
  }
  *(undefined4 *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x20)) =
       *(undefined4 *)(this + 0xc);
  lVar3 = *(long *)(param_1 + 0x20);
  *(long *)(param_1 + 0x20) = lVar3 + 4;
  uVar1 = lVar3 + 8;
  if (*(ulong *)(param_1 + 8) < uVar1) {
    (**(code **)(*(long *)param_1 + 0x18))(param_1,uVar1);
  }
  if (*(ulong *)(param_1 + 0x28) < uVar1) {
    *(ulong *)(param_1 + 0x28) = uVar1;
  }
  *(undefined4 *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x20)) =
       *(undefined4 *)(this + 0x10);
  lVar3 = *(long *)(param_1 + 0x20);
  *(long *)(param_1 + 0x20) = lVar3 + 4;
  uVar1 = lVar3 + 8;
  if (*(ulong *)(param_1 + 8) < uVar1) {
    (**(code **)(*(long *)param_1 + 0x18))(param_1,uVar1);
  }
  if (*(ulong *)(param_1 + 0x28) < uVar1) {
    *(ulong *)(param_1 + 0x28) = uVar1;
  }
  *(undefined4 *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x20)) =
       *(undefined4 *)(this + 0x14);
  *(long *)(param_1 + 0x20) = *(long *)(param_1 + 0x20) + 4;
  return;
}

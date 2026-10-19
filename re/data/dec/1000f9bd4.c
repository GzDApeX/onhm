// ==== Init @ 1000f9bd4 ====

/* SpellCastTarget::Init(INetPacket&) */

void __thiscall SpellCastTarget::Init(SpellCastTarget *this,INetPacket *param_1)

{
  long lVar1;
  ulong uVar2;
  ulong uVar3;
  long lVar4;
  
  lVar1 = *(long *)(param_1 + 0x18);
  uVar2 = *(ulong *)(param_1 + 0x28);
  if (lVar1 + 4U <= uVar2) {
    *(undefined4 *)(this + 8) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
    lVar1 = *(long *)(param_1 + 0x18) + 4;
    *(long *)(param_1 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_1 + 0x28);
  }
  if (lVar1 + 8U <= uVar2) {
    *(undefined8 *)this = *(undefined8 *)(*(long *)(param_1 + 0x10) + lVar1);
    lVar1 = *(long *)(param_1 + 0x18) + 8;
    *(long *)(param_1 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_1 + 0x28);
  }
  uVar3 = lVar1 + 4;
  if (uVar2 < uVar3) {
    if (uVar3 <= uVar2) {
LAB_1000f9c74:
      *(undefined4 *)(this + 0x10) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
      lVar4 = *(long *)(param_1 + 0x18);
      lVar1 = lVar4 + 4;
      *(long *)(param_1 + 0x18) = lVar1;
      if (*(ulong *)(param_1 + 0x28) < lVar4 + 8U) {
        return;
      }
      goto LAB_1000f9c9c;
    }
  }
  else {
    *(undefined4 *)(this + 0xc) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
    lVar4 = *(long *)(param_1 + 0x18);
    lVar1 = lVar4 + 4;
    *(long *)(param_1 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_1 + 0x28);
    uVar3 = lVar4 + 8;
    if (uVar3 <= uVar2) goto LAB_1000f9c74;
  }
  if (uVar2 < uVar3) {
    return;
  }
LAB_1000f9c9c:
  *(undefined4 *)(this + 0x14) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
  *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 4;
  return;
}

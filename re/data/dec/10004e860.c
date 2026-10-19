// ==== HandleItemUpdateCount @ 10004e860 ====

/* CGameSession::HandleItemUpdateCount(INetPacket&) */

void CGameSession::HandleItemUpdateCount(INetPacket *param_1)

{
  ulong uVar1;
  Object *this;
  long in_x1;
  uint in_w2;
  uint in_w8;
  ulong uVar2;
  ulong uVar3;
  ulong uVar4;
  
  uVar2 = *(ulong *)(in_x1 + 0x18);
  uVar3 = uVar2 + 4;
  uVar4 = *(ulong *)(in_x1 + 0x28);
  if (uVar3 <= uVar4) {
    in_w8 = *(uint *)(*(long *)(in_x1 + 0x10) + uVar2);
    *(ulong *)(in_x1 + 0x18) = uVar3;
    uVar2 = uVar3;
  }
  uVar1 = uVar2 + 8;
  if (uVar1 <= uVar4) {
    uVar3 = *(ulong *)(*(long *)(in_x1 + 0x10) + uVar2);
    *(ulong *)(in_x1 + 0x18) = uVar1;
    uVar2 = uVar1;
  }
  if (uVar2 + 4 <= uVar4) {
    in_w2 = *(uint *)(*(long *)(in_x1 + 0x10) + uVar2);
    *(ulong *)(in_x1 + 0x18) = uVar2 + 4;
  }
  if (((in_w8 < 0x1d1) &&
      (this = *(Object **)(*(long *)(*(long *)(param_1 + 0x5c0) + 0x8900) + (ulong)in_w8 * 8 + 0x70)
      , this != (Object *)0x0)) && (*(ulong *)(this + 8) == uVar3)) {
    Object::SetU32Value(this,3,in_w2);
    IGM::RefreshItemDlg(*(IGM **)(*(long *)PTR_s_instance_100f7db88 + 0x178));
    return;
  }
  return;
}

// ==== HandleRollOver @ 10004e040 ====

/* CGameSession::HandleRollOver(INetPacket&) */

void CGameSession::HandleRollOver(INetPacket *param_1)

{
  ulong uVar1;
  DlgLoot *this;
  ulonglong in_x1;
  ulonglong uVar2;
  int in_w2;
  long lVar3;
  ulong uVar4;
  
  if (*(long *)(param_1 + 0x5c0) != 0) {
    uVar4 = *(ulong *)(in_x1 + 0x18);
    uVar1 = uVar4 + 8;
    uVar2 = in_x1;
    if (uVar1 <= *(ulong *)(in_x1 + 0x28)) {
      uVar2 = *(ulonglong *)(*(long *)(in_x1 + 0x10) + uVar4);
      *(ulong *)(in_x1 + 0x18) = uVar1;
      uVar4 = uVar1;
    }
    if (uVar4 + 4 <= *(ulong *)(in_x1 + 0x28)) {
      in_w2 = *(int *)(*(long *)(in_x1 + 0x10) + uVar4);
      *(ulong *)(in_x1 + 0x18) = uVar4 + 4;
    }
    lVar3 = *(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178);
    if ((((lVar3 != 0) && (*(char *)(lVar3 + 0x7fc) == '\x01')) &&
        (this = *(DlgLoot **)(lVar3 + 0x2d0), this != (DlgLoot *)0x0)) &&
       (*(ulonglong *)(this + 0xd8) == uVar2)) {
      DlgLoot::SetItemStatus(this,uVar2,in_w2,0);
      return;
    }
  }
  return;
}

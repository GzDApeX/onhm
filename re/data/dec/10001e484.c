// ==== HandleLoginQueueUpdate @ 10001e484 ====

/* CGameSession::HandleLoginQueueUpdate(INetPacket&) */

void __thiscall CGameSession::HandleLoginQueueUpdate(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  uint uVar2;
  long lVar3;
  
  if (*(long *)(this + 0x116e8) == 0) {
    lVar3 = *(long *)(param_1 + 0x18);
    uVar1 = lVar3 + 4;
    if (*(ulong *)(param_1 + 0x28) < uVar1) {
      uVar2 = 0;
    }
    else {
      uVar2 = *(uint *)(*(long *)(param_1 + 0x10) + lVar3);
      *(ulong *)(param_1 + 0x18) = uVar1;
      uVar1 = lVar3 + 8;
    }
    if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
      *(ulong *)(param_1 + 0x18) = uVar1;
    }
    lVar3 = *(long *)(*(long *)PTR_s_instance_100f7db88 + 0x180);
    if ((lVar3 != 0) && ((*(byte *)(lVar3 + 0x729) & 1) == 0)) {
      LGM::SetPlayerQueueInfo((uint)lVar3,uVar2);
      return;
    }
  }
  return;
}

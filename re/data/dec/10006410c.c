// ==== HandleArenaState @ 10006410c ====

/* CGameSession::HandleArenaState(INetPacket&) */

void __thiscall CGameSession::HandleArenaState(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  int iVar2;
  
  uVar1 = *(long *)(param_1 + 0x18) + 4;
  if ((uVar1 <= *(ulong *)(param_1 + 0x28)) &&
     (iVar2 = *(int *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),
     *(ulong *)(param_1 + 0x18) = uVar1, iVar2 - 4U < 0xfffffffe)) {
    *(undefined2 *)(this + 0x5f0) = 0;
    *(undefined8 *)(this + 0x5fc) = 0;
    *(undefined8 *)(this + 0x5f4) = 0;
  }
  return;
}

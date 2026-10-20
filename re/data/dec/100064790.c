// ==== HandleArenaGladiatorEnterLeave @ 100064790 ====

/* CGameSession::HandleArenaGladiatorEnterLeave(INetPacket&) */

void __thiscall CGameSession::HandleArenaGladiatorEnterLeave(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  ulong uVar3;
  ulong uVar4;
  
  uVar1 = *(ulong *)(param_1 + 0x18) + 8;
  uVar4 = *(ulong *)(param_1 + 0x28);
  uVar3 = uVar1;
  if (uVar4 < uVar1) {
    uVar3 = *(ulong *)(param_1 + 0x18);
  }
  uVar2 = uVar3 + 1;
  if (uVar1 <= uVar4 || uVar2 <= uVar4) {
    if (uVar4 < uVar2) {
      uVar2 = uVar3;
    }
    *(ulong *)(param_1 + 0x18) = uVar2;
  }
  return;
}

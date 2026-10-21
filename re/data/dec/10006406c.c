// ==== HandleArenaEnterMapConfirm @ 10006406c ====

/* CGameSession::HandleArenaEnterMapConfirm(INetPacket&) */

void __thiscall CGameSession::HandleArenaEnterMapConfirm(CGameSession *this,INetPacket *param_1)

{
  undefined4 in_w8;
  ulong uVar1;
  ulong uVar2;
  ulong uVar3;
  ulong uVar4;
  
  uVar1 = *(ulong *)(param_1 + 0x18);
  uVar3 = uVar1 + 4;
  uVar2 = *(ulong *)(param_1 + 0x28);
  if (uVar3 <= uVar2) {
    in_w8 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar1);
    *(ulong *)(param_1 + 0x18) = uVar3;
    uVar1 = uVar3;
  }
  uVar4 = uVar1 + 8;
  if (uVar4 <= uVar2) {
    uVar3 = *(ulong *)(*(long *)(param_1 + 0x10) + uVar1);
    *(ulong *)(param_1 + 0x18) = uVar4;
    uVar1 = uVar4;
  }
  if (uVar1 + 4 <= uVar2) {
    uVar4 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar1);
    *(ulong *)(param_1 + 0x18) = uVar1 + 4;
  }
  if ((this[0x5f0] == (CGameSession)0x1) && (*(ulong *)(this + 0x5f8) == uVar3)) {
    this[0x5f1] = (CGameSession)0x0;
    UpdateArenaReadyState(this,0);
    return;
  }
  *(undefined2 *)(this + 0x5f0) = 1;
  *(undefined4 *)(this + 0x5f4) = in_w8;
  *(ulong *)(this + 0x5f8) = uVar3;
  *(int *)(this + 0x600) = (int)uVar4;
  UpdateArenaReadyState(this,0);
  return;
}

// ==== HandleRuneStoneCount @ 10003da38 ====

/* CGameSession::HandleRuneStoneCount(INetPacket&) */

void __thiscall CGameSession::HandleRuneStoneCount(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  CStoreFacade *this_00;
  int unaff_w19;
  
  uVar1 = *(long *)(param_1 + 0x18) + 4;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    unaff_w19 = *(int *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  _printf("CGameSession::HandleRuneStoneCount: stone count:%d\n");
  this_00 = (CStoreFacade *)Game::GetStore(*(Game **)PTR_s_instance_100f7db88);
  if (this_00 != (CStoreFacade *)0x0) {
    CStoreFacade::setRuneStoneCount(this_00,unaff_w19);
    return;
  }
  return;
}

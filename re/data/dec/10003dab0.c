// ==== HandleRuneStoneConsumed @ 10003dab0 ====

/* CGameSession::HandleRuneStoneConsumed(INetPacket&) */

void __thiscall CGameSession::HandleRuneStoneConsumed(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  Object *this_00;
  uint unaff_w19;
  
  uVar1 = *(long *)(param_1 + 0x18) + 4;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    unaff_w19 = *(uint *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  this_00 = (Object *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (this_00 != (Object *)0x0) {
    Object::SetU32Value(this_00,0x3c,unaff_w19);
    return;
  }
  return;
}

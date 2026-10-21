// ==== HandleGuildChangeTitle @ 100027704 ====

/* CGameSession::HandleGuildChangeTitle(INetPacket&) */

void __thiscall CGameSession::HandleGuildChangeTitle(CGameSession *this,INetPacket *param_1)

{
  long lVar1;
  
  lVar1 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if ((lVar1 != 0) && (*(long *)(param_1 + 0x18) + 4U <= *(ulong *)(param_1 + 0x28))) {
    *(ulong *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 4U;
  }
  return;
}

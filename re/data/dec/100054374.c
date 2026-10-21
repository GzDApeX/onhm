// ==== HandlePersonalLoot @ 100054374 ====

/* CGameSession::HandlePersonalLoot(INetPacket&) */

void __thiscall CGameSession::HandlePersonalLoot(CGameSession *this,INetPacket *param_1)

{
  PersonalLoot::Receive(param_1);
  return;
}

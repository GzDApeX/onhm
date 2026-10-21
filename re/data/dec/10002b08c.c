// ==== HandleAddDailyEvent @ 10002b08c ====

/* CGameSession::HandleAddDailyEvent(INetPacket&) */

void __thiscall CGameSession::HandleAddDailyEvent(CGameSession *this,INetPacket *param_1)

{
  CLeaderBoard::LoadListFromPacket(*(CLeaderBoard **)PTR_s_instance_100f7da78,param_1);
  return;
}

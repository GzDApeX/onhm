// ==== HandleDailyEventGetList @ 10002b07c ====

/* CGameSession::HandleDailyEventGetList(INetPacket&) */

void __thiscall CGameSession::HandleDailyEventGetList(CGameSession *this,INetPacket *param_1)

{
  CLeaderBoard::LoadListFromPacket(*(CLeaderBoard **)PTR_s_instance_100f7da78,param_1);
  return;
}

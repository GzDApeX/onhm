// ==== HandleEndDailyEvent @ 10002b09c ====

/* CGameSession::HandleEndDailyEvent(INetPacket&) */

void __thiscall CGameSession::HandleEndDailyEvent(CGameSession *this,INetPacket *param_1)

{
  CLeaderBoard::RemoveDailyEventData(*(CLeaderBoard **)PTR_s_instance_100f7da78,param_1);
  return;
}

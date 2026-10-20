// ==== HandleLeaderboardGetInfo @ 100029f9c ====

/* CGameSession::HandleLeaderboardGetInfo(INetPacket&) */

void __thiscall CGameSession::HandleLeaderboardGetInfo(CGameSession *this,INetPacket *param_1)

{
  CLeaderBoard::LoadSelfInfoFromPacket(*(CLeaderBoard **)PTR_s_instance_100f7da78,param_1);
  return;
}

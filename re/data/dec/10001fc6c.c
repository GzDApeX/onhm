// ==== HandleLogoutResp @ 10001fc6c ====

/* CGameSession::HandleLogoutResp(INetPacket&) */

void CGameSession::HandleLogoutResp(INetPacket *param_1)

{
  RuntimeSample::ResetClientState();
  ClearArenaReadyState((CGameSession *)param_1);
  ResetTalentIndicatorState((CGameSession *)param_1);
  param_1[0x630] = (INetPacket)0x0;
  Game::SetLogout(*(Game **)PTR_s_instance_100f7db88);
  PersonalLoot::Reset();
  param_1[0x5e9] = (INetPacket)0x0;
  return;
}

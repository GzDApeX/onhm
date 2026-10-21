// ==== HandleCharacterLogoutResp @ 10001fc18 ====

/* CGameSession::HandleCharacterLogoutResp(INetPacket&) */

void CGameSession::HandleCharacterLogoutResp(INetPacket *param_1)

{
  RuntimeSample::ResetClientState();
  ClearArenaReadyState((CGameSession *)param_1);
  ResetTalentIndicatorState((CGameSession *)param_1);
  if ((*(Game **)PTR_s_instance_100f7db88)[0x19d] == (Game)0x1) {
    Game::SetLogoutCharacter(*(Game **)PTR_s_instance_100f7db88);
  }
  PersonalLoot::Reset();
  param_1[0x5e9] = (INetPacket)0x0;
  return;
}

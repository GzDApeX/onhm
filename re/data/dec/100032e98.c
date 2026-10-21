// ==== GameSessionSendGetPlayerCountGoldCount @ 100032e98 ====

/* GameSessionSendGetPlayerCountGoldCount(unsigned long long, std::string const&) */

void GameSessionSendGetPlayerCountGoldCount(ulonglong param_1,string *param_2)

{
  CGameSession::SendGetPlayerGoldCount(*(ulonglong *)PTR_s_instance_100f7da70,(string *)param_1);
  return;
}

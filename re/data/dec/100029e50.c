// ==== HandleRandDungeonGetRewardInfoResp @ 100029e50 ====

/* CGameSession::HandleRandDungeonGetRewardInfoResp(INetPacket&) */

void __thiscall
CGameSession::HandleRandDungeonGetRewardInfoResp(CGameSession *this,INetPacket *param_1)

{
  CRandDungeon::LoadSpecDunRewardInfoFromPacket((CRandDungeon *)&IGM::s_randDungeon,param_1);
  return;
}

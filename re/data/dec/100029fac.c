// ==== HandleLeaderboardGetTimeLeft @ 100029fac ====

/* CGameSession::HandleLeaderboardGetTimeLeft(INetPacket&) */

CGameSession * __thiscall
CGameSession::HandleLeaderboardGetTimeLeft(CGameSession *this,INetPacket *param_1)

{
  DlgActivity *this_00;
  CGameSession *pCVar1;
  
  if ((*(long *)PTR_s_instance_100f7db78 != 0) &&
     (this_00 = *(DlgActivity **)(*(long *)PTR_s_instance_100f7db78 + 0x598),
     this = (CGameSession *)0x0, this_00 != (DlgActivity *)0x0)) {
    pCVar1 = (CGameSession *)DlgActivity::LoadDataFromPacket(this_00,param_1);
    return pCVar1;
  }
  return this;
}

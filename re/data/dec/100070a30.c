// ==== HandleTeamInviteSendSuccess @ 100070a30 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CGameSession::HandleTeamInviteSendSuccess(INetPacket&) */

void CGameSession::HandleTeamInviteSendSuccess(INetPacket *param_1)

{
  long lVar1;
  undefined8 uVar2;
  
  lVar1 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (lVar1 != 0) {
    uVar2 = CStringManager::GetString(0x67a);
    Hero::ReportError(uVar2,_DAT_100fdc3d4,0,0);
    return;
  }
  return;
}

// ==== HandleMailLimitted @ 10005eb14 ====

/* CGameSession::HandleMailLimitted(INetPacket&) */

void CGameSession::HandleMailLimitted(INetPacket *param_1)

{
  long lVar1;
  char *pcVar2;
  
  lVar1 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (lVar1 != 0) {
    pcVar2 = (char *)CStringManager::GetString(0x7c8);
    Hero::ReportError(pcVar2,0);
    return;
  }
  return;
}

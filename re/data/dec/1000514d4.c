// ==== BeginSession @ 1000514d4 ====

/* PersonalLoot::BeginSession() */

void PersonalLoot::BeginSession(void)

{
  Reset();
  DAT_100fdb5f9 = 1;
  DAT_100fdb5fc = 0;
  CGameSession::SendPersonalLoot(*(CGameSession **)PTR_s_instance_100f7da70,'\0',0,0,0,0,0);
  return;
}

// ==== MessageBoxCallback @ 1003083e0 ====

/* DlgTeam::MessageBoxCallback(void*) */

void __thiscall DlgTeam::MessageBoxCallback(DlgTeam *this,void *param_1)

{
  CGameSession::SendTeamAccept(*(CGameSession **)PTR_s_instance_100f7da70,*(int *)param_1 == 0x22);
  return;
}

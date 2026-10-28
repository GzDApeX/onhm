// ==== KickPlayerCallback @ 10030e1d8 ====

/* DlgTeamSetting::KickPlayerCallback(void*) */

void __thiscall DlgTeamSetting::KickPlayerCallback(DlgTeamSetting *this,void *param_1)

{
  if (*(int *)param_1 == 2) {
    CGameSession::SendRemoveMember
              (*(CGameSession **)PTR_s_instance_100f7da70,*(ulonglong *)(this + 0x7e8));
    return;
  }
  return;
}

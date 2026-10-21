// ==== Show @ 100288a60 ====

/* DlgPVPSetting::Show(bool) */

void __thiscall DlgPVPSetting::Show(DlgPVPSetting *this,bool param_1)

{
  long lVar1;
  
  DlgBase::Show((DlgBase *)this,param_1,true);
  if ((param_1) && (lVar1 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0), lVar1 != 0)
     ) {
    CGameSession::SendArenaGetPlayerData
              (*(CGameSession **)PTR_s_instance_100f7da70,*(ulonglong *)(lVar1 + 8));
    return;
  }
  return;
}

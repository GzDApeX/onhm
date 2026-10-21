// ==== ProcessBackKey @ 100286dbc ====

/* DlgPVPBattleResult::ProcessBackKey() */

void __thiscall DlgPVPBattleResult::ProcessBackKey(DlgPVPBattleResult *this)

{
  if (*(long *)PTR_s_instance_100f7db78 != 0) {
    CArena::SetState((CArena *)&IGM::s_arena,6);
    DAT_100fd75d8 = 0xffffffff;
  }
  CGameSession::SendArenaAbort(*(CGameSession **)PTR_s_instance_100f7da70);
  DlgBase::Show((DlgBase *)this,false,true);
  Reset(this);
  return;
}

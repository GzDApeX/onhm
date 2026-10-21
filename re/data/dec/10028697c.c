// ==== onClicked @ 10028697c ====

/* DlgPVPBattleResult::onClicked(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void DlgPVPBattleResult::onClicked(char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  if (*(ulong *)(param_1 + 0x4d8) != (ulong)(uint)param_3) {
    return;
  }
  if (*(long *)PTR_s_instance_100f7db78 != 0) {
    CArena::SetState((CArena *)&IGM::s_arena,6);
    DAT_100fd75d8 = 0xffffffff;
  }
  CGameSession::SendArenaAbort(*(CGameSession **)PTR_s_instance_100f7da70);
  DlgBase::Show((DlgBase *)param_1,false,true);
  Reset((DlgPVPBattleResult *)param_1);
  return;
}

// ==== onClicked @ 100288b60 ====

/* DlgPVPSetting::onClicked(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void DlgPVPSetting::onClicked(char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  ulong uVar1;
  
  uVar1 = (ulong)(uint)param_3;
  if (uVar1 == *(ulong *)(param_1 + 600)) {
    DlgBase::Show((DlgBase *)param_1,false,true);
    return;
  }
  if (uVar1 == *(ulong *)(param_1 + 0x278)) {
    if (param_1[0x360] == '\x01' && *(long *)PTR_s_instance_100f7db78 != 0) {
      if (IGM::s_arena == 3) goto LAB_100288c10;
      if (DAT_100fd75c0 < 0) {
        CGameSession::SendArenaJoinQueue(*(CGameSession **)PTR_s_instance_100f7da70,0);
        return;
      }
      goto LAB_100288c2c;
    }
  }
  else if ((uVar1 == *(ulong *)(param_1 + 0x2f0)) &&
          (param_1[0x361] == '\x01' && *(long *)PTR_s_instance_100f7db78 != 0)) {
    if (IGM::s_arena == 3) {
LAB_100288c10:
      CArena::ShowMsgBox((CArena *)&IGM::s_arena,1,1);
      return;
    }
    if (DAT_100fd75c0 < 0) {
      CGameSession::SendArenaJoinQueue(*(CGameSession **)PTR_s_instance_100f7da70,2);
      return;
    }
LAB_100288c2c:
    CArena::ShowMsgBox((CArena *)&IGM::s_arena,0,1);
    return;
  }
  return;
}

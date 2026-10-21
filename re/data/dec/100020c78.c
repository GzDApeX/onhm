// ==== HandleCharacterMigrationCheckResp @ 100020c78 ====

/* CGameSession::HandleCharacterMigrationCheckResp(INetPacket&) */

void __thiscall
CGameSession::HandleCharacterMigrationCheckResp(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  int unaff_w19;
  DlgCreatePlayer *this_00;
  
  uVar1 = *(ulong *)(param_1 + 0x18) + 8;
  uVar2 = *(ulong *)(param_1 + 0x18);
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar2 = uVar1;
  }
  if (uVar2 + 4 <= *(ulong *)(param_1 + 0x28)) {
    unaff_w19 = *(int *)(*(long *)(param_1 + 0x10) + uVar2);
    *(ulong *)(param_1 + 0x18) = uVar2 + 4;
  }
  this_00 = *(DlgCreatePlayer **)(*(long *)PTR_s_instance_100f7db80 + 0x278);
  UIWaitMgr::CancelWait(*(UIWaitMgr **)PTR_s_instance_100f7dbe8,0x186a4);
  if (unaff_w19 == 0) {
    if (this_00 != (DlgCreatePlayer *)0x0) {
      DlgCreatePlayer::ChangeServerShowServers(this_00);
      return;
    }
  }
  else if (this_00 != (DlgCreatePlayer *)0x0) {
    DlgCreatePlayer::WarningSwitchServer(this_00,unaff_w19);
    return;
  }
  return;
}

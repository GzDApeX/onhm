// ==== HandleCharacterMigrationFinish @ 100020d74 ====

/* CGameSession::HandleCharacterMigrationFinish(INetPacket&) */

CGameSession * __thiscall
CGameSession::HandleCharacterMigrationFinish(CGameSession *this,INetPacket *param_1)

{
  DlgCreatePlayer *this_00;
  CGameSession *pCVar1;
  long lVar2;
  
  lVar2 = *(long *)PTR_s_instance_100f7db80;
  if (lVar2 != 0) {
    if (*(long *)(param_1 + 0x18) + 8U <= *(ulong *)(param_1 + 0x28)) {
      *(ulong *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 8U;
    }
    this_00 = *(DlgCreatePlayer **)(lVar2 + 0x278);
    this = (CGameSession *)0x0;
    if (this_00 != (DlgCreatePlayer *)0x0) {
      pCVar1 = (CGameSession *)DlgCreatePlayer::ChangeServerOver(this_00,0);
      return pCVar1;
    }
  }
  return this;
}

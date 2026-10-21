// ==== HandleCharacterMigrateToResult @ 100020d1c ====

/* CGameSession::HandleCharacterMigrateToResult(INetPacket&) */

CGameSession * __thiscall
CGameSession::HandleCharacterMigrateToResult(CGameSession *this,INetPacket *param_1)

{
  DlgCreatePlayer *this_00;
  CGameSession *pCVar1;
  ulong uVar2;
  long lVar3;
  ulong uVar4;
  
  lVar3 = *(long *)PTR_s_instance_100f7db80;
  if (lVar3 != 0) {
    uVar2 = *(ulong *)(param_1 + 0x18) + 8;
    uVar4 = *(ulong *)(param_1 + 0x18);
    if (uVar2 <= *(ulong *)(param_1 + 0x28)) {
      *(ulong *)(param_1 + 0x18) = uVar2;
      uVar4 = uVar2;
    }
    if (uVar4 + 4 <= *(ulong *)(param_1 + 0x28)) {
      uVar2 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar4);
      *(ulong *)(param_1 + 0x18) = uVar4 + 4;
    }
    this_00 = *(DlgCreatePlayer **)(lVar3 + 0x278);
    this = (CGameSession *)0x0;
    if (this_00 != (DlgCreatePlayer *)0x0) {
      pCVar1 = (CGameSession *)DlgCreatePlayer::ChangeServerQueryResult(this_00,(int)uVar2);
      return pCVar1;
    }
  }
  return this;
}

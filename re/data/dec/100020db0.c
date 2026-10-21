// ==== HandleCharacterRenameRespon @ 100020db0 ====

/* CGameSession::HandleCharacterRenameRespon(INetPacket&) */

CGameSession * __thiscall
CGameSession::HandleCharacterRenameRespon(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  DlgCreatePlayer *this_00;
  CGameSession *pCVar2;
  DlgInputNameIG *this_01;
  int iVar3;
  INetPacket *pIVar4;
  long lVar5;
  
  uVar1 = *(long *)(param_1 + 0x18) + 4;
  pIVar4 = param_1;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    pIVar4 = (INetPacket *)(ulong)*(uint *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  lVar5 = *(long *)PTR_s_instance_100f7db80;
  iVar3 = (int)pIVar4;
  if (lVar5 == 0) {
    if ((*(long *)PTR_s_instance_100f7db78 != 0) &&
       (this_01 = *(DlgInputNameIG **)(*(long *)PTR_s_instance_100f7db78 + 0x540),
       this = (CGameSession *)0x0, this_01 != (DlgInputNameIG *)0x0)) {
      pCVar2 = (CGameSession *)DlgInputNameIG::RenameRequestOver(this_01,iVar3);
      return pCVar2;
    }
  }
  else {
    this_00 = *(DlgCreatePlayer **)(lVar5 + 0x278);
    this = (CGameSession *)0x0;
    if (this_00 != (DlgCreatePlayer *)0x0) {
      if ((*(long *)(lVar5 + 0x2c8) != 0) && (*(int *)(*(long *)(lVar5 + 0x2c8) + 0x2f4) == 2)) {
        pCVar2 = (CGameSession *)DlgCreatePlayer::ChangeCharacterNameResult(this_00,iVar3);
        return pCVar2;
      }
      pCVar2 = (CGameSession *)DlgCreatePlayer::ChangeServerChangeNameResult(this_00,iVar3);
      return pCVar2;
    }
  }
  return this;
}

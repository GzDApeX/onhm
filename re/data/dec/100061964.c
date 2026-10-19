// ==== HandleDungeonMode @ 100061964 ====

/* CGameSession::HandleDungeonMode(INetPacket&) */

CGameSession * __thiscall CGameSession::HandleDungeonMode(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  DlgTeamSetting *this_00;
  CGameSession *pCVar2;
  uint uVar3;
  
  uVar1 = *(long *)(param_1 + 0x18) + 1;
  if (*(ulong *)(param_1 + 0x28) < uVar1) {
    uVar3 = 0;
  }
  else {
    uVar3 = (uint)*(byte *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  if ((*(long *)PTR_s_instance_100f7db78 != 0) &&
     (this_00 = *(DlgTeamSetting **)(*(long *)PTR_s_instance_100f7db78 + 0x358),
     this = (CGameSession *)0x0, this_00 != (DlgTeamSetting *)0x0)) {
    pCVar2 = (CGameSession *)DlgTeamSetting::SetDungeonMode(this_00,uVar3,true);
    return pCVar2;
  }
  return this;
}

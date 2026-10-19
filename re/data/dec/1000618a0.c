// ==== HandleSetDungeonModeResp @ 1000618a0 ====

/* CGameSession::HandleSetDungeonModeResp(INetPacket&) */

CGameSession * __thiscall
CGameSession::HandleSetDungeonModeResp(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  DlgTeamSetting *this_00;
  long lVar2;
  char *pcVar3;
  CGameSession *pCVar4;
  uint in_w8;
  ulong uVar5;
  ulong unaff_x19;
  
  uVar5 = *(ulong *)(param_1 + 0x18);
  uVar1 = uVar5 + 1;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    in_w8 = (uint)*(byte *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar5 = uVar1;
  }
  if (uVar5 + 4 <= *(ulong *)(param_1 + 0x28)) {
    unaff_x19 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar5 + 4;
  }
  if (*(long *)PTR_s_instance_100f7db78 != 0) {
    this_00 = *(DlgTeamSetting **)(*(long *)PTR_s_instance_100f7db78 + 0x358);
    this = (CGameSession *)0x0;
    if (this_00 != (DlgTeamSetting *)0x0) {
      if ((int)unaff_x19 == 0) {
        pCVar4 = (CGameSession *)DlgTeamSetting::SetDungeonMode(this_00,in_w8 & 0xff,true);
        return pCVar4;
      }
      DlgTeamSetting::SetDungeonMode(this_00,(in_w8 ^ 1) & 0xff,false);
      lVar2 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
      this = (CGameSession *)0x0;
      if (lVar2 != 0) {
        pcVar3 = (char *)GetErrorMessage(unaff_x19);
        pCVar4 = (CGameSession *)Hero::ReportError(pcVar3,0);
        return pCVar4;
      }
    }
  }
  return this;
}

// ==== HandleRandDungeonEnterMapConfirmedPlayers @ 100029e80 ====

/* CGameSession::HandleRandDungeonEnterMapConfirmedPlayers(INetPacket&) */

void __thiscall
CGameSession::HandleRandDungeonEnterMapConfirmedPlayers(CGameSession *this,INetPacket *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
  *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 4;
  DlgRanDunWait::UpdatePlayers(*(DlgRanDunWait **)(*(long *)PTR_s_instance_100f7db78 + 0x578),iVar1)
  ;
  return;
}

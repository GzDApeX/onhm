// ==== HandleFreeTimeInfo @ 1000263a8 ====

/* CGameSession::HandleFreeTimeInfo(INetPacket&) */

void __thiscall CGameSession::HandleFreeTimeInfo(CGameSession *this,INetPacket *param_1)

{
  long lVar1;
  int iVar2;
  int iVar3;
  
  lVar1 = *(long *)(param_1 + 0x18);
  iVar2 = *(int *)(*(long *)(param_1 + 0x10) + lVar1);
  *(long *)(param_1 + 0x18) = lVar1 + 4;
  iVar3 = *(int *)(*(long *)(param_1 + 0x10) + lVar1 + 4);
  *(long *)(param_1 + 0x18) = lVar1 + 8;
  DlgStore::CallBackFreeTime(iVar2,iVar3);
  return;
}

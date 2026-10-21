// ==== HandleMaxLevelInfo @ 1000263cc ====

/* CGameSession::HandleMaxLevelInfo(INetPacket&) */

void __thiscall CGameSession::HandleMaxLevelInfo(CGameSession *this,INetPacket *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
  *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 4;
  DlgStore::CallBackMaxFreeLevel(iVar1);
  return;
}

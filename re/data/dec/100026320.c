// ==== HandleGError @ 100026320 ====

/* CGameSession::HandleGError(INetPacket&) */

void __thiscall CGameSession::HandleGError(CGameSession *this,INetPacket *param_1)

{
  undefined4 uVar1;
  char *pcVar2;
  
  uVar1 = *(undefined4 *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
  *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 4;
  pcVar2 = (char *)GetErrorMessage(uVar1);
  Hero::ReportError(pcVar2,0);
  return;
}

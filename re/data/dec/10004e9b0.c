// ==== HandleItemError @ 10004e9b0 ====

/* CGameSession::HandleItemError(INetPacket&) */

void __thiscall CGameSession::HandleItemError(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  char *pcVar2;
  ulong unaff_x19;
  
  uVar1 = *(long *)(param_1 + 0x18) + 4;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    unaff_x19 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  pcVar2 = (char *)GetErrorMessage(unaff_x19);
  Hero::ReportError(pcVar2,0);
  return;
}

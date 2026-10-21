// ==== HandleReportPlayer @ 1000429d8 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CGameSession::HandleReportPlayer(INetPacket&) */

void __thiscall CGameSession::HandleReportPlayer(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  long lVar2;
  undefined8 uVar3;
  char *pcVar4;
  int iVar5;
  
  uVar1 = *(long *)(param_1 + 0x18) + 4;
  if (*(ulong *)(param_1 + 0x28) < uVar1) {
    iVar5 = 0;
  }
  else {
    iVar5 = *(int *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  lVar2 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (lVar2 != 0) {
    if (iVar5 == 2) {
      pcVar4 = (char *)CStringManager::GetString(0x2d3);
      Hero::ReportError(pcVar4,0);
      return;
    }
    if (iVar5 == 0) {
      uVar3 = CStringManager::GetString(0x5ec);
      Hero::ReportError(uVar3,ram0x000100fdb158,0,0);
      return;
    }
  }
  return;
}

// ==== HandleObjectUpdatePosition @ 100062668 ====

/* CGameSession::HandleObjectUpdatePosition(INetPacket&) */

void __thiscall CGameSession::HandleObjectUpdatePosition(CGameSession *this,INetPacket *param_1)

{
  long *plVar1;
  long *plVar2;
  char *pcVar3;
  ulonglong uVar4;
  
  uVar4 = *(ulonglong *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
  *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 8;
  plVar1 = (long *)ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,uVar4);
  if (plVar1 != (long *)0x0) {
    (**(code **)(*plVar1 + 0x2b8))(plVar1,param_1);
    plVar2 = (long *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    if ((plVar1 == plVar2) &&
       (pcVar3 = *(char **)(*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x110) + 0x58),
       pcVar3 != (char *)0x0)) {
      GS_GamePlay::CompleteDelayedAuthorityRelocation(pcVar3);
      return;
    }
  }
  return;
}

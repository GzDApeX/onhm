// ==== HandleGuildGetAchievement @ 100027798 ====

/* CGameSession::HandleGuildGetAchievement(INetPacket&) */

void __thiscall CGameSession::HandleGuildGetAchievement(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  long *plVar2;
  INetPacket *pIVar3;
  long lVar4;
  
  lVar4 = *(long *)(param_1 + 0x18);
  uVar1 = lVar4 + 8;
  pIVar3 = param_1;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    pIVar3 = *(INetPacket **)(*(long *)(param_1 + 0x10) + lVar4);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar1 = lVar4 + 0x10;
  }
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  plVar2 = (long *)ObjectMgr::GetUnit(*(ObjectMgr **)PTR_s_instance_100f7dbe0,(ulonglong)pIVar3);
  if ((plVar2 != (long *)0x0) && (((*(uint *)plVar2[3] ^ 0xffffffff) & 0x20a) == 0)) {
                    /* WARNING: Could not recover jumptable at 0x000100027820. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(*plVar2 + 0x388))(plVar2,param_1);
    return;
  }
  return;
}

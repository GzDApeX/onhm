// ==== HandleChangeFaction @ 100024a24 ====

/* CGameSession::HandleChangeFaction(INetPacket&) */

CGameSession * __thiscall CGameSession::HandleChangeFaction(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  long *plVar2;
  CGameSession *pCVar3;
  INetPacket *pIVar4;
  ulong uVar5;
  undefined4 unaff_w19;
  
  uVar5 = *(ulong *)(param_1 + 0x18);
  uVar1 = uVar5 + 8;
  pIVar4 = param_1;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    pIVar4 = *(INetPacket **)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar5 = uVar1;
  }
  if (uVar5 + 4 <= *(ulong *)(param_1 + 0x28)) {
    unaff_w19 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar5 + 4;
  }
  if ((((ulong)pIVar4 ^ 0xffffffffffffffff) & 0xa00000000) == 0) {
    plVar2 = (long *)ObjectServer::GetUnit
                               (*(ObjectServer **)PTR_s_instance_100f7daa0,(ulonglong)pIVar4);
    this = (CGameSession *)0x0;
    if (plVar2 != (long *)0x0) {
      *(undefined4 *)(plVar2 + 0x77) = unaff_w19;
                    /* WARNING: Could not recover jumptable at 0x000100024aa8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      pCVar3 = (CGameSession *)(**(code **)(*plVar2 + 0xa8))();
      return pCVar3;
    }
  }
  return this;
}

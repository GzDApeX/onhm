// ==== HandleObjectDisappear @ 100024500 ====

/* CGameSession::HandleObjectDisappear(INetPacket&) */

CGameSession * __thiscall
CGameSession::HandleObjectDisappear(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  CGameSession *pCVar2;
  ulonglong uVar3;
  uint uVar4;
  
  uVar1 = *(long *)(param_1 + 0x18) + 8;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    uVar3 = *(ulonglong *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar4 = (uint)(uVar3 >> 0x20);
    if (((uVar4 ^ 0xffffffff) & 10) == 0) {
      this = (CGameSession *)ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,uVar3)
      ;
      if (this != (CGameSession *)0x0) {
LAB_100024584:
                    /* WARNING: Could not recover jumptable at 0x000100024590. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        pCVar2 = (CGameSession *)(**(code **)(*(long *)this + 0x90))();
        return pCVar2;
      }
      this = (CGameSession *)0x0;
    }
    else if (((((uVar4 ^ 0xffffffff) & 0x12) == 0) &&
             (this = (CGameSession *)
                     ObjectServer::GetStaticObject(*(ObjectServer **)PTR_s_instance_100f7daa0,uVar3)
             , this != (CGameSession *)0x0)) && (*(long *)(this + 0x80) != 0)) goto LAB_100024584;
  }
  return this;
}

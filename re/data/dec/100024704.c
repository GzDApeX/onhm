// ==== HandleObjectRevive @ 100024704 ====

/* CGameSession::HandleObjectRevive(INetPacket&) */

void __thiscall CGameSession::HandleObjectRevive(CGameSession *this,INetPacket *param_1)

{
  long *plVar1;
  ulonglong uVar2;
  
  uVar2 = *(ulonglong *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
  *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 8;
  plVar1 = (long *)ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,uVar2);
  if (plVar1 != (long *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x000100024740. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(*plVar1 + 0x298))();
    return;
  }
  return;
}

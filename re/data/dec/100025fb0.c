// ==== HandleObjectValueUpdate @ 100025fb0 ====

/* CGameSession::HandleObjectValueUpdate(INetPacket&) */

void __thiscall CGameSession::HandleObjectValueUpdate(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  long *plVar2;
  ulong uVar3;
  
  uVar1 = *(long *)(param_1 + 0x18) + 8;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    uVar3 = *(ulong *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
    if (((uVar3 ^ 0xffffffffffffffff) & 0xa00000000) == 0) {
      plVar2 = (long *)ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,uVar3);
    }
    else {
      if (uVar3 >> 0x20 != 4) {
        return;
      }
      plVar2 = (long *)ItemStorage::GetItemByGuid
                                 (*(ItemStorage **)(*(long *)(this + 0x5c0) + 0x8900),uVar3);
    }
    if (plVar2 != (long *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x000100026044. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (**(code **)(*plVar2 + 0x20))(plVar2,param_1);
      return;
    }
  }
  return;
}

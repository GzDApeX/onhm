// ==== HandleItemStorageBankOpenClose @ 10004fc5c ====

/* CGameSession::HandleItemStorageBankOpenClose(INetPacket&) */

void __thiscall CGameSession::HandleItemStorageBankOpenClose(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  long *plVar2;
  byte in_w8;
  
  uVar1 = *(long *)(param_1 + 0x18) + 1;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    in_w8 = *(byte *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  plVar2 = *(long **)(*(long *)PTR_s_instance_100f7db78 + 0x518);
  if (plVar2 != (long *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x00010004fca0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(*plVar2 + 0x88))(plVar2,in_w8 & 1,1);
    return;
  }
  return;
}

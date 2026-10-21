// ==== HandleGemCombine @ 10002aa88 ====

/* CGameSession::HandleGemCombine(INetPacket&) */

void __thiscall CGameSession::HandleGemCombine(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  INetPacket *pIVar2;
  
  uVar1 = *(long *)(param_1 + 0x18) + 4;
  pIVar2 = param_1;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    pIVar2 = (INetPacket *)(ulong)*(uint *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  if (*(long *)(*(long *)PTR_s_instance_100f7db78 + 0x5a0) != 0) {
    CGemCombined::_ShowErrMsg
              ((CGemCombined *)(*(long *)(*(long *)PTR_s_instance_100f7db78 + 0x5a0) + 0x570),
               (uint)pIVar2);
    return;
  }
  return;
}

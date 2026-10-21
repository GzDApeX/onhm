// ==== HandleGossip @ 10005ec30 ====

/* CGameSession::HandleGossip(INetPacket&) */

CGameSession * __thiscall CGameSession::HandleGossip(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  CGameSession *pCVar2;
  ulong uVar3;
  long lVar4;
  undefined8 unaff_x21;
  
  uVar3 = *(ulong *)(param_1 + 0x18);
  uVar1 = uVar3 + 8;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    unaff_x21 = *(undefined8 *)(*(long *)(param_1 + 0x10) + uVar3);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar3 = uVar1;
  }
  if (uVar3 + 4 <= *(ulong *)(param_1 + 0x28)) {
    *(ulong *)(param_1 + 0x18) = uVar3 + 4;
  }
  lVar4 = *(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178);
  if ((((lVar4 != 0) && (*(char *)(lVar4 + 0x7fc) == '\x01')) &&
      (lVar4 = *(long *)(lVar4 + 0x408), lVar4 != 0)) &&
     ((*(long **)(*(long *)PTR_s_instance_100f7db78 + 0x360) == (long *)0x0 ||
      (this = (CGameSession *)
              (**(code **)(**(long **)(*(long *)PTR_s_instance_100f7db78 + 0x360) + 0xa0))(),
      ((ulong)this & 1) == 0)))) {
    *(undefined8 *)(lVar4 + 0x290) = unaff_x21;
    pCVar2 = (CGameSession *)DlgNPCChat::SetChat((uint)lVar4);
    return pCVar2;
  }
  return this;
}

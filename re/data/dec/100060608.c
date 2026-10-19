// ==== HandleTeleportPermission @ 100060608 ====

/* CGameSession::HandleTeleportPermission(INetPacket&) */

CGameSession * __thiscall
CGameSession::HandleTeleportPermission(CGameSession *this,INetPacket *param_1)

{
  DlgNPCChat *this_00;
  CGameSession *pCVar1;
  ulong uVar2;
  long lVar3;
  byte in_w10;
  ulong uVar4;
  
  lVar3 = *(long *)PTR_s_instance_100f7db78;
  if (lVar3 != 0) {
    uVar4 = *(ulong *)(param_1 + 0x18);
    uVar2 = uVar4 + 1;
    if (uVar2 <= *(ulong *)(param_1 + 0x28)) {
      in_w10 = *(byte *)(*(long *)(param_1 + 0x10) + uVar4);
      *(ulong *)(param_1 + 0x18) = uVar2;
      uVar4 = uVar2;
    }
    if (uVar4 + 8 <= *(ulong *)(param_1 + 0x28)) {
      uVar2 = *(ulonglong *)(*(long *)(param_1 + 0x10) + uVar4);
      *(ulong *)(param_1 + 0x18) = uVar4 + 8;
    }
    this_00 = *(DlgNPCChat **)(lVar3 + 0x408);
    this = (CGameSession *)0x0;
    if (this_00 != (DlgNPCChat *)0x0) {
      pCVar1 = (CGameSession *)DlgNPCChat::DealTeleport(this_00,uVar2,(bool)(in_w10 & 1));
      return pCVar1;
    }
  }
  return this;
}

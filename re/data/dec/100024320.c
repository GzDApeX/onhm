// ==== HandleObjectVisibleToMC @ 100024320 ====

/* CGameSession::HandleObjectVisibleToMC(INetPacket&) */

CGameSession * __thiscall
CGameSession::HandleObjectVisibleToMC(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  byte bVar2;
  undefined *puVar3;
  ulong uVar4;
  ulong unaff_x20;
  uint uVar5;
  uint uVar6;
  CGameSession CVar7;
  
  uVar1 = *(long *)(param_1 + 0x18) + 1;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    bVar2 = *(byte *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
    puVar3 = PTR_s_instance_100f7daa0;
    uVar5 = (uint)bVar2;
    if (uVar5 != 0) {
      uVar6 = 0;
      CVar7 = (CGameSession)0x0;
      do {
        uVar4 = *(ulong *)(param_1 + 0x18);
        uVar1 = uVar4 + 8;
        if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
          unaff_x20 = *(ulong *)(*(long *)(param_1 + 0x10) + uVar4);
          *(ulong *)(param_1 + 0x18) = uVar1;
          uVar4 = uVar1;
        }
        if (uVar4 + 1 <= *(ulong *)(param_1 + 0x28)) {
          CVar7 = *(CGameSession *)(*(long *)(param_1 + 0x10) + uVar4);
          *(ulong *)(param_1 + 0x18) = uVar4 + 1;
        }
        if (((unaff_x20 >> 0x20 == 0x40a) &&
            (this = (CGameSession *)ObjectServer::GetUnit(*(ObjectServer **)puVar3,unaff_x20),
            this != (CGameSession *)0x0)) && (CVar7 != this[0x6dd])) {
          this[0x6dd] = (CGameSession)((byte)CVar7 & 1);
        }
        uVar6 = uVar6 + 1;
      } while (uVar6 < uVar5);
    }
  }
  return this;
}

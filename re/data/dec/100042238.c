// ==== HandleServerConfiguration @ 100042238 ====

/* CGameSession::HandleServerConfiguration(INetPacket&) */

void __thiscall CGameSession::HandleServerConfiguration(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  ulong uVar3;
  ulong uVar4;
  byte bVar5;
  
  uVar3 = *(ulong *)(param_1 + 0x18);
  uVar4 = uVar3 + 1;
  uVar1 = *(ulong *)(param_1 + 0x28);
  if (uVar1 < uVar4) {
    bVar5 = 0;
    uVar2 = uVar4;
    uVar4 = uVar3;
  }
  else {
    bVar5 = *(byte *)(*(long *)(param_1 + 0x10) + uVar3);
    *(ulong *)(param_1 + 0x18) = uVar4;
    uVar2 = uVar3 + 2;
  }
  _s_cheatEnable = (_s_cheatEnable | bVar5) & 1;
  uVar3 = uVar2;
  if (uVar2 <= uVar1) {
    _g_bIsShowBtnTunnelSelect = *(undefined1 *)(*(long *)(param_1 + 0x10) + uVar4);
    *(ulong *)(param_1 + 0x18) = uVar2;
    uVar3 = uVar2 + 1;
    uVar4 = uVar2;
  }
  if (uVar3 <= uVar1) {
    _s_hasZoneLimit = *(undefined1 *)(*(long *)(param_1 + 0x10) + uVar4);
    *(ulong *)(param_1 + 0x18) = uVar3;
  }
  return;
}

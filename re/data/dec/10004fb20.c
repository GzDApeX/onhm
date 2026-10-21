// ==== HandleSellRespon @ 10004fb20 ====

/* CGameSession::HandleSellRespon(INetPacket&) */

void __thiscall CGameSession::HandleSellRespon(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  int iVar2;
  undefined4 uVar3;
  
  uVar1 = *(long *)(param_1 + 0x18) + 4;
  uVar3 = 0x2c;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    iVar2 = *(int *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar3 = 0x2c;
    if (iVar2 != 0x6000) {
      uVar3 = 0x2d;
    }
  }
  SfxUI::Play2DSfx(uVar3,0,0);
  return;
}

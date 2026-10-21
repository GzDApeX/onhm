// ==== HandleLocalModelPhyMD5 @ 100042530 ====

/* CGameSession::HandleLocalModelPhyMD5(INetPacket&) */

void __thiscall CGameSession::HandleLocalModelPhyMD5(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  
  uVar1 = *(long *)(param_1 + 0x18) + 1;
  if (*(ulong *)(param_1 + 0x28) < uVar1) {
    _bModelPhyGood = 1;
  }
  else {
    _bModelPhyGood = *(undefined1 *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  _b_DataFull = _bModelPhyGood;
  this[0x651] = (CGameSession)0x0;
  return;
}

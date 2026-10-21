// ==== HandleOpenNewDungeon @ 100029ea8 ====

/* CGameSession::HandleOpenNewDungeon(INetPacket&) */

void __thiscall CGameSession::HandleOpenNewDungeon(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  
  uVar1 = *(long *)(param_1 + 0x18) + 1;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    CRandDungeon::s_bIsShowNewDungeon =
         *(undefined1 *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  return;
}

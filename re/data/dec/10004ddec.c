// ==== HandleLootRollStart @ 10004ddec ====

/* CGameSession::HandleLootRollStart(INetPacket&) */

void __thiscall CGameSession::HandleLootRollStart(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  long lVar2;
  ulong uVar3;
  ulonglong unaff_x19;
  Item aIStack_130 [256];
  
  if (*(long *)(this + 0x5c0) != 0) {
    uVar3 = *(ulong *)(param_1 + 0x18);
    uVar1 = uVar3 + 8;
    if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
      unaff_x19 = *(ulonglong *)(*(long *)(param_1 + 0x10) + uVar3);
      *(ulong *)(param_1 + 0x18) = uVar1;
      uVar3 = uVar1;
    }
    if (uVar3 + 4 <= *(ulong *)(param_1 + 0x28)) {
      *(ulong *)(param_1 + 0x18) = uVar3 + 4;
    }
    Item::Item(aIStack_130);
    if (*(long *)(param_1 + 0x18) + 8U <= *(ulong *)(param_1 + 0x28)) {
      *(ulong *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 8U;
    }
    Item::LoadFromCreatePacket((INetPacket *)aIStack_130);
    lVar2 = *(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178);
    if (((lVar2 != 0) && ((*(byte *)(lVar2 + 0x7fc) & 1) != 0)) &&
       (*(DlgLootDice **)(lVar2 + 0x2e0) != (DlgLootDice *)0x0)) {
      DlgLootDice::SetItem(*(DlgLootDice **)(lVar2 + 0x2e0),unaff_x19,aIStack_130);
    }
    Item::~Item(aIStack_130);
  }
  return;
}

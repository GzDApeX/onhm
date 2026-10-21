// ==== HandleTargetPlayerDetail @ 100060fb4 ====

/* CGameSession::HandleTargetPlayerDetail(INetPacket&) */

CGameSession * __thiscall
CGameSession::HandleTargetPlayerDetail(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  DlgWatching *this_00;
  int iVar3;
  CharacterAttribute aCStack_258 [296];
  Item aIStack_130 [32];
  int local_110;
  
  uVar1 = *(ulong *)(param_1 + 0x18) + 8;
  uVar2 = *(ulong *)(param_1 + 0x18);
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar2 = uVar1;
  }
  if (*(ulong *)(param_1 + 0x28) < uVar2 + 4) {
    iVar3 = 0;
  }
  else {
    iVar3 = *(int *)(*(long *)(param_1 + 0x10) + uVar2);
    *(ulong *)(param_1 + 0x18) = uVar2 + 4;
  }
  if ((*(long *)PTR_s_instance_100f7db78 != 0) &&
     (this_00 = *(DlgWatching **)(*(long *)PTR_s_instance_100f7db78 + 0x530),
     this_00 != (DlgWatching *)0x0)) {
    DlgWatching::ResetWatchingItems(this_00);
    Item::Item(aIStack_130);
    for (; iVar3 != 0; iVar3 = iVar3 + -1) {
      if (*(long *)(param_1 + 0x18) + 8U <= *(ulong *)(param_1 + 0x28)) {
        *(ulong *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 8U;
      }
      Item::LoadFromCreatePacket((INetPacket *)aIStack_130);
      DlgWatching::SetWatchingPlayerItem(this_00,aIStack_130,local_110);
    }
    CharacterAttribute::read(aCStack_258,param_1);
    DlgWatching::SetWatchingPlayerCharacterAttribute(this_00,aCStack_258);
    (**(code **)(*(long *)this_00 + 0x88))(this_00,1,1);
    this = (CGameSession *)Item::~Item(aIStack_130);
  }
  return this;
}

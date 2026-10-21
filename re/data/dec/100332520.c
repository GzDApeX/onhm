// ==== _SendEmbed @ 100332520 ====

/* CGemEmbed::_SendEmbed() */

void __thiscall CGemEmbed::_SendEmbed(CGemEmbed *this)

{
  int iVar1;
  long lVar2;
  long lVar3;
  Item *this_00;
  
  lVar2 = _GetItemInBag(this,*(int *)(this + 0x1c0));
  if (((lVar2 != 0) && (*(uint *)(this + 0x1e4) < 3)) &&
     (*(int *)(lVar2 + (ulong)*(uint *)(this + 0x1e4) * 4 + 0xac) == 0)) {
    lVar3 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    if (((*(uint *)(this + 0x1e0) < 0x1d1) &&
        (this_00 = *(Item **)(*(long *)(lVar3 + 0x8900) + (ulong)*(uint *)(this + 0x1e0) * 8 + 0x70)
        , this_00 != (Item *)0x0)) &&
       (iVar1 = *(int *)(lVar2 + (ulong)*(uint *)(this + 0x1e4) * 4 + 0xb8),
       lVar2 = Item::GetProto(this_00), iVar1 == *(int *)(lVar2 + 0x20c))) {
      CGameSession::SendEmbedItemGem
                (*(CGameSession **)PTR_s_instance_100f7da70,*(uint *)(this + 0x1c0),
                 *(int *)(this + 0x1e4) + 1,*(uint *)(this + 0x1e0));
      return;
    }
  }
  _Reset(this);
  return;
}

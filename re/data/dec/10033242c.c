// ==== _SendRemoveGem @ 10033242c ====

/* CGemEmbed::_SendRemoveGem() */

void __thiscall CGemEmbed::_SendRemoveGem(CGemEmbed *this)

{
  uint uVar1;
  long lVar2;
  uint uVar3;
  
  lVar2 = _GetItemInBag(this,*(int *)(this + 0x1c0));
  if (((lVar2 != 0) && (*(uint *)(this + 0x1e4) < 3)) &&
     (1 < *(uint *)(lVar2 + (ulong)*(uint *)(this + 0x1e4) * 4 + 0xac))) {
    lVar2 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    uVar1 = ItemStorage::GetItemCount(*(ItemStorage **)(lVar2 + 0x8900),0x275f,false);
    if ((*(uint *)(this + 0x1e4) < 3) &&
       (*(Item **)(this + (ulong)*(uint *)(this + 0x1e4) * 8 + 0x1c8) != (Item *)0x0)) {
      lVar2 = Item::GetProto(*(Item **)(this + (ulong)*(uint *)(this + 0x1e4) * 8 + 0x1c8));
      if (*(int *)(lVar2 + 0x208) - 8U < 0xfffffff9) {
        uVar3 = 1;
      }
      else {
        uVar3 = *(uint *)(&DAT_100d144b4 + (ulong)(*(int *)(lVar2 + 0x208) - 1) * 4);
      }
      if (uVar1 < uVar3) goto LAB_1003324d0;
    }
    else if (uVar1 == 0) goto LAB_1003324d0;
    CGameSession::SendRemoveItemGem
              (*(CGameSession **)PTR_s_instance_100f7da70,*(uint *)(this + 0x1c0),
               *(int *)(this + 0x1e4) + 1);
    return;
  }
LAB_1003324d0:
  _Reset(this);
  return;
}

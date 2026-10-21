// ==== _SendUnlockSlot @ 100332334 ====

/* CGemEmbed::_SendUnlockSlot() */

void __thiscall CGemEmbed::_SendUnlockSlot(CGemEmbed *this)

{
  int iVar1;
  CGemEmbed *this_00;
  long lVar2;
  Hero *pHVar3;
  uint uVar4;
  int iVar5;
  
  this_00 = (CGemEmbed *)_GetItemInBag(this,*(int *)(this + 0x1c0));
  if (((this_00 != (CGemEmbed *)0x0) && (*(uint *)(this + 0x1e4) < 3)) &&
     (*(int *)(this_00 + (ulong)*(uint *)(this + 0x1e4) * 4 + 0xac) == 1)) {
    lVar2 = _GetItemInBag(this_00,*(int *)(this + 0x1c0));
    if (lVar2 == 0) {
      iVar5 = 1;
    }
    else {
      uVar4 = (uint)(*(int *)(lVar2 + 0xac) != 1);
      if (*(int *)(lVar2 + 0xb0) != 1) {
        uVar4 = uVar4 + 1;
      }
      if (*(int *)(lVar2 + 0xb4) != 1) {
        uVar4 = uVar4 + 1;
      }
      iVar5 = *(int *)(&DAT_100d144a8 + (ulong)uVar4 * 4);
      if (uVar4 == 0) {
        pHVar3 = (Hero *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
        iVar1 = Hero::GetMoney(pHVar3,0);
        if (iVar1 - iVar5 < 0) goto LAB_1003323c8;
        goto LAB_100332408;
      }
    }
    lVar2 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    iVar1 = ItemStorage::GetItemCount(*(ItemStorage **)(lVar2 + 0x8900),0x275e,false);
    if (-1 < iVar1 - iVar5) {
LAB_100332408:
      CGameSession::SendUnlockItemSock
                (*(CGameSession **)PTR_s_instance_100f7da70,*(uint *)(this + 0x1c0),
                 *(int *)(this + 0x1e4) + 1);
      return;
    }
  }
LAB_1003323c8:
  _Reset(this);
  return;
}

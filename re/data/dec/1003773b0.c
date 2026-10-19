// ==== UpdateBagItems @ 1003773b0 ====

/* CPageAuction::UpdateBagItems() */

void __thiscall CPageAuction::UpdateBagItems(CPageAuction *this)

{
  undefined *puVar1;
  long lVar2;
  long lVar3;
  
  puVar1 = PTR_s_instance_100f7dbe0;
  lVar2 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (lVar2 != 0) {
    lVar2 = ObjectMgr::GetHero(*(ObjectMgr **)puVar1);
    lVar2 = *(long *)(lVar2 + 0x8900);
    if (lVar2 != 0) {
      lVar3 = 0;
      do {
        BaseBag::SetItemData
                  (*(BaseBag **)(this + 0x3c0),lVar3,*(undefined8 *)(lVar2 + 0x118 + lVar3 * 8),1);
        lVar3 = lVar3 + 1;
      } while (lVar3 != 0x78);
      BaseBag::UpdateItem(*(BaseBag **)(this + 0x3c0));
      return;
    }
  }
  return;
}

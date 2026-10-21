// ==== IsMountSkilled @ 10011d1d4 ====

/* Item::IsMountSkilled() */

undefined8 __thiscall Item::IsMountSkilled(Item *this)

{
  CTableCache *pCVar1;
  undefined8 uVar2;
  
  pCVar1 = DatabaseMgr::GetTable<ItemPrototype>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
  uVar2 = (**(code **)(*(long *)pCVar1 + 0x18))(pCVar1,*(undefined4 *)(this + 0x24),&_s_itemProto);
  if ((int)uVar2 != 0) {
    if ((*(int *)(this + 0x2c) == 0xe) && (*(int *)(this + 0x30) == 1)) {
      uVar2 = 1;
    }
    else {
      uVar2 = 0;
    }
  }
  return uVar2;
}

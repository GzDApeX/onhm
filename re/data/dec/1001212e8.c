// ==== CreateItemByPacket @ 1001212e8 ====

/* ItemStorage::CreateItemByPacket(INetPacket&) */

Item * __thiscall ItemStorage::CreateItemByPacket(ItemStorage *this,INetPacket *param_1)

{
  Item *this_00;
  long lVar1;
  Hero *pHVar2;
  
  this_00 = operator_new(0x100);
  Item::Item(this_00);
  (**(code **)(*(long *)this_00 + 0x18))(this_00,param_1);
  lVar1 = Item::GetProto(this_00);
  if (lVar1 == 0) {
    (**(code **)(*(long *)this_00 + 8))(this_00);
    this_00 = (Item *)0x0;
  }
  else {
    lVar1 = Item::GetProto(this_00);
    if (*(int *)(lVar1 + 0xe8) != 0) {
      pHVar2 = *(Hero **)(this + 8);
      lVar1 = Item::GetProto(this_00);
      Hero::LoadSpellProto(pHVar2,*(uint *)(lVar1 + 0xe8));
    }
    lVar1 = Item::GetProto(this_00);
    if (*(int *)(lVar1 + 0x100) != 0) {
      pHVar2 = *(Hero **)(this + 8);
      lVar1 = Item::GetProto(this_00);
      Hero::LoadSpellProto(pHVar2,*(uint *)(lVar1 + 0x100));
    }
  }
  return this_00;
}

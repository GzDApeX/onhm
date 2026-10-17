// ==== GetEquipSlotByType @ 100121020 ====

/* ItemStorage::GetEquipSlotByType(unsigned int, int&, int&) */

void __thiscall
ItemStorage::GetEquipSlotByType(ItemStorage *this,uint param_1,int *param_2,int *param_3)

{
  int iVar1;
  
  iVar1 = -1;
  *param_3 = -1;
  switch(param_1) {
  case 1:
    *param_2 = 0;
    return;
  case 2:
    *param_2 = 1;
    return;
  case 3:
    *param_2 = 2;
    return;
  case 4:
    *param_2 = 3;
    return;
  case 5:
  case 0x11:
    *param_2 = 4;
    return;
  case 6:
    *param_2 = 5;
    return;
  case 7:
    *param_2 = 6;
    return;
  case 8:
    *param_2 = 7;
    return;
  case 9:
    *param_2 = 8;
    *param_3 = 9;
    return;
  case 10:
    *param_2 = 10;
    *param_3 = 0xb;
    return;
  case 0xb:
    *param_2 = 0xd;
    *param_3 = 0xe;
    return;
  case 0xc:
  case 0x13:
    *param_2 = 0xe;
    return;
  case 0xd:
  case 0x15:
    *param_2 = 0xf;
    return;
  case 0xe:
    *param_2 = 0xc;
    return;
  case 0xf:
  case 0x12:
    *param_2 = 0xd;
    return;
  case 0x17:
    *param_2 = 0x10;
    return;
  case 0x18:
    *param_2 = 0x11;
    return;
  case 0x19:
    *param_2 = 0x12;
    return;
  case 0x1a:
    iVar1 = 0x13;
  }
  *param_2 = iVar1;
  return;
}



// ==== GetValidEquipSlotByType @ 100121144 ====

/* ItemStorage::GetValidEquipSlotByType(unsigned int) */

int __thiscall ItemStorage::GetValidEquipSlotByType(ItemStorage *this,uint param_1)

{
  int iVar1;
  long lVar2;
  
  iVar1 = 0;
  switch(param_1) {
  case 1:
    break;
  case 2:
    iVar1 = 1;
    break;
  case 3:
    iVar1 = 2;
    break;
  case 4:
    iVar1 = 3;
    break;
  case 5:
  case 0x11:
    iVar1 = 4;
    break;
  case 6:
    iVar1 = 5;
    break;
  case 7:
    iVar1 = 6;
    break;
  case 8:
    iVar1 = 7;
    break;
  case 9:
    iVar1 = 8;
    if (*(long *)(this + 0xb0) == 0) {
      return 8;
    }
    lVar2 = *(long *)(this + 0xb8);
    goto LAB_100121238;
  case 10:
    iVar1 = 10;
    if (*(long *)(this + 0xc0) == 0) {
      return 10;
    }
    lVar2 = *(long *)(this + 200);
LAB_100121238:
    if (lVar2 == 0) {
      iVar1 = iVar1 + 1;
    }
    break;
  case 0xb:
    if ((*(Item **)(this + 0xd8) != (Item *)0x0) &&
       (lVar2 = Item::GetProto(*(Item **)(this + 0xd8)), lVar2 != 0)) {
      Item::GetProto(*(Item **)(this + 0xd8));
    }
  case 0xf:
  case 0x12:
    iVar1 = 0xd;
    break;
  case 0xc:
  case 0x13:
    iVar1 = 0xe;
    break;
  case 0xd:
  case 0x15:
    iVar1 = 0xf;
    break;
  case 0xe:
    iVar1 = 0xc;
    break;
  default:
    iVar1 = -1;
    break;
  case 0x17:
    iVar1 = 0x10;
    break;
  case 0x18:
    iVar1 = 0x11;
    break;
  case 0x19:
    iVar1 = 0x12;
    break;
  case 0x1a:
    iVar1 = 0x13;
  }
  return iVar1;
}



// ==== CanEquip @ 10011cdf8 ====

/* Item::CanEquip() */

bool __thiscall Item::CanEquip(Item *this)

{
  return *(int *)(this + 0x2c) - 2U < 3;
}



// ==== IsEquipSlot @ 100120ae8 ====

/* ItemStorage::IsEquipSlot(int) */

bool __thiscall ItemStorage::IsEquipSlot(ItemStorage *this,int param_1)

{
  return (uint)param_1 < 0x14;
}




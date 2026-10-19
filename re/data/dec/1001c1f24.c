// ==== CAuctionCategory @ 1001c1f24 ====

/* AUCTION::CAuctionCategory::CAuctionCategory() */

void __thiscall AUCTION::CAuctionCategory::CAuctionCategory(CAuctionCategory *this)

{
  *(code **)this = Handler_All;
  *(undefined8 *)(this + 8) = 0;
  *(code **)(this + 0x10) = Handler_Weapon_S;
  *(undefined8 *)(this + 0x18) = 0;
  *(code **)(this + 0x20) = Handler_Weapon_D;
  *(undefined8 *)(this + 0x28) = 0;
  *(code **)(this + 0x30) = Handler_Weapon_R;
  *(undefined8 *)(this + 0x38) = 0;
  *(code **)(this + 0x40) = Handler_Arm_Cloth;
  *(undefined8 *)(this + 0x48) = 0;
  *(code **)(this + 0x50) = Handler_Arm_Leather;
  *(undefined8 *)(this + 0x58) = 0;
  *(code **)(this + 0x60) = Handler_Arm_Metal;
  *(undefined8 *)(this + 0x68) = 0;
  *(code **)(this + 0x70) = Handler_Other_Equipments;
  *(undefined8 *)(this + 0x78) = 0;
  *(code **)(this + 0x80) = Handler_Consumable;
  *(undefined8 *)(this + 0x88) = 0;
  *(code **)(this + 0x90) = Handler_Material;
  *(undefined8 *)(this + 0x98) = 0;
  *(code **)(this + 0xa0) = Handler_Formula;
  *(undefined8 *)(this + 0xa8) = 0;
  *(code **)(this + 0xb0) = Handler_Gems;
  *(undefined8 *)(this + 0xb8) = 0;
  return;
}

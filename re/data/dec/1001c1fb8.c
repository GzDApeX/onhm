// ==== DlgAuction @ 1001c1fb8 ====

/* DlgAuction::DlgAuction(BaseMenu*, char const*, DlgBase*) */

void __thiscall
DlgAuction::DlgAuction(DlgAuction *this,BaseMenu *param_1,char *param_2,DlgBase *param_3)

{
  undefined8 *puVar1;
  
  puVar1 = (undefined8 *)DlgBase::DlgBase((DlgBase *)this,param_1,param_2,param_3);
  *puVar1 = &PTR_ShowEffectFinish_100e7d980;
  *(undefined2 *)((long)puVar1 + 0x2d4) = 0;
  puVar1[0x5b] = 0;
  puVar1[0x4c] = 0;
  puVar1[0x4b] = 0;
  puVar1[0x4e] = 0;
  puVar1[0x4d] = 0;
  puVar1[0x50] = 0;
  puVar1[0x4f] = 0;
  puVar1[0x52] = 0;
  puVar1[0x51] = 0;
  puVar1[0x54] = 0;
  puVar1[0x53] = 0;
  puVar1[0x56] = 0;
  puVar1[0x55] = 0;
  puVar1[0x58] = 0;
  puVar1[0x57] = 0;
  *(undefined4 *)(puVar1 + 0x5c) = 0xffffffff;
  puVar1[0x59] = 0;
  puVar1[0x5d] = AUCTION::CAuctionCategory::Handler_All;
  puVar1[0x5e] = 0;
  puVar1[0x5f] = AUCTION::CAuctionCategory::Handler_Weapon_S;
  puVar1[0x60] = 0;
  puVar1[0x61] = AUCTION::CAuctionCategory::Handler_Weapon_D;
  puVar1[0x62] = 0;
  puVar1[99] = AUCTION::CAuctionCategory::Handler_Weapon_R;
  puVar1[100] = 0;
  puVar1[0x65] = AUCTION::CAuctionCategory::Handler_Arm_Cloth;
  puVar1[0x66] = 0;
  puVar1[0x67] = AUCTION::CAuctionCategory::Handler_Arm_Leather;
  puVar1[0x68] = 0;
  puVar1[0x69] = AUCTION::CAuctionCategory::Handler_Arm_Metal;
  puVar1[0x6a] = 0;
  puVar1[0x6b] = AUCTION::CAuctionCategory::Handler_Other_Equipments;
  puVar1[0x6c] = 0;
  puVar1[0x6d] = AUCTION::CAuctionCategory::Handler_Consumable;
  puVar1[0x6e] = 0;
  puVar1[0x6f] = AUCTION::CAuctionCategory::Handler_Material;
  puVar1[0x70] = 0;
  puVar1[0x71] = AUCTION::CAuctionCategory::Handler_Formula;
  puVar1[0x72] = 0;
  puVar1[0x73] = AUCTION::CAuctionCategory::Handler_Gems;
  puVar1[0x74] = 0;
  return;
}

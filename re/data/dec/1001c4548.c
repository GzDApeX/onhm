// ==== Handler_Weapon_R @ 1001c4548 ====

/* AUCTION::CAuctionCategory::Handler_Weapon_R(AUCTION::CAuctionCategory::CCategoryData&) */

undefined8 __thiscall
AUCTION::CAuctionCategory::Handler_Weapon_R(CAuctionCategory *this,CCategoryData *param_1)

{
  undefined4 uVar1;
  
  if ((*(int *)param_1 == 2) && (*(int *)(param_1 + 4) - 0x10U < 5)) {
    uVar1 = *(undefined4 *)(&DAT_100d12124 + (ulong)(*(int *)(param_1 + 4) - 0x10U) * 4);
    *(undefined4 *)(param_1 + 0xc) = 3;
    *(undefined4 *)(param_1 + 0x10) = uVar1;
    return 1;
  }
  return 0;
}

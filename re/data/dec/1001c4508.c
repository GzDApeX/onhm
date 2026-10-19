// ==== Handler_Weapon_D @ 1001c4508 ====

/* AUCTION::CAuctionCategory::Handler_Weapon_D(AUCTION::CAuctionCategory::CCategoryData&) */

undefined8 __thiscall
AUCTION::CAuctionCategory::Handler_Weapon_D(CAuctionCategory *this,CCategoryData *param_1)

{
  undefined4 uVar1;
  
  if ((*(int *)param_1 == 2) && (*(int *)(param_1 + 4) - 8U < 6)) {
    uVar1 = *(undefined4 *)(&DAT_100d1210c + (ulong)(*(int *)(param_1 + 4) - 8U) * 4);
    *(undefined4 *)(param_1 + 0xc) = 2;
    *(undefined4 *)(param_1 + 0x10) = uVar1;
    return 1;
  }
  return 0;
}

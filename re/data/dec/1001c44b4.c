// ==== Handler_Weapon_S @ 1001c44b4 ====

/* AUCTION::CAuctionCategory::Handler_Weapon_S(AUCTION::CAuctionCategory::CCategoryData&) */

undefined8 __thiscall
AUCTION::CAuctionCategory::Handler_Weapon_S(CAuctionCategory *this,CCategoryData *param_1)

{
  undefined4 uVar1;
  
  if (*(int *)param_1 == 4) {
    if (*(int *)(param_1 + 4) != 6) {
      return 0;
    }
    uVar1 = 5;
  }
  else {
    if ((*(int *)param_1 != 2) || (6 < *(uint *)(param_1 + 4))) {
      return 0;
    }
    uVar1 = *(undefined4 *)(&DAT_100d120f0 + (ulong)*(uint *)(param_1 + 4) * 4);
  }
  *(undefined4 *)(param_1 + 0xc) = 1;
  *(undefined4 *)(param_1 + 0x10) = uVar1;
  return 1;
}

// ==== Handler_Arm_Metal @ 1001c4620 ====

/* AUCTION::CAuctionCategory::Handler_Arm_Metal(AUCTION::CAuctionCategory::CCategoryData&) */

undefined8 __thiscall
AUCTION::CAuctionCategory::Handler_Arm_Metal(CAuctionCategory *this,CCategoryData *param_1)

{
  uint uVar1;
  
  if ((*(int *)param_1 == 4) && (*(int *)(param_1 + 4) - 3U < 2)) {
    *(undefined4 *)(param_1 + 0xc) = 6;
    uVar1 = *(int *)(param_1 + 8) - 1;
    if ((uVar1 < 8) && ((0xf5U >> (ulong)(uVar1 & 0x1f) & 1) != 0)) {
      *(undefined4 *)(param_1 + 0x10) = *(undefined4 *)(&DAT_100d12170 + (ulong)uVar1 * 4);
    }
    return 1;
  }
  return 0;
}

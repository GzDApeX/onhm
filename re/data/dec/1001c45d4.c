// ==== Handler_Arm_Leather @ 1001c45d4 ====

/* AUCTION::CAuctionCategory::Handler_Arm_Leather(AUCTION::CAuctionCategory::CCategoryData&) */

bool __thiscall
AUCTION::CAuctionCategory::Handler_Arm_Leather(CAuctionCategory *this,CCategoryData *param_1)

{
  uint uVar1;
  
  if (*(int *)param_1 == 4 && *(int *)(param_1 + 4) == 2) {
    *(undefined4 *)(param_1 + 0xc) = 5;
    uVar1 = *(int *)(param_1 + 8) - 1;
    if ((uVar1 < 8) && ((0xf5U >> (ulong)(uVar1 & 0x1f) & 1) != 0)) {
      *(undefined4 *)(param_1 + 0x10) = *(undefined4 *)(&DAT_100d12170 + (ulong)uVar1 * 4);
    }
  }
  return *(int *)param_1 == 4 && *(int *)(param_1 + 4) == 2;
}

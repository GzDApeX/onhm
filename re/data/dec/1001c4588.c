// ==== Handler_Arm_Cloth @ 1001c4588 ====

/* AUCTION::CAuctionCategory::Handler_Arm_Cloth(AUCTION::CAuctionCategory::CCategoryData&) */

bool __thiscall
AUCTION::CAuctionCategory::Handler_Arm_Cloth(CAuctionCategory *this,CCategoryData *param_1)

{
  uint uVar1;
  
  if (*(int *)param_1 == 4 && *(int *)(param_1 + 4) == 1) {
    *(undefined4 *)(param_1 + 0xc) = 4;
    uVar1 = *(int *)(param_1 + 8) - 1;
    if ((uVar1 < 0xe) && ((0x20f5U >> (ulong)(uVar1 & 0x1f) & 1) != 0)) {
      *(undefined4 *)(param_1 + 0x10) = *(undefined4 *)(&DAT_100d12138 + (ulong)uVar1 * 4);
    }
  }
  return *(int *)param_1 == 4 && *(int *)(param_1 + 4) == 1;
}

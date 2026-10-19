// ==== Handler_Formula @ 1001c47e8 ====

/* AUCTION::CAuctionCategory::Handler_Formula(AUCTION::CAuctionCategory::CCategoryData&) */

bool __thiscall
AUCTION::CAuctionCategory::Handler_Formula(CAuctionCategory *this,CCategoryData *param_1)

{
  uint uVar1;
  
  if (*(int *)param_1 == 7) {
    *(undefined4 *)(param_1 + 0xc) = 10;
    uVar1 = *(int *)(param_1 + 4) - 1;
    if ((uVar1 < 10) && ((0x21bU >> (ulong)(uVar1 & 0x1f) & 1) != 0)) {
      *(undefined4 *)(param_1 + 0x10) = *(undefined4 *)(&DAT_100d121e4 + (ulong)uVar1 * 4);
    }
  }
  return *(int *)param_1 == 7;
}

// ==== Handler_Gems @ 1001c4834 ====

/* AUCTION::CAuctionCategory::Handler_Gems(AUCTION::CAuctionCategory::CCategoryData&) */

bool __thiscall
AUCTION::CAuctionCategory::Handler_Gems(CAuctionCategory *this,CCategoryData *param_1)

{
  if (*(int *)param_1 == 3) {
    *(undefined4 *)(param_1 + 0xc) = 0xb;
    if (*(uint *)(param_1 + 4) < 3) {
      *(uint *)(param_1 + 0x10) = *(uint *)(param_1 + 4) + 1;
    }
  }
  return *(int *)param_1 == 3;
}

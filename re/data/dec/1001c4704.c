// ==== Handler_Consumable @ 1001c4704 ====

/* AUCTION::CAuctionCategory::Handler_Consumable(AUCTION::CAuctionCategory::CCategoryData&) */

undefined8 __thiscall
AUCTION::CAuctionCategory::Handler_Consumable(CAuctionCategory *this,CCategoryData *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  
  if (*(int *)param_1 == 0xc) {
    if (*(int *)(param_1 + 4) != 2) {
      return 0;
    }
    *(undefined4 *)(param_1 + 0xc) = 8;
    uVar2 = 6;
  }
  else {
    if (*(int *)param_1 != 0) {
      return 0;
    }
    *(undefined4 *)(param_1 + 0xc) = 8;
    uVar1 = *(int *)(param_1 + 4) - 1;
    if (8 < uVar1) {
      return 1;
    }
    if ((0x19fU >> (ulong)(uVar1 & 0x1f) & 1) == 0) {
      return 1;
    }
    uVar2 = *(undefined4 *)(&DAT_100d12190 + (ulong)uVar1 * 4);
  }
  *(undefined4 *)(param_1 + 0x10) = uVar2;
  return 1;
}

// ==== Handler_Material @ 1001c4778 ====

/* AUCTION::CAuctionCategory::Handler_Material(AUCTION::CAuctionCategory::CCategoryData&) */

undefined8 __thiscall
AUCTION::CAuctionCategory::Handler_Material(CAuctionCategory *this,CCategoryData *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  
  if (*(int *)param_1 == 0xc) {
    if (*(int *)(param_1 + 4) != 0) {
      return 0;
    }
    *(undefined4 *)(param_1 + 0xc) = 9;
    uVar2 = 4;
  }
  else {
    if (*(int *)param_1 != 6) {
      return 0;
    }
    *(undefined4 *)(param_1 + 0xc) = 9;
    uVar1 = *(uint *)(param_1 + 4);
    if (0xb < uVar1) {
      return 1;
    }
    if ((0x8e1U >> (ulong)(uVar1 & 0x1f) & 1) == 0) {
      return 1;
    }
    uVar2 = *(undefined4 *)(&DAT_100d121b4 + (ulong)uVar1 * 4);
  }
  *(undefined4 *)(param_1 + 0x10) = uVar2;
  return 1;
}

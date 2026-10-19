// ==== Handler_Other_Equipments @ 1001c4680 ====

/* AUCTION::CAuctionCategory::Handler_Other_Equipments(AUCTION::CAuctionCategory::CCategoryData&) */

undefined8 __thiscall
AUCTION::CAuctionCategory::Handler_Other_Equipments(CAuctionCategory *this,CCategoryData *param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  if ((*(int *)param_1 == 4) && (*(int *)(param_1 + 4) == 5 || *(int *)(param_1 + 4) == 0)) {
    *(undefined4 *)(param_1 + 0xc) = 7;
    iVar1 = *(int *)(param_1 + 8);
    uVar2 = 1;
    if (iVar1 < 10) {
      if (iVar1 == 2) {
        uVar2 = 2;
      }
      else if (iVar1 != 9) {
        return 1;
      }
    }
    else if (iVar1 == 10) {
      uVar2 = 3;
    }
    else {
      if (iVar1 != 0x13) {
        return 1;
      }
      uVar2 = 4;
    }
    *(undefined4 *)(param_1 + 0x10) = uVar2;
    return 1;
  }
  return 0;
}

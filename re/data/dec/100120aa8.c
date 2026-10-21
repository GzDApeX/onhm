// ==== IsBagSlot @ 100120aa8 ====

/* ItemStorage::IsBagSlot(int, int) */

bool __thiscall ItemStorage::IsBagSlot(ItemStorage *this,int param_1,int param_2)

{
  bool bVar1;
  
  if (param_2 == 1) {
    return param_1 - 0xf3U < 0x78;
  }
  if ((param_1 < 0x15) || ((bVar1 = true, 0x8c < (uint)param_1 && (0x77 < param_1 - 0xf3U)))) {
    bVar1 = false;
  }
  return bVar1;
}

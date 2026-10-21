// ==== FindFreeInventorySubSlot @ 100120dd0 ====

/* ItemStorage::FindFreeInventorySubSlot(unsigned int) */

ulong __thiscall ItemStorage::FindFreeInventorySubSlot(ItemStorage *this,uint param_1)

{
  ulong uVar1;
  ulong uVar2;
  int iVar3;
  uint uVar4;
  
  uVar4 = *(uint *)(&DAT_100d101bc + (ulong)param_1 * 4);
  uVar2 = (ulong)uVar4;
  iVar3 = *(int *)(this + (ulong)param_1 * 4 + 0xef8);
  if ((int)uVar4 < (int)(iVar3 + uVar4)) {
    if (uVar4 < 0x1d2) {
      uVar4 = 0x1d1;
    }
    do {
      uVar1 = (ulong)uVar4;
      if ((uVar4 == uVar2) || (uVar1 = uVar2, *(long *)(this + uVar2 * 8 + 0x70) == 0)) {
        return uVar1;
      }
      uVar2 = uVar2 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  return 0xffffffff;
}

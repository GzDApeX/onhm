// ==== FindFreeInventorySubSlot @ 100120cf4 ====

/* ItemStorage::FindFreeInventorySubSlot(ItemPrototype const*) */

ulong __thiscall ItemStorage::FindFreeInventorySubSlot(ItemStorage *this,ItemPrototype *param_1)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  ulong uVar5;
  ulong uVar6;
  
  if (param_1 != (ItemPrototype *)0x0) {
    iVar2 = ItemPrototype::GetSlotTag(param_1);
    uVar1 = *(uint *)(&DAT_100d101bc + (long)iVar2 * 4);
    uVar6 = (ulong)uVar1;
    iVar2 = ItemPrototype::GetSlotTag(param_1);
    iVar2 = *(int *)(&DAT_100d101bc + (long)iVar2 * 4);
    iVar3 = ItemPrototype::GetSlotTag(param_1);
    if ((int)uVar1 < *(int *)(this + (long)iVar3 * 4 + 0xef8) + iVar2) {
      uVar4 = uVar1;
      if (uVar1 < 0x1d2) {
        uVar4 = 0x1d1;
      }
      uVar5 = (ulong)uVar4;
      if (0x1d0 < uVar1) {
        return uVar5;
      }
      while( true ) {
        if (*(long *)(this + uVar6 * 8 + 0x70) == 0) {
          return uVar6;
        }
        uVar6 = uVar6 + 1;
        iVar2 = ItemPrototype::GetSlotTag(param_1);
        iVar2 = *(int *)(&DAT_100d101bc + (long)iVar2 * 4);
        iVar3 = ItemPrototype::GetSlotTag(param_1);
        if ((long)(*(int *)(this + (long)iVar3 * 4 + 0xef8) + iVar2) <= (long)uVar6) break;
        if (uVar5 == uVar6) {
          return uVar5;
        }
      }
    }
  }
  return 0xffffffff;
}

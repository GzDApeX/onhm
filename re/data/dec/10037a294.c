// ==== CanScroll @ 10037a294 ====

/* CPageAuctionList::CanScroll(gameswf::character*, int) */

bool CPageAuctionList::CanScroll(character *param_1,int param_2)

{
  bool bVar1;
  bool bVar2;
  ulong uVar3;
  long lVar4;
  ulong uVar5;
  
  lVar4 = *(long *)(param_1 + 0x630);
  if (*(long *)(param_1 + 0x638) == lVar4) {
    return false;
  }
  uVar3 = 0;
  uVar5 = 1;
  do {
    uVar3 = (**(code **)(**(long **)(lVar4 + uVar3 * 8) + 0x50))();
    bVar2 = (uint)param_2 == uVar3;
    if ((uint)param_2 == uVar3) {
      return bVar2;
    }
    lVar4 = *(long *)(param_1 + 0x630);
    bVar1 = uVar5 < (ulong)(*(long *)(param_1 + 0x638) - lVar4 >> 3);
    uVar3 = uVar5;
    uVar5 = (ulong)((int)uVar5 + 1);
  } while (bVar1);
  return bVar2;
}

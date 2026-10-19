// ==== _isBagFull @ 1001e2cac ====

/* ProductsGroup::_isBagFull() */

undefined8 ProductsGroup::_isBagFull(void)

{
  long lVar1;
  long lVar2;
  
  lVar1 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  lVar1 = *(long *)(lVar1 + 0x8900);
  if ((lVar1 != 0) && (*(uint *)(lVar1 + 0xef8) != 0)) {
    lVar2 = 0;
    do {
      if ((lVar2 == 0xde0) || (*(long *)(lVar1 + 0x118 + lVar2) == 0)) {
        return 0;
      }
      lVar2 = lVar2 + 8;
    } while ((ulong)*(uint *)(lVar1 + 0xef8) * 8 - lVar2 != 0);
  }
  return 1;
}

// ==== _isExhaustMaterial @ 1001e52a8 ====

/* ProductsGroup::_isExhaustMaterial() */

undefined1 __thiscall ProductsGroup::_isExhaustMaterial(ProductsGroup *this)

{
  int iVar1;
  uint uVar2;
  char cVar3;
  undefined *puVar4;
  long lVar5;
  uint uVar6;
  long lVar7;
  ulong uVar8;
  int iVar9;
  int iVar10;
  uint uVar11;
  long lVar12;
  ulong uVar13;
  
  puVar4 = PTR_s_instance_100f7dbe0;
  lVar7 = *(long *)(this + 0xf0);
  iVar1 = *(int *)(lVar7 + 0x10);
  if (-1 < iVar1) {
    cVar3 = *(char *)(lVar7 + 8);
    lVar5 = 0x30;
    if (cVar3 == '\0') {
      lVar5 = 0x60;
    }
    uVar6 = *(uint *)(lVar7 + 0xc);
    if (uVar6 == 0) {
      lVar5 = 0x18;
      if (cVar3 == '\0') {
        lVar5 = 0x48;
      }
      lVar12 = *(long *)(lVar7 + lVar5);
      iVar9 = (int)((ulong)(((long *)(lVar7 + lVar5))[1] - lVar12) >> 3);
      if (iVar9 <= iVar1) {
        return 0;
      }
      iVar10 = 0;
    }
    else {
      if ((int)uVar6 < 1) {
        return 0;
      }
      lVar12 = *(long *)(lVar7 + lVar5);
      if ((int)((ulong)(((long *)(lVar7 + lVar5))[1] - lVar12) >> 3) < (int)uVar6) {
        return 0;
      }
      lVar12 = lVar12 + (ulong)uVar6 * 8;
      if (*(int *)(lVar12 + -4) <= iVar1) {
        return 0;
      }
      iVar10 = *(int *)(lVar12 + -8);
      if (iVar10 < 0) {
        return 0;
      }
      lVar5 = 0x18;
      if (cVar3 == '\0') {
        lVar5 = 0x48;
      }
      lVar12 = *(long *)(lVar7 + lVar5);
      iVar9 = (int)((ulong)(((long *)(lVar7 + lVar5))[1] - lVar12) >> 3);
    }
    if (((iVar10 + iVar1 < iVar9) &&
        (lVar7 = *(long *)(lVar12 + (ulong)(uint)(iVar10 + iVar1) * 8), lVar7 != 0)) &&
       (lVar5 = *(long *)(lVar7 + 0x10), *(long *)(lVar7 + 0x18) != lVar5)) {
      uVar13 = 0;
      while( true ) {
        iVar1 = *(int *)(lVar5 + uVar13 * 0xc);
        lVar5 = ObjectMgr::GetHero(*(ObjectMgr **)puVar4);
        lVar5 = *(long *)(lVar5 + 0x8900);
        if ((lVar5 == 0) || (uVar8 = (ulong)*(uint *)(lVar5 + 0xef8), *(uint *)(lVar5 + 0xef8) == 0)
           ) {
          uVar6 = 0;
        }
        else {
          uVar6 = 0;
          uVar11 = 0x15;
          do {
            if (((uVar11 < 0x1d1) &&
                (lVar12 = *(long *)(lVar5 + 0x70 + (ulong)uVar11 * 8), lVar12 != 0)) &&
               (*(int *)(lVar12 + 0x24) == iVar1)) {
              uVar2 = *(uint *)(*(long *)(lVar12 + 0x18) + 0xc);
              if (uVar2 < 2) {
                uVar2 = 1;
              }
              uVar6 = uVar2 + uVar6;
            }
            uVar11 = uVar11 + 1;
            uVar8 = uVar8 - 1;
          } while (uVar8 != 0);
        }
        lVar5 = *(long *)(lVar7 + 0x10);
        if (*(uint *)(lVar5 + uVar13 * 0xc + 4) <= uVar6) break;
        uVar13 = (ulong)((int)uVar13 + 1);
        uVar8 = (*(long *)(lVar7 + 0x18) - lVar5 >> 2) * -0x5555555555555555;
        if (uVar8 < uVar13 || uVar8 - uVar13 == 0) {
          return 0;
        }
      }
      return 1;
    }
  }
  return 0;
}

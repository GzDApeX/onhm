// ==== _updateNeedsScroNum @ 1001e2ee8 ====

/* ProductsGroup::_updateNeedsScroNum() */

void __thiscall ProductsGroup::_updateNeedsScroNum(ProductsGroup *this)

{
  long lVar1;
  int iVar2;
  uint uVar3;
  char cVar4;
  long *plVar5;
  long lVar6;
  long lVar7;
  int iVar8;
  int iVar9;
  
  lVar6 = *(long *)(this + 0xf0);
  iVar2 = *(int *)(lVar6 + 0x10);
  if (-1 < iVar2) {
    cVar4 = *(char *)(lVar6 + 8);
    lVar1 = 0x30;
    if (cVar4 == '\0') {
      lVar1 = 0x60;
    }
    uVar3 = *(uint *)(lVar6 + 0xc);
    if (uVar3 == 0) {
      lVar1 = 0x18;
      if (cVar4 == '\0') {
        lVar1 = 0x48;
      }
      lVar7 = *(long *)(lVar6 + lVar1);
      iVar8 = (int)((ulong)(((long *)(lVar6 + lVar1))[1] - lVar7) >> 3);
      if (iVar8 <= iVar2) goto LAB_1001e3000;
      iVar9 = 0;
    }
    else {
      if (((((int)uVar3 < 1) ||
           (lVar7 = *(long *)(lVar6 + lVar1),
           (int)((ulong)(((long *)(lVar6 + lVar1))[1] - lVar7) >> 3) < (int)uVar3)) ||
          (lVar7 = lVar7 + (ulong)uVar3 * 8, *(int *)(lVar7 + -4) <= iVar2)) ||
         (iVar9 = *(int *)(lVar7 + -8), iVar9 < 0)) goto LAB_1001e3000;
      lVar1 = 0x18;
      if (cVar4 == '\0') {
        lVar1 = 0x48;
      }
      lVar7 = *(long *)(lVar6 + lVar1);
      iVar8 = (int)((ulong)(((long *)(lVar6 + lVar1))[1] - lVar7) >> 3);
    }
    if ((iVar9 + iVar2 < iVar8) &&
       (lVar6 = *(long *)(lVar7 + (ulong)(uint)(iVar9 + iVar2) * 8), lVar6 != 0)) {
      iVar2 = (int)((ulong)(*(long *)(lVar6 + 0x18) - *(long *)(lVar6 + 0x10)) >> 2) * -0x55555555;
      if (iVar2 == 1) {
        *(undefined2 *)(this + 0x179) = 0x101;
        plVar5 = *(long **)(this + 0x118);
        lVar6 = plVar5[1];
        *(undefined1 *)(*plVar5 + 0x103) = 0;
        *(undefined1 *)(lVar6 + 0x103) = 1;
        lVar6 = plVar5[3];
        *(undefined1 *)(plVar5[2] + 0x103) = 0;
      }
      else {
        if (iVar2 != 2) goto LAB_1001e3000;
        *(undefined2 *)(this + 0x179) = 0x101;
        plVar5 = *(long **)(this + 0x118);
        lVar6 = plVar5[1];
        *(undefined1 *)(*plVar5 + 0x103) = 0;
        *(undefined1 *)(lVar6 + 0x103) = 1;
        lVar6 = plVar5[3];
        *(undefined1 *)(plVar5[2] + 0x103) = 1;
      }
      *(undefined1 *)(lVar6 + 0x103) = 0;
      ScrollFreeFade::SetVisible(*(ScrollFreeFade **)(this + 0xe8),false);
      return;
    }
  }
LAB_1001e3000:
  plVar5 = *(long **)(this + 0x118);
  lVar6 = plVar5[1];
  *(undefined1 *)(*plVar5 + 0x103) = 1;
  *(undefined1 *)(lVar6 + 0x103) = 1;
  lVar6 = plVar5[3];
  *(undefined1 *)(plVar5[2] + 0x103) = 1;
  *(undefined1 *)(lVar6 + 0x103) = 1;
  lVar6 = *(long *)(this + 0xe8);
  if (*(char *)(lVar6 + 0x1e) != '\0') {
    return;
  }
  *(undefined2 *)(lVar6 + 0x1e) = 1;
  *(undefined4 *)(lVar6 + 0x14) = 0;
  *(undefined4 *)(lVar6 + 0x18) = 0;
  return;
}

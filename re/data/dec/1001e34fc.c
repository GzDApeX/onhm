// ==== _endAnim @ 1001e34fc ====

/* ProductsGroup::_endAnim(bool) */

void __thiscall ProductsGroup::_endAnim(ProductsGroup *this,bool param_1)

{
  undefined2 *puVar1;
  uint uVar2;
  ulong uVar3;
  long lVar4;
  ulong uVar5;
  long lVar6;
  long lVar7;
  ulong uVar8;
  long *plVar9;
  undefined2 local_68 [4];
  int local_60;
  undefined2 *local_58;
  uint local_50;
  undefined2 local_48 [12];
  
  if (!param_1) {
    _resetAnim(this);
    *(undefined4 *)(this + 0x1c8) = 0xffffffff;
    *(undefined1 *)(*(long *)(this + 8) + 0x103) = 0;
    local_48[0] = 0;
    gameswf::as_value::set_double((as_value *)local_48,(double)*(float *)(this + 0x1b8));
    plVar9 = *(long **)(this + 8);
    local_68[0] = 1;
    gameswf::tu_string::resize((tu_string *)local_68,2);
    puVar1 = local_58;
    if (local_68[0]._0_1_ != (tu_string)0xff) {
      puVar1 = (undefined2 *)((ulong)local_68 | 1);
    }
    *(undefined1 *)(puVar1 + 1) = 0;
    *puVar1 = 0x795f;
    local_50 = local_50 & 0xfe000000 | 0xffffff;
    (**(code **)(*plVar9 + 0x38))(plVar9,local_68,local_48);
    if (local_68[0]._0_1_ == (tu_string)0xff) {
      gameswf::free_internal(local_58,(long)local_60);
    }
    gameswf::as_value::drop_refs((as_value *)local_48);
    goto LAB_1001e36d0;
  }
  uVar2 = *(uint *)(this + 0x1c8);
  uVar3 = (ulong)uVar2;
  if (0 < (int)uVar2) {
    lVar4 = *(long *)(this + 0x100);
    if (uVar2 == 1) {
      uVar5 = 0;
LAB_1001e3618:
      lVar6 = uVar3 - uVar5;
      plVar9 = (long *)(lVar4 + uVar5 * 8);
      do {
        *(undefined1 *)(*plVar9 + 0x103) = 0;
        lVar6 = lVar6 + -1;
        plVar9 = plVar9 + 1;
      } while (lVar6 != 0);
    }
    else {
      uVar5 = uVar3 & 0x7ffffffe;
      plVar9 = (long *)(lVar4 + 8);
      uVar8 = uVar5;
      do {
        lVar6 = *plVar9;
        *(undefined1 *)(plVar9[-1] + 0x103) = 0;
        *(undefined1 *)(lVar6 + 0x103) = 0;
        plVar9 = plVar9 + 2;
        uVar8 = uVar8 - 2;
      } while (uVar8 != 0);
      if (uVar5 != uVar3) goto LAB_1001e3618;
    }
    if (4 < uVar2) goto LAB_1001e36d0;
  }
  lVar6 = *(long *)(this + 0x100);
  lVar7 = (long)(int)(uVar2 + 2);
  uVar3 = 8 - (ulong)(uVar2 + 3);
  lVar4 = lVar7;
  if ((1 < uVar3) &&
     (uVar8 = 7 - (ulong)(uVar2 + 3), (uint)uVar8 <= -uVar2 - 4 && uVar8 >> 0x20 == 0)) {
    uVar5 = uVar3 & 0xfffffffffffffffe;
    lVar4 = uVar5 + lVar7;
    plVar9 = (long *)(lVar6 + lVar7 * 8 + 8);
    uVar8 = uVar5;
    do {
      lVar7 = *plVar9;
      *(undefined1 *)(plVar9[-1] + 0x103) = 0;
      *(undefined1 *)(lVar7 + 0x103) = 0;
      plVar9 = plVar9 + 2;
      uVar8 = uVar8 - 2;
    } while (uVar8 != 0);
    if (uVar3 == uVar5) goto LAB_1001e36d0;
  }
  plVar9 = (long *)(lVar6 + lVar4 * 8);
  do {
    lVar4 = lVar4 + 1;
    *(undefined1 *)(*plVar9 + 0x103) = 0;
    plVar9 = plVar9 + 1;
  } while ((int)lVar4 != 7);
LAB_1001e36d0:
  this[0x1c6] = (ProductsGroup)0x0;
  return;
}

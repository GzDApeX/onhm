// ==== _startAnim @ 1001e3074 ====

/* ProductsGroup::_startAnim(int) */

void __thiscall ProductsGroup::_startAnim(ProductsGroup *this,int param_1)

{
  undefined4 *puVar1;
  undefined8 *puVar2;
  long lVar3;
  long *plVar4;
  long lVar5;
  int iVar6;
  float fVar7;
  undefined2 local_68 [4];
  int local_60;
  undefined8 *local_58;
  uint local_50;
  undefined2 local_48 [12];
  
  if (param_1 == *(int *)(this + 0x1c8)) {
    plVar4 = *(long **)(this + 0x100);
    lVar3 = *plVar4;
    *(undefined1 *)(lVar3 + 0x103) = 1;
    *(undefined1 *)(plVar4[1] + 0x103) = 1;
    *(undefined1 *)(plVar4[2] + 0x103) = 1;
    *(undefined1 *)(plVar4[3] + 0x103) = 1;
    *(undefined1 *)(plVar4[4] + 0x103) = 1;
    *(undefined1 *)(plVar4[5] + 0x103) = 1;
    lVar5 = plVar4[6];
    *(undefined1 *)(lVar5 + 0x103) = 1;
    if (0.0 <= *(float *)(this + 0x134)) {
      *(undefined1 *)(lVar5 + 0x103) = 0;
    }
    else {
      *(undefined1 *)(lVar3 + 0x103) = 0;
    }
    puVar1 = (undefined4 *)(*(long *)(this + 0x1a0) + (long)param_1 * 4);
    *(undefined4 *)(this + 0x1d8) = *puVar1;
    if (param_1 < 6) {
      *(undefined4 *)(this + 0x1d0) = puVar1[1];
    }
    this[0x1c5] = (ProductsGroup)0x0;
    lVar3 = *(long *)(this + 0xe0);
    if ((*(byte *)(lVar3 + 0x1e) & 1) == 0) {
      *(undefined2 *)(lVar3 + 0x1e) = 1;
      *(undefined4 *)(lVar3 + 0x14) = 0;
      *(undefined4 *)(lVar3 + 0x18) = 0;
    }
    ScrollFreeFade::SetVisible(*(ScrollFreeFade **)(this + 0xe8),false);
  }
  else {
    _resetAnim(this);
    *(int *)(this + 0x1c8) = param_1;
    fVar7 = *(float *)(this + 0x134);
    *(float *)(this + 0x1d0) = *(float *)(*(long *)(this + 0x1a0) + 4) - fVar7;
    *(float *)(this + 0x1d8) = *(float *)(*(long *)(this + 0x1a0) + 0x18) - fVar7;
    local_48[0] = 0;
    gameswf::as_value::set_double((as_value *)local_48,(double)(*(float *)(this + 0x1b8) - fVar7));
    plVar4 = *(long **)(this + 8);
    local_68[0] = 1;
    gameswf::tu_string::resize((tu_string *)local_68,2);
    puVar2 = local_58;
    if (local_68[0]._0_1_ != (tu_string)0xff) {
      puVar2 = (undefined8 *)((ulong)local_68 | 1);
    }
    *(undefined1 *)((long)puVar2 + 2) = 0;
    *(undefined2 *)puVar2 = 0x795f;
    local_50 = local_50 & 0xfe000000 | 0xffffff;
    (**(code **)(*plVar4 + 0x38))(plVar4,local_68,local_48);
    if (local_68[0]._0_1_ == (tu_string)0xff) {
      gameswf::free_internal(local_58,(long)local_60);
    }
    _resetScroll(this,(ScrollParameters *)(this + 0x168),(vector *)(this + 0x118));
    *(undefined4 *)(this + 0x188) = 0;
    _updateMakeDetailText(this);
    _updateNeedScroText(this);
    lVar3 = *(long *)(this + 0xf0);
    if (*(uint *)(lVar3 + 0xc) == 0) {
      iVar6 = 0;
    }
    else {
      lVar5 = 0x30;
      if (*(char *)(lVar3 + 8) == '\0') {
        lVar5 = 0x60;
      }
      iVar6 = *(int *)(*(long *)(lVar3 + lVar5) + (ulong)*(uint *)(lVar3 + 0xc) * 8 + -8);
    }
    lVar5 = 0x18;
    if (*(char *)(lVar3 + 8) == '\0') {
      lVar5 = 0x48;
    }
    lVar3 = *(long *)(*(long *)(lVar3 + lVar5) + (ulong)(uint)(iVar6 + *(int *)(lVar3 + 0x10)) * 8);
    if (2 < (ulong)((*(long *)(lVar3 + 0x18) - *(long *)(lVar3 + 0x10) >> 2) * -0x5555555555555555))
    {
      this[0x17a] = (ProductsGroup)0x0;
    }
    *(undefined2 *)(this + 0x1c4) = 0x101;
    *(undefined1 *)(*(long *)(this + 8) + 0x103) = 1;
    gameswf::as_value::set_double((as_value *)local_48,DAT_100d11f50);
    plVar4 = *(long **)(this + 0x70);
    local_68[0] = 1;
    gameswf::tu_string::resize((tu_string *)local_68,7);
    puVar2 = local_58;
    if (local_68[0]._0_1_ != (tu_string)0xff) {
      puVar2 = (undefined8 *)((ulong)local_68 | 1);
    }
    *puVar2 = 0x7468676965685f;
    local_50 = local_50 & 0xfe000000 | 0xffffff;
    (**(code **)(*plVar4 + 0x38))(plVar4,local_68,local_48);
    if (local_68[0]._0_1_ == (tu_string)0xff) {
      gameswf::free_internal(local_58,(long)local_60);
    }
    ScrollFreeFade::SetVisible(*(ScrollFreeFade **)(this + 0xe0),false);
    lVar3 = *(long *)(this + 0xe8);
    if ((*(byte *)(lVar3 + 0x1e) & 1) == 0) {
      *(undefined2 *)(lVar3 + 0x1e) = 1;
      *(undefined4 *)(lVar3 + 0x14) = 0;
      *(undefined4 *)(lVar3 + 0x18) = 0;
    }
    gameswf::as_value::drop_refs((as_value *)local_48);
  }
  this[0x1c6] = (ProductsGroup)0x1;
  return;
}

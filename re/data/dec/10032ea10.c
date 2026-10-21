// ==== _SetRateLevel @ 10032ea10 ====

/* CGemCombined::_SetRateLevel(int) */

void __thiscall CGemCombined::_SetRateLevel(CGemCombined *this,int param_1)

{
  uint uVar1;
  Item *this_00;
  long lVar2;
  long *plVar3;
  undefined8 in_x6;
  undefined8 in_x7;
  uint uVar4;
  ulong uVar5;
  char acStack_137 [255];
  long local_38;
  
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  *(int *)(this + 0x1d0) = param_1 >> 0x1f;
  if (*(int *)(this + 0x1d4) == 1) {
    this_00 = (Item *)_GetItemInBag(this,*(int *)(this + 0x1b8));
    if (this_00 == (Item *)0x0) {
      if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
        _Reset(this);
        return;
      }
      goto LAB_10032ebb0;
    }
    lVar2 = Item::GetProto(this_00);
    if (param_1 >> 0x1f < 0) goto LAB_10032ea78;
    uVar4 = *(uint *)(&DAT_100d14434 + (long)(*(int *)(lVar2 + 0x208) + -1) * 4);
  }
  else {
LAB_10032ea78:
    uVar4 = 0;
  }
  uVar4 = uVar4 & ((int)uVar4 >> 0x1f ^ 0xffffffffU);
  uVar1 = uVar4;
  if (99 < (int)uVar4) {
    uVar1 = 100;
  }
  *(uint *)(this + 0x1cc) = uVar1;
  if (0x62 < (int)uVar4) {
    uVar4 = 99;
  }
  RenderFX::GotoFrame(*(RenderFX **)(*(long *)this + 0x20),*(character **)(this + 0x30),uVar4,false)
  ;
  uVar5 = (ulong)*(uint *)(this + 0x1cc);
  _snprintf(acStack_137,0xff,"%d%%");
  BaseMenu::SetSWFText
            (*(BaseMenu **)this,*(undefined8 *)(this + 0x38),acStack_137,0,0,0,in_x6,in_x7,uVar5);
  if (this[0x118] != (CGemCombined)0x0) {
    this[0x118] = (CGemCombined)0x0;
    plVar3 = *(long **)(this + 0x110);
    if (plVar3 != (long *)0x0) {
      (**(code **)(*plVar3 + 0x2a0))(plVar3,2);
    }
  }
  if (this[0x150] != (CGemCombined)0x0) {
    this[0x150] = (CGemCombined)0x0;
    plVar3 = *(long **)(this + 0x148);
    if (plVar3 != (long *)0x0) {
      (**(code **)(*plVar3 + 0x2a0))(plVar3,2);
    }
  }
  if (this[0x188] != (CGemCombined)0x0) {
    this[0x188] = (CGemCombined)0x0;
    plVar3 = *(long **)(this + 0x180);
    if (plVar3 != (long *)0x0) {
      (**(code **)(*plVar3 + 0x2a0))(plVar3,2);
    }
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
    return;
  }
LAB_10032ebb0:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

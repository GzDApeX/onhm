// ==== IsHostile @ 10014eb4c ====

/* Unit::IsHostile(Unit*) */

undefined8 __thiscall Unit::IsHostile(Unit *this,Unit *param_1)

{
  int iVar1;
  
  if (((param_1 != (Unit *)0x0) && (((**(uint **)(param_1 + 0x18) ^ 0xffffffff) & 0x12) != 0)) &&
     ((*(int *)(this + 0x3b8) != 2 ||
      (iVar1 = (**(code **)(*(long *)this + 0x270))(this), iVar1 != 0)))) {
    iVar1 = *(int *)(param_1 + 0x3b8);
    if (iVar1 == 2) {
      iVar1 = (**(code **)(*(long *)param_1 + 0x270))(param_1,this);
      if (iVar1 == 0) {
        return 0;
      }
      iVar1 = *(int *)(param_1 + 0x3b8);
    }
    if (iVar1 != *(int *)(this + 0x3b8)) {
      return 1;
    }
  }
  return 0;
}

// ==== CanAttack @ 10014ebec ====

/* Unit::CanAttack(Unit*) */

undefined8 __thiscall Unit::CanAttack(Unit *this,Unit *param_1)

{
  undefined8 uVar1;
  ulong uVar2;
  
  if (((param_1 == (Unit *)0x0) || (((**(uint **)(param_1 + 0x18) ^ 0xffffffff) & 0x12) == 0)) ||
     ((uVar2 = (**(code **)(*(long *)this + 0x140))(), (uVar2 & 1) == 0 &&
      (*(int *)(param_1 + 0x3b8) == *(int *)(this + 0x3b8))))) {
    uVar1 = 0;
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}

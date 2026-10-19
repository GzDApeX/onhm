// ==== IsMaking @ 1001e6198 ====

/* DlgBusinessSkills::IsMaking() */

undefined8 __thiscall DlgBusinessSkills::IsMaking(DlgBusinessSkills *this)

{
  ulong uVar1;
  
  if (*(long **)(this + 0x2c8) != (long *)0x0) {
    uVar1 = (**(code **)(**(long **)(this + 0x2c8) + 0xa0))();
    if ((uVar1 & 1) != 0) {
      return 1;
    }
  }
  return 0;
}

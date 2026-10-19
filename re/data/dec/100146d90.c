// ==== CanInteractive @ 100146d90 ====

/* StaticObject::CanInteractive() */

ulong __thiscall StaticObject::CanInteractive(StaticObject *this)

{
  ulong uVar1;
  
  if (*(int *)(this + 0x644) == 1) {
    return 0;
  }
  if (((byte)this[0xe0] & 1) != 0) {
    return 0;
  }
  if (*(int *)(this + 0x64c) == 10 || *(int *)(this + 0x64c) == 6) {
                    /* WARNING: Could not recover jumptable at 0x000100146dcc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar1 = (**(code **)(*(long *)this + 0x38))();
    return uVar1;
  }
  return (ulong)((byte)this[0x67c] & 1);
}

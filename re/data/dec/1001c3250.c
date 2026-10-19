// ==== ProcessBackKey @ 1001c3250 ====

/* DlgAuction::ProcessBackKey() */

void __thiscall DlgAuction::ProcessBackKey(DlgAuction *this)

{
  int iVar1;
  long *plVar2;
  
  if ((*(long **)(this + 0x20) != (long *)0x0) &&
     (iVar1 = (**(code **)(**(long **)(this + 0x20) + 0x60))(), iVar1 == 0)) {
    return;
  }
  plVar2 = *(long **)(*(long *)PTR_s_instance_100f7db78 + 0x430);
  if (plVar2 != (long *)0x0) {
    (**(code **)(*plVar2 + 0x88))(plVar2,0,1);
  }
                    /* WARNING: Could not recover jumptable at 0x0001001c32bc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(long *)this + 0x88))(this,0,1);
  return;
}

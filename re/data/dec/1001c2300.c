// ==== CanScroll @ 1001c2300 ====

/* DlgAuction::CanScroll(gameswf::character*, int) */

undefined8 DlgAuction::CanScroll(character *param_1,int param_2)

{
  long *plVar1;
  undefined8 uVar2;
  
  if ((*(uint *)(param_1 + 0x2d0) < 4) &&
     (plVar1 = *(long **)(param_1 + (ulong)*(uint *)(param_1 + 0x2d0) * 8 + 0x3a8),
     plVar1 != (long *)0x0)) {
                    /* WARNING: Could not recover jumptable at 0x0001001c2320. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar2 = (**(code **)(*plVar1 + 0x118))(plVar1,param_2);
    return uVar2;
  }
  return 0;
}

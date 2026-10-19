// ==== Update @ 1001c3750 ====

/* DlgAuction::Update(int) */

void DlgAuction::Update(int param_1)

{
  long lVar1;
  
  lVar1 = (*(long **)((ulong)(uint)param_1 + 0x260))[1];
  if ((lVar1 != 0) && (*(char *)(lVar1 + 0x103) == '\x01')) {
                    /* WARNING: Could not recover jumptable at 0x0001001c3770. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(**(long **)((ulong)(uint)param_1 + 0x260) + 0x80))();
    return;
  }
  return;
}

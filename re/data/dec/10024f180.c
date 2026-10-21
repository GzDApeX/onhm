// ==== Release @ 10024f180 ====

/* DlgLeaderBoard::Release() */

void __thiscall DlgLeaderBoard::Release(DlgLeaderBoard *this)

{
  void *pvVar1;
  long *plVar2;
  
  if (*(long *)(this + 0x228) != 0) {
    pvVar1 = (void *)FUN_100188ea4();
    operator_delete(pvVar1);
    *(undefined8 *)(this + 0x228) = 0;
  }
  this[0x256] = (DlgLeaderBoard)0x0;
  plVar2 = *(long **)PTR_s_instance_100f7da78;
  *(undefined8 *)PTR_s_instance_100f7da78 = 0;
  if (plVar2 != (long *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x00010024f1cc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(*plVar2 + 8))();
    return;
  }
  return;
}

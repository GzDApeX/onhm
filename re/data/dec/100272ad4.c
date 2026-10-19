// ==== displayCallback @ 100272ad4 ====

/* DlgMailRead::displayCallback(int, int, long) */

void __thiscall DlgMailRead::displayCallback(DlgMailRead *this,int param_1,int param_2,long param_3)

{
  float fVar1;
  float fVar2;
  int iVar3;
  float fVar4;
  float fVar5;
  int local_f8;
  int iStack_f4;
  int local_f0;
  int iStack_ec;
  char acStack_e8 [128];
  long local_68;
  
  fVar1 = _scaling_X;
  local_68 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (param_3 == 0) {
    iVar3 = _IsDevice_iPad();
    fVar4 = _scaling_Y;
    fVar2 = _scaling_X;
    this = (DlgMailRead *)_IsDevice_iPad();
    if (*(int *)(*(long *)(*(long *)PTR_s_instance_100f7db88 + 400) + 0x50c) != 0) {
      fVar5 = fVar2;
      if (iVar3 == 0) {
        fVar5 = fVar4;
      }
      fVar4 = _scaling_X;
      if ((int)this == 0) {
        fVar4 = _scaling_Y;
      }
      _sprintf(acStack_e8,"ui/icons/mail/%s");
      local_f8 = (int)(fVar1 * (float)param_1);
      iStack_f4 = (int)(fVar5 * (float)param_2);
      local_f0 = (int)(fVar2 * 43.0) + (int)(fVar1 * (float)param_1);
      iStack_ec = (int)(fVar4 * 43.0) + (int)(fVar5 * (float)param_2);
      this = (DlgMailRead *)
             drawIconCallBack(&local_f8,0,*(undefined8 *)(_s_irrDevice + 0x20),acStack_e8,0);
    }
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail(this);
}

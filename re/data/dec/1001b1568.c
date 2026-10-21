// ==== ChangeCurType @ 1001b1568 ====

/* DlgAchievement::ChangeCurType(int) */

void __thiscall DlgAchievement::ChangeCurType(DlgAchievement *this,int param_1)

{
  long lVar1;
  DlgAchievement *pDVar2;
  
  if (((-1 < param_1) && (param_1 != *(int *)(this + 0x9d0))) &&
     (pDVar2 = *(DlgAchievement **)(this + 0x9b8), pDVar2 != (DlgAchievement *)0x0)) {
    do {
      while (param_1 < *(int *)(pDVar2 + 0x20)) {
        pDVar2 = *(DlgAchievement **)pDVar2;
        if (pDVar2 == (DlgAchievement *)0x0) {
          return;
        }
      }
      if (param_1 <= *(int *)(pDVar2 + 0x20)) {
        if (pDVar2 == this + 0x9b8) {
          return;
        }
        *(DlgAchievement **)(this + 0x9c8) = pDVar2;
        ScrollCycle::Reset(*(ScrollCycle **)(this + 0x228));
        ScrollCycle::SetItems
                  (*(ScrollCycle **)(this + 0x228),
                   (int)((ulong)(*(long *)(*(long *)(this + 0x9c8) + 0x30) -
                                *(long *)(*(long *)(this + 0x9c8) + 0x28)) >> 2));
        ScrollCycle::SetCurItemPointer(*(ScrollCycle **)(this + 0x228),0,0.0);
        this[0x256] = (DlgAchievement)0x0;
        lVar1 = RenderFX::Find(*(RenderFX **)(*(long *)PTR_s_instance_100f7db78 + 0x28),"desc",
                               *(character **)(this + 8));
        *(DlgAchievement *)(lVar1 + 0x103) = this[0x256];
        *(int *)(this + 0x9d0) = param_1;
                    /* WARNING: Could not recover jumptable at 0x0001001b1648. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (**(code **)(*(long *)this + 0xd0))(this);
        return;
      }
      pDVar2 = *(DlgAchievement **)(pDVar2 + 8);
    } while (pDVar2 != (DlgAchievement *)0x0);
  }
  return;
}

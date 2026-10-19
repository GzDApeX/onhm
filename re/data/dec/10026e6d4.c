// ==== SetMailListInfo @ 10026e6d4 ====

/* DlgMailBox::SetMailListInfo(int) */

void __thiscall DlgMailBox::SetMailListInfo(DlgMailBox *this,int param_1)

{
  int iVar1;
  int iVar2;
  ulong uVar3;
  
  if (*(long *)(this + 0x348) != -1) {
    *(undefined8 *)(this + 0x348) = 0xffffffffffffffff;
    iVar1 = *(int *)(*(long *)(this + 0x228) + 0x5c);
    iVar2 = (**(code **)(*(long *)this + 0xa0))();
    if (iVar2 == 0 || iVar1 != param_1) {
      ScrollCycle::Reset(*(ScrollCycle **)(this + 0x228));
      if (0x13 < param_1) {
        param_1 = 0x14;
      }
      ScrollCycle::SetItems(*(ScrollCycle **)(this + 0x228),param_1);
      uVar3 = (**(code **)(*(long *)this + 0xa0))(this);
      if ((uVar3 & 1) == 0) {
                    /* WARNING: Could not recover jumptable at 0x00010026e780. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (**(code **)(*(long *)this + 0x88))(this,1,1);
        return;
      }
    }
  }
  return;
}

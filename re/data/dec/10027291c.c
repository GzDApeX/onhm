// ==== SetMoney @ 10027291c ====

/* DlgMailRead::SetMoney(int, int) */

void __thiscall DlgMailRead::SetMoney(DlgMailRead *this,int param_1,int param_2)

{
  ulong uVar1;
  undefined8 in_x6;
  undefined8 in_x7;
  char acStack_228 [512];
  long local_28;
  
  uVar1 = (ulong)(uint)param_1;
  local_28 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (param_1 < 1) {
    *(undefined1 *)(*(long *)(this + 0x2b0) + 0x103) = 0;
  }
  else {
    *(undefined1 *)(*(long *)(this + 0x2b0) + 0x103) = 1;
    if (param_2 != 8) {
      *(undefined1 *)(*(long *)(this + 0x2d0) + 0x103) = 1;
      if (*(long *)(this + 0x330) != 0) {
        *(undefined1 *)(*(long *)(this + 0x330) + 0x103) = 0;
      }
      if (*(long *)PTR____stack_chk_guard_100f7c500 == local_28) {
        BuySellComm::tag_Price::SetPriceProtectLength((tag_Price *)(this + 0x2c8),param_1);
        return;
      }
      goto LAB_100272a20;
    }
    *(undefined1 *)(*(long *)(this + 0x2d0) + 0x103) = 0;
    if (*(long *)(this + 0x330) != 0) {
      *(undefined1 *)(*(long *)(this + 0x330) + 0x103) = 1;
    }
    _snprintf(acStack_228,0x200,"%d");
    BaseMenu::SetSWFText
              ((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),*(undefined8 *)(this + 0x338),
               acStack_228,0,0,0,in_x6,in_x7,uVar1);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_28) {
    return;
  }
LAB_100272a20:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

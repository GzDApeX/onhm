// ==== GetSortValue @ 10022a1d0 ====

/* DlgGuildList::GetSortValue(GMember_Info_Client&, DlgGuildList::SORT_TYPE, int&, int) */

void __thiscall
DlgGuildList::GetSortValue
          (undefined8 param_1_00,char *param_1,int param_3,uint *param_4,int param_5)

{
  char *pcVar1;
  uint uVar2;
  byte abStack_139 [257];
  long local_38;
  
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  *param_4 = 0xffffffff;
  if (param_3 < 2) {
    if (param_3 == 0) {
      pcVar1 = *(char **)param_1;
      if (-1 < param_1[0x17]) {
        pcVar1 = param_1;
      }
      _strcpy((char *)(abStack_139 + 1),pcVar1);
      uVar2 = (uint)abStack_139[param_5];
    }
    else {
      if (param_3 != 1) goto LAB_10022a26c;
      uVar2 = (uint)(byte)param_1[0x35];
    }
  }
  else if (param_3 == 2) {
    uVar2 = (uint)(byte)param_1[0x44];
  }
  else {
    if (param_3 != 3) goto LAB_10022a26c;
    uVar2 = *(uint *)(param_1 + 0x30);
  }
  *param_4 = uVar2;
LAB_10022a26c:
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

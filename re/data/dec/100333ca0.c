// ==== SetOffLineInfo @ 100333ca0 ====

/* Guild_UI::gud_MemberInfo::SetOffLineInfo(char const*, char const*, int, char const*) */

void Guild_UI::gud_MemberInfo::SetOffLineInfo(char *param_1,char *param_2,int param_3,char *param_4)

{
  int iVar1;
  char acStack_138 [256];
  long local_38;
  
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  iVar1 = 0x338;
  if ((int)param_4 != 0) {
    iVar1 = 0x339;
  }
  CStringManager::GetString(iVar1);
  CStringManager::GetString(0x335);
  _snprintf(acStack_138,0x100,"%s %s %s ");
  BaseMenu::SetSWFTextLengthProtect
            (*(BaseMenu **)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x18),acStack_138,0,3);
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

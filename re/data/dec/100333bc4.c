// ==== SetOnLineInfo @ 100333bc4 ====

/* Guild_UI::gud_MemberInfo::SetOnLineInfo(char const*, int, char const*) */

void Guild_UI::gud_MemberInfo::SetOnLineInfo(char *param_1,int param_2,char *param_3)

{
  int iVar1;
  char acStack_158 [256];
  long local_58;
  
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  CStringManager::GetString(0x333);
  iVar1 = 0x338;
  if ((int)param_3 != 0) {
    iVar1 = 0x339;
  }
  CStringManager::GetString(iVar1);
  CStringManager::GetString(0x334);
  CStringManager::GetString(0x5ac);
  _snprintf(acStack_158,0x100,"%s %s %s %s %s%s");
  BaseMenu::SetSWFTextLengthProtect
            (*(BaseMenu **)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x18),acStack_158,0,3);
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

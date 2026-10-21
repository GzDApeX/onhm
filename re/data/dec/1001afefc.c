// ==== SetAchievement @ 1001afefc ====

/* AchElement::SetAchievement(Achievement*) */

void __thiscall AchElement::SetAchievement(AchElement *this,Achievement *param_1)

{
  int iVar1;
  undefined1 auStack_138 [256];
  long local_38;
  
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  if ((*(long *)(this + 8) != 0) &&
     (*(Achievement **)(this + 0x40) = param_1, param_1 != (Achievement *)0x0)) {
    if ((*(int *)param_1 != 0) &&
       (iVar1 = CDbStringMgr<String_Achievement>::GetUtf8String
                          (*(undefined4 *)(param_1 + 0x10c),auStack_138,
                           *(undefined4 *)PTR_m_curLang_100f7d698), iVar1 != 0)) {
      BaseMenu::SetSWFText
                ((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),*(undefined8 *)(this + 0x10),
                 auStack_138,0,0,0);
    }
    *(bool *)(*(long *)(this + 0x38) + 0x103) = *(int *)(param_1 + 0x168) != 0;
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_38) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}

// ==== SetChat @ 100281960 ====

/* DlgNPCChat::SetChat(unsigned int) */

void DlgNPCChat::SetChat(uint param_1)

{
  int iVar1;
  DlgNPCChat *this;
  undefined1 auVar2 [16];
  char acStack_1028 [4096];
  long local_28;
  
  auVar2 = (*(code *)PTR____chkstk_darwin_100f7c490)(param_1);
  this = auVar2._0_8_;
  local_28 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (auVar2._8_4_ == 0) {
    if (*(long *)PTR____stack_chk_guard_100f7c500 == local_28) {
                    /* WARNING: Could not recover jumptable at 0x000100281a38. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (**(code **)(*(long *)this + 0x88))(this,0,1);
      return;
    }
  }
  else {
    *(int *)(this + 0x298) = auVar2._8_4_;
    iVar1 = CDbStringMgr<String_Menu>::GetUtf8String
                      (auVar2._8_8_,acStack_1028,*(undefined4 *)PTR_m_curLang_100f7d590);
    if (iVar1 != 0) {
      _g_bOnNPCChat = 1;
      SetChat(this,acStack_1028);
    }
    if (*(long *)PTR____stack_chk_guard_100f7c500 == local_28) {
      return;
    }
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

// ==== SetInvited @ 1003082d8 ====

/* DlgTeam::SetInvited(unsigned long long, char const*) */

void __thiscall DlgTeam::SetInvited(DlgTeam *this,ulonglong param_1,char *param_2)

{
  char *pcVar1;
  undefined8 *puVar2;
  long lVar3;
  undefined1 auVar4 [16];
  char acStack_138 [256];
  long local_38;
  
  auVar4._8_8_ = param_1;
  auVar4._0_8_ = this;
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  lVar3 = *(long *)(*(long *)PTR_s_instance_100f7db78 + 0x3d0);
  if (lVar3 != 0) {
    pcVar1 = (char *)CStringManager::GetString(0x1a5);
    _sprintf(acStack_138,pcVar1);
    puVar2 = operator_new(0x20);
    *puVar2 = &PTR_FUN_100e8d120;
    puVar2[1] = MessageBoxCallback;
    puVar2[2] = 0;
    puVar2[3] = this;
    auVar4 = DlgMsgBox::ShowMsg(lVar3,acStack_138,puVar2,0x66,2,0,0,0,
                                CONCAT62((uint6)((ulong)param_2 >> 0x10) & 0xffffffffff00,1),"","",0
                                ,0x10,DAT_100fede90,DAT_100fede90,0);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail(auVar4._0_8_,auVar4._8_8_);
}

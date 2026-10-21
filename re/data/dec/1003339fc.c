// ==== SetInfo @ 1003339fc ====

/* Guild_UI::gud_InfoRow::SetInfo(char const*, unsigned int, unsigned int, char const*, bool) */

void __thiscall
Guild_UI::gud_InfoRow::SetInfo
          (gud_InfoRow *this,char *param_1,uint param_2,uint param_3,char *param_4,bool param_5)

{
  char *pcVar1;
  undefined8 uVar2;
  undefined2 local_68 [16];
  long local_48;
  
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (param_5) {
    _sprintf((char *)local_68,"%d");
    uVar2 = 0xff330033;
  }
  else {
    local_68[0] = 0x2d;
    uVar2 = 0xffa2a2a2;
  }
  if (param_1 != (char *)0x0) {
    BaseMenu::SetSWFTextLengthProtect
              (*(BaseMenu **)this,*(undefined8 *)(this + 0x10),param_1,uVar2,1);
  }
  BaseMenu::SetSWFText(*(BaseMenu **)this,*(undefined8 *)(this + 0x18),local_68,uVar2,0,0);
  if (param_3 - 1 < 4) {
    pcVar1 = (char *)CStringManager::GetString(*(int *)(&DAT_100d145b0 + (ulong)(param_3 - 1) * 4));
  }
  else {
    pcVar1 = "";
  }
  BaseMenu::SetSWFText(*(BaseMenu **)this,*(undefined8 *)(this + 0x20),pcVar1,uVar2,0,0);
  BaseMenu::SetSWFTextLengthProtect(*(BaseMenu **)this,*(undefined8 *)(this + 0x28),param_4,uVar2,1)
  ;
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

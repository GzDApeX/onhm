// ==== AddTargetNameToGuild @ 10022c448 ====

/* DlgGuildManage::AddTargetNameToGuild(char const*) */

void __thiscall DlgGuildManage::AddTargetNameToGuild(DlgGuildManage *this,char *param_1)

{
  int iVar1;
  char *pcVar2;
  ulong uVar3;
  
  iVar1 = (**(code **)(*(long *)this + 0xa0))();
  if (((iVar1 != 0) &&
      (pcVar2 = (char *)Guild_UI::gud_TextEditButton::GetText((gud_TextEditButton *)(this + 0x268)),
      *pcVar2 == '\0')) &&
     (uVar3 = CCustomControl::IsActive(*(CCustomControl **)(this + 0x2a0)), (uVar3 & 1) == 0)) {
    Guild_UI::gud_TextEditButton::SetText
              ((gud_TextEditButton *)(this + 0x268),param_1,DAT_100fe7e10);
    return;
  }
  return;
}

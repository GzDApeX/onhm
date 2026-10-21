// ==== GetText @ 1003341d4 ====

/* Guild_UI::gud_TextEditButton::GetText(char*) */

void __thiscall Guild_UI::gud_TextEditButton::GetText(gud_TextEditButton *this,char *param_1)

{
  if (-1 < (char)this[0x57]) {
    _strcpy(param_1,(char *)(this + 0x40));
    return;
  }
  _strcpy(param_1,*(char **)(this + 0x40));
  return;
}

// ==== SetLastWhisper @ 1001f65b0 ====

/* DlgChatExpand::SetLastWhisper(unsigned long long, char const*) */

void __thiscall DlgChatExpand::SetLastWhisper(DlgChatExpand *this,ulonglong param_1,char *param_2)

{
  if (((param_2 != (char *)0x0) && (param_1 != 0)) && (*param_2 != '\0')) {
    *(ulonglong *)(this + 0xf38) = param_1;
    _strcpy((char *)(this + 0xf40),param_2);
    return;
  }
  return;
}

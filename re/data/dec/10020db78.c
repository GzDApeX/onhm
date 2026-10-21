// ==== StartDuel @ 10020db78 ====

/* DlgDuel::StartDuel(unsigned long long) */

void __thiscall DlgDuel::StartDuel(DlgDuel *this,ulonglong param_1)

{
  *(ulonglong *)(this + 0x268) = param_1;
  this[0x259] = (DlgDuel)0x0;
  this[0x256] = (DlgDuel)0x1;
  return;
}

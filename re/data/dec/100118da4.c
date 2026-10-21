// ==== SetStartDuel @ 100118da4 ====

/* Hero::SetStartDuel(unsigned long long) */

void __thiscall Hero::SetStartDuel(Hero *this,ulonglong param_1)

{
  *(undefined4 *)(this + 0x8630) = 0;
  *(ulonglong *)(this + 0x8638) = param_1;
  this[0x864c] = (Hero)0x0;
  return;
}

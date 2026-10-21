// ==== CancelAirAutorun @ 10010b734 ====

/* Hero::CancelAirAutorun() */

void __thiscall Hero::CancelAirAutorun(Hero *this)

{
  *(undefined2 *)(this + 0x7efc) = 0;
  *(undefined8 *)(this + 0x7ef4) = 0;
  *(undefined8 *)(this + 0x7eec) = 0;
  return;
}

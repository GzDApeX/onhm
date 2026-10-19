// ==== DisbandTeam @ 100119264 ====

/* Hero::DisbandTeam() */

void __thiscall Hero::DisbandTeam(Hero *this)

{
  void *pvVar1;
  
  if (*(Team **)(this + 0x8918) != (Team *)0x0) {
    pvVar1 = (void *)Team::~Team(*(Team **)(this + 0x8918));
    operator_delete(pvVar1);
  }
  *(undefined8 *)(this + 0x8918) = 0;
  return;
}

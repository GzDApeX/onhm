// ==== IsDueling @ 100118dc8 ====

/* Hero::IsDueling() */

bool __thiscall Hero::IsDueling(Hero *this)

{
  return *(long *)(this + 0x8638) != 0;
}

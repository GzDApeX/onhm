// ==== OnAirborneDropStateEntered @ 100110b60 ====

/* Hero::OnAirborneDropStateEntered() */

void __thiscall Hero::OnAirborneDropStateEntered(Hero *this)

{
  int iVar1;
  char *pcVar2;
  
  pcVar2 = (char *)0x1;
  iVar1 = StateManager::GetState(*(StateManager **)(this + 0x498),1);
  if (iVar1 != 0x30) {
    if (iVar1 != 0xd0) {
      return;
    }
    pcVar2 = (char *)0x2;
  }
  BeginAirAutorunAirborne((uint)this,pcVar2);
  return;
}

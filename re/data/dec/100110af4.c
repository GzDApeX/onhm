// ==== OnAirborneJumpDescending @ 100110af4 ====

/* Hero::OnAirborneJumpDescending(float, float) */

void __thiscall Hero::OnAirborneJumpDescending(Hero *this,float param_1,float param_2)

{
  int iVar1;
  char *pcVar2;
  
  if ((0.0 <= param_1) && (param_2 < 0.0)) {
    pcVar2 = (char *)0x1;
    iVar1 = StateManager::GetState(*(StateManager **)(this + 0x498),1);
    if (iVar1 != 0x28) {
      if (iVar1 != 200) {
        return;
      }
      pcVar2 = (char *)0x2;
    }
    BeginAirAutorunAirborne((uint)this,pcVar2);
    return;
  }
  return;
}

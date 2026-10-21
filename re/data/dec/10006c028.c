// ==== TickTalentPreset @ 10006c028 ====

/* CGameSession::TickTalentPreset() */

void __thiscall CGameSession::TickTalentPreset(CGameSession *this)

{
  int iVar1;
  
  if (((this[0x428] == (CGameSession)0x1) && (((byte)this[0x429] & 1) == 0)) &&
     (iVar1 = glitch::os::Timer::getRealTime(), 0x752 < (uint)(iVar1 - *(int *)(this + 0x414)) >> 3)
     ) {
    this[0x429] = (CGameSession)0x1;
    *(int *)(this + 0x418) = *(int *)(this + 0x418) + 1;
    if (*(uint *)(this + 0x420) < 2) {
      this[0x428] = (CGameSession)0x0;
    }
  }
  return;
}

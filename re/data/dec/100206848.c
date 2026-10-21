// ==== SetPlayerVipInfo @ 100206848 ====

/* DlgCreatePlayer::SetPlayerVipInfo(unsigned long long, INetPacket&) */

void __thiscall
DlgCreatePlayer::SetPlayerVipInfo(DlgCreatePlayer *this,ulonglong param_1,INetPacket *param_2)

{
  Player *this_00;
  int iVar1;
  
  this_00 = *(Player **)(this + 0x3b8);
  if ((this_00 == (Player *)0x0) || (*(ulonglong *)(this_00 + 8) != param_1)) {
    this_00 = *(Player **)(this + 0x3c0);
    if ((this_00 == (Player *)0x0) || (*(ulonglong *)(this_00 + 8) != param_1)) {
      this_00 = *(Player **)(this + 0x3c8);
      if ((this_00 == (Player *)0x0) || (*(ulonglong *)(this_00 + 8) != param_1)) {
        this_00 = *(Player **)(this + 0x3d0);
        if ((this_00 == (Player *)0x0) || (*(ulonglong *)(this_00 + 8) != param_1)) {
          this_00 = *(Player **)(this + 0x3d8);
          if (this_00 == (Player *)0x0) {
            return;
          }
          if (*(ulonglong *)(this_00 + 8) != param_1) {
            return;
          }
          iVar1 = 4;
        }
        else {
          iVar1 = 3;
        }
      }
      else {
        iVar1 = 2;
      }
    }
    else {
      iVar1 = 1;
    }
  }
  else {
    iVar1 = 0;
  }
  Player::LoadFromVipInfoPacket(this_00,param_2);
  if (*(int *)(this + 0x4fc) != iVar1) {
    return;
  }
  RefreshCurHeroVipInfo(this);
  return;
}

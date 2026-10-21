// ==== FUN_100032b38 @ 100032b38 ====

void FUN_100032b38(int param_1)

{
  DlgCreatePlayer *this;
  
  if ((*(long *)PTR_s_instance_100f7db80 != 0) &&
     (this = *(DlgCreatePlayer **)(*(long *)PTR_s_instance_100f7db80 + 0x278),
     this != (DlgCreatePlayer *)0x0)) {
    if (4 < param_1) {
      param_1 = 5;
    }
    DlgCreatePlayer::SetLastCharacterLocked(this,5 - param_1);
    return;
  }
  return;
}

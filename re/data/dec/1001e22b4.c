// ==== ShowProduceSuccess @ 1001e22b4 ====

/* DlgBusinessSkills::ShowProduceSuccess(bool) */

void __thiscall DlgBusinessSkills::ShowProduceSuccess(DlgBusinessSkills *this,bool param_1)

{
  undefined4 uVar1;
  
  if (*(uint *)(*(long *)(this + 0x2c0) + 0x1ec) != 0) {
    CSoundUtility::StopSoundByKey(*(uint *)(*(long *)(this + 0x2c0) + 0x1ec),0);
    *(undefined4 *)(*(long *)(this + 0x2c0) + 0x1ec) = 0;
  }
  uVar1 = 0x3b;
  if (!param_1) {
    uVar1 = 0x2d;
  }
  SfxUI::Play2DSfx(uVar1,0,0);
  return;
}

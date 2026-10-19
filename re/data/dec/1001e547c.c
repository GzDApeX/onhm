// ==== onSpellFailed @ 1001e547c ====

/* DlgBusinessSkills::onSpellFailed(unsigned int, unsigned int) */

void DlgBusinessSkills::onSpellFailed(uint param_1,uint param_2)

{
  uint uVar1;
  int iVar2;
  ulong uVar3;
  
  uVar3 = (ulong)param_1;
  if ((*(long *)(uVar3 + 0x2c8) != 0) &&
     ((param_2 == 0 || (*(uint *)(*(long *)(uVar3 + 0x2c8) + 0x278) == param_2)))) {
    uVar1 = *(uint *)(*(long *)(uVar3 + 0x2c0) + 0x1ec);
    if (uVar1 != 0) {
      CSoundUtility::StopSoundByKey(uVar1,0);
      *(undefined4 *)(*(long *)(uVar3 + 0x2c0) + 0x1ec) = 0;
    }
    SfxUI::Play2DSfx(0x2d,0,0);
    iVar2 = (**(code **)(**(long **)(uVar3 + 0x2c8) + 0xa0))();
    if (iVar2 != 0) {
                    /* WARNING: Could not recover jumptable at 0x0001001e5500. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (**(code **)(**(long **)(uVar3 + 0x2c8) + 0x88))(*(long **)(uVar3 + 0x2c8),0,1);
      return;
    }
  }
  return;
}

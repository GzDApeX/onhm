// ==== PlayClickSfx @ 100288ca4 ====

/* DlgPVPSetting::PlayClickSfx(gameswf::character*, int) */

void DlgPVPSetting::PlayClickSfx(character *param_1,int param_2)

{
  ulong uVar1;
  
  uVar1 = (ulong)(uint)param_2;
  if ((((uVar1 == *(ulong *)(param_1 + 0x278)) && (param_1[0x360] == (character)0x1)) ||
      ((uVar1 == *(ulong *)(param_1 + 0x2f0) && (param_1[0x361] == (character)0x1)))) &&
     (DAT_100fd75c0 < 0)) {
    SfxUI::Play2DSfx(1,uVar1,0);
    return;
  }
  return;
}

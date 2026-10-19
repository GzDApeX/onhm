// ==== PlayClickSfx @ 10038103c ====

/* CPageBid::PlayClickSfx(gameswf::character*, int) */

void CPageBid::PlayClickSfx(character *param_1,int param_2)

{
  int iVar1;
  ulong uVar2;
  undefined8 uVar3;
  character *pcVar4;
  
  pcVar4 = (character *)(ulong)(uint)param_2;
  if ((*(character **)(param_1 + 0x3f0) == (character *)0x0) ||
     (uVar2 = IsCharacterOrDescendant(pcVar4,*(character **)(param_1 + 0x3f0)), (uVar2 & 1) == 0)) {
    if ((*(character **)(param_1 + 0x458) == (character *)0x0) ||
       (iVar1 = IsCharacterOrDescendant(pcVar4,*(character **)(param_1 + 0x458)), iVar1 == 0)) {
      return;
    }
    uVar3 = 8;
  }
  else {
    uVar3 = 9;
  }
  SfxUI::Play2DSfx(uVar3,pcVar4,0);
  return;
}

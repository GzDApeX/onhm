// ==== PlayClickSfx @ 100378ec0 ====

/* CPageAuction::PlayClickSfx(gameswf::character*, int) */

void CPageAuction::PlayClickSfx(character *param_1,int param_2)

{
  int iVar1;
  ulong uVar2;
  undefined8 uVar3;
  character *pcVar4;
  
  pcVar4 = (character *)(ulong)(uint)param_2;
  if ((*(character **)(param_1 + 0x2e8) == (character *)0x0) ||
     (uVar2 = IsCharacterOrDescendant(pcVar4,*(character **)(param_1 + 0x2e8)), (uVar2 & 1) == 0)) {
    if ((*(character **)(param_1 + 0x350) == (character *)0x0) ||
       (iVar1 = IsCharacterOrDescendant(pcVar4,*(character **)(param_1 + 0x350)), iVar1 == 0)) {
      return;
    }
    uVar3 = 1;
  }
  else {
    uVar3 = 9;
  }
  SfxUI::Play2DSfx(uVar3,pcVar4,0);
  return;
}

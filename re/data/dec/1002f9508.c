// ==== RefreshPresetText @ 1002f9508 ====

/* DlgTalent::RefreshPresetText() */

character __thiscall DlgTalent::RefreshPresetText(DlgTalent *this)

{
  DlgTalent DVar1;
  DlgTalent DVar2;
  character cVar3;
  character cVar4;
  undefined *puVar5;
  bool bVar6;
  int iVar7;
  char *pcVar8;
  char *pcVar9;
  char *pcVar10;
  char *pcVar11;
  undefined8 uVar12;
  character *pcVar13;
  char *pcVar14;
  char *pcVar15;
  long lVar16;
  
  pcVar8 = (char *)CStringManager::GetString("UI_TALENT_PRESET_TAB");
  pcVar14 = pcVar8;
  if (pcVar8 != (char *)0x0) {
    if (((*pcVar8 == '\0') || (iVar7 = _strcmp(pcVar8,"ID ERR!!"), iVar7 == 0)) ||
       (iVar7 = _strcmp(pcVar8,"DB ERR!!"), iVar7 == 0)) {
      pcVar14 = (char *)0x0;
    }
    else {
      iVar7 = _strcmp(pcVar8,"ERR!!");
      pcVar14 = (char *)0x0;
      if (iVar7 != 0) {
        pcVar14 = pcVar8;
      }
    }
  }
  pcVar9 = (char *)CStringManager::GetString("UI_TALENT_PRESET_TITLE_TALENTS");
  pcVar8 = pcVar9;
  if (pcVar9 != (char *)0x0) {
    if (((*pcVar9 == '\0') || (iVar7 = _strcmp(pcVar9,"ID ERR!!"), iVar7 == 0)) ||
       (iVar7 = _strcmp(pcVar9,"DB ERR!!"), iVar7 == 0)) {
      pcVar8 = (char *)0x0;
    }
    else {
      iVar7 = _strcmp(pcVar9,"ERR!!");
      pcVar8 = (char *)0x0;
      if (iVar7 != 0) {
        pcVar8 = pcVar9;
      }
    }
  }
  pcVar10 = (char *)CStringManager::GetString("UI_TALENT_PRESET_TITLE_EQUIPMENT");
  pcVar9 = pcVar10;
  if (pcVar10 != (char *)0x0) {
    if (((*pcVar10 == '\0') || (iVar7 = _strcmp(pcVar10,"ID ERR!!"), iVar7 == 0)) ||
       (iVar7 = _strcmp(pcVar10,"DB ERR!!"), iVar7 == 0)) {
      pcVar9 = (char *)0x0;
    }
    else {
      iVar7 = _strcmp(pcVar10,"ERR!!");
      pcVar9 = (char *)0x0;
      if (iVar7 != 0) {
        pcVar9 = pcVar10;
      }
    }
  }
  pcVar10 = (char *)CStringManager::GetString("UI_TALENT_PRESET_UNAVAILABLE");
  if ((((pcVar10 == (char *)0x0) || (*pcVar10 == '\0')) ||
      (iVar7 = _strcmp(pcVar10,"ID ERR!!"), iVar7 == 0)) ||
     (iVar7 = _strcmp(pcVar10,"DB ERR!!"), iVar7 == 0)) {
    bVar6 = false;
  }
  else {
    iVar7 = _strcmp(pcVar10,"ERR!!");
    bVar6 = iVar7 != 0;
  }
  pcVar10 = (char *)CStringManager::GetString("UI_TALENT_PRESET_SAVE");
  if (((pcVar10 == (char *)0x0) || (*pcVar10 == '\0')) ||
     ((iVar7 = _strcmp(pcVar10,"ID ERR!!"), iVar7 == 0 ||
      (iVar7 = _strcmp(pcVar10,"DB ERR!!"), iVar7 == 0)))) {
    pcVar15 = (char *)0x0;
  }
  else {
    iVar7 = _strcmp(pcVar10,"ERR!!");
    pcVar15 = (char *)0x0;
    if (iVar7 != 0) {
      pcVar15 = pcVar10;
    }
  }
  pcVar11 = (char *)CStringManager::GetString("UI_TALENT_PRESET_APPLY");
  pcVar10 = pcVar11;
  if (pcVar11 != (char *)0x0) {
    if (((*pcVar11 == '\0') || (iVar7 = _strcmp(pcVar11,"ID ERR!!"), iVar7 == 0)) ||
       (iVar7 = _strcmp(pcVar11,"DB ERR!!"), iVar7 == 0)) {
      pcVar10 = (char *)0x0;
    }
    else {
      iVar7 = _strcmp(pcVar11,"ERR!!");
      pcVar10 = (char *)0x0;
      if (iVar7 != 0) {
        pcVar10 = pcVar11;
      }
    }
  }
  DVar2 = (DlgTalent)0x0;
  if (pcVar14 != (char *)0x0) {
    DVar2 = this[0x3d9];
  }
  DVar1 = (DlgTalent)0x0;
  if (pcVar8 != (char *)0x0) {
    DVar1 = DVar2;
  }
  DVar2 = (DlgTalent)0x0;
  if (pcVar9 != (char *)0x0) {
    DVar2 = DVar1;
  }
  cVar3 = (character)0x0;
  if (pcVar15 != (char *)0x0) {
    cVar3 = (character)((byte)DVar2 & bVar6);
  }
  cVar4 = (character)0x0;
  if (pcVar10 != (char *)0x0) {
    cVar4 = cVar3;
  }
  pcVar13 = *(character **)(this + 0x2f0);
  if (pcVar13 == (character *)0x0) {
    if (cVar4 == (character)0x0) {
      return (character)0x0;
    }
    uVar12 = 0;
    lVar16 = *(long *)PTR_s_instance_100f7db78;
  }
  else {
    pcVar13[0x103] = cVar4;
    if (cVar4 == (character)0x0) {
      return (character)0x0;
    }
    lVar16 = *(long *)PTR_s_instance_100f7db78;
    uVar12 = RenderFX::Find(*(RenderFX **)(lVar16 + 0x28),"text",pcVar13);
  }
  BaseMenu::SetSWFTextLengthProtect((BaseMenu *)(lVar16 + 8),uVar12,pcVar14,DAT_100feda00,1);
  puVar5 = PTR_s_instance_100f7db78;
  lVar16 = *(long *)PTR_s_instance_100f7db78;
  if (*(character **)(this + 0x2f8) == (character *)0x0) {
    uVar12 = 0;
  }
  else {
    uVar12 = RenderFX::Find(*(RenderFX **)(lVar16 + 0x28),"textTalentName",
                            *(character **)(this + 0x2f8));
  }
  BaseMenu::SetSWFTextLengthProtect((BaseMenu *)(lVar16 + 8),uVar12,pcVar8,DAT_100feda00,1);
  lVar16 = *(long *)puVar5;
  if (*(character **)(this + 0x2f8) == (character *)0x0) {
    uVar12 = 0;
  }
  else {
    uVar12 = RenderFX::Find(*(RenderFX **)(lVar16 + 0x28),"textTalentEquipName",
                            *(character **)(this + 0x2f8));
  }
  BaseMenu::SetSWFTextLengthProtect((BaseMenu *)(lVar16 + 8),uVar12,pcVar9,DAT_100feda00,1);
  lVar16 = *(long *)puVar5;
  if ((*(character **)(this + 0x2f8) == (character *)0x0) ||
     (pcVar13 = (character *)
                RenderFX::Find(*(RenderFX **)(lVar16 + 0x28),"btnSaveTalent",
                               *(character **)(this + 0x2f8)), pcVar13 == (character *)0x0)) {
    uVar12 = 0;
  }
  else {
    uVar12 = RenderFX::Find(*(RenderFX **)(*(long *)puVar5 + 0x28),"text",pcVar13);
  }
  BaseMenu::SetSWFTextLengthProtect((BaseMenu *)(lVar16 + 8),uVar12,pcVar15,DAT_100feda00,1);
  lVar16 = *(long *)puVar5;
  if ((*(character **)(this + 0x2f8) == (character *)0x0) ||
     (pcVar13 = (character *)
                RenderFX::Find(*(RenderFX **)(lVar16 + 0x28),"btnSaveTalentEquip",
                               *(character **)(this + 0x2f8)), pcVar13 == (character *)0x0)) {
    uVar12 = 0;
  }
  else {
    uVar12 = RenderFX::Find(*(RenderFX **)(*(long *)puVar5 + 0x28),"text",pcVar13);
  }
  BaseMenu::SetSWFTextLengthProtect((BaseMenu *)(lVar16 + 8),uVar12,pcVar15,DAT_100feda00,1);
  lVar16 = *(long *)puVar5;
  if (*(character **)(this + 0x2a0) == (character *)0x0) {
    uVar12 = 0;
  }
  else {
    uVar12 = RenderFX::Find(*(RenderFX **)(lVar16 + 0x28),"text",*(character **)(this + 0x2a0));
  }
  BaseMenu::SetSWFTextLengthProtect((BaseMenu *)(lVar16 + 8),uVar12,pcVar10,DAT_100feda00,1);
  lVar16 = *(long *)puVar5;
  if (*(character **)(this + 0x2a8) == (character *)0x0) {
    uVar12 = 0;
  }
  else {
    uVar12 = RenderFX::Find(*(RenderFX **)(lVar16 + 0x28),"text",*(character **)(this + 0x2a8));
  }
  BaseMenu::SetSWFTextLengthProtect((BaseMenu *)(lVar16 + 8),uVar12,pcVar10,DAT_100feda00,1);
  return cVar4;
}

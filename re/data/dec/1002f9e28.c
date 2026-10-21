// ==== SavePreset @ 1002f9e28 ====

/* DlgTalent::SavePreset(int) */

void __thiscall DlgTalent::SavePreset(DlgTalent *this,int param_1)

{
  int iVar1;
  undefined *puVar2;
  DlgTalent *this_00;
  
  EndPresetInput(this);
  puVar2 = PTR_s_instance_100f7da70;
  if (((*(char *)(*(long *)PTR_s_instance_100f7da70 + 0x42c) == '\x01') &&
      ((*(byte *)(*(long *)PTR_s_instance_100f7da70 + 0x428) & 1) == 0)) &&
     (iVar1 = *(int *)(this + (long)param_1 * 4 + 0x3d0), -1 < iVar1)) {
    this_00 = (DlgTalent *)FUN_10006dbe0(this + (long)param_1 * 0x18 + 0x2b0);
    if (((ulong)this_00 & 1) != 0) {
      CGameSession::RequestTalentPreset
                (*(CGameSession **)puVar2,2,iVar1 + 1,
                 (string *)(this + (long)param_1 * 0x18 + 0x2b0));
      UpdatePresetPage(this);
      return;
    }
    PresetNotice(this_00,"UI_TALENT_PRESET_INVALID_NAME");
    return;
  }
  return;
}

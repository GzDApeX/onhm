// ==== RequestPresetListIfNeeded @ 1002faf90 ====

/* DlgTalent::RequestPresetListIfNeeded() */

void __thiscall DlgTalent::RequestPresetListIfNeeded(DlgTalent *this)

{
  CGameSession *this_00;
  void *local_38;
  undefined8 uStack_30;
  long local_28;
  
  if ((((this[0x3d8] == (DlgTalent)0x1) && (this[0x2ed] == (DlgTalent)0x1)) &&
      (this_00 = *(CGameSession **)PTR_s_instance_100f7da70, this_00[0x42b] == (CGameSession)0x1))
     && ((((byte)this_00[0x428] & 1) == 0 &&
         (((*(int *)(this_00 + 0x438) != 2 || (*(uint *)(this_00 + 0x430) < 2)) ||
          (*(int *)(this_00 + 0x418) == *(int *)(this + 0x2e0))))))) {
    this[0x2ed] = (DlgTalent)0x0;
    local_38 = (void *)0x0;
    uStack_30 = 0;
    local_28 = 0;
    CGameSession::RequestTalentPreset(this_00,1,0,(string *)&local_38);
    if (local_28 < 0) {
      operator_delete(local_38);
    }
  }
  return;
}

// ==== ApplyPreset @ 1002fae68 ====

/* DlgTalent::ApplyPreset(void*, DlgTalent::PresetConfirmation) */

void __thiscall DlgTalent::ApplyPreset(DlgTalent *this,int *param_1,long *param_3)

{
  undefined *puVar1;
  ulong uVar2;
  long lVar3;
  void *local_48;
  undefined8 uStack_40;
  long local_38;
  
  puVar1 = PTR_s_instance_100f7da70;
  if ((((param_1 != (int *)0x0) && (*param_1 == 2)) && (this[0x3d8] == (DlgTalent)0x1)) &&
     (*(int *)((long)param_3 + 0xc) == *(int *)(this + 0x2e8))) {
    lVar3 = *(long *)PTR_s_instance_100f7da70;
    if ((((*param_3 == *(long *)(lVar3 + 0x400)) && ((int)param_3[1] == *(int *)(lVar3 + 0x41c))) &&
        ((*(char *)(lVar3 + 0x42c) == '\x01' &&
         (((*(byte *)(lVar3 + 0x428) & 1) == 0 &&
          (lVar3 = lVar3 + (long)(int)param_3[2] * 0x28, *(char *)(lVar3 + 0x488) == '\x01')))))) &&
       (uVar2 = FUN_100032acc(lVar3 + 0x490,param_3 + 3), (uVar2 & 1) == 0)) {
      *(int *)(this + 0x2e8) = *(int *)(this + 0x2e8) + 1;
      local_48 = (void *)0x0;
      uStack_40 = 0;
      local_38 = 0;
      CGameSession::RequestTalentPreset
                (*(CGameSession **)puVar1,3,(int)param_3[2] + 1,(string *)&local_48);
      if (local_38 < 0) {
        operator_delete(local_48);
      }
      UpdatePresetPage(this);
    }
  }
  return;
}

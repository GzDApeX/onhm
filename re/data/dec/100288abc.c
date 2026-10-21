// ==== onPressed @ 100288abc ====

/* DlgPVPSetting::onPressed(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void DlgPVPSetting::onPressed(char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  long *plVar1;
  long *plVar2;
  
  plVar2 = (long *)(ulong)(uint)param_3;
  plVar1 = *(long **)(param_1 + 600);
  if (plVar2 != plVar1) {
    plVar1 = *(long **)(param_1 + 0x278);
    if (plVar2 == plVar1) {
      if ((param_1[0x360] & 1U) != 0) goto LAB_100288afc;
    }
    else {
      plVar1 = *(long **)(param_1 + 0x2f0);
      if ((plVar2 == plVar1) && (param_1[0x361] == '\x01')) goto LAB_100288afc;
    }
    return;
  }
LAB_100288afc:
                    /* WARNING: Could not recover jumptable at 0x000100288b08. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*plVar1 + 0x2a0))(plVar1,1);
  return;
}

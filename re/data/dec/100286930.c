// ==== onPressed @ 100286930 ====

/* DlgPVPBattleResult::onPressed(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void DlgPVPBattleResult::onPressed(char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  long *plVar1;
  
  plVar1 = *(long **)(param_1 + 0x4d8);
  if ((long *)(ulong)(uint)param_3 != plVar1) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00010028694c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*plVar1 + 0x2a0))(plVar1,1);
  return;
}

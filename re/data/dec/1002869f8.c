// ==== onButtonReleasedOutside @ 1002869f8 ====

/* DlgPVPBattleResult::onButtonReleasedOutside(char*, gameswf::character const*, int,
   RenderFX::Cursor const&) */

void DlgPVPBattleResult::onButtonReleasedOutside
               (char *param_1,character *param_2,int param_3,Cursor *param_4)

{
                    /* WARNING: Could not recover jumptable at 0x000100286a00. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(long *)param_1 + 0x38))(param_1,param_2,param_3);
  return;
}

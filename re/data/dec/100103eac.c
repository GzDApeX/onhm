// ==== SetGiverStatus @ 100103eac ====

/* Creature::SetGiverStatus(QuestStatus) */

void __thiscall Creature::SetGiverStatus(Creature *this,int param_2)

{
  if (*(int *)(this + 0x114) == param_2) {
    return;
  }
  *(int *)(this + 0x114) = param_2;
                    /* WARNING: Could not recover jumptable at 0x000100103ec8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(long *)this + 0xa8))();
  return;
}

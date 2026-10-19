// ==== RemoveMate @ 100363478 ====

/* IGM::RemoveMate(unsigned long long) */

void __thiscall IGM::RemoveMate(IGM *this,ulonglong param_1)

{
  if (*(DlgTeam **)(*(long *)PTR_s_instance_100f7db78 + 0x350) != (DlgTeam *)0x0) {
    DlgTeam::RemoveMate(*(DlgTeam **)(*(long *)PTR_s_instance_100f7db78 + 0x350),param_1);
    return;
  }
  return;
}

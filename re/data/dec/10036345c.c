// ==== SetInvited @ 10036345c ====

/* IGM::SetInvited(unsigned long long, char const*) */

void __thiscall IGM::SetInvited(IGM *this,ulonglong param_1,char *param_2)

{
  if (*(DlgTeam **)(*(long *)PTR_s_instance_100f7db78 + 0x350) != (DlgTeam *)0x0) {
    DlgTeam::SetInvited(*(DlgTeam **)(*(long *)PTR_s_instance_100f7db78 + 0x350),param_1,param_2);
    return;
  }
  return;
}

// ==== UpdateTeamMate @ 100360ee0 ====

/* IGM::UpdateTeamMate() */

void IGM::UpdateTeamMate(void)

{
  if (*(DlgTeam **)(*(long *)PTR_s_instance_100f7db78 + 0x350) != (DlgTeam *)0x0) {
    DlgTeam::UpdateTeamMate(*(DlgTeam **)(*(long *)PTR_s_instance_100f7db78 + 0x350));
    return;
  }
  return;
}

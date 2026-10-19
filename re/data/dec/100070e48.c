// ==== HandleTeamCreate @ 100070e48 ====

/* CGameSession::HandleTeamCreate(INetPacket&) */

void __thiscall CGameSession::HandleTeamCreate(CGameSession *this,INetPacket *param_1)

{
  Team *this_00;
  long lVar1;
  
  if (*(long *)(this + 0x5c0) != 0) {
    this_00 = *(Team **)(*(long *)(this + 0x5c0) + 0x8918);
    if (this_00 == (Team *)0x0) {
      this_00 = operator_new(0x68);
      Team::Team(this_00);
      *(Team **)(*(long *)(this + 0x5c0) + 0x8918) = this_00;
    }
    Team::LoadTeamByPacket(this_00,param_1);
    lVar1 = *(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178);
    if ((lVar1 != 0) && (*(char *)(lVar1 + 0x7fc) == '\x01')) {
      IGM::UpdateTeamMate();
      if (*(DlgTopBar **)(lVar1 + 0x298) != (DlgTopBar *)0x0) {
        DlgTopBar::UpdateItem(*(DlgTopBar **)(lVar1 + 0x298));
        return;
      }
    }
  }
  return;
}

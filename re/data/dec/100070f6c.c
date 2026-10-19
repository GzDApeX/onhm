// ==== HandleTeamMemberAdd @ 100070f6c ====

/* CGameSession::HandleTeamMemberAdd(INetPacket&) */

void CGameSession::HandleTeamMemberAdd(INetPacket *param_1)

{
  long lVar1;
  
  if (*(INetPacket **)(*(long *)(param_1 + 0x5c0) + 0x8918) != (INetPacket *)0x0) {
    Team::LoadMemberByPacket(*(INetPacket **)(*(long *)(param_1 + 0x5c0) + 0x8918));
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

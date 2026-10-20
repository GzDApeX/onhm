// ==== HandleArenaGetTopPlayerData @ 1000647c0 ====

/* CGameSession::HandleArenaGetTopPlayerData(INetPacket&) */

void CGameSession::HandleArenaGetTopPlayerData(INetPacket *param_1)

{
  int iVar1;
  DlgPVPTopList *this;
  
  CArena::LoadPVPTopListFromNetpack((INetPacket *)&IGM::s_arena);
  if ((*(long *)PTR_s_instance_100f7db78 != 0) &&
     (this = *(DlgPVPTopList **)(*(long *)PTR_s_instance_100f7db78 + 0x470),
     this != (DlgPVPTopList *)0x0)) {
    iVar1 = (**(code **)(*(long *)this + 0xa0))(this);
    if (iVar1 != 0) {
      DlgPVPTopList::SetNeedRefresh(this,true);
      return;
    }
    DlgPVPTopList::SetArenaTypeAndShow(this,0);
    return;
  }
  return;
}

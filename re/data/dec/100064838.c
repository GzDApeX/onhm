// ==== HandleArenaGetSearchFromTopList @ 100064838 ====

/* CGameSession::HandleArenaGetSearchFromTopList(INetPacket&) */

CGameSession * __thiscall
CGameSession::HandleArenaGetSearchFromTopList(CGameSession *this,INetPacket *param_1)

{
  DlgPVPTopList *this_00;
  CGameSession *pCVar1;
  
  if ((*(long *)PTR_s_instance_100f7db78 != 0) &&
     (this_00 = *(DlgPVPTopList **)(*(long *)PTR_s_instance_100f7db78 + 0x470),
     this = (CGameSession *)0x0, this_00 != (DlgPVPTopList *)0x0)) {
    pCVar1 = (CGameSession *)DlgPVPTopList::LoadSearchInfo(this_00,param_1);
    return pCVar1;
  }
  return this;
}

// ==== HandleGetPlayerTodayCompleteDun @ 100045464 ====

/* CGameSession::HandleGetPlayerTodayCompleteDun(INetPacket&) */

void __thiscall
CGameSession::HandleGetPlayerTodayCompleteDun(CGameSession *this,INetPacket *param_1)

{
  DlgEventBook *this_00;
  
  if (*(CDailyDungeon **)PTR_s_instance_100f7dab0 != (CDailyDungeon *)0x0) {
    CDailyDungeon::LoadCompleteDunFromPacket(*(CDailyDungeon **)PTR_s_instance_100f7dab0,param_1);
  }
  if ((*(long *)PTR_s_instance_100f7db78 != 0) &&
     (this_00 = *(DlgEventBook **)(*(long *)PTR_s_instance_100f7db78 + 0x5c8),
     this_00 != (DlgEventBook *)0x0)) {
    DlgEventBook::OnDailyDungeonUpdate(this_00);
    return;
  }
  return;
}

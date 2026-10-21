// ==== HandleGetDailyDungeon @ 100045354 ====

/* CGameSession::HandleGetDailyDungeon(INetPacket&) */

void __thiscall CGameSession::HandleGetDailyDungeon(CGameSession *this,INetPacket *param_1)

{
  if (*(CDailyDungeon **)PTR_s_instance_100f7dab0 != (CDailyDungeon *)0x0) {
    CDailyDungeon::LoadDailyDungeonFromPacket(*(CDailyDungeon **)PTR_s_instance_100f7dab0,param_1);
    return;
  }
  return;
}

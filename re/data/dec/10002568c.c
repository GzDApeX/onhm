// ==== HandleQuestComplete @ 10002568c ====

/* CGameSession::HandleQuestComplete(INetPacket&) */

void __thiscall CGameSession::HandleQuestComplete(CGameSession *this,INetPacket *param_1)

{
  if (*(Hero **)(this + 0x5c0) != (Hero *)0x0) {
    Hero::HandleCompleteQuest(*(Hero **)(this + 0x5c0),param_1);
    return;
  }
  return;
}

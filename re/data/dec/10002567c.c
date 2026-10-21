// ==== HandleQuestAccept @ 10002567c ====

/* CGameSession::HandleQuestAccept(INetPacket&) */

void __thiscall CGameSession::HandleQuestAccept(CGameSession *this,INetPacket *param_1)

{
  if (*(Hero **)(this + 0x5c0) != (Hero *)0x0) {
    Hero::HandleAcceptQuest(*(Hero **)(this + 0x5c0),param_1);
    return;
  }
  return;
}

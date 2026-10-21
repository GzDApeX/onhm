// ==== HandleRequestCreatureQuest @ 10002566c ====

/* CGameSession::HandleRequestCreatureQuest(INetPacket&) */

void CGameSession::HandleRequestCreatureQuest(INetPacket *param_1)

{
  if (*(INetPacket **)(param_1 + 0x5c0) != (INetPacket *)0x0) {
    Hero::HandleGetQuests(*(INetPacket **)(param_1 + 0x5c0));
    return;
  }
  return;
}

// ==== HandleQuestShared @ 100025a68 ====

/* CGameSession::HandleQuestShared(INetPacket&) */

void CGameSession::HandleQuestShared(INetPacket *param_1)

{
  if (*(long *)(param_1 + 0x5c0) != 0) {
    DlgQuestLog::ShowShareQuery(*(INetPacket **)(*(long *)PTR_s_instance_100f7db78 + 0x300));
    return;
  }
  return;
}

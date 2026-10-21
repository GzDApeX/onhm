// ==== HandleArenaAbort @ 100064770 ====

/* CGameSession::HandleArenaAbort(INetPacket&) */

void CGameSession::HandleArenaAbort(INetPacket *param_1)

{
  *(undefined2 *)(param_1 + 0x5f0) = 0;
  *(undefined8 *)(param_1 + 0x5fc) = 0;
  *(undefined8 *)(param_1 + 0x5f4) = 0;
  CArena::SetState((CArena *)&IGM::s_arena,0);
  return;
}

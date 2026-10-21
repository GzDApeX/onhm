// ==== MsgTimerCallback @ 10020d9d4 ====

/* DlgDuel::MsgTimerCallback(void*) */

void DlgDuel::MsgTimerCallback(void *param_1)

{
  *(undefined1 *)((long)param_1 + 0x259) = 0;
  *(undefined1 *)((long)param_1 + 0x256) = 0;
  CGameSession::SendDuelOutOfRange(*(CGameSession **)PTR_s_instance_100f7da70);
  return;
}

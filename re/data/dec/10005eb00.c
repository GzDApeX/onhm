// ==== HandleMail @ 10005eb00 ====

/* CGameSession::HandleMail(INetPacket&) */

void CGameSession::HandleMail(INetPacket *param_1)

{
  MailSystem::HandleMailPacket(*(INetPacket **)(*(long *)PTR_s_instance_100f7db88 + 400));
  return;
}

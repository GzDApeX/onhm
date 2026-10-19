// ==== HandleChatGetPlayerInfo @ 10005d024 ====

/* CGameSession::HandleChatGetPlayerInfo(INetPacket&) */

void __thiscall CGameSession::HandleChatGetPlayerInfo(CGameSession *this,INetPacket *param_1)

{
  if (*(DlgChatPlayerInfo **)(*(long *)PTR_s_instance_100f7db78 + 0x5f0) != (DlgChatPlayerInfo *)0x0
     ) {
    DlgChatPlayerInfo::HandleChatGetPlayerInfo
              (*(DlgChatPlayerInfo **)(*(long *)PTR_s_instance_100f7db78 + 0x5f0),param_1);
    return;
  }
  return;
}

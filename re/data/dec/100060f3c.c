// ==== HandleServerChatCdTimeError @ 100060f3c ====

/* CGameSession::HandleServerChatCdTimeError(INetPacket&) */

INetPacket * CGameSession::HandleServerChatCdTimeError(INetPacket *param_1)

{
  undefined8 uVar1;
  long lVar2;
  
  lVar2 = *(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178);
  if ((lVar2 != 0) && (*(char *)(lVar2 + 0x7fc) == '\x01')) {
    uVar1 = CStringManager::GetString(0x597);
    param_1 = (INetPacket *)IGM::ReceiveMsg(lVar2,9,0,"",0,"",uVar1,0,0xffffffff);
  }
  return param_1;
}

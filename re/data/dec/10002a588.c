// ==== HandleSendItemNotice @ 10002a588 ====

/* CGameSession::HandleSendItemNotice(INetPacket&) */

void CGameSession::HandleSendItemNotice(INetPacket *param_1)

{
  long lVar1;
  undefined8 uVar2;
  
  lVar1 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (lVar1 != 0) {
    uVar2 = CStringManager::GetString(0x771);
    Hero::ReportError(uVar2,0xff00ffff,0,0);
    return;
  }
  return;
}

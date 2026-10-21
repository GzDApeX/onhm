// ==== HandleItemStorageBank @ 10004fca8 ====

/* CGameSession::HandleItemStorageBank(INetPacket&) */

void __thiscall CGameSession::HandleItemStorageBank(CGameSession *this,INetPacket *param_1)

{
  long lVar1;
  
  lVar1 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  ItemStorage::LoadFromBankPacket(*(ItemStorage **)(lVar1 + 0x8900),param_1);
  return;
}

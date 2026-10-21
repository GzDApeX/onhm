// ==== HandleGetVIPStatus @ 100044b6c ====

/* CGameSession::HandleGetVIPStatus(INetPacket&) */

void __thiscall CGameSession::HandleGetVIPStatus(CGameSession *this,INetPacket *param_1)

{
  Player *this_00;
  
  this_00 = (Player *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if ((this_00 != (Player *)0x0) && (*(long *)(param_1 + 0x28) != *(long *)(param_1 + 0x18))) {
    Player::LoadFromVipInfoPacket(this_00,param_1);
    return;
  }
  return;
}

// ==== HandleUpdateObjectStatus @ 10002474c ====

/* CGameSession::HandleUpdateObjectStatus(INetPacket&) */

void __thiscall CGameSession::HandleUpdateObjectStatus(CGameSession *this,INetPacket *param_1)

{
  ObjectServer::UpdateObjectStatus(*(ObjectServer **)PTR_s_instance_100f7daa0,param_1);
  return;
}

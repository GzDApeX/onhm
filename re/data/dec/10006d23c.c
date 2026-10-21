// ==== HandleAuraAdd @ 10006d23c ====

/* CGameSession::HandleAuraAdd(INetPacket&) */

void __thiscall CGameSession::HandleAuraAdd(CGameSession *this,INetPacket *param_1)

{
  Unit *this_00;
  ulonglong uVar1;
  
  uVar1 = *(ulonglong *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
  *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 8;
  this_00 = (Unit *)ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,uVar1);
  if (this_00 != (Unit *)0x0) {
    Unit::LoadAndAddAura(this_00,param_1);
    return;
  }
  return;
}

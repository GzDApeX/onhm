// ==== HandleRideOnMount @ 1000210e4 ====

/* CGameSession::HandleRideOnMount(INetPacket&) */

void __thiscall CGameSession::HandleRideOnMount(CGameSession *this,INetPacket *param_1)

{
  Unit *this_00;
  ulonglong uVar1;
  
  uVar1 = *(ulonglong *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
  *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 8;
  this_00 = (Unit *)ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,uVar1);
  if (this_00 != (Unit *)0x0) {
    Unit::ReceiveMountPacket(this_00,param_1);
                    /* WARNING: Could not recover jumptable at 0x00010002113c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(*(long *)this_00 + 0xb0))(this_00,0);
    return;
  }
  return;
}

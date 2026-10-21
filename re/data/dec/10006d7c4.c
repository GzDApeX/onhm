// ==== HandleSpellChannelStart @ 10006d7c4 ====

/* CGameSession::HandleSpellChannelStart(INetPacket&) */

void CGameSession::HandleSpellChannelStart(INetPacket *param_1)

{
  ulong uVar1;
  Unit *pUVar2;
  long in_x1;
  ulonglong in_x8;
  ulong uVar3;
  ulong unaff_x19;
  
  uVar3 = *(ulong *)(in_x1 + 0x18);
  uVar1 = uVar3 + 8;
  if (uVar1 <= *(ulong *)(in_x1 + 0x28)) {
    in_x8 = *(ulonglong *)(*(long *)(in_x1 + 0x10) + uVar3);
    *(ulong *)(in_x1 + 0x18) = uVar1;
    uVar3 = uVar1;
  }
  if (uVar3 + 4 <= *(ulong *)(in_x1 + 0x28)) {
    unaff_x19 = (ulong)*(uint *)(*(long *)(in_x1 + 0x10) + uVar3);
    *(ulong *)(in_x1 + 0x18) = uVar3 + 4;
  }
  pUVar2 = (Unit *)ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,in_x8);
  if (pUVar2 == (Unit *)0x0) {
    return;
  }
  Unit::SetSpellCastTime(pUVar2,unaff_x19,unaff_x19,2,0);
  return;
}

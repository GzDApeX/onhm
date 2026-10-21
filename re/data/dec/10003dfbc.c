// ==== HandlePlayerGoldCount @ 10003dfbc ====

/* CGameSession::HandlePlayerGoldCount(INetPacket&) */

void __thiscall CGameSession::HandlePlayerGoldCount(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  Object *this_00;
  CStoreFacade *this_01;
  ulong uVar2;
  long lVar3;
  ulonglong unaff_x20;
  uint unaff_w21;
  
  uVar2 = *(ulong *)(param_1 + 0x18);
  uVar1 = uVar2 + 8;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    unaff_x20 = *(ulonglong *)(*(long *)(param_1 + 0x10) + uVar2);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar2 = uVar1;
  }
  if (uVar2 + 4 <= *(ulong *)(param_1 + 0x28)) {
    unaff_w21 = *(uint *)(*(long *)(param_1 + 0x10) + uVar2);
    *(ulong *)(param_1 + 0x18) = uVar2 + 4;
  }
  _printf("CGameSession::HandlePlayerGoldCount: playerid:%d, gold count:%d\n");
  if (((*(long *)PTR_s_instance_100f7db80 != 0) &&
      (lVar3 = *(long *)(*(long *)PTR_s_instance_100f7db80 + 0x278), lVar3 != 0)) &&
     (((this_00 = *(Object **)(lVar3 + 0x3b8), this_00 != (Object *)0x0 &&
       (*(ulonglong *)(this_00 + 8) == unaff_x20)) ||
      ((((this_00 = *(Object **)(lVar3 + 0x3c0), this_00 != (Object *)0x0 &&
         (*(ulonglong *)(this_00 + 8) == unaff_x20)) ||
        ((this_00 = *(Object **)(lVar3 + 0x3c8), this_00 != (Object *)0x0 &&
         (*(ulonglong *)(this_00 + 8) == unaff_x20)))) ||
       (((this_00 = *(Object **)(lVar3 + 0x3d0), this_00 != (Object *)0x0 &&
         (*(ulonglong *)(this_00 + 8) == unaff_x20)) ||
        ((this_00 = *(Object **)(lVar3 + 0x3d8), this_00 != (Object *)0x0 &&
         (*(ulonglong *)(this_00 + 8) == unaff_x20)))))))))) {
    Object::SetU32Value(this_00,0x3b,unaff_w21);
    _printf(
           "CGameSession::HandlePlayerGoldCount: find player and already set gold count on this player."
           );
  }
  this_01 = (CStoreFacade *)Game::GetStore(*(Game **)PTR_s_instance_100f7db88);
  if (this_01 == (CStoreFacade *)0x0) {
    return;
  }
  CStoreFacade::setPlayerGoldCount(this_01,unaff_x20,(string *)(this + 0x11860),unaff_w21);
  return;
}

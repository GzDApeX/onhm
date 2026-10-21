// ==== HandleBindGoldOnPlayerResp @ 10003de44 ====

/* CGameSession::HandleBindGoldOnPlayerResp(INetPacket&) */

void __thiscall CGameSession::HandleBindGoldOnPlayerResp(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  Object *pOVar2;
  CStoreFacade *this_00;
  ulong uVar3;
  long lVar4;
  ulonglong unaff_x20;
  uint unaff_w21;
  
  uVar3 = *(ulong *)(param_1 + 0x18);
  uVar1 = uVar3 + 8;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    unaff_x20 = *(ulonglong *)(*(long *)(param_1 + 0x10) + uVar3);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar3 = uVar1;
  }
  if (uVar3 + 4 <= *(ulong *)(param_1 + 0x28)) {
    unaff_w21 = *(uint *)(*(long *)(param_1 + 0x10) + uVar3);
    *(ulong *)(param_1 + 0x18) = uVar3 + 4;
  }
  _printf("CGameSession::HandleBindGoldOnPlayerResp: playerid:%d, gold count:%d\n");
  if (*(long *)PTR_s_instance_100f7db80 == 0) {
    if (*(long *)PTR_s_instance_100f7db78 != 0) {
      pOVar2 = (Object *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
      Object::SetU32Value(pOVar2,0x3b,unaff_w21);
    }
  }
  else {
    lVar4 = *(long *)(*(long *)PTR_s_instance_100f7db80 + 0x278);
    if ((lVar4 != 0) &&
       ((((((pOVar2 = *(Object **)(lVar4 + 0x3b8), pOVar2 != (Object *)0x0 &&
            (*(ulonglong *)(pOVar2 + 8) == unaff_x20)) ||
           ((pOVar2 = *(Object **)(lVar4 + 0x3c0), pOVar2 != (Object *)0x0 &&
            (*(ulonglong *)(pOVar2 + 8) == unaff_x20)))) ||
          ((pOVar2 = *(Object **)(lVar4 + 0x3c8), pOVar2 != (Object *)0x0 &&
           (*(ulonglong *)(pOVar2 + 8) == unaff_x20)))) ||
         ((pOVar2 = *(Object **)(lVar4 + 0x3d0), pOVar2 != (Object *)0x0 &&
          (*(ulonglong *)(pOVar2 + 8) == unaff_x20)))) ||
        ((pOVar2 = *(Object **)(lVar4 + 0x3d8), pOVar2 != (Object *)0x0 &&
         (*(ulonglong *)(pOVar2 + 8) == unaff_x20)))))) {
      Object::SetU32Value(pOVar2,0x3b,unaff_w21);
      _printf(
             "CGameSession::HandleBindGoldOnPlayerResp: find player and already set gold count on this player."
             );
    }
  }
  this_00 = (CStoreFacade *)Game::GetStore(*(Game **)PTR_s_instance_100f7db88);
  if (this_00 == (CStoreFacade *)0x0) {
    return;
  }
  CStoreFacade::setPlayerGoldCount(this_00,unaff_x20,(string *)(this + 0x11860),unaff_w21);
  return;
}

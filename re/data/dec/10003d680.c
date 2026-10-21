// ==== HandleBindGoldOnPlayerInGameBuyGold @ 10003d680 ====

/* CGameSession::HandleBindGoldOnPlayerInGameBuyGold(INetPacket&) */

void CGameSession::HandleBindGoldOnPlayerInGameBuyGold(INetPacket *param_1)

{
  ulong uVar1;
  Object *pOVar2;
  long in_x1;
  long in_x8;
  ulong uVar3;
  long lVar4;
  uint unaff_w19;
  
  uVar3 = *(ulong *)(in_x1 + 0x18);
  uVar1 = uVar3 + 8;
  if (uVar1 <= *(ulong *)(in_x1 + 0x28)) {
    in_x8 = *(long *)(*(long *)(in_x1 + 0x10) + uVar3);
    *(ulong *)(in_x1 + 0x18) = uVar1;
    uVar3 = uVar1;
  }
  if (uVar3 + 4 <= *(ulong *)(in_x1 + 0x28)) {
    unaff_w19 = *(uint *)(*(long *)(in_x1 + 0x10) + uVar3);
    *(ulong *)(in_x1 + 0x18) = uVar3 + 4;
  }
  if (*(long *)PTR_s_instance_100f7db80 == 0) {
    if (*(long *)PTR_s_instance_100f7db78 != 0) {
      pOVar2 = (Object *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
      Object::SetU32Value(pOVar2,0x3b,unaff_w19);
    }
  }
  else {
    lVar4 = *(long *)(*(long *)PTR_s_instance_100f7db80 + 0x278);
    if ((lVar4 != 0) &&
       ((((((pOVar2 = *(Object **)(lVar4 + 0x3b8), pOVar2 != (Object *)0x0 &&
            (*(long *)(pOVar2 + 8) == in_x8)) ||
           ((pOVar2 = *(Object **)(lVar4 + 0x3c0), pOVar2 != (Object *)0x0 &&
            (*(long *)(pOVar2 + 8) == in_x8)))) ||
          ((pOVar2 = *(Object **)(lVar4 + 0x3c8), pOVar2 != (Object *)0x0 &&
           (*(long *)(pOVar2 + 8) == in_x8)))) ||
         ((pOVar2 = *(Object **)(lVar4 + 0x3d0), pOVar2 != (Object *)0x0 &&
          (*(long *)(pOVar2 + 8) == in_x8)))) ||
        ((pOVar2 = *(Object **)(lVar4 + 0x3d8), pOVar2 != (Object *)0x0 &&
         (*(long *)(pOVar2 + 8) == in_x8)))))) {
      Object::SetU32Value(pOVar2,0x3b,unaff_w19);
      _printf(
             "CGameSession::HandleBindGoldOnPlayerResp: find player and already set gold count on this player."
             );
    }
  }
  CharactersTransferGold::SetAccountGold(*(CharactersTransferGold **)PTR_s_instance_100f7db70,0);
  return;
}

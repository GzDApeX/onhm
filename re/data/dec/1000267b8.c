// ==== HandleAuctionRequest @ 1000267b8 ====

/* CGameSession::HandleAuctionRequest(INetPacket&) */

void CGameSession::HandleAuctionRequest(INetPacket *param_1)

{
  undefined *puVar1;
  int iVar2;
  Unit *this;
  long lVar3;
  long *plVar4;
  
  this = (Unit *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if ((((this != (Unit *)0x0) &&
       (lVar3 = Unit::GetTarget(this), puVar1 = PTR_s_instance_100f7db78, lVar3 != 0)) &&
      (**(int **)(lVar3 + 0x18) == 0x40a)) && ((*(byte *)(lVar3 + 0x632) >> 5 & 1) != 0)) {
    plVar4 = *(long **)(*(long *)PTR_s_instance_100f7db78 + 0x448);
    if (plVar4 != (long *)0x0) {
      iVar2 = (**(code **)(**(long **)(*(long *)PTR_s_instance_100f7db78 + 0x360) + 0xa0))();
      if (iVar2 != 0) {
        (**(code **)(**(long **)(*(long *)puVar1 + 0x360) + 200))();
      }
      plVar4[0x1b] = *(long *)(lVar3 + 8);
                    /* WARNING: Could not recover jumptable at 0x000100026864. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (**(code **)(*plVar4 + 0x88))(plVar4,1,1);
      return;
    }
  }
  return;
}

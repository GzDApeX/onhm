// ==== HandleSNSShareReward @ 100050160 ====

/* CGameSession::HandleSNSShareReward(INetPacket&) */

CGameSession * __thiscall CGameSession::HandleSNSShareReward(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  uint uVar2;
  Hero *pHVar3;
  CGameSession *pCVar4;
  ulong unaff_x19;
  
  uVar1 = *(long *)(param_1 + 0x18) + 4;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    uVar2 = *(uint *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    unaff_x19 = (ulong)uVar2;
    *(ulong *)(param_1 + 0x18) = uVar1;
    if (6 < uVar2) {
      return this;
    }
  }
  pHVar3 = (Hero *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (pHVar3 == (Hero *)0x0) {
    return (CGameSession *)0x0;
  }
  pCVar4 = (CGameSession *)Hero::SetGotSNSReward(pHVar3,unaff_x19,1);
  return pCVar4;
}

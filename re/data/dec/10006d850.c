// ==== HandleSpellChannelUpdate @ 10006d850 ====

/* CGameSession::HandleSpellChannelUpdate(INetPacket&) */

void __thiscall CGameSession::HandleSpellChannelUpdate(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  Unit *pUVar3;
  ulong uVar4;
  ulong uVar5;
  ulonglong unaff_x19;
  ulong unaff_x20;
  ulong unaff_x21;
  
  uVar5 = *(ulong *)(param_1 + 0x18);
  uVar1 = uVar5 + 8;
  uVar4 = *(ulong *)(param_1 + 0x28);
  if (uVar1 <= uVar4) {
    unaff_x19 = *(ulonglong *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar5 = uVar1;
  }
  uVar1 = uVar5 + 4;
  if (uVar1 <= uVar4) {
    unaff_x20 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar2 = uVar5 + 8;
    uVar5 = uVar1;
    uVar1 = uVar2;
  }
  if (uVar1 <= uVar4) {
    unaff_x21 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  pUVar3 = (Unit *)ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,unaff_x19);
  if ((pUVar3 != (Unit *)0x0) &&
     (Unit::SetSpellCastTime(pUVar3,unaff_x20,unaff_x21,2,0), (int)unaff_x20 == 0)) {
    StateManager::SetState(*(StateManager **)(pUVar3 + 0x498),0x800,0);
    SpellEffectMgr::RemoveChannellingSpellEffects
              (*(SpellEffectMgr **)PTR_s_instance_100f7db08,unaff_x19);
    return;
  }
  return;
}

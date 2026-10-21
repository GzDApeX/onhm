// ==== HandleSpellInterrupt @ 10006a0d8 ====

/* CGameSession::HandleSpellInterrupt(INetPacket&) */

void __thiscall CGameSession::HandleSpellInterrupt(CGameSession *this,INetPacket *param_1)

{
  uint uVar1;
  Unit *this_00;
  ulong uVar2;
  ulong uVar3;
  ulong uVar4;
  ulonglong uVar5;
  uint uVar6;
  
  uVar3 = *(ulong *)(param_1 + 0x18);
  uVar4 = uVar3 + 8;
  uVar2 = *(ulong *)(param_1 + 0x28);
  if (uVar2 < uVar4) {
    uVar5 = 0;
    uVar4 = uVar3;
  }
  else {
    uVar5 = *(ulonglong *)(*(long *)(param_1 + 0x10) + uVar3);
    *(ulong *)(param_1 + 0x18) = uVar4;
  }
  uVar3 = uVar4 + 4;
  if (uVar2 < uVar3) {
    uVar6 = 0;
  }
  else {
    uVar6 = *(uint *)(*(long *)(param_1 + 0x10) + uVar4);
    *(ulong *)(param_1 + 0x18) = uVar3;
    uVar3 = uVar4 + 8;
  }
  if (uVar3 <= uVar2) {
    *(ulong *)(param_1 + 0x18) = uVar3;
  }
  LootPrizeRouting::SpellInterrupted(uVar5,uVar6);
  this_00 = (Unit *)ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,uVar5);
  if (this_00 != (Unit *)0x0) {
    uVar1 = StateManager::GetState(*(StateManager **)(this_00 + 0x498),2);
    if ((uVar1 & 0xfffff7ff) == 0x3000) {
      if (*(StateManager **)(this_00 + 0x498) != (StateManager *)0x0) {
        StateManager::SetState(*(StateManager **)(this_00 + 0x498),0x800,0);
      }
      Unit::StopCurrentAnimInstSound(this_00);
    }
    if (*(Model **)(this_00 + 0x80) != (Model *)0x0) {
      Model::SetNextUpperAnim(*(Model **)(this_00 + 0x80),"",false,1.0,0);
    }
    Unit::SetSpellCastTime(this_00,0,0,1,uVar6);
    SpellEffectMgr::RemoveSpellEffectByGuid(*(SpellEffectMgr **)PTR_s_instance_100f7db08,uVar5,1);
    return;
  }
  return;
}

// ==== HandleAuraRemove @ 10006d2bc ====

/* CGameSession::HandleAuraRemove(INetPacket&) */

void __thiscall CGameSession::HandleAuraRemove(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  undefined *puVar2;
  uint uVar3;
  long lVar4;
  ulong uVar5;
  ulong uVar6;
  ulong uVar7;
  ulonglong unaff_x19;
  ulong unaff_x20;
  uint unaff_w21;
  undefined8 local_40;
  undefined4 local_38;
  
  uVar7 = *(ulong *)(param_1 + 0x18);
  uVar1 = uVar7 + 8;
  uVar5 = *(ulong *)(param_1 + 0x28);
  uVar6 = uVar1;
  if (uVar1 <= uVar5) {
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar6 = uVar7 + 0x10;
    uVar7 = uVar1;
  }
  if (uVar6 <= uVar5) {
    unaff_x19 = *(ulonglong *)(*(long *)(param_1 + 0x10) + uVar7);
    *(ulong *)(param_1 + 0x18) = uVar6;
    uVar7 = uVar6;
  }
  uVar1 = uVar7 + 4;
  if (uVar1 <= uVar5) {
    unaff_w21 = *(uint *)(*(long *)(param_1 + 0x10) + uVar7);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar6 = uVar7 + 8;
    uVar7 = uVar1;
    uVar1 = uVar6;
  }
  if (uVar1 <= uVar5) {
    unaff_x20 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar7);
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  lVar4 = ObjectMgr::GetUnit(*(ObjectMgr **)PTR_s_instance_100f7dbe0,unaff_x19);
  if (lVar4 != 0) {
    BuffDataList::removeItem(*(BuffDataList **)(lVar4 + 0x5e8),unaff_w21);
    uVar3 = StateManager::GetState(*(StateManager **)(lVar4 + 0x498),2);
    if (((uVar3 & 0xfffff7ff) == 0x3000) && (unaff_w21 == *(uint *)(lVar4 + 0x5c8))) {
      StateManager::SetState(*(StateManager **)(lVar4 + 0x498),0x800,0);
      if (*(Model **)(lVar4 + 0x80) != (Model *)0x0) {
        Model::SetNextUpperAnim(*(Model **)(lVar4 + 0x80),"",false,1.0,0);
      }
    }
  }
  puVar2 = PTR_s_instance_100f7db08;
  local_40 = 0;
  local_38 = 0;
  SpellEffectMgr::AddSpellEffect
            (*(SpellEffectMgr **)PTR_s_instance_100f7db08,unaff_x19,unaff_x20,6,&local_40);
  SpellEffectMgr::RemoveAurasEffect(*(SpellEffectMgr **)puVar2,unaff_x19,(uint)unaff_x20);
  return;
}

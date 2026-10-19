// ==== HandleObjectCreate @ 100024140 ====

/* CGameSession::HandleObjectCreate(INetPacket&) */

void __thiscall CGameSession::HandleObjectCreate(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  undefined *puVar2;
  int iVar3;
  Item *this_00;
  char *pcVar4;
  uint uVar5;
  ulonglong uVar6;
  ItemStorage *this_01;
  
  uVar1 = *(long *)(param_1 + 0x18) + 8;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    uVar6 = *(ulonglong *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
    puVar2 = PTR_s_instance_100f7daa0;
    uVar5 = (uint)(uVar6 >> 0x20);
    if (((uVar5 ^ 0xffffffff) & 0x12) == 0) {
      ObjectServer::SpawnStaticObject(*(ObjectServer **)PTR_s_instance_100f7daa0,uVar6,param_1);
    }
    else if (((uVar5 ^ 0xffffffff) & 10) == 0) {
      ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,uVar6);
      ObjectServer::SpawnUnit(*(ObjectServer **)puVar2,uVar6,param_1);
    }
    else if (uVar5 == 0x802) {
      ObjectServer::SpawnEtherealObject(*(ObjectServer **)PTR_s_instance_100f7daa0,uVar6,param_1);
    }
    else if (uVar5 == 4) {
      this_01 = *(ItemStorage **)(*(long *)(this + 0x5c0) + 0x8900);
      this_00 = (Item *)ItemStorage::CreateItemByPacket(this_01,param_1);
      if (this_00 != (Item *)0x0) {
        *(ulonglong *)(this_00 + 8) = uVar6;
        ItemStorage::AddItemToSlot(this_01,this_00,*(int *)(this_00 + 0x20));
        (**(code **)(**(long **)(this + 0x5c0) + 0x3b8))();
        iVar3 = Item::IsMountSummon(this_00);
        puVar2 = PTR_s_instance_100f7dbd8;
        if (iVar3 != 0) {
          TeachMgr::CheckHint(*(TeachMgr **)PTR_s_instance_100f7dbd8,0x29,(LocatableObject *)0x0);
        }
        iVar3 = Item::IsResgents(this_00);
        if (iVar3 != 0) {
          TeachMgr::CheckHint(*(TeachMgr **)puVar2,0x38,(LocatableObject *)0x0);
        }
      }
    }
    if (*(ulonglong *)(*(long *)PTR_s_instance_100f7dbe0 + 0x88) != uVar6) {
      return;
    }
  }
  OnHeroCreated(this);
  pcVar4 = *(char **)(*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x110) + 0x58);
  if (pcVar4 == (char *)0x0) {
    return;
  }
  GS_GamePlay::CompleteDelayedAuthorityRelocation(pcVar4);
  return;
}

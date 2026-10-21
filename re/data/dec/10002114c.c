// ==== HandleDailyBonus @ 10002114c ====

/* CGameSession::HandleDailyBonus(INetPacket&) */

void __thiscall CGameSession::HandleDailyBonus(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  undefined *puVar2;
  CTableCache *pCVar3;
  undefined4 uVar4;
  int iVar5;
  Item *this_00;
  undefined1 *puVar6;
  long lVar7;
  ItemPrototype aIStack_2c0 [392];
  void *local_138;
  char local_121;
  void *local_110;
  char local_f9;
  void *local_d0;
  char local_b9;
  void *local_a8;
  char local_91;
  void *local_90;
  void *local_88;
  
  uVar1 = *(long *)(param_1 + 0x18) + 4;
  if (*(ulong *)(param_1 + 0x28) < uVar1) {
    iVar5 = 0;
  }
  else {
    iVar5 = *(int *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  DlgDailyBonus::s_bHasDailyBonus = 1;
  DlgDailyBonus::s_dailyBonusDays = iVar5;
  ItemPrototype::ItemPrototype(aIStack_2c0);
  puVar2 = PTR_s_instance_100f7da60;
  lVar7 = 0;
  uVar4 = 0;
  this_00 = (Item *)&DlgDailyBonus::s_pItemProtoDailyBonus;
  puVar6 = &DlgDailyBonus::s_pItemDailyBonus;
  do {
    if ((lVar7 < iVar5) || (lVar7 == 6)) {
      uVar1 = *(long *)(param_1 + 0x18) + 4;
      if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
        uVar4 = *(undefined4 *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
        *(ulong *)(param_1 + 0x18) = uVar1;
      }
      pCVar3 = DatabaseMgr::GetTable<ItemDisplayInfo>(*(DatabaseMgr **)puVar2);
      (**(code **)(*(long *)pCVar3 + 0x18))(pCVar3,uVar4,puVar6);
      pCVar3 = DatabaseMgr::GetTable<ItemPrototype>(*(DatabaseMgr **)puVar2);
      (**(code **)(*(long *)pCVar3 + 0x18))(pCVar3,uVar4,aIStack_2c0);
      Item::LoadFromItemProto(this_00,aIStack_2c0);
    }
    lVar7 = lVar7 + 1;
    this_00 = this_00 + 0x100;
    puVar6 = puVar6 + 0x80;
  } while (lVar7 != 7);
  if (local_90 != (void *)0x0) {
    local_88 = local_90;
    operator_delete(local_90);
  }
  if (local_91 < '\0') {
    operator_delete(local_a8);
  }
  if (local_b9 < '\0') {
    operator_delete(local_d0);
  }
  if (local_f9 < '\0') {
    operator_delete(local_110);
  }
  if (local_121 < '\0') {
    operator_delete(local_138);
  }
  return;
}

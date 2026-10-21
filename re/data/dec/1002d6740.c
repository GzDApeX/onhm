// ==== HandleAcceptLottoItem @ 1002d6740 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CStoreLotto::HandleAcceptLottoItem(INetPacket&) */

void __thiscall CStoreLotto::HandleAcceptLottoItem(CStoreLotto *this,INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  undefined4 uVar3;
  int iVar4;
  CTableCache *pCVar5;
  char *pcVar6;
  long lVar7;
  ulong uVar8;
  undefined4 uVar9;
  ulong unaff_x19;
  int unaff_w20;
  Item aIStack_5c0 [256];
  ItemPrototype aIStack_4c0 [392];
  void *local_338;
  char local_321;
  void *local_310;
  char local_2f9;
  void *local_2d0;
  char local_2b9;
  void *local_2a8;
  char local_291;
  void *local_290;
  void *local_288;
  char local_250;
  undefined7 uStack_24f;
  char local_239;
  char acStack_238 [512];
  long local_38;
  
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  uVar8 = *(ulong *)(param_1 + 0x18);
  uVar1 = uVar8 + 4;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    unaff_w20 = *(int *)(*(long *)(param_1 + 0x10) + uVar8);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar2 = uVar8 + 8;
    uVar8 = uVar1;
    uVar1 = uVar2;
  }
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    unaff_x19 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar8);
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  local_239 = '\0';
  local_250 = '\0';
  ItemPrototype::ItemPrototype(aIStack_4c0);
  pCVar5 = DatabaseMgr::GetTable<ItemPrototype>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
  iVar4 = (**(code **)(*(long *)pCVar5 + 0x18))(pCVar5,unaff_x19,aIStack_4c0);
  if (iVar4 == 0) goto LAB_1002d68f4;
  Item::Item(aIStack_5c0);
  Item::LoadFromItemProto(aIStack_5c0,aIStack_4c0);
  Item::GetName(aIStack_5c0);
  std::string::assign(&local_250);
  uVar3 = _DAT_100fecd74;
  uVar9 = 0;
  if (unaff_w20 < 0x601d) {
    if (unaff_w20 == 0x6000) {
      pcVar6 = (char *)CStringManager::GetString(0x63a);
      goto LAB_1002d6898;
    }
    if (unaff_w20 == 0x6004) {
      pcVar6 = (char *)CStringManager::GetString(0x63b);
      goto LAB_1002d6898;
    }
  }
  else {
    if (unaff_w20 == 0x601d) {
      pcVar6 = (char *)CStringManager::GetString(0x63c);
    }
    else {
      if (unaff_w20 != 0x601e) goto LAB_1002d68c4;
      pcVar6 = (char *)CStringManager::GetString(0x63b);
    }
LAB_1002d6898:
    _snprintf(acStack_238,0x200,pcVar6);
    uVar9 = uVar3;
  }
LAB_1002d68c4:
  lVar7 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (lVar7 != 0) {
    Hero::ReportError(acStack_238,uVar9,1,0);
  }
  Item::~Item(aIStack_5c0);
LAB_1002d68f4:
  s_bDisable_close = 0;
  if (local_290 != (void *)0x0) {
    local_288 = local_290;
    operator_delete(local_290);
  }
  if (local_291 < '\0') {
    operator_delete(local_2a8);
  }
  if (local_2b9 < '\0') {
    operator_delete(local_2d0);
  }
  if (local_2f9 < '\0') {
    operator_delete(local_310);
  }
  if (local_321 < '\0') {
    operator_delete(local_338);
  }
  if (local_239 < '\0') {
    operator_delete((void *)CONCAT71(uStack_24f,local_250));
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_38) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}

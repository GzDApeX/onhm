// ==== SetItem @ 100317150 ====

/* DlgTrade::SetItem(int) */

undefined8 __thiscall DlgTrade::SetItem(DlgTrade *this,int param_1)

{
  uint uVar1;
  uint uVar2;
  undefined *puVar3;
  bool bVar4;
  int iVar5;
  long lVar6;
  long lVar7;
  ulong uVar8;
  char *pcVar9;
  Item *this_00;
  
  puVar3 = PTR_s_instance_100f7dbe0;
  lVar6 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  lVar7 = ObjectMgr::GetHero(*(ObjectMgr **)puVar3);
  if (((uint)param_1 < 0x1d1) &&
     (this_00 = *(Item **)(*(long *)(lVar7 + 0x8900) + (ulong)(uint)param_1 * 8 + 0x70),
     this_00 != (Item *)0x0)) {
    lVar7 = Item::GetProto(this_00);
    if (lVar7 == 0) {
      return 0;
    }
    if (*(int *)(lVar7 + 4) == 10) {
      ObjectMgr::GetHero(*(ObjectMgr **)puVar3);
      iVar5 = 0x302;
    }
    else {
      uVar8 = Item::IsBinded(this_00);
      if ((uVar8 & 1) == 0) {
        if (*(int *)(lVar6 + 0x892c) == param_1) {
          return 0;
        }
        iVar5 = *(int *)(lVar6 + 0x8930);
        if (iVar5 == param_1) {
          return 0;
        }
        if (*(int *)(lVar6 + 0x8934) == param_1) {
          return 0;
        }
        if (*(int *)(lVar6 + 0x8938) == param_1) {
          return 0;
        }
        if (*(int *)(lVar6 + 0x893c) == param_1) {
          return 0;
        }
        if (*(int *)(lVar6 + 0x8940) == param_1) {
          return 0;
        }
        bVar4 = *(int *)(lVar6 + 0x892c) != -1;
        uVar2 = -(uint)bVar4;
        if (bVar4 && iVar5 == -1) {
          uVar2 = 1;
        }
        uVar1 = 2;
        if ((bVar4 && iVar5 == -1) == bVar4 || *(int *)(lVar6 + 0x8934) != -1) {
          uVar1 = uVar2;
        }
        uVar2 = 3;
        if (*(int *)(lVar6 + 0x8938) != -1 || -1 < (int)uVar1) {
          uVar2 = uVar1;
        }
        uVar1 = 4;
        if (*(int *)(lVar6 + 0x893c) != -1 || -1 < (int)uVar2) {
          uVar1 = uVar2;
        }
        uVar2 = 5;
        if (*(int *)(lVar6 + 0x8940) != -1 || -1 < (int)uVar1) {
          uVar2 = uVar1;
        }
        if ((int)uVar2 < 0) {
          return 0;
        }
        *(int *)(lVar6 + 0x892c + (ulong)uVar2 * 4) = param_1;
        *(ulong *)(*(long *)(this + 0x360) + (ulong)uVar2 * 0x10 + 8) =
             (ulong)*(uint *)(this_00 + 0x24);
        CGameSession::SendPlayerTradeUpdate(*(CGameSession **)PTR_s_instance_100f7da70);
        UpdateItem(this);
        return 1;
      }
      ObjectMgr::GetHero(*(ObjectMgr **)puVar3);
      iVar5 = 0x206f;
    }
    pcVar9 = (char *)CStringManager::GetString(iVar5);
    Hero::ReportError(pcVar9,0);
  }
  return 0;
}

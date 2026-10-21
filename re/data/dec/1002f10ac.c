// ==== LoadDailyDungeonFromPacket @ 1002f10ac ====

/* CDailyDungeon::LoadDailyDungeonFromPacket(INetPacket&) */

void __thiscall CDailyDungeon::LoadDailyDungeonFromPacket(CDailyDungeon *this,INetPacket *param_1)

{
  ulong uVar1;
  uint uVar2;
  int iVar3;
  CTableCache *pCVar4;
  CDailyDungeon *pCVar5;
  CDailyDungeon *pCVar6;
  CDailyDungeon *pCVar7;
  CDailyDungeon *pCVar8;
  ulong unaff_x21;
  CDailyDungeon *pCVar9;
  undefined8 local_68;
  uint local_60;
  uint local_5c;
  undefined4 local_44;
  
  pCVar9 = this + 0x18;
  local_68 = pCVar9;
  FUN_10000b79c(&local_68,*(undefined8 *)pCVar9);
  *(undefined8 *)(this + 0x18) = 0;
  *(undefined8 *)(this + 0x20) = 0;
  *(CDailyDungeon **)(this + 0x10) = pCVar9;
  *(undefined4 *)(this + 8) = 0;
  uVar1 = *(long *)(param_1 + 0x18) + 4;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    unaff_x21 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  pCVar4 = DatabaseMgr::GetTable<DailyDungeon>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
  if (pCVar4 != (CTableCache *)0x0) {
    DailyDungeon::DailyDungeon((DailyDungeon *)&local_68);
    iVar3 = (**(code **)(*(long *)pCVar4 + 0x18))(pCVar4,unaff_x21,&local_68);
    if (iVar3 != 0) {
      pCVar8 = *(CDailyDungeon **)pCVar9;
      uVar2 = local_68._4_4_;
      pCVar5 = pCVar8;
      pCVar7 = pCVar9;
      pCVar6 = pCVar9;
      if (pCVar8 != (CDailyDungeon *)0x0) {
        do {
          while (pCVar7 = pCVar5, local_68._4_4_ < *(uint *)(pCVar7 + 0x1c)) {
            pCVar5 = *(CDailyDungeon **)pCVar7;
            pCVar6 = pCVar7;
            if (*(CDailyDungeon **)pCVar7 == (CDailyDungeon *)0x0) goto LAB_1002f1194;
          }
          pCVar5 = pCVar7;
          if (local_68._4_4_ <= *(uint *)(pCVar7 + 0x1c)) goto LAB_1002f11dc;
          pCVar5 = *(CDailyDungeon **)(pCVar7 + 8);
        } while (*(CDailyDungeon **)(pCVar7 + 8) != (CDailyDungeon *)0x0);
        pCVar6 = pCVar7 + 8;
      }
LAB_1002f1194:
      pCVar5 = operator_new(0x28);
      *(uint *)(pCVar5 + 0x1c) = uVar2;
      *(undefined4 *)(pCVar5 + 0x20) = 0;
      *(undefined8 *)pCVar5 = 0;
      *(undefined8 *)(pCVar5 + 8) = 0;
      *(CDailyDungeon **)(pCVar5 + 0x10) = pCVar7;
      *(CDailyDungeon **)pCVar6 = pCVar5;
      if (**(long **)(this + 0x10) != 0) {
        *(long *)(this + 0x10) = **(long **)(this + 0x10);
      }
      FUN_10000b484(*(undefined8 *)(this + 0x18),pCVar5);
      pCVar8 = *(CDailyDungeon **)(this + 0x18);
      *(long *)(this + 0x20) = *(long *)(this + 0x20) + 1;
LAB_1002f11dc:
      *(undefined4 *)(pCVar5 + 0x20) = 0;
      pCVar5 = pCVar9;
      pCVar7 = pCVar9;
      if (pCVar8 != (CDailyDungeon *)0x0) {
        do {
          while (pCVar6 = pCVar8, pCVar5 = pCVar6, local_60 < *(uint *)(pCVar6 + 0x1c)) {
            pCVar8 = *(CDailyDungeon **)pCVar6;
            pCVar7 = pCVar6;
            if (*(CDailyDungeon **)pCVar6 == (CDailyDungeon *)0x0) goto LAB_1002f1224;
          }
          if (local_60 <= *(uint *)(pCVar6 + 0x1c)) goto LAB_1002f126c;
          pCVar8 = *(CDailyDungeon **)(pCVar6 + 8);
        } while (*(CDailyDungeon **)(pCVar6 + 8) != (CDailyDungeon *)0x0);
        pCVar7 = pCVar6 + 8;
      }
LAB_1002f1224:
      pCVar6 = operator_new(0x28);
      *(uint *)(pCVar6 + 0x1c) = local_60;
      *(undefined4 *)(pCVar6 + 0x20) = 0;
      *(undefined8 *)pCVar6 = 0;
      *(undefined8 *)(pCVar6 + 8) = 0;
      *(CDailyDungeon **)(pCVar6 + 0x10) = pCVar5;
      *(CDailyDungeon **)pCVar7 = pCVar6;
      if (**(long **)(this + 0x10) != 0) {
        *(long *)(this + 0x10) = **(long **)(this + 0x10);
      }
      FUN_10000b484(*(undefined8 *)(this + 0x18),pCVar6);
      *(long *)(this + 0x20) = *(long *)(this + 0x20) + 1;
LAB_1002f126c:
      *(undefined4 *)(pCVar6 + 0x20) = 0;
      pCVar8 = *(CDailyDungeon **)pCVar9;
      pCVar5 = pCVar9;
      if (*(CDailyDungeon **)pCVar9 != (CDailyDungeon *)0x0) {
        do {
          while (pCVar7 = pCVar8, pCVar9 = pCVar7, local_5c < *(uint *)(pCVar7 + 0x1c)) {
            pCVar8 = *(CDailyDungeon **)pCVar7;
            pCVar5 = pCVar7;
            if (*(CDailyDungeon **)pCVar7 == (CDailyDungeon *)0x0) goto LAB_1002f12b4;
          }
          if (local_5c <= *(uint *)(pCVar7 + 0x1c)) goto LAB_1002f12fc;
          pCVar8 = *(CDailyDungeon **)(pCVar7 + 8);
        } while (*(CDailyDungeon **)(pCVar7 + 8) != (CDailyDungeon *)0x0);
        pCVar5 = pCVar7 + 8;
      }
LAB_1002f12b4:
      pCVar7 = operator_new(0x28);
      *(uint *)(pCVar7 + 0x1c) = local_5c;
      *(undefined4 *)(pCVar7 + 0x20) = 0;
      *(undefined8 *)pCVar7 = 0;
      *(undefined8 *)(pCVar7 + 8) = 0;
      *(CDailyDungeon **)(pCVar7 + 0x10) = pCVar9;
      *(CDailyDungeon **)pCVar5 = pCVar7;
      if (**(long **)(this + 0x10) != 0) {
        *(long *)(this + 0x10) = **(long **)(this + 0x10);
      }
      FUN_10000b484(*(undefined8 *)(this + 0x18),pCVar7);
      *(long *)(this + 0x20) = *(long *)(this + 0x20) + 1;
LAB_1002f12fc:
      *(undefined4 *)(pCVar7 + 0x20) = 0;
      *(undefined4 *)(this + 8) = local_44;
    }
  }
  CGameSession::SendGetPlayerTodayCompleteDun(*(CGameSession **)PTR_s_instance_100f7da70);
  return;
}

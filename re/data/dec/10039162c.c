// ==== LoadDunInfoListFromTable @ 10039162c ====

/* CRandDungeon::LoadDunInfoListFromTable() */

void __thiscall CRandDungeon::LoadDunInfoListFromTable(CRandDungeon *this)

{
  undefined *puVar1;
  CTableCache *pCVar2;
  long lVar3;
  undefined8 *puVar4;
  ulong uVar5;
  CRandDungeon *pCVar6;
  undefined8 *puVar7;
  undefined8 local_90;
  undefined8 uStack_88;
  undefined8 local_80;
  undefined8 local_78;
  undefined8 **local_70;
  undefined1 *puStack_68;
  CRandDungeon *local_60;
  undefined8 *local_58;
  
  puVar1 = PTR_s_instance_100f7da60;
  pCVar6 = this + 0x70;
  if (*(long *)(this + 0x78) == *(long *)pCVar6) {
    uVar5 = 0;
    puVar7 = (undefined8 *)&DAT_100d158b8;
    do {
      uStack_88 = puVar7[1];
      local_90 = *puVar7;
      local_78 = puVar7[3];
      local_80 = puVar7[2];
      if ((uVar5 & 1) == 0) {
        pCVar2 = DatabaseMgr::GetTable<MapInfo>(*(DatabaseMgr **)puVar1);
        lVar3 = (**(code **)(*(long *)pCVar2 + 0x38))(pCVar2,uStack_88._4_4_);
        local_80 = CONCAT44(local_80._4_4_,*(undefined4 *)(lVar3 + 0x10));
      }
      pCVar2 = DatabaseMgr::GetTable<DungeonReward>(*(DatabaseMgr **)puVar1);
      lVar3 = (**(code **)(*(long *)pCVar2 + 0x38))(pCVar2,uVar5);
      local_78 = NEON_rev64(*(undefined8 *)(lVar3 + 0x10),4);
      local_58 = *(undefined8 **)(this + 0x78);
      local_70 = &local_58;
      local_60 = pCVar6;
      if (local_58 < *(undefined8 **)(this + 0x80)) {
        local_58[1] = uStack_88;
        *local_58 = local_90;
        local_58[3] = local_78;
        local_58[2] = local_80;
        puVar4 = local_58 + 4;
        puStack_68 = (undefined1 *)&local_90;
      }
      else {
        puStack_68 = (undefined1 *)&local_90;
        FUN_10026f6a4(&local_70);
        puVar4 = local_58;
      }
      *(undefined8 **)(this + 0x78) = puVar4;
      uVar5 = uVar5 + 1;
      puVar7 = puVar7 + 4;
    } while (uVar5 != 0x12);
  }
  return;
}

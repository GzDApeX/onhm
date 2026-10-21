// ==== LoadAchievement @ 100135b10 ====

/* WARNING: Removing unreachable block (ram,0x000100135b7c) */
/* WARNING: Type propagation algorithm not settling */
/* Player::LoadAchievement(INetPacket&) */

void __thiscall Player::LoadAchievement(Player *this,INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  undefined *puVar3;
  CTableCache *pCVar4;
  ulong uVar5;
  ulong uVar6;
  void *pvVar7;
  int iVar8;
  long lVar9;
  int local_380 [84];
  void *local_230;
  char local_219;
  undefined4 local_1e8 [84];
  void *local_98;
  undefined8 uStack_90;
  undefined7 local_88;
  char cStack_81;
  undefined4 local_80;
  undefined4 uStack_7c;
  undefined4 uStack_78;
  undefined4 uStack_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 uStack_60;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  undefined1 uStack_54;
  
  for (lVar9 = *(long *)(this + 0x688); *(long *)(this + 0x680) != lVar9; lVar9 = lVar9 + -0x198) {
  }
  *(long *)(this + 0x688) = *(long *)(this + 0x680);
  uVar1 = *(long *)(param_1 + 0x18) + 4;
  if (*(ulong *)(param_1 + 0x28) < uVar1) {
    Achievement::Achievement((Achievement *)local_1e8);
  }
  else {
    iVar8 = *(int *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
    Achievement::Achievement((Achievement *)local_1e8);
    puVar3 = PTR_s_instance_100f7da60;
    if (0 < iVar8) {
      do {
        uVar1 = *(long *)(param_1 + 0x18) + 4;
        if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
          local_1e8[0] = *(undefined4 *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
          *(ulong *)(param_1 + 0x18) = uVar1;
        }
        Achievement::Achievement((Achievement *)local_380);
        pCVar4 = DatabaseMgr::GetTable<Achievement>(*(DatabaseMgr **)puVar3);
        (**(code **)(*(long *)pCVar4 + 0x18))(pCVar4,local_1e8[0],local_380);
        if (local_380[0] != 0) {
          Achievement::LoadFromAchievement((Achievement *)local_1e8,(Achievement *)local_380);
          lVar9 = *(long *)(param_1 + 0x10);
          uVar6 = *(ulong *)(param_1 + 0x18);
          uVar1 = uVar6 + 1;
          uVar5 = *(ulong *)(param_1 + 0x28);
          if (uVar1 <= uVar5) {
            uStack_54 = *(undefined1 *)(lVar9 + uVar6);
            *(ulong *)(param_1 + 0x18) = uVar1;
            uVar6 = uVar1;
          }
          uVar1 = uVar6 + 4;
          if (uVar1 <= uVar5) {
            uStack_7c = *(undefined4 *)(lVar9 + uVar6);
            *(ulong *)(param_1 + 0x18) = uVar1;
            uVar2 = uVar6 + 8;
            uVar6 = uVar1;
            uVar1 = uVar2;
          }
          uVar2 = uVar1;
          if (uVar1 <= uVar5) {
            uStack_78 = *(undefined4 *)(lVar9 + uVar6);
            *(ulong *)(param_1 + 0x18) = uVar1;
            uVar2 = uVar1 + 4;
            uVar6 = uVar1;
          }
          if (uVar2 <= uVar5) {
            uStack_74 = *(undefined4 *)(lVar9 + uVar6);
            *(ulong *)(param_1 + 0x18) = uVar2;
            uVar6 = uVar2;
            uVar2 = uVar2 + 4;
          }
          uVar1 = uVar2;
          if (uVar2 <= uVar5) {
            local_70 = *(undefined4 *)(lVar9 + uVar6);
            *(ulong *)(param_1 + 0x18) = uVar2;
            uVar1 = uVar2 + 4;
            uVar6 = uVar2;
          }
          uVar2 = uVar1;
          if (uVar1 <= uVar5) {
            local_6c = *(undefined4 *)(lVar9 + uVar6);
            *(ulong *)(param_1 + 0x18) = uVar1;
            uVar2 = uVar1 + 4;
            uVar6 = uVar1;
          }
          uVar1 = uVar2;
          if (uVar2 <= uVar5) {
            local_68 = *(undefined4 *)(lVar9 + uVar6);
            *(ulong *)(param_1 + 0x18) = uVar2;
            uVar1 = uVar2 + 4;
            uVar6 = uVar2;
          }
          if (uVar1 <= uVar5) {
            local_64 = *(undefined4 *)(lVar9 + uVar6);
            *(ulong *)(param_1 + 0x18) = uVar1;
            uVar6 = uVar1;
            uVar1 = uVar1 + 4;
          }
          uVar2 = uVar1;
          if (uVar1 <= uVar5) {
            uStack_60 = *(undefined4 *)(lVar9 + uVar6);
            *(ulong *)(param_1 + 0x18) = uVar1;
            uVar2 = uVar1 + 4;
            uVar6 = uVar1;
          }
          if (uVar2 <= uVar5) {
            uStack_5c = *(undefined4 *)(lVar9 + uVar6);
            *(ulong *)(param_1 + 0x18) = uVar2;
            uVar6 = uVar2;
            uVar2 = uVar2 + 4;
          }
          if (uVar2 <= uVar5) {
            uStack_58 = *(undefined4 *)(lVar9 + uVar6);
            *(ulong *)(param_1 + 0x18) = uVar2;
          }
          pvVar7 = *(void **)(this + 0x688);
          if (pvVar7 < *(void **)(this + 0x690)) {
            _memcpy(pvVar7,local_1e8,0x150);
            if (cStack_81 < '\0') {
              FUN_10000f614((long)pvVar7 + 0x150,local_98,uStack_90);
            }
            else {
              *(ulong *)((long)pvVar7 + 0x160) = CONCAT17(cStack_81,local_88);
              *(undefined8 *)((long)pvVar7 + 0x158) = uStack_90;
              *(void **)((long)pvVar7 + 0x150) = local_98;
            }
            *(ulong *)((long)pvVar7 + 0x18d) =
                 CONCAT17(uStack_54,CONCAT43(uStack_58,uStack_5c._1_3_));
            *(ulong *)((long)pvVar7 + 0x185) =
                 CONCAT17((undefined1)uStack_5c,CONCAT43(uStack_60,local_64._1_3_));
            *(ulong *)((long)pvVar7 + 0x170) = CONCAT44(uStack_74,uStack_78);
            *(ulong *)((long)pvVar7 + 0x168) = CONCAT44(uStack_7c,local_80);
            *(ulong *)((long)pvVar7 + 0x180) = CONCAT44(local_64,local_68);
            *(ulong *)((long)pvVar7 + 0x178) = CONCAT44(local_6c,local_70);
            lVar9 = (long)pvVar7 + 0x198;
            *(long *)(this + 0x688) = lVar9;
          }
          else {
            lVar9 = FUN_10013677c(this + 0x680,local_1e8);
          }
          *(long *)(this + 0x688) = lVar9;
        }
        if (local_219 < '\0') {
          operator_delete(local_230);
        }
        iVar8 = iVar8 + -1;
      } while (iVar8 != 0);
    }
  }
  if (cStack_81 < '\0') {
    operator_delete(local_98);
  }
  return;
}

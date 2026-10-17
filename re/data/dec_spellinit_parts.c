// ==== _LoadTalent @ 10006949c ====

/* CGameSession::_LoadTalent(INetPacket&) */

void __thiscall CGameSession::_LoadTalent(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  long lVar5;
  ulong uVar6;
  ulong uVar7;
  int iVar8;
  int iVar9;
  undefined4 unaff_w24;
  uint unaff_w25;
  undefined8 *puVar10;
  undefined8 *puVar11;
  undefined8 *local_88;
  uint local_80;
  undefined4 local_7c;
  undefined4 local_78;
  uint local_74;
  undefined4 local_70;
  undefined4 local_6c;
  long local_68;
  
  local_68 = *(long *)PTR____stack_chk_guard_100f7c500;
  uVar6 = *(ulong *)(param_1 + 0x28);
  lVar5 = *(long *)(param_1 + 0x10);
  uVar7 = *(ulong *)(param_1 + 0x18);
  uVar1 = uVar7 + 4;
  if (uVar1 <= uVar6) {
    local_74 = *(uint *)(lVar5 + uVar7);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar2 = uVar7 + 8;
    uVar7 = uVar1;
    uVar1 = uVar2;
  }
  uVar2 = uVar1;
  if (uVar1 <= uVar6) {
    local_80 = *(uint *)(lVar5 + uVar7);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar2 = uVar1 + 4;
    uVar7 = uVar1;
  }
  if (uVar2 <= uVar6) {
    local_70 = *(undefined4 *)(lVar5 + uVar7);
    *(ulong *)(param_1 + 0x18) = uVar2;
    uVar7 = uVar2;
    uVar2 = uVar2 + 4;
  }
  uVar1 = uVar2;
  if (uVar2 <= uVar6) {
    local_7c = *(undefined4 *)(lVar5 + uVar7);
    *(ulong *)(param_1 + 0x18) = uVar2;
    uVar1 = uVar2 + 4;
    uVar7 = uVar2;
  }
  uVar2 = uVar1;
  if (uVar1 <= uVar6) {
    local_6c = *(undefined4 *)(lVar5 + uVar7);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar2 = uVar1 + 4;
    uVar7 = uVar1;
  }
  if (uVar2 <= uVar6) {
    local_78 = *(undefined4 *)(lVar5 + uVar7);
    *(ulong *)(param_1 + 0x18) = uVar2;
  }
  Hero::SetSkillsetId(*(Hero **)(this + 0x5c0),&local_74);
  Hero::SetTalentUsedPoint(*(Hero **)(this + 0x5c0),&local_80);
  lVar5 = *(long *)(this + 0x5c0);
  iVar8 = (int)lVar5 + 0x8000;
  puVar3 = (undefined8 *)(lVar5 + 0x8888);
  local_88 = puVar3;
  FUN_10000b79c(&local_88,*(undefined8 *)(lVar5 + 0x8888));
  *(undefined8 **)(lVar5 + 0x8880) = puVar3;
  *(undefined8 *)(lVar5 + 0x8890) = 0;
  *puVar3 = 0;
  uVar1 = *(long *)(param_1 + 0x18) + 4;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    iVar8 = *(int *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
    if (iVar8 == 0) goto LAB_100069728;
  }
  iVar9 = 0;
  do {
    uVar7 = *(ulong *)(param_1 + 0x18);
    uVar1 = uVar7 + 4;
    if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
      unaff_w25 = *(uint *)(*(long *)(param_1 + 0x10) + uVar7);
      *(ulong *)(param_1 + 0x18) = uVar1;
      uVar6 = uVar7 + 8;
      uVar7 = uVar1;
      uVar1 = uVar6;
    }
    if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
      unaff_w24 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar7);
      *(ulong *)(param_1 + 0x18) = uVar1;
    }
    lVar5 = *(long *)(this + 0x5c0);
    puVar3 = *(undefined8 **)(lVar5 + 0x8888);
    if (*(undefined8 **)(lVar5 + 0x8888) == (undefined8 *)0x0) {
      puVar10 = (undefined8 *)(lVar5 + 0x8888);
      puVar11 = (undefined8 *)(lVar5 + 0x8888);
    }
    else {
      do {
        while (puVar4 = puVar3, puVar10 = puVar4, unaff_w25 < *(uint *)((long)puVar4 + 0x1c)) {
          puVar3 = (undefined8 *)*puVar4;
          puVar11 = puVar4;
          if ((undefined8 *)*puVar4 == (undefined8 *)0x0) goto LAB_1000696f0;
        }
        if (unaff_w25 <= *(uint *)((long)puVar4 + 0x1c)) goto LAB_100069648;
        puVar3 = (undefined8 *)puVar4[1];
      } while ((undefined8 *)puVar4[1] != (undefined8 *)0x0);
      puVar11 = puVar4 + 1;
    }
LAB_1000696f0:
    puVar4 = operator_new(0x28);
    *(uint *)((long)puVar4 + 0x1c) = unaff_w25;
    *(undefined4 *)(puVar4 + 4) = 0;
    *puVar4 = 0;
    puVar4[1] = 0;
    puVar4[2] = puVar10;
    *puVar11 = puVar4;
    if (**(long **)(lVar5 + 0x8880) != 0) {
      *(long *)(lVar5 + 0x8880) = **(long **)(lVar5 + 0x8880);
    }
    FUN_10000b484(*(undefined8 *)(lVar5 + 0x8888),puVar4);
    *(long *)(lVar5 + 0x8890) = *(long *)(lVar5 + 0x8890) + 1;
LAB_100069648:
    *(undefined4 *)(puVar4 + 4) = unaff_w24;
    iVar9 = iVar9 + 1;
  } while (iVar9 != iVar8);
LAB_100069728:
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_68) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ==== _LoadUiConfig @ 1000697a0 ====

/* CGameSession::_LoadUiConfig(INetPacket&) */

void __thiscall CGameSession::_LoadUiConfig(CGameSession *this,INetPacket *param_1)

{
  uint uVar1;
  undefined8 uVar2;
  ulong uVar3;
  ulong uVar4;
  ulong uVar5;
  ulong uVar6;
  byte *pbVar7;
  long lVar8;
  byte bVar9;
  uint *puVar10;
  uint *puVar11;
  uint local_8c;
  uint *local_88;
  uint *local_80;
  uint *local_78;
  undefined8 local_70;
  undefined4 local_68;
  undefined7 local_60;
  undefined1 uStack_59;
  undefined7 uStack_58;
  undefined1 uStack_51;
  uint **local_50;
  long local_48;
  
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  uVar3 = *(ulong *)(param_1 + 0x28);
  uVar4 = *(ulong *)(param_1 + 0x18);
  if (uVar3 - uVar4 < 4) {
LAB_1000697dc:
    uVar2 = 0;
  }
  else {
    uVar5 = uVar4 + 4;
    uVar6 = uVar3 - uVar5;
    if (uVar3 < uVar5) {
      local_88 = (uint *)0x0;
      local_80 = (uint *)0x0;
      local_78 = (uint *)0x0;
      uVar5 = uVar4;
LAB_100069804:
      uVar4 = uVar5 + 4;
      if (uVar3 < uVar4) {
        local_60 = (undefined7)*(undefined8 *)(this + 0x1196d);
        uStack_59 = (undefined1)*(undefined8 *)(this + 0x11974);
        uStack_58 = (undefined7)((ulong)*(undefined8 *)(this + 0x11974) >> 8);
        uVar4 = uVar5;
      }
      else {
        uVar1 = *(uint *)(*(long *)(param_1 + 0x10) + uVar5);
        uVar5 = (ulong)uVar1;
        *(ulong *)(param_1 + 0x18) = uVar4;
        if ((0xf < uVar1) || (uVar3 - uVar4 < uVar5 + 4)) goto LAB_100069b9c;
        local_60 = (undefined7)*(undefined8 *)(this + 0x1196d);
        uStack_59 = (undefined1)*(undefined8 *)(this + 0x11974);
        uStack_58 = (undefined7)((ulong)*(undefined8 *)(this + 0x11974) >> 8);
        if (uVar1 != 0) {
          lVar8 = *(long *)(param_1 + 0x10);
          pbVar7 = (byte *)&local_60;
          do {
            uVar6 = uVar4 + 1;
            if (uVar3 < uVar6) {
              bVar9 = 0;
            }
            else {
              bVar9 = *(byte *)(lVar8 + uVar4);
              *(ulong *)(param_1 + 0x18) = uVar6;
              uVar4 = uVar6;
              if (1 < bVar9) goto LAB_100069b9c;
            }
            *pbVar7 = bVar9;
            uVar5 = uVar5 - 1;
            pbVar7 = pbVar7 + 1;
          } while (uVar5 != 0);
        }
      }
      uVar5 = uVar4 + 4;
      if (uVar3 < uVar5) {
        local_70 = *(uint **)(this + 0x11960);
        local_68 = *(undefined4 *)(this + 0x11968);
      }
      else {
        uVar1 = *(uint *)(*(long *)(param_1 + 0x10) + uVar4);
        *(ulong *)(param_1 + 0x18) = uVar5;
        if ((0xd < uVar1) || (uVar3 - uVar5 < (ulong)uVar1)) goto LAB_100069b9c;
        local_70 = *(uint **)(this + 0x11960);
        local_68 = *(undefined4 *)(this + 0x11968);
        if (uVar1 != 0) {
          uVar4 = 0;
          lVar8 = *(long *)(param_1 + 0x10);
          do {
            uVar6 = uVar5 + 1;
            if (uVar3 < uVar6) {
              bVar9 = 0;
              uVar6 = uVar5;
            }
            else {
              bVar9 = *(byte *)(lVar8 + uVar5);
              *(ulong *)(param_1 + 0x18) = uVar6;
              if (1 < bVar9) goto LAB_100069b9c;
            }
            if (uVar4 < 0xc) {
              *(byte *)((long)&local_70 + uVar4) = bVar9;
            }
            uVar4 = uVar4 + 1;
            uVar5 = uVar6;
          } while (uVar1 != uVar4);
        }
      }
      puVar10 = local_88;
      if (local_88 != local_80) {
        do {
          puVar11 = puVar10 + 1;
          Hero::AddTutorial(*(Hero **)(this + 0x5c0),*puVar10);
          puVar10 = puVar11;
        } while (puVar11 != local_80);
      }
      TeachMgr::IsUpdateTipOver = 1;
      TeachMgr::IsReceivedTeachStatus = 1;
      *(ulong *)(this + 0x1196d) = CONCAT17(uStack_59,local_60);
      *(ulong *)(this + 0x11974) = CONCAT71(uStack_58,uStack_59);
      this[0x11960] = local_70._0_1_;
      DlgLanguageFilter::SetLanguageFilter(0,local_70._0_1_ != (CGameSession)0x0);
      this[0x11961] = local_70._1_1_;
      DlgLanguageFilter::SetLanguageFilter(1,local_70._1_1_ != (CGameSession)0x0);
      this[0x11962] = local_70._2_1_;
      DlgLanguageFilter::SetLanguageFilter(2,local_70._2_1_ != (CGameSession)0x0);
      this[0x11963] = local_70._3_1_;
      DlgLanguageFilter::SetLanguageFilter(3,local_70._3_1_ != (CGameSession)0x0);
      this[0x11964] = local_70._4_1_;
      DlgLanguageFilter::SetLanguageFilter(4,local_70._4_1_ != (CGameSession)0x0);
      this[0x11965] = local_70._5_1_;
      DlgLanguageFilter::SetLanguageFilter(5,local_70._5_1_ != (CGameSession)0x0);
      this[0x11966] = local_70._6_1_;
      DlgLanguageFilter::SetLanguageFilter(6,local_70._6_1_ != (CGameSession)0x0);
      this[0x11967] = local_70._7_1_;
      DlgLanguageFilter::SetLanguageFilter(7,local_70._7_1_ != (CGameSession)0x0);
      this[0x11968] = local_68._0_1_;
      DlgLanguageFilter::SetLanguageFilter(8,local_68._0_1_ != (CGameSession)0x0);
      this[0x11969] = local_68._1_1_;
      DlgLanguageFilter::SetLanguageFilter(9,local_68._1_1_ != (CGameSession)0x0);
      this[0x1196a] = local_68._2_1_;
      DlgLanguageFilter::SetLanguageFilter(10,local_68._2_1_ != (CGameSession)0x0);
      this[0x1196b] = local_68._3_1_;
      DlgLanguageFilter::SetLanguageFilter(0xb,local_68._3_1_ != (CGameSession)0x0);
      this[0x1196c] = (CGameSession)0x0;
      uVar2 = 1;
    }
    else {
      uVar1 = *(uint *)(*(long *)(param_1 + 0x10) + uVar4);
      uVar4 = (ulong)uVar1;
      *(ulong *)(param_1 + 0x18) = uVar5;
      if (uVar6 >> 2 < uVar4) goto LAB_1000697dc;
      local_88 = (uint *)0x0;
      local_80 = (uint *)0x0;
      local_78 = (uint *)0x0;
      if (uVar1 != 0) {
        local_88 = operator_new(uVar4 << 2);
        local_78 = local_88 + uVar4;
        local_80 = local_88;
        do {
          local_8c = 0;
          uVar3 = *(long *)(param_1 + 0x18) + 4;
          if (uVar3 <= *(ulong *)(param_1 + 0x28)) {
            local_8c = *(uint *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
            *(ulong *)(param_1 + 0x18) = uVar3;
          }
          local_60 = SUB87(&local_70,0);
          uStack_59 = (undefined1)((ulong)&local_70 >> 0x38);
          uStack_58 = SUB87(&local_8c,0);
          uStack_51 = (undefined1)((ulong)&local_8c >> 0x38);
          local_70 = local_80;
          local_50 = &local_88;
          if (local_80 < local_78) {
            *local_80 = local_8c;
            local_80 = local_80 + 1;
          }
          else {
            FUN_10001aedc(&local_60);
            local_80 = local_70;
          }
          uVar1 = (int)uVar4 - 1;
          uVar4 = (ulong)uVar1;
        } while (uVar1 != 0);
        uVar3 = *(ulong *)(param_1 + 0x28);
        uVar5 = *(ulong *)(param_1 + 0x18);
        uVar6 = uVar3 - uVar5;
      }
      if (3 < uVar6) goto LAB_100069804;
LAB_100069b9c:
      uVar2 = 0;
    }
    if (local_88 != (uint *)0x0) {
      local_80 = local_88;
      operator_delete(local_88);
    }
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail(uVar2);
}




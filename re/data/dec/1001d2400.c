// ==== onClicked @ 1001d2400 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* DlgBlackMarketBid::onClicked(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void DlgBlackMarketBid::onClicked(char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  undefined1 auVar1 [16];
  undefined1 auVar2 [16];
  undefined1 auVar3 [16];
  undefined *puVar4;
  uint uVar5;
  int iVar6;
  undefined8 *puVar7;
  long lVar8;
  Hero *pHVar9;
  ulong uVar10;
  DlgBlackMarketBid *pDVar11;
  long *plVar12;
  code *UNRECOVERED_JUMPTABLE;
  long *plVar13;
  DlgMsgInput *pDVar14;
  float fVar15;
  undefined1 auVar16 [16];
  char acStack_148 [256];
  long local_48;
  
  auVar3._8_8_ = param_2;
  auVar3._0_8_ = param_1;
  auVar16._8_8_ = param_2;
  auVar16._0_8_ = param_1;
  auVar2._8_8_ = param_2;
  auVar2._0_8_ = param_1;
  auVar1._8_8_ = param_2;
  auVar1._0_8_ = param_1;
  plVar12 = (long *)(ulong)(uint)param_3;
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  pDVar11 = (DlgBlackMarketBid *)param_1;
  if (plVar12 == *(long **)(param_1 + 0x260)) {
LAB_1001d267c:
    UNRECOVERED_JUMPTABLE = *(code **)(*(long *)param_1 + 0x88);
    if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
LAB_1001d269c:
                    /* WARNING: Could not recover jumptable at 0x0001001d26b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*UNRECOVERED_JUMPTABLE)(param_1,0,1);
      return;
    }
  }
  else {
    plVar13 = *(long **)(param_1 + 0x2a0);
    if (plVar12 == plVar13) {
      param_2 = (character *)(ulong)(byte)param_1[0x2d4];
      param_1[0x2d4] = param_1[0x2d4] ^ 1;
      if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
                    /* WARNING: Could not recover jumptable at 0x0001001d253c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (**(code **)(*plVar13 + 0x2a0))(plVar13);
        return;
      }
      goto LAB_1001d2804;
    }
    if (plVar12 == *(long **)(param_1 + 0x278)) {
      if ((*(uint *)(param_1 + 0x2d8) < 2) && (auVar16 = auVar3, -1 < *(int *)(param_1 + 0x2e0))) {
        lVar8 = gameswf::character::get_world_matrix(*(character **)(param_1 + 8));
        fVar15 = *(float *)(lVar8 + 8);
        lVar8 = gameswf::character::get_world_matrix(*(character **)(param_1 + 8));
        DlgBlackMarketBidderList::SetPosAndShow
                  (*(DlgBlackMarketBidderList **)(*(long *)PTR_s_instance_100f7db78 + 0x5e8),
                   (int)(fVar15 / 20.0),(int)(*(float *)(lVar8 + 0x14) / 20.0 + 25.0),
                   (int)*(float *)(param_1 + 0x78) + 0x14,*(int *)(param_1 + 0x2e0),
                   *(int *)(param_1 + 0x2d8));
        auVar16 = System::CurrentTimeMillis();
        puVar4 = PTR_s_instance_100f7da70;
        if (999 < (ulong)(auVar16._0_8_ - *(long *)(param_1 + 0x2f0))) {
          *(long *)(param_1 + 0x2f0) = auVar16._0_8_;
          param_2 = (character *)(ulong)(byte)param_1[0x2e0];
          pDVar11 = (DlgBlackMarketBid *)*(CGameSession **)puVar4;
          if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
            CGameSession::SendGetBlackMarketGoodsBidderList(*(CGameSession **)puVar4,param_1[0x2e0])
            ;
            return;
          }
          goto LAB_1001d2804;
        }
      }
    }
    else if (plVar12 == *(long **)(param_1 + 0x2b8)) {
      if (((1 < *(uint *)(param_1 + 0x2d8)) || (*(int *)(param_1 + 0x2e0) < 0)) ||
         (*(int *)(param_1 + 0x2e8) < 1)) goto LAB_1001d267c;
      if (*(int *)(param_1 + 0x2e4) < *(int *)(param_1 + 0x2e8)) {
        (**(code **)(*(long *)param_1 + 0x88))(param_1,0,1);
        auVar16 = CStringManager::GetString(0x20db);
        param_2 = auVar16._8_8_;
        pDVar11 = auVar16._0_8_;
        if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
          _ShowMsg(pDVar11,(char *)pDVar11);
          return;
        }
        goto LAB_1001d2804;
      }
      auVar16 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
      param_2 = auVar16._8_8_;
      pHVar9 = auVar16._0_8_;
      if (pHVar9 == (Hero *)0x0) {
        UNRECOVERED_JUMPTABLE = *(code **)(*(long *)param_1 + 0x88);
        pDVar11 = (DlgBlackMarketBid *)0x0;
        if (*(long *)PTR____stack_chk_guard_100f7c500 != local_48) goto LAB_1001d2804;
        goto LAB_1001d269c;
      }
      if (*(int *)(param_1 + 0x2d8) == 0) {
        uVar10 = Hero::GetMoney(pHVar9,0);
        uVar5 = (uint)((uVar10 & 0xffffffff) / 10000);
        iVar6 = 0x20dc;
      }
      else {
        uVar5 = Hero::GetMoney(pHVar9,8);
        iVar6 = 0x20de;
      }
      CStringManager::GetString(iVar6);
      _snprintf(acStack_148,0x100,"%s");
      if (uVar5 < *(uint *)(param_1 + 0x2e4)) {
        pDVar11 = (DlgBlackMarketBid *)(**(code **)(*(long *)param_1 + 0x88))(param_1,0,1);
        auVar16 = _ShowMsg(pDVar11,acStack_148);
      }
      else {
        CGameSession::SendBlackMarketBid
                  (*(CGameSession **)PTR_s_instance_100f7da70,param_1[0x2e0],param_1[0x2d8],
                   *(uint *)(param_1 + 0x2e4),(bool)param_1[0x2d4]);
        auVar16 = (**(code **)(*(long *)param_1 + 0x88))(param_1,0,1);
      }
    }
    else {
      auVar16 = auVar1;
      if ((plVar12 == *(long **)(param_1 + 0x2a8)) &&
         (pDVar14 = *(DlgMsgInput **)(*(long *)PTR_s_instance_100f7db78 + 0x430), auVar16 = auVar2,
         pDVar14 != (DlgMsgInput *)0x0)) {
        puVar7 = operator_new(0x20);
        *puVar7 = &PTR_FUN_100e7e2b0;
        puVar7[1] = SetTextField;
        puVar7[2] = 0;
        puVar7[3] = param_1;
        auVar16 = CStringManager::GetString(0x800);
        param_2 = auVar16._8_8_;
        pDVar11 = auVar16._0_8_;
        if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
          DlgMsgInput::StartInput(pDVar14,auVar16._0_8_,ram0x000100fe59b8,puVar7,10,1);
          return;
        }
        goto LAB_1001d2804;
      }
    }
    param_2 = auVar16._8_8_;
    pDVar11 = auVar16._0_8_;
    if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
      return;
    }
  }
LAB_1001d2804:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail(pDVar11,param_2);
}

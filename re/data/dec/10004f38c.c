// ==== HandleBuyRespon @ 10004f38c ====

/* CGameSession::HandleBuyRespon(INetPacket&) */

void __thiscall CGameSession::HandleBuyRespon(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  char cVar2;
  byte bVar3;
  undefined *puVar4;
  int iVar5;
  char *pcVar6;
  CTableCache *pCVar7;
  int iVar8;
  ulong uVar9;
  int iVar10;
  ulong unaff_x19;
  long lVar11;
  STOREM *pSVar12;
  char cVar13;
  undefined8 in_stack_fffffffffffffbf0;
  undefined8 local_3d0;
  undefined8 uStack_3c8;
  undefined8 uStack_3c0;
  undefined8 uStack_3b8;
  undefined8 local_3b0;
  undefined8 uStack_3a8;
  undefined8 uStack_3a0;
  undefined8 uStack_398;
  undefined8 local_390;
  undefined8 uStack_388;
  undefined8 uStack_380;
  undefined8 uStack_378;
  undefined8 local_370;
  undefined8 uStack_368;
  undefined8 uStack_360;
  undefined8 uStack_358;
  undefined8 local_350;
  undefined8 uStack_348;
  undefined8 uStack_340;
  undefined8 uStack_338;
  undefined8 local_330;
  undefined8 uStack_328;
  undefined8 uStack_320;
  undefined8 uStack_318;
  undefined8 local_310;
  undefined8 uStack_308;
  undefined8 uStack_300;
  undefined8 uStack_2f8;
  undefined8 local_2f0;
  undefined8 uStack_2e8;
  undefined8 uStack_2e0;
  undefined8 uStack_2d8;
  undefined8 local_2d0;
  undefined8 uStack_2c8;
  undefined8 uStack_2c0;
  undefined8 uStack_2b8;
  undefined8 local_2b0;
  undefined8 uStack_2a8;
  undefined8 uStack_2a0;
  undefined8 uStack_298;
  undefined8 local_290;
  undefined8 uStack_288;
  undefined8 uStack_280;
  undefined8 uStack_278;
  undefined8 local_270;
  undefined8 uStack_268;
  undefined8 uStack_260;
  undefined8 uStack_258;
  undefined8 local_250;
  undefined8 uStack_248;
  undefined8 uStack_240;
  undefined8 uStack_238;
  undefined8 local_230;
  undefined8 uStack_228;
  undefined8 uStack_220;
  undefined8 uStack_218;
  undefined8 local_210;
  undefined8 uStack_208;
  undefined8 uStack_200;
  undefined8 uStack_1f8;
  undefined8 local_1f0;
  undefined8 uStack_1e8;
  undefined8 uStack_1e0;
  undefined8 uStack_1d8;
  undefined8 local_1d0;
  undefined8 uStack_1c8;
  undefined8 uStack_1c0;
  undefined8 uStack_1b8;
  undefined8 local_1b0;
  undefined8 uStack_1a8;
  undefined8 uStack_1a0;
  undefined8 uStack_198;
  undefined8 local_190;
  undefined8 uStack_188;
  undefined8 uStack_180;
  undefined8 uStack_178;
  undefined8 local_170;
  undefined8 uStack_168;
  undefined8 uStack_160;
  undefined8 uStack_158;
  undefined8 local_150;
  void *pvStack_148;
  undefined8 uStack_140;
  long lStack_138;
  undefined8 local_130;
  undefined8 uStack_128;
  void *local_120;
  undefined8 uStack_118;
  long local_110;
  undefined8 uStack_108;
  undefined8 uStack_100;
  undefined8 uStack_f8;
  undefined8 local_f0;
  undefined8 uStack_e8;
  void *local_e0;
  undefined8 uStack_d8;
  char local_c9;
  void *local_b8;
  char local_a1;
  void *local_a0;
  void *local_98;
  long local_58;
  
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  uVar9 = *(ulong *)(param_1 + 0x18);
  uVar1 = uVar9 + 4;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    unaff_x19 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar9);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar9 = uVar1;
  }
  iVar8 = 0x593;
  if (uVar9 + 1 <= *(ulong *)(param_1 + 0x28)) {
    bVar3 = *(byte *)(*(long *)(param_1 + 0x10) + uVar9);
    *(ulong *)(param_1 + 0x18) = uVar9 + 1;
    iVar8 = 0x523;
    if ((bVar3 & 1) == 0) {
      iVar8 = 0x593;
    }
  }
  if (DAT_100fdb510 == 0) {
    cVar13 = '\0';
  }
  else {
    cVar13 = *(char *)(DAT_100fdb4f0[DAT_100fdb508 >> 0xc] + (DAT_100fdb508 & 0xfff));
    DAT_100fdb510 = DAT_100fdb510 + -1;
    DAT_100fdb508 = DAT_100fdb508 + 1;
    if (0x1fff < DAT_100fdb508) {
      operator_delete((void *)*DAT_100fdb4f0);
      DAT_100fdb4f0 = DAT_100fdb4f0 + 1;
      DAT_100fdb508 = DAT_100fdb508 - 0x1000;
    }
  }
  if (DAT_100fdb4e0 == 0) {
    iVar5 = 0;
  }
  else {
    iVar5 = *(int *)(DAT_100fdb4c0[DAT_100fdb4d8 >> 10] + (DAT_100fdb4d8 & 0x3ff) * 4);
    DAT_100fdb4e0 = DAT_100fdb4e0 + -1;
    DAT_100fdb4d8 = DAT_100fdb4d8 + 1;
    if (0x7ff < DAT_100fdb4d8) {
      operator_delete((void *)*DAT_100fdb4c0);
      DAT_100fdb4c0 = DAT_100fdb4c0 + 1;
      DAT_100fdb4d8 = DAT_100fdb4d8 - 0x400;
    }
  }
  iVar10 = (int)unaff_x19;
  cVar2 = '\0';
  if (iVar10 == 0x6020) {
    cVar2 = cVar13;
  }
  if (cVar2 == '\x01') {
    if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
      RefreshNickShopQuote(this);
      return;
    }
    goto LAB_10004fae4;
  }
  if (iVar10 < 0x6022) {
    if (iVar10 < 0x601b) {
      if (iVar10 == 0x6000) {
        if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
          SfxUI::Play2DSfx(0x2c,0,0);
          return;
        }
        goto LAB_10004fae4;
      }
      if (iVar10 != 0x601a) goto LAB_10004f9c4;
      SfxUI::Play2DSfx(0x2c,0,0);
      lVar11 = *(long *)(*(long *)PTR_s_instance_100f7db78 + 0x3d0);
      if (lVar11 != 0) {
        uStack_e8 = 0;
        local_f0 = 0;
        uStack_d8 = 0;
        local_e0 = (void *)0x0;
        uStack_108 = 0;
        local_110 = 0;
        uStack_f8 = 0;
        uStack_100 = 0;
        uStack_128 = 0;
        local_130 = 0;
        uStack_118 = 0;
        local_120 = (void *)0x0;
        pvStack_148 = (void *)0x0;
        local_150 = 0;
        lStack_138 = 0;
        uStack_140 = 0;
        uStack_168 = 0;
        local_170 = 0;
        uStack_158 = 0;
        uStack_160 = 0;
        uStack_188 = 0;
        local_190 = 0;
        uStack_178 = 0;
        uStack_180 = 0;
        uStack_1a8 = 0;
        local_1b0 = 0;
        uStack_198 = 0;
        uStack_1a0 = 0;
        uStack_1c8 = 0;
        local_1d0 = 0;
        uStack_1b8 = 0;
        uStack_1c0 = 0;
        uStack_1e8 = 0;
        local_1f0 = 0;
        uStack_1d8 = 0;
        uStack_1e0 = 0;
        uStack_208 = 0;
        local_210 = 0;
        uStack_1f8 = 0;
        uStack_200 = 0;
        uStack_228 = 0;
        local_230 = 0;
        uStack_218 = 0;
        uStack_220 = 0;
        uStack_248 = 0;
        local_250 = 0;
        uStack_238 = 0;
        uStack_240 = 0;
        uStack_268 = 0;
        local_270 = 0;
        uStack_258 = 0;
        uStack_260 = 0;
        uStack_288 = 0;
        local_290 = 0;
        uStack_278 = 0;
        uStack_280 = 0;
        uStack_2a8 = 0;
        local_2b0 = 0;
        uStack_298 = 0;
        uStack_2a0 = 0;
        uStack_2c8 = 0;
        local_2d0 = 0;
        uStack_2b8 = 0;
        uStack_2c0 = 0;
        pcVar6 = (char *)CStringManager::GetString(iVar8);
        _snprintf((char *)&local_2d0,0x200,pcVar6);
        DlgMsgBox::ShowMsg(lVar11,&local_2d0,0,10,2,3,0,0,
                           CONCAT62((uint6)((ulong)in_stack_fffffffffffffbf0 >> 0x10) &
                                    0xffffffffff00,1),"","",0,0x10,DAT_100fdb420,DAT_100fdb420,0);
      }
      pSVar12 = *(STOREM **)PTR_s_instance_100f7dba0;
      if (pSVar12 == (STOREM *)0x0) {
        pSVar12 = operator_new(0x6f8);
        STOREM::STOREM(pSVar12);
        (**(code **)(*(long *)pSVar12 + 0x10))(pSVar12,0);
      }
      if (*(long *)(pSVar12 + 0x240) != 0) {
        DlgStore::RequestStone();
      }
    }
    else {
      if (iVar10 != 0x601b) {
        if (iVar10 == 0x601c) {
          SfxUI::Play2DSfx(0x2d,0,0);
          ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
          iVar8 = 0x522;
          goto LAB_10004f9bc;
        }
LAB_10004f9c4:
        SfxUI::Play2DSfx(0x2d,0,0);
        ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
        pcVar6 = (char *)GetErrorMessage(unaff_x19);
        goto LAB_10004f9ec;
      }
      SfxUI::Play2DSfx(0x2d,0,0);
      puVar4 = PTR_s_instance_100f7dba0;
      pSVar12 = *(STOREM **)PTR_s_instance_100f7dba0;
      if (pSVar12 == (STOREM *)0x0) {
        pSVar12 = operator_new(0x6f8);
        STOREM::STOREM(pSVar12);
        (**(code **)(*(long *)pSVar12 + 0x10))(pSVar12,0);
        pSVar12 = *(STOREM **)puVar4;
        if (pSVar12 == (STOREM *)0x0) {
          pSVar12 = operator_new(0x6f8);
          STOREM::STOREM(pSVar12);
          (**(code **)(*(long *)pSVar12 + 0x10))(pSVar12,0);
        }
      }
      if (*(DlgStore **)(pSVar12 + 0x240) != (DlgStore *)0x0) {
        if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
          DlgStore::ShowMsgToOpenStore(*(DlgStore **)(pSVar12 + 0x240),0,2);
          return;
        }
        goto LAB_10004fae4;
      }
    }
LAB_10004fa74:
    if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
      return;
    }
  }
  else {
    if (iVar10 < 0x6025) {
      if (iVar10 != 0x6022) {
        if (iVar10 == 0x6024) {
          SfxUI::Play2DSfx(0x2d,0,0);
          lVar11 = *(long *)(*(long *)PTR_s_instance_100f7db78 + 0x3d0);
          if (lVar11 != 0) {
            uStack_e8 = 0;
            local_f0 = 0;
            uStack_d8 = 0;
            local_e0 = (void *)0x0;
            uStack_108 = 0;
            local_110 = 0;
            uStack_f8 = 0;
            uStack_100 = 0;
            uStack_128 = 0;
            local_130 = 0;
            uStack_118 = 0;
            local_120 = (void *)0x0;
            pvStack_148 = (void *)0x0;
            local_150 = 0;
            lStack_138 = 0;
            uStack_140 = 0;
            uStack_168 = 0;
            local_170 = 0;
            uStack_158 = 0;
            uStack_160 = 0;
            uStack_188 = 0;
            local_190 = 0;
            uStack_178 = 0;
            uStack_180 = 0;
            uStack_1a8 = 0;
            local_1b0 = 0;
            uStack_198 = 0;
            uStack_1a0 = 0;
            uStack_1c8 = 0;
            local_1d0 = 0;
            uStack_1b8 = 0;
            uStack_1c0 = 0;
            uStack_1e8 = 0;
            local_1f0 = 0;
            uStack_1d8 = 0;
            uStack_1e0 = 0;
            uStack_208 = 0;
            local_210 = 0;
            uStack_1f8 = 0;
            uStack_200 = 0;
            uStack_228 = 0;
            local_230 = 0;
            uStack_218 = 0;
            uStack_220 = 0;
            uStack_248 = 0;
            local_250 = 0;
            uStack_238 = 0;
            uStack_240 = 0;
            uStack_268 = 0;
            local_270 = 0;
            uStack_258 = 0;
            uStack_260 = 0;
            uStack_288 = 0;
            local_290 = 0;
            uStack_278 = 0;
            uStack_280 = 0;
            uStack_2a8 = 0;
            local_2b0 = 0;
            uStack_298 = 0;
            uStack_2a0 = 0;
            uStack_2c8 = 0;
            local_2d0 = 0;
            uStack_2b8 = 0;
            uStack_2c0 = 0;
            pcVar6 = (char *)CStringManager::GetString(0x20c8);
            _snprintf((char *)&local_2d0,0x200,pcVar6);
            DlgMsgBox::ShowMsg(lVar11,&local_2d0,0,10,2,1,0,0,
                               CONCAT62((uint6)((ulong)in_stack_fffffffffffffbf0 >> 0x10) &
                                        0xffffffffff00,1),"","",0,0x10,DAT_100fdb420,DAT_100fdb420,0
                              );
          }
          goto LAB_10004fa74;
        }
        goto LAB_10004f9c4;
      }
      SfxUI::Play2DSfx(0x2d,0,0);
      ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
      iVar8 = 0x6ea;
    }
    else {
      if (iVar10 != 0x6025) {
        if (iVar10 != 0x6027) goto LAB_10004f9c4;
        SfxUI::Play2DSfx(0x2d,0,0);
        ItemPrototype::ItemPrototype((ItemPrototype *)&local_2d0);
        if (iVar5 == 0) {
LAB_10004fa24:
          ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
          pcVar6 = (char *)CStringManager::GetString(0x522);
          Hero::ReportError(pcVar6,0);
        }
        else {
          pCVar7 = DatabaseMgr::GetTable<ItemPrototype>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
          iVar5 = (**(code **)(*(long *)pCVar7 + 0x18))(pCVar7,iVar5,&local_2d0);
          iVar8 = 0;
          if (uStack_280._4_4_ != 0) {
            iVar8 = iVar5;
          }
          if (iVar8 != 1) goto LAB_10004fa24;
          uStack_2e8 = 0;
          local_2f0 = 0;
          uStack_2d8 = 0;
          uStack_2e0 = 0;
          uStack_308 = 0;
          local_310 = 0;
          uStack_2f8 = 0;
          uStack_300 = 0;
          uStack_328 = 0;
          local_330 = 0;
          uStack_318 = 0;
          uStack_320 = 0;
          uStack_348 = 0;
          local_350 = 0;
          uStack_338 = 0;
          uStack_340 = 0;
          uStack_368 = 0;
          local_370 = 0;
          uStack_358 = 0;
          uStack_360 = 0;
          uStack_388 = 0;
          local_390 = 0;
          uStack_378 = 0;
          uStack_380 = 0;
          uStack_3a8 = 0;
          local_3b0 = 0;
          uStack_398 = 0;
          uStack_3a0 = 0;
          uStack_3c8 = 0;
          local_3d0 = 0;
          uStack_3b8 = 0;
          uStack_3c0 = 0;
          pcVar6 = (char *)CStringManager::GetString(0x20f7);
          _snprintf((char *)&local_3d0,0x100,pcVar6);
          ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
          Hero::ReportError((char *)&local_3d0,0);
        }
        if (local_a0 != (void *)0x0) {
          local_98 = local_a0;
          operator_delete(local_a0);
        }
        if (local_a1 < '\0') {
          operator_delete(local_b8);
        }
        if (local_c9 < '\0') {
          operator_delete(local_e0);
        }
        if (local_110 < 0) {
          operator_delete(local_120);
        }
        if (lStack_138 < 0) {
          operator_delete(pvStack_148);
        }
        goto LAB_10004fa74;
      }
      SfxUI::Play2DSfx(0x2d,0,0);
      ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
      iVar8 = 0x20c9;
    }
LAB_10004f9bc:
    pcVar6 = (char *)CStringManager::GetString(iVar8);
LAB_10004f9ec:
    if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
      Hero::ReportError(pcVar6,0);
      return;
    }
  }
LAB_10004fae4:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

// ==== HandleOpenLottoBox @ 1002d57bc ====

/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CStoreLotto::HandleOpenLottoBox(INetPacket&) */

void __thiscall CStoreLotto::HandleOpenLottoBox(CStoreLotto *this,INetPacket *param_1)

{
  ulong uVar1;
  uint uVar2;
  undefined4 *puVar3;
  undefined *puVar4;
  bool bVar5;
  int iVar6;
  undefined8 *puVar7;
  char *pcVar8;
  undefined8 uVar9;
  CTableCache *pCVar10;
  undefined4 *puVar11;
  character *pcVar12;
  ulong uVar13;
  undefined4 uVar14;
  ulong uVar15;
  ulong unaff_x20;
  long lVar16;
  ulong uVar17;
  DlgStore *pDVar18;
  long *plVar19;
  STOREM *pSVar20;
  undefined4 unaff_w22;
  byte unaff_w23;
  uint unaff_w25;
  undefined8 in_stack_fffffffffffff690;
  string local_928;
  undefined7 uStack_927;
  char local_911;
  undefined1 local_910;
  undefined7 uStack_90f;
  char local_8f9;
  char local_8f8;
  undefined7 uStack_8f7;
  char local_8e1;
  undefined8 local_8e0;
  undefined8 uStack_8d8;
  undefined8 uStack_8d0;
  undefined8 uStack_8c8;
  undefined8 local_8c0;
  undefined8 uStack_8b8;
  undefined8 uStack_8b0;
  undefined8 uStack_8a8;
  undefined8 local_8a0;
  undefined8 uStack_898;
  undefined8 uStack_890;
  undefined8 uStack_888;
  undefined8 local_880;
  undefined8 uStack_878;
  undefined8 uStack_870;
  undefined8 uStack_868;
  undefined8 local_860;
  undefined8 uStack_858;
  undefined8 uStack_850;
  undefined8 uStack_848;
  undefined8 local_840;
  undefined8 uStack_838;
  undefined8 uStack_830;
  undefined8 uStack_828;
  undefined8 local_820;
  undefined8 uStack_818;
  undefined8 uStack_810;
  undefined8 uStack_808;
  undefined8 local_800;
  undefined8 uStack_7f8;
  undefined8 uStack_7f0;
  undefined8 uStack_7e8;
  undefined8 local_7e0;
  undefined8 uStack_7d8;
  undefined8 uStack_7d0;
  undefined8 uStack_7c8;
  undefined8 local_7c0;
  undefined8 uStack_7b8;
  undefined8 uStack_7b0;
  undefined8 uStack_7a8;
  undefined8 local_7a0;
  undefined8 uStack_798;
  undefined8 uStack_790;
  undefined8 uStack_788;
  undefined8 local_780;
  undefined8 uStack_778;
  undefined8 uStack_770;
  undefined8 uStack_768;
  undefined8 local_760;
  undefined8 uStack_758;
  undefined8 uStack_750;
  undefined8 uStack_748;
  undefined8 local_740;
  undefined8 uStack_738;
  undefined8 uStack_730;
  undefined8 uStack_728;
  undefined8 local_720;
  undefined8 uStack_718;
  undefined8 uStack_710;
  undefined8 uStack_708;
  undefined8 local_700;
  undefined8 uStack_6f8;
  undefined8 uStack_6f0;
  undefined8 uStack_6e8;
  ItemPrototype aIStack_6e0 [20];
  uint local_6cc;
  void *local_558;
  char local_541;
  void *local_530;
  char local_519;
  void *local_4f0;
  char local_4d9;
  void *local_4c8;
  char local_4b1;
  void *local_4b0;
  undefined8 local_470;
  undefined8 uStack_468;
  undefined8 local_460;
  undefined8 uStack_458;
  undefined8 local_450;
  undefined8 uStack_448;
  undefined8 local_440;
  undefined8 uStack_438;
  undefined8 local_430;
  undefined8 uStack_428;
  undefined8 local_420;
  undefined8 uStack_418;
  undefined8 local_410;
  undefined8 uStack_408;
  undefined8 local_400;
  undefined8 uStack_3f8;
  undefined8 local_3f0;
  undefined8 uStack_3e8;
  undefined8 local_3e0;
  undefined8 uStack_3d8;
  undefined8 local_3d0;
  undefined8 uStack_3c8;
  undefined8 local_3c0;
  undefined8 uStack_3b8;
  undefined8 local_3b0;
  undefined8 uStack_3a8;
  undefined8 local_3a0;
  undefined8 uStack_398;
  undefined8 local_390;
  undefined8 uStack_388;
  undefined8 local_380;
  undefined8 uStack_378;
  undefined8 local_370;
  undefined8 uStack_368;
  undefined8 local_360;
  undefined8 uStack_358;
  undefined8 local_350;
  undefined8 uStack_348;
  undefined8 local_340;
  undefined8 uStack_338;
  undefined8 local_330;
  undefined8 uStack_328;
  undefined8 local_320;
  undefined8 uStack_318;
  undefined8 local_310;
  undefined8 uStack_308;
  undefined8 local_300;
  undefined8 uStack_2f8;
  undefined8 local_2f0;
  undefined8 uStack_2e8;
  undefined8 local_2e0;
  undefined8 uStack_2d8;
  undefined8 local_2d0;
  undefined8 uStack_2c8;
  undefined8 local_2c0;
  undefined8 uStack_2b8;
  undefined8 local_2b0;
  undefined8 uStack_2a8;
  undefined8 local_2a0;
  undefined8 uStack_298;
  undefined8 local_290;
  undefined8 uStack_288;
  undefined8 local_280;
  undefined8 uStack_278;
  char acStack_268 [512];
  long local_68;
  
  local_68 = *(long *)PTR____stack_chk_guard_100f7c500;
  uVar15 = *(ulong *)(param_1 + 0x18);
  uVar17 = uVar15 + 4;
  uVar13 = *(ulong *)(param_1 + 0x28);
  if (uVar17 <= uVar13) {
    unaff_w25 = *(uint *)(*(long *)(param_1 + 0x10) + uVar15);
    *(ulong *)(param_1 + 0x18) = uVar17;
    uVar1 = uVar15 + 8;
    uVar15 = uVar17;
    uVar17 = uVar1;
  }
  uVar1 = uVar17;
  if (uVar17 <= uVar13) {
    unaff_x20 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar15);
    *(ulong *)(param_1 + 0x18) = uVar17;
    uVar1 = uVar17 + 4;
    uVar15 = uVar17;
  }
  if (uVar1 <= uVar13) {
    unaff_w22 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar15);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar15 = uVar1;
  }
  if (uVar15 + 1 <= uVar13) {
    unaff_w23 = *(byte *)(*(long *)(param_1 + 0x10) + uVar15);
    *(ulong *)(param_1 + 0x18) = uVar15 + 1;
  }
  puVar4 = PTR_s_instance_100f7dba0;
  if (*(long *)PTR_s_instance_100f7dba0 == 0) {
LAB_1002d58c8:
    bVar5 = false;
  }
  else {
    plVar19 = *(long **)(*(long *)PTR_s_instance_100f7dba0 + 0x240);
    *(undefined1 *)(plVar19[0x11a] + 0x103) = 0;
    *(undefined1 *)(plVar19[0x11c] + 0x103) = 0;
    iVar6 = (**(code **)(*plVar19 + 0xa0))(plVar19);
    if (iVar6 == 0) goto LAB_1002d58c8;
    bVar5 = *(int *)((long)plVar19 + 0xc7c) == 0;
  }
  if (*(int *)(this + 0x2e4) != -2) {
    *(undefined4 *)(this + 0x2e4) = 0xffffffff;
  }
  if ((int)unaff_w25 < 0x6010) {
    if (unaff_w25 == 0x6000) {
      uStack_278 = 0;
      local_280 = 0;
      uStack_288 = 0;
      local_290 = 0;
      uStack_298 = 0;
      local_2a0 = 0;
      uStack_2a8 = 0;
      local_2b0 = 0;
      uStack_2b8 = 0;
      local_2c0 = 0;
      uStack_2c8 = 0;
      local_2d0 = 0;
      uStack_2d8 = 0;
      local_2e0 = 0;
      uStack_2e8 = 0;
      local_2f0 = 0;
      uStack_2f8 = 0;
      local_300 = 0;
      uStack_308 = 0;
      local_310 = 0;
      uStack_318 = 0;
      local_320 = 0;
      uStack_328 = 0;
      local_330 = 0;
      uStack_338 = 0;
      local_340 = 0;
      uStack_348 = 0;
      local_350 = 0;
      uStack_358 = 0;
      local_360 = 0;
      uStack_368 = 0;
      local_370 = 0;
      uStack_378 = 0;
      local_380 = 0;
      uStack_388 = 0;
      local_390 = 0;
      uStack_398 = 0;
      local_3a0 = 0;
      uStack_3a8 = 0;
      local_3b0 = 0;
      uStack_3b8 = 0;
      local_3c0 = 0;
      uStack_3c8 = 0;
      local_3d0 = 0;
      uStack_3d8 = 0;
      local_3e0 = 0;
      uStack_3e8 = 0;
      local_3f0 = 0;
      uStack_3f8 = 0;
      local_400 = 0;
      uStack_408 = 0;
      local_410 = 0;
      uStack_418 = 0;
      local_420 = 0;
      uStack_428 = 0;
      local_430 = 0;
      uStack_438 = 0;
      local_440 = 0;
      uStack_448 = 0;
      local_450 = 0;
      uStack_458 = 0;
      local_460 = 0;
      uStack_468 = 0;
      local_470 = 0;
      local_8e1 = '\0';
      local_8f8 = '\0';
      ItemPrototype::ItemPrototype(aIStack_6e0);
      pCVar10 = DatabaseMgr::GetTable<ItemPrototype>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
      iVar6 = (**(code **)(*(long *)pCVar10 + 0x18))(pCVar10,unaff_x20,aIStack_6e0);
      local_8f9 = '\0';
      local_910 = 0;
      local_911 = '\0';
      local_928 = (string)0x0;
      if (iVar6 == 0) {
        pcVar8 = (char *)CStringManager::GetString(0x631);
        _snprintf((char *)&local_470,0x200,pcVar8);
        if (bVar5) {
          *(undefined8 *)(this + 0x588) = 0;
          *(undefined4 *)(this + 0x590) = 0xffffffff;
          lVar16 = *(long *)(*(long *)(this + 8) + 0x260);
          if (lVar16 != 0) {
            puVar7 = operator_new(0x20);
            *puVar7 = &PTR_FUN_100e8b378;
            puVar7[1] = TipForMessageBox;
            puVar7[2] = 0;
            puVar7[3] = this;
            DlgMsgBox::ShowMsg(lVar16,&local_470,puVar7,10,2,1,0,1,
                               CONCAT62((uint6)((ulong)in_stack_fffffffffffff690 >> 0x10) &
                                        0xffffffffff00,1),"","",0,0x10,DAT_100fecd70,DAT_100fecd70,0
                              );
          }
          goto LAB_1002d623c;
        }
        lVar16 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
        if (lVar16 != 0) {
          Hero::ReportError(&local_470,_DAT_100fecd74,1,0);
        }
      }
      else {
        Item::Item((Item *)&local_8e0);
        Item::LoadFromItemProto((Item *)&local_8e0,aIStack_6e0);
        Item::GetName((Item *)&local_8e0);
        std::string::assign(&local_8f8);
        pcVar8 = (char *)CStringManager::GetString(0x630);
        _snprintf((char *)&local_470,0x200,pcVar8);
        puVar11 = (undefined4 *)GetQualityColor(local_6cc);
        puVar3 = &DAT_100fecdd0;
        if (local_6cc != 5) {
          puVar3 = puVar11;
        }
        GetHtmlString(&local_8f8,&local_910,0,*puVar3);
        pSVar20 = *(STOREM **)puVar4;
        if (pSVar20 == (STOREM *)0x0) {
          pSVar20 = operator_new(0x6f8);
          STOREM::STOREM(pSVar20);
          (**(code **)(*(long *)pSVar20 + 0x10))(pSVar20,0);
        }
        pcVar12 = (character *)
                  RenderFX::Find(*(RenderFX **)(pSVar20 + 0x28),"store.dlgLottoItemInfo.textInfo");
        Item::GetDesc((Item *)&local_8e0,&local_928,pcVar12,true);
        if (bVar5) {
          Item::~Item((Item *)&local_8e0);
          uVar14 = (undefined4)unaff_x20;
          *(undefined4 *)(this + 0x588) = uVar14;
          *(undefined4 *)(this + 0x58c) = unaff_w22;
          if ((unaff_w23 & 1) == 0) {
            DAT_100fd7308 = (undefined8 *)0x0;
            DAT_100fd731c = 0;
            DAT_100fd7310 = &DAT_200000002;
            DAT_100fd7318 = 0;
            DAT_100fd7300 = 0;
            DAT_100fd7320 = 0;
            _DAT_100fd7328 = _DAT_100fd7328 & 0xffff00;
            std::string::assign(&s_msgItemNext);
            std::string::assign((char *)((long)&DAT_100fd72cf + 1));
            _DAT_100fd7328 = _DAT_100fd7328 & 0xff;
            ram0x000100fd72f0 = 0;
            DAT_100fd72f8 = 0;
            ram0x000100fd72e8 = 0;
            std::string::assign(&DAT_100fd7330);
            std::string::assign((char *)((long)&DAT_100fd7347 + 1));
            DAT_100fd735f._1_1_ = 0;
            DAT_100fd7364 = 0;
            DAT_100fd736c = DAT_100d095b0;
            DAT_100fd7374 = DAT_100fecd70;
            DAT_100fd7378 = DAT_100fecd70;
            DAT_100fd737c = 0;
            std::string::assign(&s_msgItemNext);
            DAT_100fd7308 = operator_new(0x20);
            *DAT_100fd7308 = &PTR_FUN_100e8b378;
            DAT_100fd7308[1] = TipForMessageBox;
            DAT_100fd7308[2] = 0;
            DAT_100fd7308[3] = this;
            DAT_100fd7310 = (undefined1 *)DAT_100d12f00;
            DAT_100fd7318 = 6;
            DAT_100fd731c = 0;
            _DAT_100fd7328 = 0x10001;
            std::string::assign(&DAT_100fd7330);
            std::string::assign((char *)((long)&DAT_100fd7347 + 1));
            DAT_100fd7364 = 0;
            DAT_100fd736c = CONCAT44(DAT_100fd736c._4_4_,uVar14);
            if (*(int *)(this + 0x2e4) == -2) {
              if (*(DlgMsgBox **)(*(long *)(this + 8) + 0x260) != (DlgMsgBox *)0x0) {
                DlgMsgBox::ShowMsg(*(DlgMsgBox **)(*(long *)(this + 8) + 0x260),
                                   (tag_MsgItem *)&s_msgItemNext,true);
              }
              goto LAB_1002d61ec;
            }
            uVar14 = 2;
            if (*(int *)(this + 0x590) != 1) {
              uVar14 = 3;
            }
            if (*(int *)(this + 0x590) == 0) {
              uVar14 = 1;
            }
            SetEffectState(this,uVar14);
          }
          else {
            uStack_6f8 = 0;
            local_700 = 0;
            uStack_6e8 = 0;
            uStack_6f0 = 0;
            uStack_718 = 0;
            local_720 = 0;
            uStack_708 = 0;
            uStack_710 = 0;
            uStack_738 = 0;
            local_740 = 0;
            uStack_728 = 0;
            uStack_730 = 0;
            uStack_758 = 0;
            local_760 = 0;
            uStack_748 = 0;
            uStack_750 = 0;
            uStack_778 = 0;
            local_780 = 0;
            uStack_768 = 0;
            uStack_770 = 0;
            uStack_798 = 0;
            local_7a0 = 0;
            uStack_788 = 0;
            uStack_790 = 0;
            uStack_7b8 = 0;
            local_7c0 = 0;
            uStack_7a8 = 0;
            uStack_7b0 = 0;
            uStack_7d8 = 0;
            local_7e0 = 0;
            uStack_7c8 = 0;
            uStack_7d0 = 0;
            uStack_7f8 = 0;
            local_800 = 0;
            uStack_7e8 = 0;
            uStack_7f0 = 0;
            uStack_818 = 0;
            local_820 = 0;
            uStack_808 = 0;
            uStack_810 = 0;
            uStack_838 = 0;
            local_840 = 0;
            uStack_828 = 0;
            uStack_830 = 0;
            uStack_858 = 0;
            local_860 = 0;
            uStack_848 = 0;
            uStack_850 = 0;
            uStack_878 = 0;
            local_880 = 0;
            uStack_868 = 0;
            uStack_870 = 0;
            uStack_898 = 0;
            local_8a0 = 0;
            uStack_888 = 0;
            uStack_890 = 0;
            uStack_8b8 = 0;
            local_8c0 = 0;
            uStack_8a8 = 0;
            uStack_8b0 = 0;
            uStack_8d8 = 0;
            local_8e0 = 0;
            uStack_8c8 = 0;
            uStack_8d0 = 0;
            pcVar8 = (char *)CStringManager::GetString(0x632);
            _snprintf((char *)&local_8e0,0x200,pcVar8);
            DAT_100fd7308 = (undefined8 *)0x0;
            DAT_100fd731c = 0;
            DAT_100fd7310 = &DAT_200000002;
            DAT_100fd7318 = 0;
            DAT_100fd7300 = 0;
            DAT_100fd7320 = 0;
            _DAT_100fd7328 = _DAT_100fd7328 & 0xffff00;
            std::string::assign(&s_msgItemNext);
            std::string::assign((char *)((long)&DAT_100fd72cf + 1));
            _DAT_100fd7328 = _DAT_100fd7328 & 0xff;
            ram0x000100fd72f0 = 0;
            DAT_100fd72f8 = 0;
            ram0x000100fd72e8 = 0;
            std::string::assign(&DAT_100fd7330);
            std::string::assign((char *)((long)&DAT_100fd7347 + 1));
            DAT_100fd735f._1_1_ = 0;
            DAT_100fd7364 = 0;
            DAT_100fd736c = DAT_100d095b0;
            DAT_100fd7374 = DAT_100fecd70;
            DAT_100fd7378 = DAT_100fecd70;
            DAT_100fd737c = 0;
            std::string::assign(&s_msgItemNext);
            DAT_100fd7308 = operator_new(0x10);
            *DAT_100fd7308 = &PTR_FUN_100e75ff0;
            DAT_100fd7308[1] = QuestionAcceptLottoItem;
            DAT_100fd7310 = (undefined1 *)DAT_100d13d60;
            DAT_100fd7318 = 6;
            DAT_100fd731c = 0;
            _DAT_100fd7328 = 0x10001;
            std::string::assign(&DAT_100fd7330);
            std::string::assign((char *)((long)&DAT_100fd7347 + 1));
            DAT_100fd7364 = 0;
            DAT_100fd736c = CONCAT44(DAT_100fd736c._4_4_,uVar14);
            if (*(int *)(this + 0x2e4) == -2) {
              if (*(DlgMsgBox **)(*(long *)(this + 8) + 0x260) != (DlgMsgBox *)0x0) {
                DlgMsgBox::ShowMsg(*(DlgMsgBox **)(*(long *)(this + 8) + 0x260),
                                   (tag_MsgItem *)&s_msgItemNext,true);
              }
LAB_1002d61ec:
              *(undefined4 *)(this + 0x2e4) = 0xffffffff;
            }
            else {
              uVar14 = 2;
              if (*(int *)(this + 0x590) != 1) {
                uVar14 = 3;
              }
              if (*(int *)(this + 0x590) == 0) {
                uVar14 = 1;
              }
              SetEffectState(this,uVar14);
            }
          }
LAB_1002d623c:
          plVar19 = (long *)Game::GetStore(*(Game **)PTR_s_instance_100f7db88);
          if (plVar19 != (long *)0x0) {
            (**(code **)(*plVar19 + 0x70))(plVar19,DlgStore::CallBackExpiredTime);
          }
        }
        else {
          lVar16 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
          if (lVar16 != 0) {
            Hero::ReportError(&local_470,_DAT_100fecd74,1,0);
          }
          Item::~Item((Item *)&local_8e0);
        }
      }
      if (local_911 < '\0') {
        operator_delete((void *)CONCAT71(uStack_927,local_928));
      }
      if (local_8f9 < '\0') {
        operator_delete((void *)CONCAT71(uStack_90f,local_910));
      }
      if (local_4b0 != (void *)0x0) {
        operator_delete(local_4b0);
      }
      if (local_4b1 < '\0') {
        operator_delete(local_4c8);
      }
      if (local_4d9 < '\0') {
        operator_delete(local_4f0);
      }
      if (local_519 < '\0') {
        operator_delete(local_530);
      }
      if (local_541 < '\0') {
        operator_delete(local_558);
      }
      if (local_8e1 < '\0') {
        operator_delete((void *)CONCAT71(uStack_8f7,local_8f8));
      }
      goto LAB_1002d62ac;
    }
    if (unaff_w25 == 0x6004) {
      s_bDisable_close = 0;
      if ((bVar5) && (lVar16 = *(long *)(*(long *)(this + 8) + 0x260), lVar16 != 0)) {
        puVar7 = operator_new(0x20);
        *puVar7 = &PTR_FUN_100e8b378;
        puVar7[1] = QuestionRegainLottoList;
        puVar7[2] = 0;
        puVar7[3] = this;
        pcVar8 = (char *)CStringManager::GetString(0x63e);
        _snprintf(acStack_268,0x200,pcVar8);
        DlgMsgBox::ShowMsg(lVar16,acStack_268,puVar7,10,2,1,0,1,
                           CONCAT62((uint6)((ulong)in_stack_fffffffffffff690 >> 0x10) &
                                    0xffffffffff00,1),"","",0,0x10,DAT_100fecd70,DAT_100fecd70,0);
      }
      goto LAB_1002d62ac;
    }
  }
  else {
    if (unaff_w25 == 0x6010) {
      s_bDisable_close = 0;
      pSVar20 = *(STOREM **)puVar4;
      if (pSVar20 == (STOREM *)0x0) {
        pSVar20 = operator_new(0x6f8);
        STOREM::STOREM(pSVar20);
        (**(code **)(*(long *)pSVar20 + 0x10))(pSVar20,0);
      }
      pDVar18 = *(DlgStore **)(pSVar20 + 0x240);
      SfxUI::Play2DSfx(0x2d,0,0);
      if (pDVar18 != (DlgStore *)0x0) {
        if (*(uint *)(this + 0x590) < 3) {
          pcVar8 = (char *)CStringManager::GetString(0x8cf);
          _sprintf((char *)aIStack_6e0,pcVar8);
          DlgStore::ShowMsgToOpenStore(pDVar18,aIStack_6e0,2);
        }
        else {
          DlgStore::ShowMsgToOpenStore(pDVar18,0,2);
        }
      }
      *(undefined4 *)(this + 0x590) = 0xffffffff;
      goto LAB_1002d62ac;
    }
    if (unaff_w25 == 0x6023) {
      if ((bVar5) && (lVar16 = *(long *)(*(long *)(this + 8) + 0x260), lVar16 != 0)) {
        s_bDisable_close = 0;
        *(undefined4 *)(this + 0x590) = 0xffffffff;
        uVar9 = CStringManager::GetString(0x20bf);
        DlgMsgBox::ShowMsg(lVar16,uVar9,0,10,2,1,0,1,
                           CONCAT62((uint6)((ulong)in_stack_fffffffffffff690 >> 0x10) &
                                    0xffffffffff00,1),"","",0,0x10,DAT_100fecd70,DAT_100fecd70,0);
      }
      goto LAB_1002d62ac;
    }
  }
  s_bDisable_close = 0;
  if ((bVar5) && (lVar16 = *(long *)(*(long *)(this + 8) + 0x260), lVar16 != 0)) {
    iVar6 = 0x122;
    if (unaff_w25 != 0x9001) {
      iVar6 = 0x62f;
    }
    uVar2 = 0;
    if (unaff_w25 != 0x9001) {
      uVar2 = unaff_w25;
    }
    uVar17 = (ulong)uVar2;
    pcVar8 = (char *)CStringManager::GetString(iVar6);
    _snprintf(acStack_268,0x200,pcVar8);
    DlgMsgBox::ShowMsg(lVar16,acStack_268,0,10,2,1,0,1,
                       CONCAT62((uint6)(uVar17 >> 0x10) & 0xffffffffff00,1),"","",0,0x10,
                       DAT_100fecd70,DAT_100fecd70,0);
  }
LAB_1002d62ac:
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_68) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}

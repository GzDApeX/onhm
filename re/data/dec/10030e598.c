// ==== Update @ 10030e598 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* DlgTeamSetting::Update(int) */

void __thiscall DlgTeamSetting::Update(DlgTeamSetting *this,int param_1)

{
  ulong uVar1;
  int iVar2;
  undefined *puVar3;
  undefined *puVar4;
  int iVar5;
  size_t sVar6;
  char *pcVar7;
  undefined8 uVar8;
  Player *pPVar9;
  undefined8 *****pppppuVar10;
  ButtonUnit *pBVar11;
  Hero *this_00;
  undefined8 in_x6;
  undefined8 in_x7;
  DlgTeamSetting DVar12;
  ulong uVar13;
  long lVar14;
  ButtonUnitGroup *this_01;
  bool bVar15;
  long *plVar16;
  long lVar17;
  CGameSession *pCVar18;
  undefined1 *puVar19;
  undefined8 ****local_3b8;
  size_t sStack_3b0;
  undefined8 local_3a8;
  undefined1 local_3a0;
  undefined7 uStack_39f;
  char local_389;
  undefined8 ****local_388;
  size_t sStack_380;
  undefined8 local_378;
  undefined8 ****local_370;
  size_t sStack_368;
  undefined8 local_360;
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
  undefined8 uStack_148;
  undefined8 uStack_140;
  undefined8 uStack_138;
  undefined8 local_130;
  undefined8 uStack_128;
  undefined8 uStack_120;
  undefined8 uStack_118;
  undefined8 local_110;
  undefined8 uStack_108;
  undefined8 uStack_100;
  undefined8 uStack_f8;
  undefined8 local_f0;
  undefined8 uStack_e8;
  undefined8 uStack_e0;
  undefined8 uStack_d8;
  undefined8 local_d0;
  undefined8 uStack_c8;
  undefined8 uStack_c0;
  undefined8 uStack_b8;
  undefined8 local_b0;
  undefined8 uStack_a8;
  undefined8 uStack_a0;
  undefined8 uStack_98;
  undefined8 local_90;
  undefined8 uStack_88;
  undefined8 uStack_80;
  undefined8 uStack_78;
  long local_68;
  
  puVar3 = PTR_s_instance_100f7db78;
  local_68 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (((*(char *)(*(long *)(this + 0x270) + 0x103) == '\x01') &&
      (*(long *)PTR_s_instance_100f7db78 != 0)) && (-1 < (long)DAT_100fd75c0)) {
    uStack_88 = 0;
    local_90 = 0;
    uStack_78 = 0;
    uStack_80 = 0;
    uStack_a8 = 0;
    local_b0 = 0;
    uStack_98 = 0;
    uStack_a0 = 0;
    uStack_c8 = 0;
    local_d0 = 0;
    uStack_b8 = 0;
    uStack_c0 = 0;
    uStack_e8 = 0;
    local_f0 = 0;
    uStack_d8 = 0;
    uStack_e0 = 0;
    uStack_108 = 0;
    local_110 = 0;
    uStack_f8 = 0;
    uStack_100 = 0;
    uStack_128 = 0;
    local_130 = 0;
    uStack_118 = 0;
    uStack_120 = 0;
    uStack_148 = 0;
    local_150 = 0;
    uStack_138 = 0;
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
    sStack_368 = 0;
    local_370 = (undefined8 *****)0x0;
    uStack_358 = 0;
    local_360 = 0;
    if ((DAT_100fd75b8 & 0xfffffffd) == 0) {
      TranslateTime(DAT_100fd75c0 / 1000,&local_170,0x100,0x10);
    }
    sVar6 = _strlen((char *)&local_170);
    if (0x7ffffffffffffff6 < sVar6) {
                    /* WARNING: Subroutine does not return */
      FUN_100009bf0();
    }
    if (sVar6 < 0x17) {
      local_378 = CONCAT17((char)sVar6,(undefined7)local_378);
      pppppuVar10 = &local_388;
    }
    else {
      uVar13 = (sVar6 & 0x7ffffffffffffff8) + 8;
      uVar1 = 0x19;
      if (uVar13 != 0x18) {
        uVar1 = uVar13;
      }
      pppppuVar10 = operator_new(uVar1);
      local_378 = uVar1 | 0x8000000000000000;
      local_388 = pppppuVar10;
      sStack_380 = sVar6;
    }
    _memcpy(pppppuVar10,&local_170,sVar6);
    *(undefined1 *)((long)pppppuVar10 + sVar6) = 0;
    local_389 = '\0';
    local_3a0 = 0;
    GetHtmlStringNew(&local_388,&local_3a0,0xffffffff,0,_DAT_100fedfc4,0);
    pcVar7 = (char *)CStringManager::GetString(0x452);
    puVar19 = (undefined1 *)CONCAT71(uStack_39f,local_3a0);
    if (-1 < local_389) {
      puVar19 = &local_3a0;
    }
    _snprintf((char *)&local_370,0x100,pcVar7);
    lVar14 = 0x6f8;
    if (DAT_100fd75b8 != 0) {
      lVar14 = 0x770;
    }
    BaseMenu::SetSWFText
              ((BaseMenu *)(*(long *)puVar3 + 8),*(undefined8 *)(this + lVar14),&local_370,0,0,0,
               in_x6,in_x7,puVar19);
    if (local_389 < '\0') {
      operator_delete((void *)CONCAT71(uStack_39f,local_3a0));
    }
    if (-1 < (long)local_378) goto LAB_10030e7ac;
    operator_delete(local_388);
    uVar13 = *(ulong *)(this + 0x958);
  }
  else {
LAB_10030e7ac:
    uVar13 = *(ulong *)(this + 0x958);
  }
  if (-1 < (long)uVar13) {
    uVar13 = uVar13 + (long)param_1;
    *(ulong *)(this + 0x958) = uVar13;
  }
  if ((*(char *)(*(long *)(this + 0x270) + 0x103) == '\x01' && *(long *)puVar3 != 0) &&
     (-1 < (long)uVar13)) {
    uStack_88 = 0;
    local_90 = 0;
    uStack_78 = 0;
    uStack_80 = 0;
    uStack_a8 = 0;
    local_b0 = 0;
    uStack_98 = 0;
    uStack_a0 = 0;
    uStack_c8 = 0;
    local_d0 = 0;
    uStack_b8 = 0;
    uStack_c0 = 0;
    uStack_e8 = 0;
    local_f0 = 0;
    uStack_d8 = 0;
    uStack_e0 = 0;
    uStack_108 = 0;
    local_110 = 0;
    uStack_f8 = 0;
    uStack_100 = 0;
    uStack_128 = 0;
    local_130 = 0;
    uStack_118 = 0;
    uStack_120 = 0;
    uStack_148 = 0;
    local_150 = 0;
    uStack_138 = 0;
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
    sStack_368 = 0;
    local_370 = (undefined8 *****)0x0;
    uStack_358 = 0;
    local_360 = 0;
    TranslateTime(uVar13 / 1000,&local_170,0x100,0x10);
    sVar6 = _strlen((char *)&local_170);
    if (0x7ffffffffffffff6 < sVar6) {
                    /* WARNING: Subroutine does not return */
      FUN_100009bf0();
    }
    if (sVar6 < 0x17) {
      local_378 = CONCAT17((char)sVar6,(undefined7)local_378);
      pppppuVar10 = &local_388;
    }
    else {
      uVar13 = (sVar6 & 0x7ffffffffffffff8) + 8;
      uVar1 = 0x19;
      if (uVar13 != 0x18) {
        uVar1 = uVar13;
      }
      pppppuVar10 = operator_new(uVar1);
      local_378 = uVar1 | 0x8000000000000000;
      local_388 = pppppuVar10;
      sStack_380 = sVar6;
    }
    _memcpy(pppppuVar10,&local_170,sVar6);
    *(undefined1 *)((long)pppppuVar10 + sVar6) = 0;
    local_389 = '\0';
    local_3a0 = 0;
    GetHtmlStringNew(&local_388,&local_3a0,0xffffffff,0,_DAT_100fedfc4,0);
    uVar8 = CStringManager::GetString(0x7dd);
    puVar19 = (undefined1 *)CONCAT71(uStack_39f,local_3a0);
    if (-1 < local_389) {
      puVar19 = &local_3a0;
    }
    _snprintf((char *)&local_370,0x100,"%s %s");
    BaseMenu::SetSWFText
              ((BaseMenu *)(*(long *)puVar3 + 8),*(undefined8 *)(this + 0x950),&local_370,0,0,0,
               in_x6,in_x7,uVar8,puVar19);
    if (local_389 < '\0') {
      operator_delete((void *)CONCAT71(uStack_39f,local_3a0));
    }
    if ((long)local_378 < 0) {
      operator_delete(local_388);
    }
  }
  puVar4 = PTR_s_instance_100f7dbe0;
  pPVar9 = (Player *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if ((this[0x868] == (DlgTeamSetting)0x1) &&
     (lVar14 = *(long *)(*(long *)puVar3 + 0x290), (*(byte *)(lVar14 + 0x3f4) & 1) == 0)) {
    plVar16 = (long *)(lVar14 + 0x3c0);
    if (((-1 < *(char *)(lVar14 + 0x3d7)) || (plVar16 = (long *)*plVar16, plVar16 != (long *)0x0))
       && ((char)*plVar16 != '\0')) {
      sVar6 = _strlen((char *)plVar16);
      if (0x7ffffffffffffff6 < sVar6) {
                    /* WARNING: Subroutine does not return */
        FUN_100009bf0();
      }
      if (sVar6 < 0x17) {
        local_360 = CONCAT17((char)sVar6,(undefined7)local_360);
        pppppuVar10 = &local_370;
      }
      else {
        uVar13 = (sVar6 & 0x7ffffffffffffff8) + 8;
        uVar1 = 0x19;
        if (uVar13 != 0x18) {
          uVar1 = uVar13;
        }
        pppppuVar10 = operator_new(uVar1);
        local_360 = uVar1 | 0x8000000000000000;
        local_370 = pppppuVar10;
        sStack_368 = sVar6;
      }
      _memmove(pppppuVar10,plVar16,sVar6);
      *(undefined1 *)((long)pppppuVar10 + sVar6) = 0;
      iVar5 = DlgChatControl::IsPlayerMaskOff((string *)&local_370);
      if ((long)local_360 < 0) {
        operator_delete(local_370);
      }
      if (iVar5 == 0) {
        pCVar18 = *(CGameSession **)PTR_s_instance_100f7da70;
        sVar6 = _strlen((char *)plVar16);
        if (0x7ffffffffffffff6 < sVar6) {
                    /* WARNING: Subroutine does not return */
          FUN_100009bf0();
        }
        if (sVar6 < 0x17) {
          local_3a8 = CONCAT17((char)sVar6,(undefined7)local_3a8);
          pppppuVar10 = &local_3b8;
        }
        else {
          uVar13 = (sVar6 & 0x7ffffffffffffff8) + 8;
          uVar1 = 0x19;
          if (uVar13 != 0x18) {
            uVar1 = uVar13;
          }
          pppppuVar10 = operator_new(uVar1);
          local_3a8 = uVar1 | 0x8000000000000000;
          local_3b8 = pppppuVar10;
          sStack_3b0 = sVar6;
        }
        _memmove(pppppuVar10,plVar16,sVar6);
        *(undefined1 *)((long)pppppuVar10 + sVar6) = 0;
        CGameSession::SendTeamInvite(pCVar18,&local_3b8);
        if ((long)local_3a8 < 0) {
          operator_delete(local_3b8);
        }
      }
      else {
        pcVar7 = (char *)CStringManager::GetString(0x20a5);
        Hero::ReportError(pcVar7,0);
      }
    }
    this[0x868] = (DlgTeamSetting)0x0;
    pBVar11 = (ButtonUnit *)
              ButtonUnitGroup::GetButton
                        ((ButtonUnitGroup *)(this + 0x230),*(character **)(this + 0x2d0));
    ButtonUnit::Released(pBVar11);
  }
  if (*(char *)(*(long *)(this + 0x268) + 0x103) == '\x01') {
    CRandDungeonDlg::Update((int)this + 0x458,(Player *)(ulong)(uint)param_1);
  }
  lVar14 = *(long *)(pPVar9 + 0x8918);
  DungeonExhausting::Update((DungeonExhausting *)(this + 0x438),pPVar9);
  FUN_10030aed4(this + 0x3c0,*(int *)(*(long *)(pPVar9 + 0x18) + 0x120) != 0);
  if (lVar14 == 0) {
    if (*(int *)(this + 0x864) == 0) goto LAB_10030ecc8;
    *(undefined4 *)(this + 0x864) = 0;
LAB_10030ec4c:
    bVar15 = true;
  }
  else {
    lVar17 = *(long *)(this + 0x858);
    iVar5 = *(int *)(this + 0x844);
    iVar2 = *(int *)(this + 0x848);
    if (this[0x860] == (DlgTeamSetting)(*(long *)(lVar14 + 8) == *(long *)(pPVar9 + 8))) {
      if (((byte)this[0x860] & 1) != 0) goto LAB_10030ebc0;
LAB_10030ebf0:
      if ((*(long *)(lVar14 + 8) != lVar17 || *(int *)(lVar14 + 0x10) != iVar5) ||
          *(int *)(lVar14 + 0x14) != iVar2) {
        UpdateTeamInfo(this);
        DVar12 = this[0x860];
        iVar5 = 1;
        if (((byte)DVar12 & 1) != 0) {
          iVar5 = 2;
        }
        goto LAB_10030ec20;
      }
      if (*(int *)(this + 0x864) == 1) goto LAB_10030ecc8;
      *(undefined4 *)(this + 0x864) = 1;
    }
    else {
      UpdateTeamInfo(this);
      if (((byte)this[0x860] & 1) == 0) goto LAB_10030ebf0;
LAB_10030ebc0:
      iVar5 = 2;
      DVar12 = (DlgTeamSetting)0x1;
LAB_10030ec20:
      if (iVar5 == *(int *)(this + 0x864)) goto LAB_10030ecc8;
      *(int *)(this + 0x864) = iVar5;
      if (((byte)DVar12 & 1) != 0) {
        pBVar11 = (ButtonUnit *)
                  ButtonUnitGroup::GetButton
                            ((ButtonUnitGroup *)(this + 0x230),*(character **)(this + 0x2c8));
        ButtonUnit::EnableButton(pBVar11,true);
        goto LAB_10030ec4c;
      }
    }
    bVar15 = false;
  }
  this_01 = (ButtonUnitGroup *)(this + 0x230);
  pBVar11 = (ButtonUnit *)ButtonUnitGroup::GetButton(this_01,*(character **)(this + 0x2d8));
  ButtonUnit::EnableButton(pBVar11,lVar14 != 0);
  pBVar11 = (ButtonUnit *)ButtonUnitGroup::GetButton(this_01,*(character **)(this + 0x2d0));
  ButtonUnit::EnableButton(pBVar11,bVar15);
  pBVar11 = (ButtonUnit *)ButtonUnitGroup::GetButton(this_01,*(character **)(this + 0x410));
  ButtonUnit::EnableButton(pBVar11,bVar15);
  pBVar11 = (ButtonUnit *)ButtonUnitGroup::GetButton(this_01,*(character **)(this + 0x420));
  ButtonUnit::EnableButton(pBVar11,bVar15);
LAB_10030ecc8:
  this_00 = (Hero *)ObjectMgr::GetHero(*(ObjectMgr **)puVar4);
  lVar14 = Hero::GetCurMapInfo(this_00);
  if ((lVar14 != 0) && (*(int *)(lVar14 + 8) == 2)) {
    pBVar11 = (ButtonUnit *)
              ButtonUnitGroup::GetButton
                        ((ButtonUnitGroup *)(this + 0x230),*(character **)(this + 0x410));
    ButtonUnit::EnableButton(pBVar11,false);
    pBVar11 = (ButtonUnit *)
              ButtonUnitGroup::GetButton
                        ((ButtonUnitGroup *)(this + 0x230),*(character **)(this + 0x420));
    ButtonUnit::EnableButton(pBVar11,false);
    *(undefined1 *)(*(long *)(this + 0x3f8) + 0x103) = 0;
    *(undefined1 *)(*(long *)(this + 0x400) + 0x103) = 0;
  }
  DlgBase::Update((DlgBase *)this,param_1);
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

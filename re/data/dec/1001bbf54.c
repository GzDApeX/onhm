// ==== ShowTeleportCostMsg @ 1001bbf54 ====

/* WARNING: Type propagation algorithm not settling */
/* DlgAreaMap::ShowTeleportCostMsg(unsigned int, unsigned int, unsigned int) */

void __thiscall
DlgAreaMap::ShowTeleportCostMsg(DlgAreaMap *this,uint param_1,uint param_2,uint param_3)

{
  ulong uVar1;
  ulong uVar2;
  DlgAreaMap *pDVar3;
  bool bVar4;
  uint uVar5;
  DlgAreaMap *pDVar6;
  size_t sVar7;
  undefined8 *******pppppppuVar8;
  char *pcVar9;
  undefined8 *puVar10;
  Hero *pHVar11;
  DlgAreaMap *pDVar12;
  DlgAreaMap *pDVar13;
  long lVar14;
  undefined1 *puVar15;
  undefined1 local_3d0;
  undefined7 uStack_3cf;
  char local_3b9;
  undefined8 *******local_3b8;
  size_t sStack_3b0;
  undefined8 local_3a8;
  undefined1 local_3a0;
  undefined7 uStack_39f;
  char local_389;
  undefined8 *******local_388;
  size_t sStack_380;
  undefined8 local_378;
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
  
  local_68 = *(long *)PTR____stack_chk_guard_100f7c500;
  this[0x500] = (DlgAreaMap)0x1;
  *(undefined4 *)(this + 0x504) = 0;
  lVar14 = *(long *)(*(long *)PTR_s_instance_100f7db78 + 0x3d0);
  if (lVar14 != 0) {
    pDVar12 = *(DlgAreaMap **)(this + 0x4d0);
    pDVar6 = this;
    do {
      if (param_2 == *(uint *)(pDVar12 + 0x20)) {
        pDVar6 = (DlgAreaMap *)(ulong)*(uint *)(pDVar12 + 0x1c);
      }
      pDVar13 = pDVar12;
      pDVar3 = *(DlgAreaMap **)(pDVar12 + 8);
      if (*(DlgAreaMap **)(pDVar12 + 8) == (DlgAreaMap *)0x0) {
        do {
          pDVar12 = *(DlgAreaMap **)(pDVar13 + 0x10);
          bVar4 = pDVar13 != *(DlgAreaMap **)pDVar12;
          pDVar13 = pDVar12;
        } while (bVar4);
      }
      else {
        do {
          pDVar12 = pDVar3;
          pDVar3 = *(DlgAreaMap **)pDVar12;
        } while (*(DlgAreaMap **)pDVar12 != (DlgAreaMap *)0x0);
      }
    } while (pDVar12 != this + 0x4d8);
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
    CDbStringMgr<String_Zones>::GetUtf8String
              (pDVar6,&local_f0,*(undefined4 *)PTR_m_curLang_100f7d5f0);
    sVar7 = _strlen((char *)&local_f0);
    if (0x7ffffffffffffff6 < sVar7) {
                    /* WARNING: Subroutine does not return */
      FUN_100009bf0();
    }
    if (sVar7 < 0x17) {
      local_378 = CONCAT17((char)sVar7,(undefined7)local_378);
      pppppppuVar8 = &local_388;
    }
    else {
      uVar1 = (sVar7 & 0x7ffffffffffffff8) + 8;
      uVar2 = 0x19;
      if (uVar1 != 0x18) {
        uVar2 = uVar1;
      }
      pppppppuVar8 = operator_new(uVar2);
      local_378 = uVar2 | 0x8000000000000000;
      local_388 = pppppppuVar8;
      sStack_380 = sVar7;
    }
    _memcpy(pppppppuVar8,&local_f0,sVar7);
    *(undefined1 *)((long)pppppppuVar8 + sVar7) = 0;
    local_389 = '\0';
    local_3a0 = 0;
    GetHtmlString(&local_388,&local_3a0,0,DAT_100fe514c);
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
    CStringManager::FormatMoney((char *)&local_170,0x80,param_3);
    sVar7 = _strlen((char *)&local_170);
    if (0x7ffffffffffffff6 < sVar7) {
                    /* WARNING: Subroutine does not return */
      FUN_100009bf0();
    }
    if (sVar7 < 0x17) {
      local_3a8 = CONCAT17((char)sVar7,(undefined7)local_3a8);
      pppppppuVar8 = &local_3b8;
    }
    else {
      uVar1 = (sVar7 & 0x7ffffffffffffff8) + 8;
      uVar2 = 0x19;
      if (uVar1 != 0x18) {
        uVar2 = uVar1;
      }
      pppppppuVar8 = operator_new(uVar2);
      local_3a8 = uVar2 | 0x8000000000000000;
      local_3b8 = pppppppuVar8;
      sStack_3b0 = sVar7;
    }
    _memcpy(pppppppuVar8,&local_170,sVar7);
    *(undefined1 *)((long)pppppppuVar8 + sVar7) = 0;
    local_3b9 = '\0';
    local_3d0 = 0;
    GetHtmlString(&local_3b8,&local_3d0,0,DAT_100fe514c);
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
    uStack_368 = 0;
    local_370 = 0;
    uStack_358 = 0;
    uStack_360 = 0;
    pcVar9 = (char *)CStringManager::GetString(0x550);
    puVar15 = (undefined1 *)CONCAT71(uStack_39f,local_3a0);
    if (-1 < local_389) {
      puVar15 = &local_3a0;
    }
    _snprintf((char *)&local_370,0x200,pcVar9);
    puVar10 = operator_new(0x28);
    *puVar10 = &PTR_FUN_100e7d4d8;
    puVar10[1] = MsgCallbackTeleportQuestion;
    puVar10[2] = 0;
    puVar10[3] = this;
    *(uint *)(puVar10 + 4) = param_2;
    if ((__canTeleport & 1) != 0) {
      this[0x588] = (DlgAreaMap)0x0;
      pHVar11 = (Hero *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
      uVar5 = Hero::GetMoney(pHVar11,0);
      if (uVar5 < param_3) {
        this[0x588] = (DlgAreaMap)0x1;
      }
      DlgMsgBox::ShowMsg(lVar14,&local_370,puVar10,6,2,0,0,0,
                         CONCAT62((uint6)((ulong)puVar15 >> 0x10) & 0xffffffffff00,1),"","",0,0x10,
                         DAT_100fe5100,DAT_100fe5100,0);
    }
    if (local_3b9 < '\0') {
      operator_delete((void *)CONCAT71(uStack_3cf,local_3d0));
    }
    if ((long)local_3a8 < 0) {
      operator_delete(local_3b8);
    }
    if (local_389 < '\0') {
      operator_delete((void *)CONCAT71(uStack_39f,local_3a0));
    }
    if ((long)local_378 < 0) {
      operator_delete(local_388);
    }
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_68) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}

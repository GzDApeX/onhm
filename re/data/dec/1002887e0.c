// ==== Update @ 1002887e0 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* DlgPVPSetting::Update(int) */

void DlgPVPSetting::Update(int param_1)

{
  ulong uVar1;
  ulong uVar2;
  long lVar3;
  size_t sVar4;
  undefined8 ****ppppuVar5;
  char *pcVar6;
  undefined8 in_x6;
  undefined8 in_x7;
  undefined1 *puVar7;
  undefined1 local_380;
  undefined7 uStack_37f;
  char local_369;
  undefined8 ***local_368;
  size_t sStack_360;
  undefined8 local_358;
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
  undefined8 local_70;
  undefined8 uStack_68;
  undefined8 uStack_60;
  undefined8 uStack_58;
  long local_48;
  
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (-1 < (long)DAT_100fd75c0) {
    uStack_68 = 0;
    local_70 = 0;
    uStack_58 = 0;
    uStack_60 = 0;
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
    if ((DAT_100fd75b8 & 0xfffffffd) == 0) {
      TranslateTime(DAT_100fd75c0 / 1000,&local_150,0x100,0x10);
    }
    sVar4 = _strlen((char *)&local_150);
    if (0x7ffffffffffffff6 < sVar4) {
                    /* WARNING: Subroutine does not return */
      FUN_100009bf0();
    }
    if (sVar4 < 0x17) {
      local_358 = CONCAT17((char)sVar4,(undefined7)local_358);
      ppppuVar5 = &local_368;
    }
    else {
      uVar1 = (sVar4 & 0x7ffffffffffffff8) + 8;
      uVar2 = 0x19;
      if (uVar1 != 0x18) {
        uVar2 = uVar1;
      }
      ppppuVar5 = operator_new(uVar2);
      local_358 = uVar2 | 0x8000000000000000;
      local_368 = ppppuVar5;
      sStack_360 = sVar4;
    }
    _memcpy(ppppuVar5,&local_150,sVar4);
    *(undefined1 *)((long)ppppuVar5 + sVar4) = 0;
    local_369 = '\0';
    local_380 = 0;
    GetHtmlStringNew(&local_368,&local_380,0xffffffff,0,_DAT_100feafb4,0);
    pcVar6 = (char *)CStringManager::GetString(0x452);
    puVar7 = (undefined1 *)CONCAT71(uStack_37f,local_380);
    if (-1 < local_369) {
      puVar7 = &local_380;
    }
    _snprintf((char *)&local_350,0x100,pcVar6);
    lVar3 = 0x2d8;
    if (DAT_100fd75b8 != 0) {
      lVar3 = 0x350;
    }
    BaseMenu::SetSWFText
              ((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),
               *(undefined8 *)((ulong)(uint)param_1 + lVar3),&local_350,0,0,0,in_x6,in_x7,puVar7);
    if (local_369 < '\0') {
      operator_delete((void *)CONCAT71(uStack_37f,local_380));
    }
    if ((long)local_358 < 0) {
      operator_delete(local_368);
    }
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

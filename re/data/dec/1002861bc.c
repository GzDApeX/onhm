// ==== Show @ 1002861bc ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* DlgPVPBattleResult::Show(bool) */

void __thiscall DlgPVPBattleResult::Show(DlgPVPBattleResult *this,bool param_1)

{
  undefined8 *puVar1;
  long lVar2;
  undefined *puVar3;
  char cVar4;
  bool bVar5;
  int iVar6;
  char *pcVar7;
  undefined8 uVar8;
  undefined8 in_x6;
  undefined8 in_x7;
  long lVar9;
  bool bVar10;
  undefined4 *puVar11;
  DlgUILock *this_00;
  DlgPVPBattleResult *pDVar12;
  long lVar13;
  ulong uVar14;
  uint uVar15;
  undefined1 *puVar16;
  undefined8 local_320;
  undefined8 uStack_318;
  undefined8 uStack_310;
  undefined8 uStack_308;
  undefined8 local_300;
  undefined8 local_2f8;
  void *local_2f0;
  undefined8 uStack_2e8;
  long local_2e0;
  undefined8 local_2d8;
  undefined8 local_2d0;
  undefined8 uStack_2c8;
  undefined8 uStack_2c0;
  undefined8 uStack_2b8;
  undefined8 local_2b0;
  undefined1 local_2a0;
  undefined7 uStack_29f;
  char local_289;
  char local_288;
  undefined7 uStack_287;
  char local_271;
  undefined8 local_270;
  void *pvStack_268;
  undefined8 uStack_260;
  long local_258;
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
  long local_70;
  
  local_70 = *(long *)PTR____stack_chk_guard_100f7c500;
  DlgBase::Show((DlgBase *)this,param_1,true);
  Reset(this);
  cVar4 = DAT_100fd7878;
  if (((param_1) && (*(long *)PTR_s_instance_100f7db78 != 0)) &&
     (DAT_100fd7878 == '\b' || DAT_100fd7878 == '\x04')) {
    lVar9 = 0;
    local_271 = '\0';
    local_288 = '\0';
    local_289 = '\0';
    uVar15 = 1;
    if (DAT_100fd7878 != '\x04') {
      uVar15 = 2;
    }
    local_2a0 = 0;
    bVar5 = true;
    do {
      bVar10 = bVar5;
      lVar13 = 0;
      uVar14 = 0;
      pDVar12 = this + lVar9 * 0x140 + 600;
      do {
        if ((cVar4 != '\x04') || (uVar14 < 2)) {
          lVar2 = lVar13 + lVar9 * 0xa8;
          local_270 = *(undefined8 *)((long)&IGM::s_arena + lVar2 + 0x180);
          puVar1 = (undefined8 *)((long)&IGM::s_arena + lVar2 + 0x188);
          if (*(char *)((long)&IGM::s_arena + lVar2 + 0x19f) < '\0') {
            FUN_10000f614(&pvStack_268,*puVar1,*(undefined8 *)((long)&IGM::s_arena + lVar2 + 400));
          }
          else {
            uStack_260 = *(undefined8 *)((long)&IGM::s_arena + lVar2 + 400);
            pvStack_268 = (void *)*puVar1;
            local_258 = *(long *)((long)&IGM::s_arena + lVar2 + 0x198);
          }
          local_250 = *(undefined8 *)((long)&IGM::s_arena + lVar13 + lVar9 * 0xa8 + 0x1a0);
          puVar1 = (undefined8 *)
                   (&DAT_100fd7880 + lVar13 + (ulong)(uint)((int)lVar9 << (ulong)uVar15) * 0x28);
          uStack_2c8 = puVar1[1];
          local_2d0 = *puVar1;
          uStack_2b8 = puVar1[3];
          uStack_2c0 = puVar1[2];
          local_2b0 = puVar1[4];
          local_2f8 = local_270;
          if (local_258 < 0) {
            FUN_10000f614(&local_2f0,pvStack_268,uStack_260);
          }
          else {
            uStack_2e8 = uStack_260;
            local_2f0 = pvStack_268;
            local_2e0 = local_258;
          }
          uStack_318 = uStack_2c8;
          local_320 = local_2d0;
          uStack_308 = uStack_2b8;
          uStack_310 = uStack_2c0;
          local_300 = local_2b0;
          local_2d8 = local_250;
          FUN_1002866f4(pDVar12,&local_2f8,&local_320);
          if (local_2e0 < 0) {
            operator_delete(local_2f0);
          }
          *(undefined1 *)(*(long *)(pDVar12 + 8) + 0x103) = 1;
          if (local_258 < 0) {
            operator_delete(pvStack_268);
          }
        }
        uVar14 = uVar14 + 1;
        lVar13 = lVar13 + 0x28;
        pDVar12 = pDVar12 + 0x50;
      } while (lVar13 != 0xa0);
      lVar9 = 1;
      bVar5 = false;
    } while (bVar10);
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
    pvStack_268 = (void *)0x0;
    local_270 = 0;
    local_258 = 0;
    uStack_260 = 0;
    iVar6 = CArena::GetMyBattleResult((CArena *)&IGM::s_arena);
    puVar3 = PTR_s_instance_100f7db78;
    if (iVar6 == 0) {
      pcVar7 = (char *)CStringManager::GetString(0x435);
      puVar11 = (undefined4 *)&DAT_100fead64;
    }
    else if (iVar6 == 1) {
      pcVar7 = (char *)CStringManager::GetString(0x436);
      puVar11 = (undefined4 *)((long)&DAT_100fead6f + 1);
    }
    else {
      pcVar7 = (char *)CStringManager::GetString(0x437);
      puVar11 = (undefined4 *)((long)&DAT_100fead6b + 1);
    }
    _sprintf((char *)&local_270,pcVar7);
    BaseMenu::SetSWFText
              ((BaseMenu *)(*(long *)puVar3 + 8),*(undefined8 *)(this + 0x4e0),&local_270,*puVar11,0
               ,0);
    iVar6 = CArena::GetMyThisRoundGainedArenaPoint((CArena *)&IGM::s_arena);
    lVar9 = (long)iVar6;
    _sprintf((char *)&local_270,"%d");
    std::string::assign(&local_288);
    GetHtmlStringNew(&local_288,&local_2a0,0xffffffff,0,ram0x000100fead6c,0,in_x6,in_x7,lVar9);
    uVar8 = CStringManager::GetString(0x43d);
    puVar16 = (undefined1 *)CONCAT71(uStack_29f,local_2a0);
    if (-1 < local_289) {
      puVar16 = &local_2a0;
    }
    _sprintf((char *)&local_270,"%s %s");
    BaseMenu::SetSWFText
              ((BaseMenu *)(*(long *)puVar3 + 8),*(undefined8 *)(this + 0x4e8),&local_270,
               DAT_100feadb8,0,0,in_x6,in_x7,uVar8,puVar16);
    if (DAT_100fd75d8 < 30000) {
      uVar14 = (ulong)(30000 - DAT_100fd75d8) / 1000;
      _sprintf((char *)&local_270,"%d");
      std::string::assign(&local_288);
      GetHtmlStringNew(&local_288,&local_2a0,0xffffffff,0,_DAT_100fead64,0,in_x6,in_x7,uVar14);
      pcVar7 = (char *)CStringManager::GetString(0x438);
      puVar16 = (undefined1 *)CONCAT71(uStack_29f,local_2a0);
      if (-1 < local_289) {
        puVar16 = &local_2a0;
      }
      _sprintf((char *)&local_270,pcVar7);
      BaseMenu::SetSWFText
                ((BaseMenu *)(*(long *)puVar3 + 8),*(undefined8 *)(this + 0x4f0),&local_270,
                 DAT_100feadb8,0,0,in_x6,in_x7,puVar16);
    }
    this_00 = *(DlgUILock **)(*(long *)puVar3 + 0x480);
    iVar6 = (**(code **)(*(long *)this_00 + 0xa0))(this_00);
    if (iVar6 != 0) {
      DlgUILock::Show(this_00,false);
    }
    if (local_289 < '\0') {
      operator_delete((void *)CONCAT71(uStack_29f,local_2a0));
    }
    if (local_271 < '\0') {
      operator_delete((void *)CONCAT71(uStack_287,local_288));
    }
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_70) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}

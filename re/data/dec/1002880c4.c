// ==== UpdateArenaPlayerDisplay @ 1002880c4 ====

/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* DlgPVPSetting::UpdateArenaPlayerDisplay() */

void __thiscall DlgPVPSetting::UpdateArenaPlayerDisplay(DlgPVPSetting *this)

{
  uint uVar1;
  ulong uVar2;
  undefined *puVar3;
  size_t sVar4;
  undefined8 uVar5;
  undefined8 *******pppppppuVar6;
  undefined8 in_x6;
  undefined8 in_x7;
  long lVar7;
  ulong uVar8;
  undefined1 *puVar9;
  undefined8 *******local_2f0;
  size_t sStack_2e8;
  undefined8 local_2e0;
  undefined8 local_2d8;
  void *local_2d0;
  undefined8 uStack_2c8;
  long local_2c0;
  undefined8 local_2b8;
  undefined8 uStack_2b0;
  undefined8 local_2a8;
  undefined8 local_2a0;
  void *local_298;
  undefined8 uStack_290;
  long local_288;
  undefined8 local_280;
  undefined8 uStack_278;
  undefined8 local_270;
  undefined1 local_268;
  undefined7 uStack_267;
  char local_251;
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
  ClearArenaPlayerDisplay(this);
  puVar3 = PTR_s_instance_100f7db78;
  if (*(long *)PTR_s_instance_100f7db78 != 0) {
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
    local_251 = '\0';
    local_268 = 0;
    local_2a0 = DAT_100fd7628;
    if (DAT_100fd7640._7_1_ < '\0') {
      FUN_10000f614(&local_298,DAT_100fd7630,DAT_100fd7638);
    }
    else {
      uStack_290 = DAT_100fd7638;
      local_298 = DAT_100fd7630;
      local_288 = CONCAT17(DAT_100fd7640._7_1_,(undefined7)DAT_100fd7640);
    }
    uStack_278 = uRam0000000100fd7650;
    local_280 = _DAT_100fd7648;
    local_270 = DAT_100fd7658;
    local_2d8 = DAT_100fd7660;
    if (DAT_100fd7678._7_1_ < '\0') {
      FUN_10000f614(&local_2d0,DAT_100fd7668,DAT_100fd7670);
    }
    else {
      uStack_2c8 = DAT_100fd7670;
      local_2d0 = DAT_100fd7668;
      local_2c0 = CONCAT17(DAT_100fd7678._7_1_,(undefined7)DAT_100fd7678);
    }
    uStack_2b0 = uRam0000000100fd7688;
    local_2b8 = _DAT_100fd7680;
    local_2a8 = DAT_100fd7690;
    if (local_280._1_1_ == '\0') {
      _snprintf((char *)&local_250,0x200,"%d");
      sVar4 = _strlen((char *)&local_250);
      if (0x7ffffffffffffff6 < sVar4) {
                    /* WARNING: Subroutine does not return */
        FUN_100009bf0();
      }
      if (sVar4 < 0x17) {
        local_2e0 = CONCAT17((char)sVar4,(undefined7)local_2e0);
        pppppppuVar6 = &local_2f0;
      }
      else {
        uVar8 = (sVar4 & 0x7ffffffffffffff8) + 8;
        uVar2 = 0x19;
        if (uVar8 != 0x18) {
          uVar2 = uVar8;
        }
        pppppppuVar6 = operator_new(uVar2);
        local_2e0 = uVar2 | 0x8000000000000000;
        local_2f0 = pppppppuVar6;
        sStack_2e8 = sVar4;
      }
      _memcpy(pppppppuVar6,&local_250,sVar4);
      *(undefined1 *)((long)pppppppuVar6 + sVar4) = 0;
      GetHtmlStringNew(&local_2f0,&local_268,0xffffffff,0,_DAT_100feafb4,0);
      uVar5 = CStringManager::GetString(0x449);
      puVar9 = (undefined1 *)CONCAT71(uStack_267,local_268);
      if (-1 < local_251) {
        puVar9 = &local_268;
      }
      _snprintf((char *)&local_250,0x200,"%s %s");
      BaseMenu::SetSWFText
                ((BaseMenu *)(*(long *)puVar3 + 8),*(undefined8 *)(this + 0x270),&local_250,0,0,0,
                 in_x6,in_x7,uVar5,puVar9);
      lVar7 = (long)(short)(local_270._4_2_ + (short)local_270 + local_270._2_2_);
      _snprintf((char *)&local_250,0x200,"%d");
      BaseMenu::SetSWFText
                ((BaseMenu *)(*(long *)puVar3 + 8),*(undefined8 *)(this + 0x2b0),&local_250,0,0,0,
                 in_x6,in_x7,lVar7);
      lVar7 = (long)(short)local_270;
      _snprintf((char *)&local_250,0x200,"%d");
      BaseMenu::SetSWFText
                ((BaseMenu *)(*(long *)puVar3 + 8),*(undefined8 *)(this + 0x2b8),&local_250,0,0,0,
                 in_x6,in_x7,lVar7);
      lVar7 = (long)local_270._2_2_;
      _snprintf((char *)&local_250,0x200,"%d");
      BaseMenu::SetSWFText
                ((BaseMenu *)(*(long *)puVar3 + 8),*(undefined8 *)(this + 0x2c0),&local_250,0,0,0,
                 in_x6,in_x7,lVar7);
      uVar1 = (int)local_270._2_2_ + (int)(short)local_270 + (int)local_270._4_2_;
      if ((int)uVar1 < 1) {
        uVar8 = 0;
      }
      else {
        uVar8 = (ulong)(uint)(int)(((float)(int)(short)local_270 / (float)uVar1) * 100.0);
      }
      _snprintf((char *)&local_250,0x200,"%d%%");
      BaseMenu::SetSWFText
                ((BaseMenu *)(*(long *)puVar3 + 8),*(undefined8 *)(this + 0x2c8),&local_250,0,0,0,
                 in_x6,in_x7,uVar8);
      if ((long)local_2e0 < 0) {
        operator_delete(local_2f0);
      }
    }
    if (local_2b8._1_1_ == '\x02') {
      _snprintf((char *)&local_250,0x200,"%d");
      sVar4 = _strlen((char *)&local_250);
      if (0x7ffffffffffffff6 < sVar4) {
                    /* WARNING: Subroutine does not return */
        FUN_100009bf0();
      }
      if (sVar4 < 0x17) {
        local_2e0 = CONCAT17((char)sVar4,(undefined7)local_2e0);
        pppppppuVar6 = &local_2f0;
      }
      else {
        uVar8 = (sVar4 & 0x7ffffffffffffff8) + 8;
        uVar2 = 0x19;
        if (uVar8 != 0x18) {
          uVar2 = uVar8;
        }
        pppppppuVar6 = operator_new(uVar2);
        local_2e0 = uVar2 | 0x8000000000000000;
        local_2f0 = pppppppuVar6;
        sStack_2e8 = sVar4;
      }
      _memcpy(pppppppuVar6,&local_250,sVar4);
      *(undefined1 *)((long)pppppppuVar6 + sVar4) = 0;
      GetHtmlStringNew(&local_2f0,&local_268,0xffffffff,0,_DAT_100feafb4,0);
      uVar5 = CStringManager::GetString(0x449);
      puVar9 = (undefined1 *)CONCAT71(uStack_267,local_268);
      if (-1 < local_251) {
        puVar9 = &local_268;
      }
      _snprintf((char *)&local_250,0x200,"%s %s");
      BaseMenu::SetSWFText
                ((BaseMenu *)(*(long *)puVar3 + 8),*(undefined8 *)(this + 0x2e8),&local_250,0,0,0,
                 in_x6,in_x7,uVar5,puVar9);
      lVar7 = (long)(short)(local_2a8._4_2_ + (short)local_2a8 + local_2a8._2_2_);
      _snprintf((char *)&local_250,0x200,"%d");
      BaseMenu::SetSWFText
                ((BaseMenu *)(*(long *)puVar3 + 8),*(undefined8 *)(this + 0x328),&local_250,0,0,0,
                 in_x6,in_x7,lVar7);
      lVar7 = (long)(short)local_2a8;
      _snprintf((char *)&local_250,0x200,"%d");
      BaseMenu::SetSWFText
                ((BaseMenu *)(*(long *)puVar3 + 8),*(undefined8 *)(this + 0x330),&local_250,0,0,0,
                 in_x6,in_x7,lVar7);
      lVar7 = (long)local_2a8._2_2_;
      _snprintf((char *)&local_250,0x200,"%d");
      BaseMenu::SetSWFText
                ((BaseMenu *)(*(long *)puVar3 + 8),*(undefined8 *)(this + 0x338),&local_250,0,0,0,
                 in_x6,in_x7,lVar7);
      uVar1 = (int)local_2a8._2_2_ + (int)(short)local_2a8 + (int)local_2a8._4_2_;
      if ((int)uVar1 < 1) {
        uVar8 = 0;
      }
      else {
        uVar8 = (ulong)(uint)(int)(((float)(int)(short)local_2a8 / (float)uVar1) * 100.0);
      }
      _snprintf((char *)&local_250,0x200,"%d%%");
      BaseMenu::SetSWFText
                ((BaseMenu *)(*(long *)puVar3 + 8),*(undefined8 *)(this + 0x340),&local_250,0,0,0,
                 in_x6,in_x7,uVar8);
      if ((long)local_2e0 < 0) {
        operator_delete(local_2f0);
      }
    }
    InitArenaBtnState(this);
    if (local_2c0 < 0) {
      operator_delete(local_2d0);
    }
    if (local_288 < 0) {
      operator_delete(local_298);
    }
    if (local_251 < '\0') {
      operator_delete((void *)CONCAT71(uStack_267,local_268));
    }
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

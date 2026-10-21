// ==== HandleAccountShop @ 100032338 ====

/* CGameSession::HandleAccountShop(INetPacket&) */

void __thiscall CGameSession::HandleAccountShop(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  bool bVar2;
  bool bVar3;
  int iVar4;
  void *pvVar5;
  long lVar6;
  char *pcVar7;
  undefined8 uVar8;
  CTableCache *pCVar9;
  undefined4 uVar10;
  ulong uVar11;
  ulong uVar12;
  ulong uVar13;
  DlgStoreDeathMsg *this_00;
  ulong uVar14;
  int unaff_w22;
  uint uVar15;
  ulong unaff_x23;
  byte unaff_w25;
  ulong unaff_x27;
  int local_3c0;
  int local_3bc;
  int local_3b8;
  uint local_3b4;
  int local_3b0;
  undefined8 local_3a8;
  undefined4 local_3a0;
  void *local_398;
  ulong local_390;
  ulong local_388;
  undefined8 local_380;
  undefined8 uStack_378;
  undefined8 uStack_370;
  undefined8 uStack_368;
  undefined8 local_360;
  undefined8 uStack_358;
  undefined8 uStack_350;
  undefined8 uStack_348;
  undefined8 local_340;
  undefined8 uStack_338;
  undefined8 uStack_330;
  undefined8 uStack_328;
  undefined8 local_320;
  undefined8 uStack_318;
  undefined8 uStack_310;
  undefined8 uStack_308;
  undefined8 local_300;
  undefined8 uStack_2f8;
  undefined8 uStack_2f0;
  undefined8 uStack_2e8;
  undefined8 local_2e0;
  undefined8 uStack_2d8;
  undefined8 uStack_2d0;
  undefined8 uStack_2c8;
  undefined8 local_2c0;
  undefined8 uStack_2b8;
  undefined8 uStack_2b0;
  undefined8 uStack_2a8;
  undefined8 local_2a0;
  undefined8 uStack_298;
  undefined8 uStack_290;
  undefined8 uStack_288;
  undefined **local_280;
  undefined8 uStack_278;
  undefined8 uStack_270;
  undefined8 local_268;
  undefined8 uStack_260;
  undefined8 local_258;
  undefined8 local_250;
  undefined8 uStack_248;
  undefined8 local_240;
  undefined8 uStack_238;
  undefined8 uStack_230;
  undefined8 uStack_228;
  undefined8 local_220;
  undefined8 uStack_218;
  undefined8 uStack_210;
  undefined8 uStack_208;
  undefined8 local_200;
  undefined8 uStack_1f8;
  undefined8 uStack_1f0;
  undefined8 uStack_1e8;
  undefined8 local_1e0;
  undefined8 uStack_1d8;
  undefined8 uStack_1d0;
  undefined8 uStack_1c8;
  undefined8 local_1c0;
  undefined8 uStack_1b8;
  undefined8 uStack_1b0;
  undefined8 uStack_1a8;
  undefined8 local_1a0;
  undefined8 uStack_198;
  undefined8 uStack_190;
  undefined8 uStack_188;
  undefined8 local_180;
  undefined8 uStack_178;
  undefined8 uStack_170;
  undefined8 uStack_168;
  undefined8 local_160;
  undefined8 uStack_158;
  undefined8 uStack_150;
  undefined8 uStack_148;
  undefined8 local_140;
  undefined8 uStack_138;
  undefined8 uStack_130;
  undefined8 uStack_128;
  undefined8 local_120;
  undefined8 uStack_118;
  undefined8 uStack_110;
  undefined8 uStack_108;
  undefined8 local_100;
  undefined8 uStack_f8;
  undefined8 uStack_f0;
  undefined8 uStack_e8;
  undefined8 local_e0;
  undefined8 uStack_d8;
  undefined8 uStack_d0;
  undefined8 uStack_c8;
  undefined8 local_c0;
  undefined8 uStack_b8;
  undefined8 uStack_b0;
  undefined8 uStack_a8;
  undefined8 local_a0;
  undefined8 uStack_98;
  undefined8 uStack_90;
  undefined8 uStack_88;
  long local_78;
  
  local_78 = *(long *)PTR____stack_chk_guard_100f7c500;
  uVar14 = *(ulong *)(param_1 + 0x28);
  uVar13 = *(ulong *)(param_1 + 0x18);
  if ((uVar14 - uVar13) - 0x801 < 0xfffffffffffff828) goto LAB_100032a38;
  local_390 = 0;
  uVar12 = uVar13 + 4;
  if (uVar12 <= uVar14) {
    iVar4 = *(int *)(*(long *)(param_1 + 0x10) + uVar13);
    *(ulong *)(param_1 + 0x18) = uVar12;
    unaff_w25 = iVar4 == 1;
    uVar1 = uVar13 + 8;
    uVar13 = uVar12;
    uVar12 = uVar1;
  }
  uVar1 = uVar12;
  if (uVar12 <= uVar14) {
    unaff_w22 = *(int *)(*(long *)(param_1 + 0x10) + uVar13);
    *(ulong *)(param_1 + 0x18) = uVar12;
    uVar1 = uVar12 + 4;
    uVar13 = uVar12;
  }
  if (uVar1 <= uVar14) {
    local_3b0 = *(int *)(*(long *)(param_1 + 0x10) + uVar13);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar13 = uVar1;
    uVar1 = uVar1 + 4;
  }
  uVar11 = uVar1;
  uVar12 = uVar13;
  if (uVar1 <= uVar14) {
    uVar13 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar13);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar11 = uVar1 + 4;
    uVar12 = uVar1;
  }
  iVar4 = (int)uVar13;
  uVar13 = uVar11;
  if (uVar11 <= uVar14) {
    unaff_x27 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar12);
    *(ulong *)(param_1 + 0x18) = uVar11;
    uVar13 = uVar11 + 4;
    uVar12 = uVar11;
  }
  uVar1 = uVar13;
  if (uVar13 <= uVar14) {
    local_3b4 = *(uint *)(*(long *)(param_1 + 0x10) + uVar12);
    *(ulong *)(param_1 + 0x18) = uVar13;
    uVar1 = uVar13 + 4;
    uVar12 = uVar13;
  }
  if (uVar1 <= uVar14) {
    local_3bc = *(int *)(*(long *)(param_1 + 0x10) + uVar12);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar12 = uVar1;
    uVar1 = uVar1 + 4;
  }
  uVar13 = uVar1;
  if (uVar1 <= uVar14) {
    local_3b8 = *(int *)(*(long *)(param_1 + 0x10) + uVar12);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar13 = uVar1 + 4;
    uVar12 = uVar1;
  }
  if (uVar13 <= uVar14) {
    local_3c0 = *(int *)(*(long *)(param_1 + 0x10) + uVar12);
    *(ulong *)(param_1 + 0x18) = uVar13;
    uVar12 = uVar13;
  }
  uVar13 = uVar12 + 2;
  if (uVar14 < uVar13) {
    local_398 = (void *)0x0;
    local_388 = 0;
    uVar13 = uVar12;
  }
  else {
    unaff_x23 = (ulong)*(ushort *)(*(long *)(param_1 + 0x10) + uVar12);
    *(ulong *)(param_1 + 0x18) = uVar13;
    local_398 = (void *)0x0;
    local_388 = 0;
    if ((unaff_x23 != 0) && (unaff_x23 <= uVar14 - uVar13)) {
      pvVar5 = operator_new__(unaff_x23);
      if (uVar13 + unaff_x23 <= uVar14) {
        _memcpy(pvVar5,(void *)(*(long *)(param_1 + 0x10) + uVar13),unaff_x23);
        *(ulong *)(param_1 + 0x18) = uVar13 + unaff_x23;
      }
      std::string::append((char *)&local_398,(ulong)pvVar5);
      operator_delete__(pvVar5);
      uVar13 = *(ulong *)(param_1 + 0x18);
      uVar14 = *(ulong *)(param_1 + 0x28);
    }
  }
  uVar12 = uVar13 + 4;
  if (uVar12 <= uVar14) {
    unaff_x23 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar13);
    *(ulong *)(param_1 + 0x18) = uVar12;
    uVar13 = uVar12;
  }
  if ((((((unaff_w25 & unaff_w22 == DAT_100fdb1c4) == 1) && (local_3b0 == DAT_100fdb1c8)) &&
       (iVar4 == DAT_100fdb1cc)) &&
      ((uVar15 = (uint)unaff_x23, uVar15 < 0x101 && (uVar14 - uVar13 == (ulong)(uVar15 << 2))))) &&
     (local_3b4 < 7)) {
    uVar13 = local_390;
    if (-1 < (long)local_388) {
      uVar13 = local_388 >> 0x38;
    }
    if (uVar13 < 0x21) {
      if (local_3b4 == 6) {
        bVar3 = false;
LAB_10003264c:
        bVar2 = local_3b0 == 1;
        if ((!bVar2) || (uVar13 = FUN_100032acc(&local_398,&DAT_100fdb1e0), (uVar13 & 1) == 0)) {
          DAT_100fdb1c4 = 0;
          DAT_100fdb1f8 = local_3b4 == 6 && local_3b0 == 1;
          if (local_3b4 != 6) goto LAB_1000326e4;
LAB_100032738:
          if (uVar15 != 0) {
            uVar13 = *(ulong *)(param_1 + 0x18);
            do {
              uVar14 = uVar13 + 4;
              if (uVar14 <= *(ulong *)(param_1 + 0x28)) {
                *(ulong *)(param_1 + 0x18) = uVar14;
                uVar13 = uVar14;
              }
              uVar15 = (int)unaff_x23 - 1;
              unaff_x23 = (ulong)uVar15;
            } while (uVar15 != 0);
          }
          if (local_3b0 != 2) {
            if (local_3b4 == 0 && local_3b0 == 0) {
              DAT_100fdb1d0._0_4_ = (undefined4)unaff_x27;
              DAT_100fdb1d0._4_4_ = local_3c0;
              std::string::operator=((string *)&DAT_100fdb1e0,(string *)&local_398);
              uStack_98 = 0;
              local_a0 = 0;
              uStack_88 = 0;
              uStack_90 = 0;
              uStack_b8 = 0;
              local_c0 = 0;
              uStack_a8 = 0;
              uStack_b0 = 0;
              uStack_d8 = 0;
              local_e0 = 0;
              uStack_c8 = 0;
              uStack_d0 = 0;
              uStack_f8 = 0;
              local_100 = 0;
              uStack_e8 = 0;
              uStack_f0 = 0;
              uStack_118 = 0;
              local_120 = 0;
              uStack_108 = 0;
              uStack_110 = 0;
              uStack_138 = 0;
              local_140 = 0;
              uStack_128 = 0;
              uStack_130 = 0;
              uStack_158 = 0;
              local_160 = 0;
              uStack_148 = 0;
              uStack_150 = 0;
              uStack_178 = 0;
              local_180 = 0;
              uStack_168 = 0;
              uStack_170 = 0;
              uStack_198 = 0;
              local_1a0 = 0;
              uStack_188 = 0;
              uStack_190 = 0;
              uStack_1b8 = 0;
              local_1c0 = 0;
              uStack_1a8 = 0;
              uStack_1b0 = 0;
              uStack_1d8 = 0;
              local_1e0 = 0;
              uStack_1c8 = 0;
              uStack_1d0 = 0;
              uStack_1f8 = 0;
              local_200 = 0;
              uStack_1e8 = 0;
              uStack_1f0 = 0;
              uStack_218 = 0;
              local_220 = 0;
              uStack_208 = 0;
              uStack_210 = 0;
              uStack_238 = 0;
              local_240 = 0;
              uStack_228 = 0;
              uStack_230 = 0;
              local_258 = 0;
              uStack_260 = 0;
              uStack_248 = 0;
              local_250 = 0;
              uStack_278 = 0;
              local_280 = (undefined **)0x0;
              local_268 = 0;
              uStack_270 = 0;
              if (iVar4 == 2) {
                if (*(long *)PTR_s_instance_100f7db78 != 0) {
                  this_00 = *(DlgStoreDeathMsg **)(*(long *)PTR_s_instance_100f7db78 + 1000);
                  pCVar9 = DatabaseMgr::GetTable<Sticker_Package>
                                     (*(DatabaseMgr **)PTR_s_instance_100f7da60);
                  local_3a8 = 0;
                  local_3a0 = 0;
                  uStack_298 = 0;
                  local_2a0 = 0;
                  uStack_288 = 0;
                  uStack_290 = 0;
                  uStack_2b8 = 0;
                  local_2c0 = 0;
                  uStack_2a8 = 0;
                  uStack_2b0 = 0;
                  uStack_2d8 = 0;
                  local_2e0 = 0;
                  uStack_2c8 = 0;
                  uStack_2d0 = 0;
                  uStack_2f8 = 0;
                  local_300 = 0;
                  uStack_2e8 = 0;
                  uStack_2f0 = 0;
                  uStack_318 = 0;
                  local_320 = 0;
                  uStack_308 = 0;
                  uStack_310 = 0;
                  uStack_338 = 0;
                  local_340 = 0;
                  uStack_328 = 0;
                  uStack_330 = 0;
                  uStack_358 = 0;
                  local_360 = 0;
                  uStack_348 = 0;
                  uStack_350 = 0;
                  uStack_378 = 0;
                  local_380 = 0;
                  uStack_368 = 0;
                  uStack_370 = 0;
                  if ((pCVar9 != (CTableCache *)0x0) &&
                     (iVar4 = (**(code **)(*(long *)pCVar9 + 0x18))(pCVar9,unaff_x27,&local_3a8),
                     iVar4 != 0)) {
                    uVar13 = CDbStringMgr<String_Sticker>::GetUtf8String
                                       (local_3a8._4_4_,&local_380,
                                        *(undefined4 *)PTR_m_curLang_100f7d638);
                    if ((uVar13 & 1) != 0) {
                      pcVar7 = (char *)CStringManager::GetString(0x768);
                      _snprintf((char *)&local_280,0x200,pcVar7);
                      if (this_00 != (DlgStoreDeathMsg *)0x0) {
                        uVar10 = 6;
                        goto LAB_10003286c;
                      }
                    }
                  }
                }
              }
              else if ((iVar4 == 1) && (*(long *)PTR_s_instance_100f7db80 != 0)) {
                this_00 = *(DlgStoreDeathMsg **)(*(long *)PTR_s_instance_100f7db80 + 0x330);
                pcVar7 = (char *)CStringManager::GetString(0x6e0);
                _snprintf((char *)&local_280,0x200,pcVar7);
                if (this_00 != (DlgStoreDeathMsg *)0x0) {
                  uVar10 = 4;
LAB_10003286c:
                  *(undefined4 *)(this_00 + 0x328) = uVar10;
                  *(undefined1 *)(*(long *)(this_00 + 0x278) + 0x103) = 0;
                  DlgStoreDeathMsg::SetMsg(this_00,(char *)&local_280,"");
                  *(int *)(this_00 + 0x32c) = local_3c0;
                  (**(code **)(*(long *)this_00 + 0x88))(this_00,1,1);
                }
              }
            }
            else {
              if (iVar4 == 1) {
                if ((*(long *)PTR_s_instance_100f7db80 != 0) &&
                   (lVar6 = *(long *)(*(long *)PTR_s_instance_100f7db80 + 0x278), lVar6 != 0)) {
                  if ((bool)(bVar3 & bVar2)) {
                    DlgCreatePlayer::UnLockLastCharacter();
                    FUN_100032b38(local_3b8);
                  }
                  else {
                    DlgCreatePlayer::UnlockLastCharacterFailedWithError((int)lVar6);
                  }
                }
              }
              else {
                local_258 = 0;
                uStack_260 = 0;
                local_268 = 0;
                uStack_270 = 0;
                uStack_278 = 0;
                local_250 = CONCAT62(local_250._2_6_,0xa61);
                INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
                local_280 = &PTR_FUN_100e709f8;
                uVar10 = 2;
                if (local_3b4 != 1) {
                  uVar10 = 3;
                }
                if ((local_3b4 & 5) == 0) {
                  uVar10 = 1;
                }
                uVar8 = FUN_100032b6c(&local_280,uVar10);
                FUN_100032b6c(uVar8,unaff_x27);
                HandleBuyChatSticker(this,(INetPacket *)&local_280);
                FUN_10001c84c(&local_280);
              }
              if ((DAT_100fdb1f8 & 1) == 0) {
                if (DAT_100fdb1f0._7_1_ < '\0') {
                  *(undefined1 *)CONCAT71(DAT_100fdb1e0._1_7_,(undefined1)DAT_100fdb1e0) = 0;
                  DAT_100fdb1e8 = 0;
                }
                else {
                  DAT_100fdb1e0._0_1_ = 0;
                  DAT_100fdb1f0._7_1_ = '\0';
                }
              }
            }
          }
        }
      }
      else if ((0xfffffffb < local_3b8 - 7U) && (-1 < local_3bc)) {
        bVar3 = local_3b4 == 0;
        if (local_3b4 != 0 || local_3b0 != 0) goto LAB_10003264c;
        if ((uVar13 != 0x20) || (local_3c0 < 1)) goto LAB_100032a28;
        bVar2 = false;
        DAT_100fdb1f8 = false;
        bVar3 = true;
LAB_1000326e4:
        DAT_100fdb1c4 = 0;
        if (local_3b8 == 3) {
          DlgStore::s_unlockCharacterCost = 10;
        }
        else if (local_3b8 == 4) {
          DlgStore::s_unlockCharacterCost = 0x14;
        }
        else {
          DlgStore::s_unlockCharacterCost = 0x28;
          if (local_3b8 != 5) {
            DlgStore::s_unlockCharacterCost = 0;
          }
        }
        DlgStore::s_heroStone = local_3bc;
        FUN_100032b38(local_3b8);
        goto LAB_100032738;
      }
    }
  }
LAB_100032a28:
  if ((long)local_388 < 0) {
    operator_delete(local_398);
  }
LAB_100032a38:
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_78) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

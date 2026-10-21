// ==== onClicked @ 100226830 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* DlgGuildInteractor::onClicked(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void DlgGuildInteractor::onClicked(char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  ulong uVar1;
  ulong uVar2;
  int iVar3;
  long lVar4;
  CGameSession *pCVar5;
  size_t sVar6;
  undefined8 *puVar7;
  char *pcVar8;
  undefined8 ***pppuVar9;
  uint uVar10;
  uint uVar11;
  character *pcVar12;
  DlgMsgInput *pDVar13;
  long lVar14;
  string *psVar15;
  long *plVar16;
  undefined8 **local_2a8;
  undefined8 uStack_2a0;
  long local_298;
  undefined8 **local_290;
  size_t sStack_288;
  undefined8 local_280;
  undefined8 **local_278;
  size_t sStack_270;
  undefined8 local_268;
  undefined8 **local_260;
  size_t sStack_258;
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
  undefined8 local_80;
  undefined8 uStack_78;
  undefined8 uStack_70;
  undefined8 uStack_68;
  long local_58;
  
  pcVar12 = (character *)(ulong)(uint)param_3;
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (pcVar12 == *(character **)(param_1 + 600)) {
LAB_100227000:
    (**(code **)(*(long *)param_1 + 0x88))(param_1,0,1);
  }
  else if (pcVar12 == *(character **)(param_1 + 0x298)) {
    uVar11 = *(uint *)(*(long *)(*(long *)(param_1 + 0x60) + 0x4e8) + 0x6488);
    if ((uVar11 < 2) &&
       ((uVar11 < *(uint *)(param_1 + 0x338) ||
        (*(int *)(*(long *)(*(long *)(param_1 + 0x60) + 0x4e8) + 0x6498) ==
         *(int *)(param_1 + 0x348))))) {
      Guild_UI::gud_TextEditButton::onClick((gud_TextEditButton *)(param_1 + 0x268),pcVar12);
      param_1[0x360] = '\x01';
      param_1[0x361] = '\0';
      param_1[0x362] = '\0';
      param_1[0x363] = '\0';
      goto LAB_100227024;
    }
  }
  else if (pcVar12 == *(character **)(param_1 + 0x2d0)) {
    lVar4 = ButtonUnitGroup::GetButton
                      ((ButtonUnitGroup *)(param_1 + 0x230),*(character **)(param_1 + 0x2d0));
    if (((*(long *)(lVar4 + 0x88) == 0) || ((*(byte *)(*(long *)(lVar4 + 0x88) + 0x103) & 1) == 0))
       && (pDVar13 = *(DlgMsgInput **)(*(long *)PTR_s_instance_100f7db78 + 0x430),
          pDVar13 != (DlgMsgInput *)0x0)) {
      puVar7 = operator_new(0x20);
      *puVar7 = &PTR_FUN_100e828b0;
      puVar7[1] = MessageInputCallback;
      puVar7[2] = 0;
      puVar7[3] = param_1;
      pcVar8 = (char *)CStringManager::GetString(0x52f);
      sVar6 = _strlen(pcVar8);
      if (0x7ffffffffffffff6 < sVar6) {
LAB_10022705c:
                    /* WARNING: Subroutine does not return */
        FUN_100009bf0();
      }
      if (sVar6 < 0x17) {
        local_250 = CONCAT17((char)sVar6,(undefined7)local_250);
        pppuVar9 = &local_260;
      }
      else {
        uVar1 = (sVar6 & 0x7ffffffffffffff8) + 8;
        uVar2 = 0x19;
        if (uVar1 != 0x18) {
          uVar2 = uVar1;
        }
        pppuVar9 = operator_new(uVar2);
        local_250 = uVar2 | 0x8000000000000000;
        local_260 = pppuVar9;
        sStack_258 = sVar6;
      }
      _memmove(pppuVar9,pcVar8,sVar6);
      *(undefined1 *)((long)pppuVar9 + sVar6) = 0;
      std::string::append((char *)&local_260);
      pcVar8 = *(char **)(param_1 + 0x308);
      if (-1 < param_1[799]) {
        pcVar8 = param_1 + 0x308;
      }
      std::string::append((char *)&local_260,(ulong)pcVar8);
      pppuVar9 = (undefined8 ***)local_260;
      if (-1 < (long)local_250) {
        pppuVar9 = &local_260;
      }
      DlgMsgInput::StartInput(pDVar13,pppuVar9,DAT_100fd64b8,puVar7,100,0);
      (**(code **)(*(long *)param_1 + 0x88))(param_1,0,1);
      if ((long)local_250 < 0) {
        operator_delete(local_260);
      }
    }
  }
  else if (pcVar12 == *(character **)(param_1 + 0x2d8)) {
    lVar4 = ButtonUnitGroup::GetButton
                      ((ButtonUnitGroup *)(param_1 + 0x230),*(character **)(param_1 + 0x2d8));
    if ((*(long *)(lVar4 + 0x88) == 0) || ((*(byte *)(*(long *)(lVar4 + 0x88) + 0x103) & 1) == 0)) {
      psVar15 = (string *)(param_1 + 0x308);
      iVar3 = DlgChatControl::IsPlayerMaskOff(psVar15);
      if (iVar3 == 0) {
        if (param_1[799] < '\0') {
          psVar15 = *(string **)psVar15;
        }
        pCVar5 = *(CGameSession **)PTR_s_instance_100f7da70;
        sVar6 = _strlen((char *)psVar15);
        if (0x7ffffffffffffff6 < sVar6) goto LAB_10022705c;
        if (sVar6 < 0x17) {
          local_268 = CONCAT17((char)sVar6,(undefined7)local_268);
          pppuVar9 = &local_278;
        }
        else {
          uVar1 = (sVar6 & 0x7ffffffffffffff8) + 8;
          uVar2 = 0x19;
          if (uVar1 != 0x18) {
            uVar2 = uVar1;
          }
          pppuVar9 = operator_new(uVar2);
          local_268 = uVar2 | 0x8000000000000000;
          local_278 = pppuVar9;
          sStack_270 = sVar6;
        }
        _memmove(pppuVar9,psVar15,sVar6);
        *(undefined1 *)((long)pppuVar9 + sVar6) = 0;
        CGameSession::SendTeamInvite(pCVar5,&local_278);
        if ((long)local_268 < 0) {
          operator_delete(local_278);
        }
        (**(code **)(*(long *)param_1 + 0x88))(param_1,0,1);
      }
      else {
        ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
        pcVar8 = (char *)CStringManager::GetString(0x20a5);
        Hero::ReportError(pcVar8,0);
      }
    }
  }
  else if (pcVar12 == *(character **)(param_1 + 0x2e0)) {
    lVar4 = ButtonUnitGroup::GetButton
                      ((ButtonUnitGroup *)(param_1 + 0x230),*(character **)(param_1 + 0x2e0));
    if ((*(long *)(lVar4 + 0x88) == 0) || ((*(byte *)(*(long *)(lVar4 + 0x88) + 0x103) & 1) == 0)) {
      pcVar8 = param_1 + 0x308;
      if (param_1[799] < '\0') {
        pcVar8 = *(char **)pcVar8;
      }
      pCVar5 = *(CGameSession **)PTR_s_instance_100f7da70;
      sVar6 = _strlen(pcVar8);
      if (0x7ffffffffffffff6 < sVar6) goto LAB_10022705c;
      if (sVar6 < 0x17) {
        local_280 = CONCAT17((char)sVar6,(undefined7)local_280);
        pppuVar9 = &local_290;
      }
      else {
        uVar1 = (sVar6 & 0x7ffffffffffffff8) + 8;
        uVar2 = 0x19;
        if (uVar1 != 0x18) {
          uVar2 = uVar1;
        }
        pppuVar9 = operator_new(uVar2);
        local_280 = uVar2 | 0x8000000000000000;
        local_290 = pppuVar9;
        sStack_288 = sVar6;
      }
      _memmove(pppuVar9,pcVar8,sVar6);
      *(undefined1 *)((long)pppuVar9 + sVar6) = 0;
      CGameSession::SendSocialAddByName(pCVar5,&local_290,1);
      if ((long)local_280 < 0) {
        operator_delete(local_290);
      }
      (**(code **)(*(long *)param_1 + 0x88))(param_1,0,1);
    }
  }
  else if (pcVar12 == *(character **)(param_1 + 0x2e8)) {
    lVar4 = ButtonUnitGroup::GetButton
                      ((ButtonUnitGroup *)(param_1 + 0x230),*(character **)(param_1 + 0x2e8));
    if ((*(long *)(lVar4 + 0x88) == 0) || ((*(byte *)(*(long *)(lVar4 + 0x88) + 0x103) & 1) == 0)) {
      lVar4 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
      if (*(int *)(param_1 + 0x348) == *(int *)(lVar4 + 8)) {
        lVar14 = *(long *)(*(long *)(param_1 + 0x60) + 0x3c8);
        if (lVar14 != 0) {
          local_2a8 = (undefined8 ***)0x0;
          uStack_2a0 = 0;
          local_298 = 0;
          GetHtmlString(lVar4 + 0x2b48,&local_2a8,0,_DAT_100fe7bd4);
          pcVar8 = (char *)CStringManager::GetString(0x348);
          pppuVar9 = (undefined8 ***)local_2a8;
          if (-1 < local_298) {
            pppuVar9 = &local_2a8;
          }
          _snprintf((char *)&local_260,0x100,pcVar8);
          puVar7 = operator_new(0x10);
          *puVar7 = &PTR_FUN_100e75ff0;
          puVar7[1] = QuitGuildQuestion;
          DlgMsgBox::ShowMsg(lVar14,&local_260,puVar7,6,2,0,0,0,
                             CONCAT62((uint6)((ulong)pppuVar9 >> 0x10) & 0xffffffffff00,1),"","",0,
                             0x10,DAT_100fe7bd0,DAT_100fe7bd0,0);
          if (local_298 < 0) {
            operator_delete(local_2a8);
          }
        }
      }
      else {
        lVar4 = *(long *)(*(long *)PTR_s_instance_100f7db78 + 0x3d0);
        if (lVar4 != 0) {
          plVar16 = (long *)(param_1 + 0x308);
          puVar7 = operator_new(0x20);
          *puVar7 = &PTR_FUN_100e828b0;
          puVar7[1] = KickoutQuestion;
          puVar7[2] = 0;
          puVar7[3] = param_1;
          uStack_78 = 0;
          local_80 = 0;
          uStack_68 = 0;
          uStack_70 = 0;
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
          sStack_258 = 0;
          local_260 = (undefined8 ***)0x0;
          uStack_248 = 0;
          local_250 = 0;
          pcVar8 = (char *)CStringManager::GetString(0x61f);
          if (param_1[799] < '\0') {
            plVar16 = (long *)*plVar16;
          }
          _snprintf((char *)&local_260,0x200,pcVar8);
          DlgMsgBox::ShowMsg(lVar4,&local_260,puVar7,6,2,0,0,0,
                             CONCAT62((uint6)((ulong)plVar16 >> 0x10) & 0xffffffffff00,1),"","",0,
                             0x10,DAT_100fe7bd0,DAT_100fe7bd0,0);
        }
      }
    }
  }
  else if (pcVar12 == *(character **)(param_1 + 0x2f0)) {
    lVar4 = ButtonUnitGroup::GetButton
                      ((ButtonUnitGroup *)(param_1 + 0x230),*(character **)(param_1 + 0x2f0));
    if ((*(long *)(lVar4 + 0x88) == 0) || ((*(byte *)(*(long *)(lVar4 + 0x88) + 0x103) & 1) == 0)) {
      uVar11 = *(int *)(param_1 + 0x338) - 1;
      if (uVar11 != 0) {
        pCVar5 = *(CGameSession **)PTR_s_instance_100f7da70;
        uVar10 = *(uint *)(param_1 + 0x348);
        goto LAB_100226ffc;
      }
      lVar4 = *(long *)(*(long *)PTR_s_instance_100f7db78 + 0x3d0);
      if (lVar4 != 0) {
        plVar16 = (long *)(param_1 + 0x308);
        puVar7 = operator_new(0x20);
        *puVar7 = &PTR_FUN_100e828b0;
        puVar7[1] = PromoteToMasterQuestion;
        puVar7[2] = 0;
        puVar7[3] = param_1;
        uStack_78 = 0;
        local_80 = 0;
        uStack_68 = 0;
        uStack_70 = 0;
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
        sStack_258 = 0;
        local_260 = (undefined8 ***)0x0;
        uStack_248 = 0;
        local_250 = 0;
        pcVar8 = (char *)CStringManager::GetString(0x59f);
        if (param_1[799] < '\0') {
          plVar16 = (long *)*plVar16;
        }
        _snprintf((char *)&local_260,0x200,pcVar8);
        DlgMsgBox::ShowMsg(lVar4,&local_260,puVar7,6,2,1,0,0,
                           CONCAT62((uint6)((ulong)plVar16 >> 0x10) & 0xffffffffff00,1),"","",0,0x10
                           ,DAT_100fe7bd0,DAT_100fe7bd0,0);
      }
    }
  }
  else if (pcVar12 == *(character **)(param_1 + 0x2f8)) {
    lVar4 = ButtonUnitGroup::GetButton
                      ((ButtonUnitGroup *)(param_1 + 0x230),*(character **)(param_1 + 0x2f8));
    if ((*(long *)(lVar4 + 0x88) == 0) || ((*(byte *)(*(long *)(lVar4 + 0x88) + 0x103) & 1) == 0)) {
      pCVar5 = *(CGameSession **)PTR_s_instance_100f7da70;
      uVar10 = *(uint *)(param_1 + 0x348);
      uVar11 = *(int *)(param_1 + 0x338) + 1;
LAB_100226ffc:
      CGameSession::SendGuildRise(pCVar5,uVar10,uVar11);
      goto LAB_100227000;
    }
  }
  Guild_UI::gud_TextEditButton::OnOtherClickCallBack(param_1 + 0x268);
LAB_100227024:
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_58) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}

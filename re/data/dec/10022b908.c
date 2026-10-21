// ==== onClicked @ 10022b908 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* DlgGuildManage::onClicked(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void DlgGuildManage::onClicked(char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  float *pfVar1;
  undefined2 *puVar2;
  ulong uVar3;
  float fVar4;
  float fVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  gud_TextEditButton *this;
  long lVar10;
  ulong uVar11;
  char *pcVar12;
  undefined8 *puVar13;
  size_t sVar14;
  undefined8 *****pppppuVar15;
  character *pcVar16;
  long lVar17;
  long *plVar18;
  float fVar19;
  float fVar20;
  float fVar21;
  float fVar22;
  undefined2 local_1c8 [12];
  undefined8 ****local_1b0;
  undefined8 uStack_1a8;
  long local_1a0;
  undefined8 ****local_198;
  size_t local_190;
  undefined8 local_188;
  uint local_180;
  long local_98;
  
  pcVar16 = (character *)(ulong)(uint)param_3;
  local_98 = *(long *)PTR____stack_chk_guard_100f7c500;
  this = (gud_TextEditButton *)
         Guild_UI::gud_TextEditButtonGroup::GetButton
                   ((gud_TextEditButtonGroup *)(param_1 + 0x538),pcVar16);
  if (this != (gud_TextEditButton *)0x0) {
    local_1b0 = (undefined8 ****)((ulong)local_1b0 & 0xffffffffffff0000);
    gameswf::as_value::set_double((as_value *)&local_1b0,(double)*(float *)(param_1 + 0x5c0));
    plVar18 = *(long **)(param_1 + 600);
    local_198 = (undefined8 ****)CONCAT62(local_198._2_6_,1);
    gameswf::tu_string::resize((tu_string *)&local_198,2);
    puVar2 = local_188;
    if (local_198._0_1_ != (tu_string)0xff) {
      puVar2 = (undefined2 *)((ulong)&local_198 | 1);
    }
    *(undefined1 *)(puVar2 + 1) = 0;
    *puVar2 = 0x795f;
    local_180 = local_180 & 0xfe000000 | 0xffffff;
    (**(code **)(*plVar18 + 0x38))(plVar18,&local_198,&local_1b0);
    if (local_198._0_1_ == (tu_string)0xff) {
      gameswf::free_internal(local_188,(long)(int)local_190);
    }
    iVar9 = _SCREEN_HEIGHT;
    lVar10 = gameswf::character::get_world_matrix(*(character **)(this + 0x30));
    fVar21 = *(float *)(lVar10 + 0x14);
    iVar6 = _IsDevice_iPad();
    fVar21 = fVar21 / 20.0;
    pfVar1 = &_scaling_X;
    if (iVar6 == 0) {
      pfVar1 = &_scaling_Y;
    }
    if ((float)iVar9 * 0.5 < (fVar21 + 32.0) * *pfVar1) {
      local_1c8[0] = 0;
      iVar6 = _IsDevice_iPad();
      fVar4 = _scaling_Y;
      fVar20 = _scaling_X;
      fVar22 = *(float *)(param_1 + 0x5c0);
      iVar7 = _IsDevice_iPad();
      fVar5 = _scaling_Y;
      fVar19 = _scaling_X;
      iVar8 = _IsDevice_iPad();
      if (iVar7 == 0) {
        fVar19 = fVar5;
      }
      if (iVar6 == 0) {
        fVar20 = fVar4;
      }
      pfVar1 = &_scaling_X;
      if (iVar8 == 0) {
        pfVar1 = &_scaling_Y;
      }
      gameswf::as_value::set_double
                ((as_value *)local_1c8,
                 (double)(fVar22 - (fVar21 * fVar19 - ((float)iVar9 * 0.5 + fVar20 * -32.0)) /
                                   *pfVar1));
      plVar18 = *(long **)(param_1 + 600);
      local_198 = (undefined8 ****)CONCAT62(local_198._2_6_,1);
      gameswf::tu_string::resize((tu_string *)&local_198,2);
      puVar2 = local_188;
      if (local_198._0_1_ != (tu_string)0xff) {
        puVar2 = (undefined2 *)((ulong)&local_198 | 1);
      }
      *(undefined1 *)(puVar2 + 1) = 0;
      *puVar2 = 0x795f;
      local_180 = local_180 & 0xfe000000 | 0xffffff;
      (**(code **)(*plVar18 + 0x38))(plVar18,&local_198,local_1c8);
      if (local_198._0_1_ == (tu_string)0xff) {
        gameswf::free_internal(local_188,(long)(int)local_190);
      }
      Guild_UI::gud_TextEditButton::LocateEditBox(this);
      gameswf::as_value::drop_refs((as_value *)local_1c8);
    }
    gameswf::as_value::drop_refs((as_value *)&local_1b0);
  }
  uVar11 = Guild_UI::gud_TextEditButtonGroup::OnClick
                     ((gud_TextEditButtonGroup *)(param_1 + 0x538),pcVar16);
  if ((uVar11 & 1) == 0) {
    Guild_UI::gud_TextEditButtonGroup::InactiveAllButton
              ((gud_TextEditButtonGroup *)(param_1 + 0x538));
  }
  if (pcVar16 == *(character **)(param_1 + 0x2d0)) {
    pcVar12 = (char *)Guild_UI::gud_TextEditButton::GetText((gud_TextEditButton *)(param_1 + 0x268))
    ;
    if (*pcVar12 != '\0') {
      sVar14 = _strlen(pcVar12);
      if (0x7ffffffffffffff6 < sVar14) {
                    /* WARNING: Subroutine does not return */
        FUN_100009bf0();
      }
      if (sVar14 < 0x17) {
        local_188 = (undefined2 *)CONCAT17((char)sVar14,(undefined7)local_188);
        pppppuVar15 = &local_198;
      }
      else {
        uVar11 = (sVar14 & 0x7ffffffffffffff8) + 8;
        uVar3 = 0x19;
        if (uVar11 != 0x18) {
          uVar3 = uVar11;
        }
        pppppuVar15 = operator_new(uVar3);
        local_188 = (undefined2 *)(uVar3 | 0x8000000000000000);
        local_198 = pppppuVar15;
        local_190 = sVar14;
      }
      _memmove(pppppuVar15,pcVar12,sVar14);
      *(undefined1 *)((long)pppppuVar15 + sVar14) = 0;
      iVar9 = DlgChatControl::IsPlayerMaskOff((string *)&local_198);
      if ((long)local_188 < 0) {
        operator_delete(local_198);
      }
      if (iVar9 == 0) {
        CGameSession::SendGuildInvite(*(CGameSession **)PTR_s_instance_100f7da70,pcVar12);
      }
      else {
        ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
        pcVar12 = (char *)CStringManager::GetString(0x20a5);
        Hero::ReportError(pcVar12,0);
      }
    }
  }
  else if (pcVar16 == *(character **)(param_1 + 0x348)) {
    pcVar12 = (char *)Guild_UI::gud_TextEditButton::GetText((gud_TextEditButton *)(param_1 + 0x2e0))
    ;
    if (*pcVar12 != '\0') {
      CGameSession::SendGuildChangeTip(*(CGameSession **)PTR_s_instance_100f7da70,pcVar12);
    }
  }
  else if (pcVar16 == *(character **)(param_1 + 0x550)) {
    (**(code **)(*(long *)param_1 + 0x88))(param_1,0,1);
    (**(code **)(**(long **)(*(long *)(param_1 + 0x60) + 0x4e8) + 0x88))
              (*(long **)(*(long *)(param_1 + 0x60) + 0x4e8),1,1);
  }
  else if (pcVar16 == *(character **)(param_1 + 0x558)) {
    lVar10 = ButtonUnitGroup::GetButton
                       ((ButtonUnitGroup *)(param_1 + 0x230),*(character **)(param_1 + 0x558));
    if ((*(long *)(lVar10 + 0x88) == 0) || ((*(byte *)(*(long *)(lVar10 + 0x88) + 0x103) & 1) == 0))
    {
      lVar10 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
      lVar17 = *(long *)(*(long *)(param_1 + 0x60) + 0x3c8);
      if (lVar17 != 0) {
        local_1b0 = (undefined8 *****)0x0;
        uStack_1a8 = 0;
        local_1a0 = 0;
        GetHtmlString(lVar10 + 0x2b48,&local_1b0,0,_DAT_100fe7e14);
        pcVar12 = (char *)CStringManager::GetString(0x348);
        pppppuVar15 = (undefined8 *****)local_1b0;
        if (-1 < local_1a0) {
          pppppuVar15 = &local_1b0;
        }
        _sprintf((char *)&local_198,pcVar12);
        puVar13 = operator_new(0x10);
        *puVar13 = &PTR_FUN_100e75ff0;
        puVar13[1] = QuitGuildQuestion;
        DlgMsgBox::ShowMsg(lVar17,&local_198,puVar13,6,2,0,0,0,
                           CONCAT62((uint6)((ulong)pppppuVar15 >> 0x10) & 0xffffffffff00,1),"","",0,
                           0x10,DAT_100fe7e10,DAT_100fe7e10,0);
        if (local_1a0 < 0) {
          operator_delete(local_1b0);
        }
      }
    }
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_98) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}

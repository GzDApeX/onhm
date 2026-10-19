// ==== onClicked @ 10021a458 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* DlgFriendList::onClicked(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void DlgFriendList::onClicked(char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  char *pcVar1;
  int iVar2;
  long lVar3;
  char cVar4;
  undefined *puVar5;
  int iVar6;
  long *plVar7;
  ulong uVar8;
  CallbackFuncBase *pCVar9;
  int *piVar10;
  matrix *this;
  undefined8 *puVar11;
  character *extraout_x1;
  character *extraout_x1_00;
  undefined8 uVar12;
  character *extraout_x1_01;
  character *extraout_x1_02;
  ulonglong *puVar13;
  code *UNRECOVERED_JUMPTABLE;
  int iVar14;
  int iVar15;
  PopupMenuFriend *pPVar16;
  DlgGuildList *pDVar17;
  undefined8 uVar18;
  DlgMsgInput *pDVar19;
  CGameSession *pCVar20;
  PopupMenuIgnored *pPVar21;
  long *plVar22;
  long lVar23;
  ulonglong *puVar24;
  long lVar25;
  undefined8 local_d0;
  float local_c8;
  float fStack_c4;
  void *local_c0;
  undefined8 uStack_b8;
  long local_b0;
  void *local_a0;
  undefined8 uStack_98;
  long local_90;
  undefined8 local_88;
  undefined8 local_80;
  char *local_78;
  
  plVar22 = (long *)(ulong)(uint)param_3;
  if ((*(long **)(param_1 + 0x20) != (long *)0x0) &&
     (iVar6 = (**(code **)(**(long **)(param_1 + 0x20) + 0x60))(), param_2 = extraout_x1, iVar6 == 0
     )) {
    return;
  }
  if (*(long **)(param_1 + 0x298) != plVar22) {
    if ((*(long **)(param_1 + 0x2a8) == plVar22) &&
       (iVar6 = (**(code **)(**(long **)(param_1 + 0x2a8) + 0x278))(),
       puVar5 = PTR_s_instance_100f7db78, param_2 = extraout_x1_00, iVar6 != 2)) {
      if (*(int *)(param_1 + 0x350) == 1) {
        return;
      }
      pPVar21 = *(PopupMenuIgnored **)(*(long *)PTR_s_instance_100f7db78 + 0x420);
      if ((pPVar21 != (PopupMenuIgnored *)0x0) &&
         (iVar6 = (**(code **)(*(long *)pPVar21 + 0xa0))(pPVar21), iVar6 != 0)) {
        PopupMenuIgnored::_Close(pPVar21);
      }
      pPVar16 = *(PopupMenuFriend **)(*(long *)puVar5 + 0x418);
      *(undefined8 *)(param_1 + 0x1c0) = *(undefined8 *)(param_1 + 0x1b8);
      if ((pPVar16 != (PopupMenuFriend *)0x0) &&
         (iVar6 = (**(code **)(*(long *)pPVar16 + 0xa0))(pPVar16), iVar6 != 0)) {
        PopupMenuFriend::_Close(pPVar16);
      }
      lVar23 = *(long *)puVar5;
      uVar18 = *(undefined8 *)(param_1 + 0x268);
      uVar12 = CStringManager::GetString(0x2d5);
      BaseMenu::SetSWFText((BaseMenu *)(lVar23 + 8),uVar18,uVar12,0,0,0);
      lVar23 = *(long *)puVar5;
      uVar18 = *(undefined8 *)(param_1 + 0x270);
      uVar12 = CStringManager::GetString(0x33e);
      BaseMenu::SetSWFText((BaseMenu *)(lVar23 + 8),uVar18,uVar12,0,0,0);
      lVar23 = *(long *)puVar5;
      uVar18 = *(undefined8 *)(param_1 + 0x260);
      uVar12 = CStringManager::GetString(0x2d4);
      BaseMenu::SetSWFText((BaseMenu *)(lVar23 + 8),uVar18,uVar12,0,0,0);
      RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar5 + 0x28),*(character **)(param_1 + 0x298),0,
                          false);
      RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar5 + 0x28),*(character **)(param_1 + 0x2a0),0,
                          false);
      RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar5 + 0x28),*(character **)(param_1 + 0x2a8),1,
                          false);
      lVar23 = *(long *)puVar5;
      uVar18 = *(undefined8 *)(param_1 + 0x270);
      uVar12 = CStringManager::GetString(0x33e);
      BaseMenu::SetSWFText((BaseMenu *)(lVar23 + 8),uVar18,uVar12,DAT_100fe766c,0,0);
      SfxUI::Play2DSfx(7,*(undefined8 *)(param_1 + 0x2a8),0);
      param_1[0x350] = '\x01';
      param_1[0x351] = '\0';
      param_1[0x352] = '\0';
      param_1[0x353] = '\0';
      param_1 = *(char **)(*(long *)puVar5 + 0x4f0);
      if ((long *)param_1 == (long *)0x0) {
        return;
      }
      uVar8 = (**(code **)(*(long *)param_1 + 0xa0))(param_1);
      if ((uVar8 & 1) != 0) {
        return;
      }
      UNRECOVERED_JUMPTABLE = *(code **)(*(long *)param_1 + 0x88);
      uVar12 = 1;
    }
    else {
      if (*(long **)(param_1 + 0x2a0) == plVar22) {
        if (*(int *)(param_1 + 0x350) == 2) {
          return;
        }
        pcVar1 = param_1 + 0x1b8;
        puVar11 = *(undefined8 **)(param_1 + 0x1b8);
        *(undefined8 **)(param_1 + 0x1c0) = puVar11;
        local_80 = param_1 + 0x2b0;
        if (puVar11 < *(undefined8 **)(param_1 + 0x1c8)) {
          local_d0 = puVar11 + 1;
          *puVar11 = *(undefined8 *)local_80;
        }
        else {
          local_d0 = puVar11;
          local_88 = &local_d0;
          local_78 = pcVar1;
          FUN_100015a00(&local_88,param_2);
          param_2 = extraout_x1_02;
        }
        *(undefined8 **)(param_1 + 0x1c0) = local_d0;
        local_80 = param_1 + 0x2b8;
        if (local_d0 < *(undefined8 **)(param_1 + 0x1c8)) {
          *local_d0 = *(undefined8 *)local_80;
          puVar11 = local_d0 + 1;
          local_88 = &local_d0;
          local_78 = pcVar1;
        }
        else {
          local_88 = &local_d0;
          local_78 = pcVar1;
          FUN_100015a00(&local_88,param_2);
          puVar11 = local_d0;
        }
        *(undefined8 **)(param_1 + 0x1c0) = puVar11;
        puVar5 = PTR_s_instance_100f7db78;
        pPVar16 = *(PopupMenuFriend **)(*(long *)PTR_s_instance_100f7db78 + 0x418);
        if ((pPVar16 != (PopupMenuFriend *)0x0) &&
           (iVar6 = (**(code **)(*(long *)pPVar16 + 0xa0))(pPVar16), iVar6 != 0)) {
          PopupMenuFriend::_Close(pPVar16);
        }
        pDVar17 = *(DlgGuildList **)(*(long *)puVar5 + 0x4f0);
        plVar22 = *(long **)(*(long *)puVar5 + 0x4f8);
        if (((pDVar17 != (DlgGuildList *)0x0) &&
            (uVar8 = (**(code **)(*(long *)pDVar17 + 0xa0))(pDVar17), (uVar8 & 1) != 0)) ||
           ((plVar22 != (long *)0x0 && (iVar6 = (**(code **)(*plVar22 + 0xa0))(plVar22), iVar6 != 0)
            ))) {
          DlgGuildList::Close(pDVar17);
        }
        SfxUI::Play2DSfx(7,*(undefined8 *)(param_1 + 0x2a0),0);
        param_1[0x350] = '\x02';
        param_1[0x351] = '\0';
        param_1[0x352] = '\0';
        param_1[0x353] = '\0';
        lVar23 = *(long *)puVar5;
        uVar18 = *(undefined8 *)(param_1 + 0x268);
        uVar12 = CStringManager::GetString(0x2d5);
        BaseMenu::SetSWFText((BaseMenu *)(lVar23 + 8),uVar18,uVar12,0,0,0);
        lVar23 = *(long *)puVar5;
        uVar18 = *(undefined8 *)(param_1 + 0x270);
        uVar12 = CStringManager::GetString(0x33e);
        BaseMenu::SetSWFText((BaseMenu *)(lVar23 + 8),uVar18,uVar12,0,0,0);
        lVar23 = *(long *)puVar5;
        uVar18 = *(undefined8 *)(param_1 + 0x260);
        uVar12 = CStringManager::GetString(0x2d4);
        BaseMenu::SetSWFText((BaseMenu *)(lVar23 + 8),uVar18,uVar12,0,0,0);
        RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar5 + 0x28),*(character **)(param_1 + 0x298),
                            0,false);
        RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar5 + 0x28),*(character **)(param_1 + 0x2a8),
                            0,false);
        lVar23 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
        if ((lVar23 != 0) && (*(int *)(lVar23 + 0x7eb0) < 1)) {
          RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar5 + 0x28),
                              *(character **)(param_1 + 0x2a8),2,false);
        }
        RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar5 + 0x28),*(character **)(param_1 + 0x2a0),
                            1,false);
        lVar23 = *(long *)puVar5;
        uVar18 = *(undefined8 *)(param_1 + 0x268);
        uVar12 = CStringManager::GetString(0x2d5);
        BaseMenu::SetSWFText((BaseMenu *)(lVar23 + 8),uVar18,uVar12,DAT_100fe766c,0,0);
        goto LAB_10021ab78;
      }
      if (*(long **)(param_1 + 0x2b0) == plVar22) {
        cVar4 = param_1[0x3c7];
        if (cVar4 < '\0') {
          if (*(long *)(param_1 + 0x3b8) == 0) {
            return;
          }
        }
        else if (cVar4 == '\0') {
          return;
        }
        pCVar20 = *(CGameSession **)PTR_s_instance_100f7da70;
        if (*(int *)(param_1 + 0x350) != 0) {
          if (cVar4 < '\0') {
            FUN_10000f614(&local_c0,*(undefined8 *)(param_1 + 0x3b0),
                          *(undefined8 *)(param_1 + 0x3b8));
          }
          else {
            uStack_b8 = *(undefined8 *)(param_1 + 0x3b8);
            local_c0 = *(void **)(param_1 + 0x3b0);
            local_b0 = *(long *)(param_1 + 0x3c0);
          }
          CGameSession::SendSocialAddByName(pCVar20,&local_c0,0);
          if (-1 < local_b0) {
            return;
          }
          operator_delete(local_c0);
          return;
        }
        if (cVar4 < '\0') {
          FUN_10000f614(&local_a0,*(undefined8 *)(param_1 + 0x3b0),*(undefined8 *)(param_1 + 0x3b8))
          ;
        }
        else {
          uStack_98 = *(undefined8 *)(param_1 + 0x3b8);
          local_a0 = *(void **)(param_1 + 0x3b0);
          local_90 = *(long *)(param_1 + 0x3c0);
        }
        CGameSession::SendSocialAddByName(pCVar20,&local_a0,1);
        if (-1 < local_90) {
          return;
        }
        operator_delete(local_a0);
        return;
      }
      if (*(long **)(param_1 + 0x2b8) == plVar22) {
        pDVar19 = *(DlgMsgInput **)(*(long *)PTR_s_instance_100f7db78 + 0x430);
        if (pDVar19 == (DlgMsgInput *)0x0) {
          return;
        }
        puVar11 = operator_new(0x20);
        *puVar11 = &PTR_FUN_100e81f70;
        puVar11[1] = MessageInputCallback;
        puVar11[2] = 0;
        puVar11[3] = param_1;
        uVar12 = CStringManager::GetString(0x2da);
        DlgMsgInput::StartInput(pDVar19,uVar12,ram0x000100fe7638,puVar11,0xc,0);
        return;
      }
      if (*(long **)(param_1 + 0x2c0) != plVar22) {
        if ((param_1[0x354] & 1U) != 0) {
          return;
        }
        plVar7 = *(long **)(param_1 + 0x18);
        if ((plVar7 != (long *)0x0) &&
           (uVar8 = (**(code **)(*plVar7 + 0x80))(plVar7,1), (uVar8 & 1) != 0)) {
          return;
        }
        puVar5 = PTR_s_instance_100f7db78;
        lVar23 = 0;
        do {
          lVar25 = *(long *)(param_1 + 0x2f0) + lVar23;
          if (*(long **)(lVar25 + 0x28) == plVar22) {
            *(undefined1 *)(*(long *)(lVar25 + 0x40) + 0x103) = 1;
            lVar3 = 0x1d8;
            if (*(int *)(param_1 + 0x350) != 0) {
              lVar3 = 0x1e0;
            }
            pPVar21 = *(PopupMenuIgnored **)(*(long *)puVar5 + lVar3 + 0x240);
            puVar24 = *(ulonglong **)(lVar25 + 0x48);
            if (pPVar21 != (PopupMenuIgnored *)0x0 && puVar24 != (ulonglong *)0x0) {
              pCVar9 = operator_new(0x20);
              *(undefined ***)pCVar9 = &PTR_FUN_100e81f70;
              *(code **)(pCVar9 + 8) = PopupMenuCallback;
              *(undefined8 *)(pCVar9 + 0x10) = 0;
              *(char **)(pCVar9 + 0x18) = param_1;
              local_88 = (undefined8 *)0x0;
              local_80 = (char *)0x0;
              (**(code **)(**(long **)(lVar25 + 0x28) + 0x260))(*(long **)(lVar25 + 0x28),&local_d0)
              ;
              lVar25 = *(long *)(*(long *)(param_1 + 0x2f0) + lVar23 + 0x28);
              if (*(character **)(lVar25 + 0x78) != (character *)0x0) {
                piVar10 = *(int **)(lVar25 + 0x70);
                if ((*(byte *)(piVar10 + 1) & 1) == 0) {
                  iVar6 = *piVar10;
                  *piVar10 = iVar6 + -1;
                  if (iVar6 + -1 == 0) {
                    gameswf::free_internal(piVar10,0);
                  }
                  *(undefined8 *)(lVar25 + 0x70) = 0;
                  *(undefined8 *)(lVar25 + 0x78) = 0;
                }
                else {
                  this = (matrix *)
                         gameswf::character::get_world_matrix(*(character **)(lVar25 + 0x78));
                  gameswf::matrix::transform(this,(rect *)&local_d0);
                }
              }
              lVar25 = gameswf::character::get_world_matrix
                                 (*(character **)(*(long *)(param_1 + 0x2f0) + lVar23 + 0x28));
              local_88 = (undefined8 *)
                         CONCAT44(local_88._4_4_,(int)(*(float *)(lVar25 + 8) / 20.0 + 0.5));
              lVar25 = gameswf::character::get_world_matrix
                                 (*(character **)(*(long *)(param_1 + 0x2f0) + lVar23 + 0x28));
              iVar14 = (int)(*(float *)(lVar25 + 0x14) / 20.0 + 0.5);
              iVar15 = (int)((local_d0._4_4_ - (float)local_d0) / 20.0 + 0.5);
              iVar6 = (int)local_88 + iVar15;
              iVar2 = iVar15 + 3;
              if (-1 < iVar15) {
                iVar2 = iVar15;
              }
              local_88 = (undefined8 *)CONCAT44(iVar14,(iVar2 >> 2) + (int)local_88);
              local_80 = (char *)CONCAT44((int)((fStack_c4 - local_c8) / 20.0 + 0.5) + iVar14,
                                          iVar6 - (iVar2 >> 2));
              puVar13 = puVar24 + 1;
              if (*(int *)(param_1 + 0x350) == 0) {
                if (*(char *)((long)puVar24 + 0x1f) < '\0') {
                  puVar13 = (ulonglong *)*puVar13;
                }
                PopupMenuFriend::SetPlayer
                          ((PopupMenuFriend *)pPVar21,(rect *)&local_88,*puVar24,(char *)puVar13,
                           pCVar9,SUB81(puVar24[4],0));
              }
              else {
                if (*(char *)((long)puVar24 + 0x1f) < '\0') {
                  puVar13 = (ulonglong *)*puVar13;
                }
                PopupMenuIgnored::SetPlayer
                          (pPVar21,(rect *)&local_88,*puVar24,(char *)puVar13,pCVar9);
              }
            }
          }
          else {
            *(undefined1 *)(*(long *)(lVar25 + 0x40) + 0x103) = 0;
          }
          lVar23 = lVar23 + 0x28;
        } while (lVar23 != 0xf0);
        return;
      }
      UNRECOVERED_JUMPTABLE = *(code **)(*(long *)param_1 + 0x88);
      uVar12 = 0;
    }
                    /* WARNING: Could not recover jumptable at 0x00010021ae2c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*UNRECOVERED_JUMPTABLE)(param_1,uVar12,1);
    return;
  }
  if (*(int *)(param_1 + 0x350) == 0) {
    return;
  }
  pcVar1 = param_1 + 0x1b8;
  puVar11 = *(undefined8 **)(param_1 + 0x1b8);
  *(undefined8 **)(param_1 + 0x1c0) = puVar11;
  local_80 = param_1 + 0x2b8;
  if (puVar11 < *(undefined8 **)(param_1 + 0x1c8)) {
    local_d0 = puVar11 + 1;
    *puVar11 = *(undefined8 *)local_80;
  }
  else {
    local_d0 = puVar11;
    local_88 = &local_d0;
    local_78 = pcVar1;
    FUN_100015a00(&local_88,param_2);
    param_2 = extraout_x1_01;
  }
  *(undefined8 **)(param_1 + 0x1c0) = local_d0;
  local_80 = param_1 + 0x2b0;
  if (local_d0 < *(undefined8 **)(param_1 + 0x1c8)) {
    *local_d0 = *(undefined8 *)local_80;
    puVar11 = local_d0 + 1;
    local_88 = &local_d0;
    local_78 = pcVar1;
  }
  else {
    local_88 = &local_d0;
    local_78 = pcVar1;
    FUN_100015a00(&local_88,param_2);
    puVar11 = local_d0;
  }
  *(undefined8 **)(param_1 + 0x1c0) = puVar11;
  puVar5 = PTR_s_instance_100f7db78;
  pPVar21 = *(PopupMenuIgnored **)(*(long *)PTR_s_instance_100f7db78 + 0x420);
  if ((pPVar21 != (PopupMenuIgnored *)0x0) &&
     (iVar6 = (**(code **)(*(long *)pPVar21 + 0xa0))(pPVar21), iVar6 != 0)) {
    PopupMenuIgnored::_Close(pPVar21);
  }
  pDVar17 = *(DlgGuildList **)(*(long *)puVar5 + 0x4f0);
  plVar22 = *(long **)(*(long *)puVar5 + 0x4f8);
  if (((pDVar17 != (DlgGuildList *)0x0) &&
      (uVar8 = (**(code **)(*(long *)pDVar17 + 0xa0))(pDVar17), (uVar8 & 1) != 0)) ||
     ((plVar22 != (long *)0x0 && (iVar6 = (**(code **)(*plVar22 + 0xa0))(plVar22), iVar6 != 0)))) {
    DlgGuildList::Close(pDVar17);
  }
  param_1[0x350] = '\0';
  param_1[0x351] = '\0';
  param_1[0x352] = '\0';
  param_1[0x353] = '\0';
  lVar23 = *(long *)puVar5;
  uVar18 = *(undefined8 *)(param_1 + 0x268);
  uVar12 = CStringManager::GetString(0x2d5);
  BaseMenu::SetSWFText((BaseMenu *)(lVar23 + 8),uVar18,uVar12,0,0,0);
  lVar23 = *(long *)puVar5;
  uVar18 = *(undefined8 *)(param_1 + 0x270);
  uVar12 = CStringManager::GetString(0x33e);
  BaseMenu::SetSWFText((BaseMenu *)(lVar23 + 8),uVar18,uVar12,0,0,0);
  lVar23 = *(long *)puVar5;
  uVar18 = *(undefined8 *)(param_1 + 0x260);
  uVar12 = CStringManager::GetString(0x2d4);
  BaseMenu::SetSWFText((BaseMenu *)(lVar23 + 8),uVar18,uVar12,0,0,0);
  RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar5 + 0x28),*(character **)(param_1 + 0x298),1,
                      false);
  lVar23 = *(long *)puVar5;
  uVar18 = *(undefined8 *)(param_1 + 0x260);
  uVar12 = CStringManager::GetString(0x2d4);
  BaseMenu::SetSWFText((BaseMenu *)(lVar23 + 8),uVar18,uVar12,DAT_100fe766c,0,0);
  RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar5 + 0x28),*(character **)(param_1 + 0x2a8),0,
                      false);
  lVar23 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if ((lVar23 != 0) && (*(int *)(lVar23 + 0x7eb0) < 1)) {
    RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar5 + 0x28),*(character **)(param_1 + 0x2a8),2,
                        false);
  }
  RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar5 + 0x28),*(character **)(param_1 + 0x2a0),0,
                      false);
  SfxUI::Play2DSfx(7,*(undefined8 *)(param_1 + 0x298),0);
LAB_10021ab78:
  UpdateSocialInfo((DlgFriendList *)param_1);
  UpdateItem((DlgFriendList *)param_1);
  return;
}

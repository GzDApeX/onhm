// ==== onClicked @ 10030d024 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* DlgTeamSetting::onClicked(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void DlgTeamSetting::onClicked(char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  uint uVar1;
  bool bVar2;
  undefined *puVar3;
  bool bVar4;
  int iVar5;
  long lVar6;
  long lVar7;
  Hero *this;
  char *pcVar8;
  undefined8 *puVar9;
  char *pcVar10;
  character *pcVar11;
  byte bVar12;
  character *pcVar13;
  long *plVar14;
  long *plVar15;
  ulong uVar16;
  ulong uVar17;
  ulong uVar18;
  ulong uVar19;
  DlgChatText *pDVar20;
  long *plVar21;
  undefined8 uVar22;
  long *plVar23;
  char *pcVar24;
  uint uVar25;
  code *pcVar26;
  long lVar27;
  char *pcVar28;
  undefined8 in_stack_fffffffffffffe40;
  char acStack_170 [256];
  long local_70;
  
  pcVar11 = (character *)(ulong)(uint)param_3;
  local_70 = *(long *)PTR____stack_chk_guard_100f7c500;
  _puts("DlgTeamSetting::onClicked");
  if ((*(long **)(param_1 + 0x20) == (long *)0x0) ||
     (iVar5 = (**(code **)(**(long **)(param_1 + 0x20) + 0x60))(), iVar5 != 0)) {
    lVar6 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    lVar27 = *(long *)(lVar6 + 0x8918);
    if (lVar27 != 0) {
      param_1[0x860] = *(long *)(lVar27 + 8) == *(long *)(lVar6 + 8);
    }
    if (pcVar11 == *(character **)(param_1 + 0x2e0)) {
      if (*(long *)PTR____stack_chk_guard_100f7c500 == local_70) {
                    /* WARNING: Could not recover jumptable at 0x00010030d19c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (**(code **)(*(long *)param_1 + 0x88))(param_1,0,1);
        return;
      }
      goto LAB_10030e098;
    }
    if (pcVar11 == *(character **)(param_1 + 0x788)) {
      iVar5 = 0;
LAB_10030d228:
      ShowTab((DlgTeamSetting *)param_1,iVar5,true);
    }
    else {
      if (pcVar11 == *(character **)(param_1 + 0x790)) {
        iVar5 = 1;
        goto LAB_10030d228;
      }
      if (pcVar11 == *(character **)(param_1 + 0x798)) {
        iVar5 = 2;
        goto LAB_10030d228;
      }
      if (((param_1[0x3f0] == '\0') || (*(character **)(param_1 + 0x3c8) == (character *)0x0)) ||
         (iVar5 = IsCharacterOrDescendant(pcVar11,*(character **)(param_1 + 0x3c8)),
         puVar3 = PTR_s_instance_100f7dbe0, iVar5 == 0)) {
        if (pcVar11 == *(character **)(param_1 + 0x690)) {
          if ((param_1[0x780] == '\x01') && (*(long *)PTR_s_instance_100f7db78 != 0)) {
            if (IGM::s_arena == 3) {
LAB_10030d748:
              uVar22 = 1;
            }
            else {
              if (DAT_100fd75c0 < 0) {
                CGameSession::SendArenaJoinQueue(*(CGameSession **)PTR_s_instance_100f7da70,0);
                goto LAB_10030d230;
              }
LAB_10030dbc8:
              uVar22 = 0;
            }
            CArena::ShowMsgBox((CArena *)&IGM::s_arena,uVar22,1);
          }
        }
        else if (pcVar11 == *(character **)(param_1 + 0x708)) {
          if ((param_1[0x781] == '\x01') && (*(long *)PTR_s_instance_100f7db78 != 0)) {
            if (IGM::s_arena == 3) goto LAB_10030d748;
            if (-1 < DAT_100fd75c0) goto LAB_10030dbc8;
            CGameSession::SendArenaJoinQueue(*(CGameSession **)PTR_s_instance_100f7da70,2);
          }
          else if ((param_1[0x8e0] == '\0') ||
                  ((*(character **)(param_1 + 0x8b8) == (character *)0x0 ||
                   (iVar5 = IsCharacterOrDescendant(pcVar11,*(character **)(param_1 + 0x8b8)),
                   iVar5 == 0)))) {
            if ((param_1[0x918] != '\0') &&
               (((*(character **)(param_1 + 0x8f0) != (character *)0x0 &&
                 (iVar5 = IsCharacterOrDescendant(pcVar11,*(character **)(param_1 + 0x8f0)),
                 iVar5 != 0)) && (param_1[0x918] == '\x01')))) {
              param_1[0x958] = -1;
              param_1[0x959] = -1;
              param_1[0x95a] = -1;
              param_1[0x95b] = -1;
              param_1[0x95c] = -1;
              param_1[0x95d] = -1;
              param_1[0x95e] = -1;
              param_1[0x95f] = -1;
              *(undefined1 *)(*(long *)(param_1 + 0x950) + 0x103) = 0;
              if ((param_1[0x8e0] & 1U) == 0) {
                (**(code **)(*(long *)(param_1 + 0x8b0) + 0x20))(param_1 + 0x8b0,0);
                param_1[0x8e0] = '\x01';
              }
              *(undefined1 *)(*(long *)(param_1 + 0x8b8) + 0x103) = 1;
              *(undefined1 *)(*(long *)(param_1 + 0x8f0) + 0x103) = 0;
              FUN_10030aed4(param_1 + 0x8e8,0);
            }
          }
          else if (param_1[0x8e0] == '\x01') {
            param_1[0x958] = '\0';
            param_1[0x959] = '\0';
            param_1[0x95a] = '\0';
            param_1[0x95b] = '\0';
            param_1[0x95c] = '\0';
            param_1[0x95d] = '\0';
            param_1[0x95e] = '\0';
            param_1[0x95f] = '\0';
            lVar7 = *(long *)(param_1 + 0x950);
            *(undefined1 *)(lVar7 + 0x103) = 1;
            BaseMenu::SetSWFText((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),lVar7,"",0,0,0)
            ;
            FUN_10030aed4(param_1 + 0x8b0,0);
            *(undefined1 *)(*(long *)(param_1 + 0x8b8) + 0x103) = 0;
            *(undefined1 *)(*(long *)(param_1 + 0x8f0) + 0x103) = 1;
            if ((param_1[0x918] & 1U) == 0) {
              (**(code **)(*(long *)(param_1 + 0x8e8) + 0x20))(param_1 + 0x8e8,0);
              param_1[0x918] = '\x01';
            }
          }
        }
      }
      else if (param_1[0x3f0] == '\x01') {
        lVar7 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
        lVar7 = ItemStorage::GetItemById(*(ItemStorage **)(lVar7 + 0x8900),0x1978);
        if (lVar7 == 0) {
          lVar7 = *(long *)(*(long *)PTR_s_instance_100f7db78 + 0x3d0);
          if (lVar7 != 0) {
            puVar9 = operator_new(0x20);
            *puVar9 = &PTR_FUN_100e8d300;
            puVar9[1] = ResetExhauCallback;
            puVar9[2] = 0;
            puVar9[3] = param_1;
            uVar22 = CStringManager::GetString(0x732);
            in_stack_fffffffffffffe40 =
                 CONCAT62((uint6)((ulong)in_stack_fffffffffffffe40 >> 0x10) & 0xffffffffff00,1);
            DlgMsgBox::ShowMsg(lVar7,uVar22,puVar9,6,2,0,0,0,in_stack_fffffffffffffe40,"","",0,0x10,
                               DAT_100fedfc0,DAT_100fedfc0,0);
          }
        }
        else {
          this = (Hero *)ObjectMgr::GetHero(*(ObjectMgr **)puVar3);
          Hero::UseItem(this,*(int *)(lVar7 + 0x20));
        }
      }
    }
LAB_10030d230:
    if (*(char *)(*(long *)(param_1 + 0x268) + 0x103) == '\x01') {
      CRandDungeonDlg::onClicked(param_1 + 0x458,param_2,param_3,param_4);
      if (pcVar11 == *(character **)(param_1 + 0x650)) {
        bVar12 = 0;
      }
      else {
        if (pcVar11 != *(character **)(param_1 + 0x658)) goto LAB_10030d290;
        bVar12 = 1;
      }
      *(byte *)(*(long *)(param_1 + 0x640) + 0x103) = bVar12 ^ 1;
      *(byte *)(*(long *)(param_1 + 0x648) + 0x103) = bVar12;
    }
LAB_10030d290:
    if (pcVar11 == *(character **)(param_1 + 0x3f8)) {
      uVar25 = *(uint *)(param_1 + 0x84c);
LAB_10030d2bc:
      uVar1 = uVar25 + 1 & 1;
      bVar4 = -2 < (int)uVar25;
      uVar25 = -uVar1;
      if (bVar4) {
        uVar25 = uVar1;
      }
      *(uint *)(param_1 + 0x84c) = uVar25;
    }
    else {
      uVar25 = *(uint *)(param_1 + 0x84c);
      if (pcVar11 == *(character **)(param_1 + 0x400)) goto LAB_10030d2bc;
    }
    lVar7 = *(long *)PTR_s_instance_100f7db78;
    uVar22 = *(undefined8 *)(param_1 + 0x408);
    pcVar10 = *(char **)(param_1 + 0x830);
    if (*(char **)(param_1 + 0x830) == (char *)0x0) {
      pcVar24 = param_1 + 0x830;
      pcVar28 = param_1 + 0x830;
    }
    else {
      do {
        while (pcVar8 = pcVar10, pcVar24 = pcVar8, (int)uVar25 < *(int *)(pcVar8 + 0x20)) {
          pcVar10 = *(char **)pcVar8;
          pcVar28 = pcVar8;
          if (*(char **)pcVar8 == (char *)0x0) goto LAB_10030d31c;
        }
        if ((int)uVar25 <= *(int *)(pcVar8 + 0x20)) goto LAB_10030d36c;
        pcVar10 = *(char **)(pcVar8 + 8);
      } while (*(char **)(pcVar8 + 8) != (char *)0x0);
      pcVar28 = pcVar8 + 8;
    }
LAB_10030d31c:
    pcVar8 = operator_new(0x30);
    *(uint *)(pcVar8 + 0x20) = uVar25;
    pcVar8[0x28] = '\0';
    pcVar8[0x29] = '\0';
    pcVar8[0x2a] = '\0';
    pcVar8[0x2b] = '\0';
    pcVar8[0x2c] = '\0';
    pcVar8[0x2d] = '\0';
    pcVar8[0x2e] = '\0';
    pcVar8[0x2f] = '\0';
    pcVar8[0] = '\0';
    pcVar8[1] = '\0';
    pcVar8[2] = '\0';
    pcVar8[3] = '\0';
    pcVar8[4] = '\0';
    pcVar8[5] = '\0';
    pcVar8[6] = '\0';
    pcVar8[7] = '\0';
    pcVar8[8] = '\0';
    pcVar8[9] = '\0';
    pcVar8[10] = '\0';
    pcVar8[0xb] = '\0';
    pcVar8[0xc] = '\0';
    pcVar8[0xd] = '\0';
    pcVar8[0xe] = '\0';
    pcVar8[0xf] = '\0';
    *(char **)(pcVar8 + 0x10) = pcVar24;
    *(char **)pcVar28 = pcVar8;
    if (**(long **)(param_1 + 0x828) != 0) {
      *(long *)(param_1 + 0x828) = **(long **)(param_1 + 0x828);
    }
    FUN_10000b484(*(undefined8 *)(param_1 + 0x830),pcVar8);
    *(long *)(param_1 + 0x838) = *(long *)(param_1 + 0x838) + 1;
    uVar25 = *(uint *)(param_1 + 0x84c);
LAB_10030d36c:
    BaseMenu::SetSWFText
              ((BaseMenu *)(lVar7 + 8),uVar22,*(undefined8 *)(pcVar8 + 0x28),
               *(undefined4 *)(param_1 + (long)(int)uVar25 * 4 + 0x430),0,0);
    if (pcVar11 == *(character **)(param_1 + 0x410)) {
      lVar7 = ButtonUnitGroup::GetButton
                        ((ButtonUnitGroup *)(param_1 + 0x230),*(character **)(param_1 + 0x410));
      if ((*(long *)(lVar7 + 0x88) != 0) && ((*(byte *)(*(long *)(lVar7 + 0x88) + 0x103) & 1) != 0))
      goto LAB_10030d398;
      lVar7 = *(long *)(*(long *)PTR_s_instance_100f7db78 + 0x3d0);
      if (lVar7 != 0) {
        iVar5 = 0x5e2;
        pcVar26 = CallbackDungeonReset;
        goto LAB_10030d428;
      }
    }
    else {
LAB_10030d398:
      if (pcVar11 == *(character **)(param_1 + 0x420)) {
        lVar7 = ButtonUnitGroup::GetButton
                          ((ButtonUnitGroup *)(param_1 + 0x230),*(character **)(param_1 + 0x420));
        if (((*(long *)(lVar7 + 0x88) == 0) ||
            ((*(byte *)(*(long *)(lVar7 + 0x88) + 0x103) & 1) == 0)) &&
           ((*(int *)(param_1 + 0x850) != *(int *)(param_1 + 0x84c) &&
            (lVar7 = *(long *)(*(long *)PTR_s_instance_100f7db78 + 0x3d0), lVar7 != 0)))) {
          iVar5 = 0x5ee;
          pcVar26 = CallbackChangeDungeonMode;
LAB_10030d428:
          puVar9 = operator_new(0x20);
          *puVar9 = &PTR_FUN_100e8d300;
          puVar9[1] = pcVar26;
          puVar9[2] = 0;
          puVar9[3] = param_1;
          uVar22 = CStringManager::GetString(iVar5);
          in_stack_fffffffffffffe40 =
               CONCAT62((uint6)((ulong)in_stack_fffffffffffffe40 >> 0x10) & 0xffffffffff00,1);
          DlgMsgBox::ShowMsg(lVar7,uVar22,puVar9,6,2,0,0,0,in_stack_fffffffffffffe40,"","",0,0x10,
                             DAT_100fedfc0,DAT_100fedfc0,0);
        }
      }
    }
    if (lVar27 == 0) {
      if ((pcVar11 == *(character **)(param_1 + 0x2d0)) && ((param_1[0x868] & 1U) == 0)) {
        param_1[0x868] = '\x01';
        pDVar20 = *(DlgChatText **)(*(long *)PTR_s_instance_100f7db78 + 0x290);
        uVar22 = CStringManager::GetString(0x1a4);
        if (*(long *)PTR____stack_chk_guard_100f7c500 == local_70) {
          DlgChatText::BeginInput(pDVar20,uVar22,_DAT_100fedfc4);
          return;
        }
        goto LAB_10030e098;
      }
    }
    else if ((param_1[0x860] & 1U) == 0) {
      if (pcVar11 == *(character **)(param_1 + 0x2d8)) {
        param_1[0x861] = '\x01';
        lVar6 = *(long *)(*(long *)PTR_s_instance_100f7db78 + 0x3d0);
        if (lVar6 != 0) {
          puVar9 = operator_new(0x20);
          *puVar9 = &PTR_FUN_100e8d300;
          puVar9[1] = MessageBoxCallback;
          puVar9[2] = 0;
          puVar9[3] = param_1;
          uVar22 = CStringManager::GetString(0x1f1);
          DlgMsgBox::ShowMsg(lVar6,uVar22,puVar9,6,2,0,0,0,
                             CONCAT62((uint6)((ulong)in_stack_fffffffffffffe40 >> 0x10) &
                                      0xffffffffff00,1),"","",0,0x10,DAT_100fedfc0,DAT_100fedfc0,0);
        }
      }
    }
    else {
      pcVar13 = *(character **)(param_1 + 0x348);
      if (pcVar11 != pcVar13) {
        *(undefined1 *)(*(long *)(param_1 + 0x350) + 0x103) = 0;
      }
      if (pcVar11 == *(character **)(param_1 + 0x298)) {
        iVar5 = *(int *)(param_1 + 0x844) + 2;
LAB_10030d764:
        *(int *)(param_1 + 0x844) = iVar5 % 3;
LAB_10030d7c0:
        bVar2 = false;
        bVar4 = true;
      }
      else {
        if (pcVar11 == *(character **)(param_1 + 0x2a0)) {
          iVar5 = *(int *)(param_1 + 0x844) + 1;
          goto LAB_10030d764;
        }
        if (pcVar11 == *(character **)(param_1 + 0x2a8)) {
          iVar5 = 6;
          if (3 < *(int *)(param_1 + 0x848)) {
            iVar5 = *(int *)(param_1 + 0x848) + -1;
          }
LAB_10030d7bc:
          *(int *)(param_1 + 0x848) = iVar5;
          goto LAB_10030d7c0;
        }
        if (pcVar11 == *(character **)(param_1 + 0x2b0)) {
          iVar5 = 3;
          if (*(int *)(param_1 + 0x848) < 6) {
            iVar5 = *(int *)(param_1 + 0x848) + 1;
          }
          goto LAB_10030d7bc;
        }
        if (pcVar11 == *(character **)(param_1 + 0x2b8)) {
          bVar4 = false;
          goto LAB_10030dbe4;
        }
        if (pcVar11 != *(character **)(param_1 + 0x2c0)) {
          if (pcVar11 == *(character **)(param_1 + 0x2d8)) {
            bVar4 = true;
            param_1[0x861] = '\x01';
            lVar6 = *(long *)(*(long *)PTR_s_instance_100f7db78 + 0x3d0);
            if (lVar6 != 0) {
              puVar9 = operator_new(0x20);
              *puVar9 = &PTR_FUN_100e8d300;
              puVar9[1] = MessageBoxCallback;
              puVar9[2] = 0;
              puVar9[3] = param_1;
              uVar22 = CStringManager::GetString(0x1f1);
              DlgMsgBox::ShowMsg(lVar6,uVar22,puVar9,6,2,0,0,0,
                                 CONCAT62((uint6)((ulong)in_stack_fffffffffffffe40 >> 0x10) &
                                          0xffffffffff00,1),"","",0,0x10,DAT_100fedfc0,DAT_100fedfc0
                                 ,0);
            }
LAB_10030dbe4:
            bVar2 = false;
            goto LAB_10030d7c4;
          }
          if (pcVar11 == *(character **)(param_1 + 0x2d0)) {
            bVar4 = true;
            if ((param_1[0x868] & 1U) == 0) {
              param_1[0x868] = '\x01';
              DlgChatText::BeginInput
                        (*(DlgChatText **)(*(long *)PTR_s_instance_100f7db78 + 0x290),"Invite :",
                         _DAT_100fedfc4);
            }
            goto LAB_10030dbe4;
          }
          if (pcVar11 == pcVar13) {
            lVar6 = *(long *)(param_1 + 0x350);
            if (*(char *)(lVar6 + 0x103) != '\x01') {
              *(undefined1 *)(lVar6 + 0x103) = 1;
              plVar14 = *(long **)(lVar27 + 0x30);
              if (plVar14 == (long *)(lVar27 + 0x38)) {
                uVar16 = 0;
              }
              else {
                uVar16 = 0;
                do {
                  uVar17 = uVar16;
                  *(undefined1 *)(*(long *)(param_1 + uVar17 * 8 + 0x358) + 0x103) = 1;
                  plVar21 = plVar14 + 9;
                  if (*(char *)((long)plVar14 + 0x5f) < '\0') {
                    plVar21 = (long *)*plVar21;
                  }
                  BaseMenu::SetSWFTextLengthProtect
                            ((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),
                             *(undefined8 *)(param_1 + uVar17 * 8 + 0x370),plVar21,DAT_100fedfc0,1);
                  *(long *)(param_1 + uVar17 * 8 + 2000) = plVar14[4];
                  plVar21 = (long *)plVar14[1];
                  plVar23 = plVar14;
                  if ((long *)plVar14[1] == (long *)0x0) {
                    do {
                      plVar14 = (long *)plVar23[2];
                      bVar4 = plVar23 != (long *)*plVar14;
                      plVar23 = plVar14;
                    } while (bVar4);
                  }
                  else {
                    do {
                      plVar14 = plVar21;
                      plVar21 = (long *)*plVar14;
                    } while ((long *)*plVar14 != (long *)0x0);
                  }
                  uVar16 = uVar17 + 1;
                } while (plVar14 != (long *)(lVar27 + 0x38));
                if (1 < uVar17) goto LAB_10030d7c0;
              }
              uVar17 = uVar16 & 0xffffffff;
              iVar5 = (int)uVar16;
              uVar16 = 4 - (ulong)(iVar5 + 1);
              if (((1 < uVar16) && (uVar18 = 3 - (ulong)(iVar5 + 1), (uint)uVar18 <= -iVar5 - 2U))
                 && (uVar18 >> 0x20 == 0)) {
                uVar19 = uVar16 & 0xfffffffffffffffe;
                plVar14 = (long *)(param_1 + uVar17 * 8 + 0x360);
                uVar18 = uVar19;
                do {
                  lVar6 = *plVar14;
                  *(undefined1 *)(plVar14[-1] + 0x103) = 0;
                  *(undefined1 *)(lVar6 + 0x103) = 0;
                  plVar14 = plVar14 + 2;
                  uVar18 = uVar18 - 2;
                } while (uVar18 != 0);
                uVar17 = uVar17 + uVar19;
                if (uVar16 == uVar19) goto LAB_10030d7c0;
              }
              bVar4 = true;
              plVar14 = (long *)(param_1 + uVar17 * 8 + 0x358);
              do {
                uVar17 = uVar17 + 1;
                bVar2 = false;
                *(undefined1 *)(*plVar14 + 0x103) = 0;
                plVar14 = plVar14 + 1;
              } while ((int)uVar17 != 3);
              goto LAB_10030d7c4;
            }
            *(undefined1 *)(lVar6 + 0x103) = 0;
          }
          else {
            if (pcVar11 == *(character **)(param_1 + 0x388)) {
              lVar7 = 2000;
            }
            else if (pcVar11 == *(character **)(param_1 + 0x390)) {
              lVar7 = 0x7d8;
            }
            else {
              if (pcVar11 != *(character **)(param_1 + 0x398)) {
                if (pcVar11 == *(character **)(param_1 + 0x2c8)) {
                  iVar5 = *(int *)(lVar27 + 0x14);
                  if (*(int *)(param_1 + 0x844) != *(int *)(lVar27 + 0x10)) {
                    CGameSession::SendTeamLootMethod(*(CGameSession **)PTR_s_instance_100f7da70);
                  }
                  if (*(int *)(param_1 + 0x848) != iVar5) {
                    CGameSession::SendTeamLootQuality(*(CGameSession **)PTR_s_instance_100f7da70);
                  }
                  if (*(ulonglong *)(lVar27 + 8) != *(ulonglong *)(param_1 + 0x858)) {
                    CGameSession::SendAssignLeader
                              (*(CGameSession **)PTR_s_instance_100f7da70,
                               *(ulonglong *)(param_1 + 0x858));
                  }
                  bVar4 = true;
                  (**(code **)(*(long *)param_1 + 0x88))(param_1,0,1);
                  goto LAB_10030dbe4;
                }
                goto LAB_10030d7c0;
              }
              lVar7 = 0x7e0;
            }
            *(undefined8 *)(param_1 + 0x7e8) = *(undefined8 *)(param_1 + lVar7);
            lVar7 = *(long *)(*(long *)PTR_s_instance_100f7db78 + 0x3d0);
            if (lVar7 != 0) {
              pcVar10 = (char *)CStringManager::GetString(0x53e);
              plVar14 = (long *)(*(long *)(lVar6 + 0x8918) + 0x38);
              if ((long *)*plVar14 != (long *)0x0) {
                plVar21 = plVar14;
                plVar23 = (long *)*plVar14;
                do {
                  while (plVar14 = plVar23, (ulong)plVar23[4] <= *(ulong *)(param_1 + 0x7e8)) {
                    if ((*(ulong *)(param_1 + 0x7e8) <= (ulong)plVar23[4]) ||
                       (plVar15 = plVar23 + 1, plVar14 = plVar21, plVar23 = (long *)*plVar15,
                       (long *)*plVar15 == (long *)0x0)) goto LAB_10030dff8;
                  }
                  plVar15 = (long *)*plVar23;
                  plVar21 = plVar23;
                  plVar23 = plVar15;
                } while (plVar15 != (long *)0x0);
              }
LAB_10030dff8:
              plVar21 = plVar14 + 9;
              if (*(char *)((long)plVar14 + 0x5f) < '\0') {
                plVar21 = (long *)*plVar21;
              }
              _sprintf(acStack_170,pcVar10);
              puVar9 = operator_new(0x20);
              *puVar9 = &PTR_FUN_100e8d300;
              puVar9[1] = KickPlayerCallback;
              puVar9[2] = 0;
              puVar9[3] = param_1;
              DlgMsgBox::ShowMsg(lVar7,acStack_170,puVar9,6,2,0,0,0,
                                 CONCAT62((uint6)((ulong)plVar21 >> 0x10) & 0xffffffffff00,1),"","",
                                 0,0x10,DAT_100fedfc0,DAT_100fedfc0,0);
            }
          }
          goto LAB_10030d7c0;
        }
        bVar4 = false;
        bVar2 = true;
      }
LAB_10030d7c4:
      lVar6 = *(long *)PTR_s_instance_100f7db78;
      uVar22 = *(undefined8 *)(param_1 + 0x300);
      iVar5 = *(int *)(param_1 + 0x844);
      pcVar10 = *(char **)(param_1 + 0x800);
      if (*(char **)(param_1 + 0x800) == (char *)0x0) {
        pcVar24 = param_1 + 0x800;
        pcVar28 = param_1 + 0x800;
      }
      else {
        do {
          while (pcVar8 = pcVar10, pcVar24 = pcVar8, *(int *)(pcVar8 + 0x20) <= iVar5) {
            if (iVar5 <= *(int *)(pcVar8 + 0x20)) goto LAB_10030d86c;
            pcVar10 = *(char **)(pcVar8 + 8);
            if (*(char **)(pcVar8 + 8) == (char *)0x0) {
              pcVar28 = pcVar8 + 8;
              goto LAB_10030d81c;
            }
          }
          pcVar10 = *(char **)pcVar8;
          pcVar28 = pcVar8;
        } while (*(char **)pcVar8 != (char *)0x0);
      }
LAB_10030d81c:
      pcVar8 = operator_new(0x30);
      *(int *)(pcVar8 + 0x20) = iVar5;
      pcVar8[0x28] = '\0';
      pcVar8[0x29] = '\0';
      pcVar8[0x2a] = '\0';
      pcVar8[0x2b] = '\0';
      pcVar8[0x2c] = '\0';
      pcVar8[0x2d] = '\0';
      pcVar8[0x2e] = '\0';
      pcVar8[0x2f] = '\0';
      pcVar8[0] = '\0';
      pcVar8[1] = '\0';
      pcVar8[2] = '\0';
      pcVar8[3] = '\0';
      pcVar8[4] = '\0';
      pcVar8[5] = '\0';
      pcVar8[6] = '\0';
      pcVar8[7] = '\0';
      pcVar8[8] = '\0';
      pcVar8[9] = '\0';
      pcVar8[10] = '\0';
      pcVar8[0xb] = '\0';
      pcVar8[0xc] = '\0';
      pcVar8[0xd] = '\0';
      pcVar8[0xe] = '\0';
      pcVar8[0xf] = '\0';
      *(char **)(pcVar8 + 0x10) = pcVar24;
      *(char **)pcVar28 = pcVar8;
      if (**(long **)(param_1 + 0x7f8) != 0) {
        *(long *)(param_1 + 0x7f8) = **(long **)(param_1 + 0x7f8);
      }
      FUN_10000b484(*(undefined8 *)(param_1 + 0x800),pcVar8);
      *(long *)(param_1 + 0x808) = *(long *)(param_1 + 0x808) + 1;
LAB_10030d86c:
      BaseMenu::SetSWFText((BaseMenu *)(lVar6 + 8),uVar22,*(undefined8 *)(pcVar8 + 0x28),0,0,0);
      lVar6 = *(long *)PTR_s_instance_100f7db78;
      uVar22 = *(undefined8 *)(param_1 + 0x308);
      iVar5 = *(int *)(param_1 + 0x848);
      pcVar10 = *(char **)(param_1 + 0x818);
      if (*(char **)(param_1 + 0x818) == (char *)0x0) {
        pcVar24 = param_1 + 0x818;
        pcVar28 = param_1 + 0x818;
      }
      else {
        do {
          while (pcVar8 = pcVar10, pcVar24 = pcVar8, iVar5 < *(int *)(pcVar8 + 0x20)) {
            pcVar10 = *(char **)pcVar8;
            pcVar28 = pcVar8;
            if (*(char **)pcVar8 == (char *)0x0) goto LAB_10030d8e0;
          }
          if (iVar5 <= *(int *)(pcVar8 + 0x20)) goto LAB_10030d934;
          pcVar10 = *(char **)(pcVar8 + 8);
        } while (*(char **)(pcVar8 + 8) != (char *)0x0);
        pcVar28 = pcVar8 + 8;
      }
LAB_10030d8e0:
      pcVar8 = operator_new(0x30);
      *(int *)(pcVar8 + 0x20) = iVar5;
      pcVar8[0x28] = '\0';
      pcVar8[0x29] = '\0';
      pcVar8[0x2a] = '\0';
      pcVar8[0x2b] = '\0';
      pcVar8[0x2c] = '\0';
      pcVar8[0x2d] = '\0';
      pcVar8[0x2e] = '\0';
      pcVar8[0x2f] = '\0';
      pcVar8[0] = '\0';
      pcVar8[1] = '\0';
      pcVar8[2] = '\0';
      pcVar8[3] = '\0';
      pcVar8[4] = '\0';
      pcVar8[5] = '\0';
      pcVar8[6] = '\0';
      pcVar8[7] = '\0';
      pcVar8[8] = '\0';
      pcVar8[9] = '\0';
      pcVar8[10] = '\0';
      pcVar8[0xb] = '\0';
      pcVar8[0xc] = '\0';
      pcVar8[0xd] = '\0';
      pcVar8[0xe] = '\0';
      pcVar8[0xf] = '\0';
      *(char **)(pcVar8 + 0x10) = pcVar24;
      *(char **)pcVar28 = pcVar8;
      if (**(long **)(param_1 + 0x810) != 0) {
        *(long *)(param_1 + 0x810) = **(long **)(param_1 + 0x810);
      }
      FUN_10000b484(*(undefined8 *)(param_1 + 0x818),pcVar8);
      *(long *)(param_1 + 0x820) = *(long *)(param_1 + 0x820) + 1;
      iVar5 = *(int *)(param_1 + 0x848);
LAB_10030d934:
      BaseMenu::SetSWFText
                ((BaseMenu *)(lVar6 + 8),uVar22,*(undefined8 *)(pcVar8 + 0x28),
                 *(undefined4 *)(&DAT_100fedfa0 + (long)iVar5 * 4),0,0);
      if (!bVar4) {
        plVar21 = (long *)(lVar27 + 0x38);
        plVar14 = (long *)*plVar21;
        if (plVar14 != (long *)0x0) {
          plVar23 = plVar14;
LAB_10030d984:
          do {
            if (*(ulong *)(param_1 + 0x858) < (ulong)plVar23[4]) goto LAB_10030d97c;
            if (*(ulong *)(param_1 + 0x858) <= (ulong)plVar23[4]) {
              if (plVar23 != plVar21) {
                lVar6 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
                if (bVar2) {
                  plVar14 = (long *)plVar23[1];
                  if ((long *)plVar23[1] == (long *)0x0) {
                    do {
                      plVar15 = (long *)plVar23[2];
                      bVar4 = plVar23 != (long *)*plVar15;
                      plVar23 = plVar15;
                    } while (bVar4);
                  }
                  else {
                    do {
                      plVar15 = plVar14;
                      plVar14 = (long *)*plVar15;
                    } while ((long *)*plVar15 != (long *)0x0);
                  }
                  if (plVar15 != plVar21) goto LAB_10030da24;
                }
                else if (plVar23 != *(long **)(lVar27 + 0x30)) {
                  plVar14 = (long *)*plVar23;
                  if ((long *)*plVar23 == (long *)0x0) {
                    do {
                      plVar15 = (long *)plVar23[2];
                      bVar4 = plVar23 == (long *)*plVar15;
                      plVar23 = plVar15;
                    } while (bVar4);
                  }
                  else {
                    do {
                      plVar15 = plVar14;
                      plVar14 = (long *)plVar15[1];
                    } while ((long *)plVar15[1] != (long *)0x0);
                  }
                  goto LAB_10030da24;
                }
                plVar14 = (long *)(lVar6 + 0x1d8);
                if (*(char *)(lVar6 + 0x1ef) < '\0') {
                  plVar14 = (long *)*plVar14;
                }
                plVar21 = (long *)(lVar6 + 8);
                goto LAB_10030da38;
              }
              break;
            }
            plVar23 = (long *)plVar23[1];
          } while (plVar23 != (long *)0x0);
          goto LAB_10030da0c;
        }
        if (bVar2) goto LAB_10030da10;
        do {
          plVar15 = (long *)plVar21[2];
          bVar4 = plVar21 == (long *)*plVar15;
          plVar21 = plVar15;
        } while (bVar4);
        goto LAB_10030da24;
      }
    }
  }
LAB_10030da68:
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_70) {
    return;
  }
LAB_10030e098:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
LAB_10030d97c:
  plVar23 = (long *)*plVar23;
  if (plVar23 == (long *)0x0) goto LAB_10030da0c;
  goto LAB_10030d984;
LAB_10030da0c:
  if (bVar2) {
LAB_10030da10:
    plVar15 = *(long **)(lVar27 + 0x30);
  }
  else {
    do {
      plVar15 = plVar14;
      plVar14 = (long *)plVar15[1];
    } while ((long *)plVar15[1] != (long *)0x0);
  }
LAB_10030da24:
  plVar21 = plVar15 + 4;
  plVar14 = plVar15 + 9;
  if (*(char *)((long)plVar15 + 0x5f) < '\0') {
    plVar14 = (long *)*plVar14;
  }
LAB_10030da38:
  *(long *)(param_1 + 0x858) = *plVar21;
  BaseMenu::SetSWFText
            ((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),*(undefined8 *)(param_1 + 0x310),
             plVar14,DAT_100fee004,0,0);
  goto LAB_10030da68;
}

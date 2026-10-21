// ==== CallBackInAppBuy @ 1002e3630 ====

/* WARNING: Type propagation algorithm not settling */
/* DlgStore::CallBackInAppBuy(std::string const&, InAppPurchaseBuyError, unsigned long long,
   std::string const&) */

void DlgStore::CallBackInAppBuy(undefined8 param_1,int param_2,long param_3,undefined8 *param_4)

{
  ulong uVar1;
  ulong uVar2;
  undefined *puVar3;
  undefined *puVar4;
  int iVar5;
  long *plVar6;
  char *pcVar7;
  size_t sVar8;
  undefined8 uVar9;
  undefined ********ppppppppuVar10;
  undefined8 *******pppppppuVar11;
  undefined8 *puVar12;
  string *extraout_x1;
  long lVar13;
  DlgStore *this;
  STOREM *pSVar14;
  DlgMsgBox *this_00;
  undefined8 in_stack_fffffffffffffa90;
  void *local_528 [2];
  char local_511;
  void *local_510 [2];
  char local_4f9;
  undefined ********local_4f8;
  ulong local_4f0;
  ulong local_4e8;
  undefined8 *******local_4e0;
  undefined8 uStack_4d8;
  ulong local_4d0;
  undefined8 *******local_4c0;
  undefined8 uStack_4b8;
  undefined8 local_4b0;
  undefined8 uStack_4a8;
  undefined8 local_4a0;
  undefined8 uStack_498;
  undefined8 uStack_490;
  undefined8 uStack_488;
  undefined8 local_480;
  undefined8 uStack_478;
  undefined8 uStack_470;
  undefined8 uStack_468;
  undefined4 local_460;
  undefined ********local_458;
  size_t local_450;
  undefined8 uStack_448;
  undefined8 uStack_440;
  undefined8 uStack_438;
  undefined8 local_430;
  undefined2 local_428;
  long local_58;
  
  puVar4 = PTR_s_instance_100f7dba0;
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  pSVar14 = *(STOREM **)PTR_s_instance_100f7dba0;
  if (pSVar14 == (STOREM *)0x0) {
    pSVar14 = operator_new(0x6f8);
    STOREM::STOREM(pSVar14);
    (**(code **)(*(long *)pSVar14 + 0x10))(pSVar14,0);
    pSVar14 = *(STOREM **)puVar4;
    if (pSVar14 == (STOREM *)0x0) {
      pSVar14 = operator_new(0x6f8);
      STOREM::STOREM(pSVar14);
      (**(code **)(*(long *)pSVar14 + 0x10))(pSVar14,0);
    }
  }
  this = *(DlgStore **)(pSVar14 + 0x240);
  UIWaitMgr::CancelWait(*(UIWaitMgr **)PTR_s_instance_100f7dbe8,(long)(this + 4));
  pSVar14 = *(STOREM **)puVar4;
  if (pSVar14 == (STOREM *)0x0) {
    pSVar14 = operator_new(0x6f8);
    STOREM::STOREM(pSVar14);
    (**(code **)(*(long *)pSVar14 + 0x10))(pSVar14,0);
  }
  puVar4 = PTR_s_instance_100f7db88;
  this_00 = *(DlgMsgBox **)(pSVar14 + 0x268);
  plVar6 = (long *)Game::GetStore(*(Game **)PTR_s_instance_100f7db88);
  if (param_2 == 3) {
    pcVar7 = (char *)CStringManager::GetString(0x4fa);
    sVar8 = _strlen(pcVar7);
    if (0x7ffffffffffffff6 < sVar8) {
LAB_1002e414c:
                    /* WARNING: Subroutine does not return */
      FUN_100009bf0();
    }
    if (sVar8 < 0x17) {
      uStack_448 = CONCAT17((char)sVar8,(undefined7)uStack_448);
      ppppppppuVar10 = (undefined ********)&local_458;
    }
    else {
      uVar1 = (sVar8 & 0x7ffffffffffffff8) + 8;
      uVar2 = 0x19;
      if (uVar1 != 0x18) {
        uVar2 = uVar1;
      }
      ppppppppuVar10 = operator_new(uVar2);
      uStack_448 = uVar2 | 0x8000000000000000;
      local_458 = ppppppppuVar10;
      local_450 = sVar8;
    }
    _memmove(ppppppppuVar10,pcVar7,sVar8);
    *(char *)((long)ppppppppuVar10 + sVar8) = '\0';
    std::string::append((char *)&local_458);
    pcVar7 = (char *)CStringManager::GetString(0x284);
    sVar8 = _strlen(pcVar7);
    if (0x7ffffffffffffff6 < sVar8) {
                    /* WARNING: Subroutine does not return */
      FUN_100009bf0();
    }
    if (sVar8 < 0x17) {
      local_4b0 = CONCAT17((char)sVar8,(undefined7)local_4b0);
      pppppppuVar11 = &local_4c0;
    }
    else {
      uVar1 = (sVar8 & 0x7ffffffffffffff8) + 8;
      uVar2 = 0x19;
      if (uVar1 != 0x18) {
        uVar2 = uVar1;
      }
      pppppppuVar11 = operator_new(uVar2);
      local_4b0 = uVar2 | 0x8000000000000000;
      local_4c0 = pppppppuVar11;
    }
    _memmove(pppppppuVar11,pcVar7,sVar8);
    *(undefined1 *)((long)pppppppuVar11 + sVar8) = 0;
    if (*(Game **)puVar4 != (Game *)0x0) {
      ppppppppuVar10 = local_458;
      if (-1 < (long)uStack_448) {
        ppppppppuVar10 = (undefined ********)&local_458;
      }
      Game::SetWarning(*(Game **)puVar4,(char *)ppppppppuVar10,false,true,0,false);
    }
  }
  else {
    if ((param_2 != 0) || ((_b_didPurchaseVerified & 1) != 0)) {
      if (param_2 == 2) {
        local_4f8 = (undefined ********)0x0;
        local_4f0 = 0;
        local_4e8 = 0;
        (**(code **)(*plVar6 + 0x38))(plVar6,&local_4f8);
        iVar5 = (**(code **)(*plVar6 + 0x40))(plVar6);
        uVar9 = (**(code **)(*plVar6 + 0x48))(plVar6);
        (**(code **)(*plVar6 + 0x30))(plVar6);
        _bzero(&local_458,0x400);
        if (iVar5 == 0) {
          iVar5 = (**(code **)(*plVar6 + 0x30))(plVar6);
          if (iVar5 == 999) {
            pcVar7 = (char *)CStringManager::GetString(0x5a6);
            _strncpy((char *)&local_458,pcVar7,0x3ff);
            DlgMsgBox::ShowMsg(this_00,&local_458,0,10,2,1,0,1,
                               CONCAT62((uint6)((ulong)in_stack_fffffffffffffa90 >> 0x10) &
                                        0xffffffffff00,1),"","",0,0x10,DAT_100fecd70,DAT_100fecd70,0
                              );
          }
          else {
            uVar9 = CStringManager::GetString(0x4fa);
            FUN_10001e3dc(local_510,uVar9);
            std::string::append((char *)local_510);
            ppppppppuVar10 = local_4f8;
            if (-1 < (long)local_4e8) {
              ppppppppuVar10 = (undefined ********)&local_4f8;
            }
            std::string::append((char *)local_510,(ulong)ppppppppuVar10);
            uVar1 = local_4f0;
            if (-1 < (long)local_4e8) {
              uVar1 = local_4e8 >> 0x38;
            }
            if (uVar1 != 0) {
              std::string::append((char *)local_510);
            }
            local_460 = 0;
            uStack_478 = 0;
            local_480 = 0;
            uStack_468 = 0;
            uStack_470 = 0;
            uStack_498 = 0;
            local_4a0 = 0;
            uStack_488 = 0;
            uStack_490 = 0;
            uStack_4b8 = 0;
            local_4c0 = (undefined8 *******)0x0;
            uStack_4a8 = 0;
            local_4b0 = 0;
            itoa(iVar5,(char *)&local_4c0,10);
            pcVar7 = (char *)CStringManager::GetString(0x20a2);
            _snprintf((char *)&local_458,0x3ff,pcVar7);
            std::string::append((char *)local_510);
            uVar9 = CStringManager::GetString(0x284);
            FUN_10001e3dc(local_528,uVar9);
            ShowInappPurchaseFailedMsg((string *)local_510,extraout_x1);
            if (local_511 < '\0') {
              operator_delete(local_528[0]);
            }
            if (local_4f9 < '\0') {
              operator_delete(local_510[0]);
            }
          }
        }
        else {
          pcVar7 = (char *)CStringManager::GetString(0x5bf);
          _snprintf((char *)&local_458,0x3ff,pcVar7);
          DlgMsgBox::ShowMsg(this_00,&local_458,0,10,2,1,0,1,
                             CONCAT62((uint6)((ulong)uVar9 >> 0x10) & 0xffffffffff00,1),"","",0,0x10
                             ,DAT_100fecd70,DAT_100fecd70,0);
        }
        ppppppppuVar10 = local_4f8;
        if (-1 < (long)local_4e8) goto LAB_1002e3fb4;
LAB_1002e3fb0:
        operator_delete(ppppppppuVar10);
      }
      else if (param_2 == 0) {
        iVar5 = 2;
        if (CStoreLotto::s_useItemNeedBuyLotto != 5) {
          iVar5 = 3;
        }
        if (*(int *)(this + 0xc7c) != 0) {
          iVar5 = *(int *)(this + 0xc7c);
        }
        if (iVar5 == 3) {
          if (this_00 != (DlgMsgBox *)0x0) {
            FUN_10001e3dc(&local_458,"");
            if (*(long *)PTR_s_instance_100f7db80 == 0) {
              ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
              std::string::assign((char *)&local_458);
            }
            else {
              lVar13 = *(long *)(*(long *)PTR_s_instance_100f7db80 + 0x278);
              if ((lVar13 != 0) &&
                 ((((((*(long *)(lVar13 + 0x3b8) != 0 &&
                      (*(long *)(*(long *)(lVar13 + 0x3b8) + 8) == param_3)) ||
                     ((*(long *)(lVar13 + 0x3c0) != 0 &&
                      (*(long *)(*(long *)(lVar13 + 0x3c0) + 8) == param_3)))) ||
                    ((*(long *)(lVar13 + 0x3c8) != 0 &&
                     (*(long *)(*(long *)(lVar13 + 0x3c8) + 8) == param_3)))) ||
                   ((*(long *)(lVar13 + 0x3d0) != 0 &&
                    (*(long *)(*(long *)(lVar13 + 0x3d0) + 8) == param_3)))) ||
                  ((*(long *)(lVar13 + 0x3d8) != 0 &&
                   (*(long *)(*(long *)(lVar13 + 0x3d8) + 8) == param_3)))))) {
                std::string::assign((char *)&local_458);
              }
            }
            if (*(char *)((long)param_4 + 0x17) < '\0') {
              FUN_10000f614(&local_4c0,*param_4,param_4[1]);
            }
            else {
              uStack_4b8 = param_4[1];
              local_4c0 = (undefined8 *******)*param_4;
              local_4b0 = param_4[2];
            }
            puVar12 = operator_new(0x40);
            if ((long)local_4b0 < 0) {
              FUN_10000f614(&local_4e0,local_4c0,uStack_4b8);
            }
            else {
              uStack_4d8 = uStack_4b8;
              local_4e0 = local_4c0;
              local_4d0 = local_4b0;
            }
            *puVar12 = &PTR_FUN_100e8b450;
            puVar12[1] = CallbackOnPressDlgOfBuyGoldSuccess;
            puVar12[2] = 0;
            puVar12[3] = this;
            puVar12[4] = param_3;
            if ((long)local_4d0 < 0) {
              FUN_10000f614(puVar12 + 5,local_4e0,uStack_4d8);
              if ((long)local_4d0 < 0) {
                operator_delete(local_4e0);
              }
            }
            else {
              puVar12[6] = uStack_4d8;
              puVar12[5] = local_4e0;
              puVar12[7] = local_4d0;
            }
            uVar9 = CStringManager::GetString(0x4ec);
            DlgMsgBox::ShowMsg(this_00,uVar9,puVar12,10,2,5,0,1,
                               CONCAT62((uint6)((ulong)in_stack_fffffffffffffa90 >> 0x10) &
                                        0xffffffffff00,1),"","",0,0x10,DAT_100fecd70,DAT_100fecd70,0
                              );
            goto LAB_1002e3cc8;
          }
        }
        else if (iVar5 == 2) {
          if (this_00 != (DlgMsgBox *)0x0) {
            DlgMsgBox::DisableOpenCloseSfxOnce(this_00);
            SfxUI::Play2DSfx(0x2c,0,0);
            uVar9 = CStringManager::GetString(0x4ed);
            DlgMsgBox::ShowMsg(this_00,uVar9,0,10,2,4,0,1,
                               CONCAT62((uint6)((ulong)in_stack_fffffffffffffa90 >> 0x10) &
                                        0xffffffffff00,1),"","",0,0x10,DAT_100fecd70,DAT_100fecd70,0
                              );
          }
        }
        else if (iVar5 == 1) {
          if (this_00 != (DlgMsgBox *)0x0) {
            uVar9 = CStringManager::GetString(0x4eb);
            DlgMsgBox::ShowMsg(this_00,uVar9,0,10,2,3,0,1,
                               CONCAT62((uint6)((ulong)in_stack_fffffffffffffa90 >> 0x10) &
                                        0xffffffffff00,1),"","",0,0x10,DAT_100fecd70,DAT_100fecd70,0
                              );
          }
          RequestTime();
          puVar3 = PTR_s_instance_100f7da70;
          iVar5 = CClientSession::IsConnectionOk(*(CClientSession **)PTR_s_instance_100f7da70);
          if (iVar5 != 0) {
            local_430 = 0;
            uStack_448 = 0;
            local_450 = 0;
            uStack_438 = 0;
            uStack_440 = 0;
            local_428 = 0xf;
            INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
            local_458 = (undefined ********)&PTR_FUN_100e709f8;
            CClientSession::SendPacket(*(CClientSession **)puVar3,(INetPacket *)&local_458);
            FUN_10001c84c(&local_458);
          }
        }
      }
      else {
        pcVar7 = (char *)CStringManager::GetString(0x4fa);
        sVar8 = _strlen(pcVar7);
        if (0x7ffffffffffffff6 < sVar8) goto LAB_1002e414c;
        if (sVar8 < 0x17) {
          uStack_448 = CONCAT17((char)sVar8,(undefined7)uStack_448);
          ppppppppuVar10 = (undefined ********)&local_458;
        }
        else {
          uVar1 = (sVar8 & 0x7ffffffffffffff8) + 8;
          uVar2 = 0x19;
          if (uVar1 != 0x18) {
            uVar2 = uVar1;
          }
          ppppppppuVar10 = operator_new(uVar2);
          uStack_448 = uVar2 | 0x8000000000000000;
          local_458 = ppppppppuVar10;
          local_450 = sVar8;
        }
        _memmove(ppppppppuVar10,pcVar7,sVar8);
        *(char *)((long)ppppppppuVar10 + sVar8) = '\0';
        pcVar7 = (char *)CStringManager::GetString(0x284);
        sVar8 = _strlen(pcVar7);
        if (0x7ffffffffffffff6 < sVar8) {
                    /* WARNING: Subroutine does not return */
          FUN_100009bf0();
        }
        if (sVar8 < 0x17) {
          local_4b0 = CONCAT17((char)sVar8,(undefined7)local_4b0);
          pppppppuVar11 = &local_4c0;
        }
        else {
          uVar1 = (sVar8 & 0x7ffffffffffffff8) + 8;
          uVar2 = 0x19;
          if (uVar1 != 0x18) {
            uVar2 = uVar1;
          }
          pppppppuVar11 = operator_new(uVar2);
          local_4b0 = uVar2 | 0x8000000000000000;
          local_4c0 = pppppppuVar11;
        }
        _memmove(pppppppuVar11,pcVar7,sVar8);
        *(undefined1 *)((long)pppppppuVar11 + sVar8) = 0;
        if (*(Game **)puVar4 != (Game *)0x0) {
          ppppppppuVar10 = local_458;
          if (-1 < (long)uStack_448) {
            ppppppppuVar10 = (undefined ********)&local_458;
          }
          Game::SetWarning(*(Game **)puVar4,(char *)ppppppppuVar10,false,true,0,false);
        }
LAB_1002e3cc8:
        if ((long)local_4b0 < 0) {
          operator_delete(local_4c0);
        }
        ppppppppuVar10 = local_458;
        if ((long)uStack_448 < 0) goto LAB_1002e3fb0;
      }
LAB_1002e3fb4:
      plVar6 = (long *)Game::GetStore(*(Game **)puVar4);
      if (plVar6 != (long *)0x0) {
        (**(code **)(*plVar6 + 0x70))(plVar6,CallBackExpiredTime);
      }
      RequestGold(this);
      goto LAB_1002e3fdc;
    }
    pcVar7 = (char *)CStringManager::GetString(0x4fa);
    sVar8 = _strlen(pcVar7);
    if (0x7ffffffffffffff6 < sVar8) goto LAB_1002e414c;
    if (sVar8 < 0x17) {
      uStack_448 = CONCAT17((char)sVar8,(undefined7)uStack_448);
      ppppppppuVar10 = (undefined ********)&local_458;
    }
    else {
      uVar1 = (sVar8 & 0x7ffffffffffffff8) + 8;
      uVar2 = 0x19;
      if (uVar1 != 0x18) {
        uVar2 = uVar1;
      }
      ppppppppuVar10 = operator_new(uVar2);
      uStack_448 = uVar2 | 0x8000000000000000;
      local_458 = ppppppppuVar10;
      local_450 = sVar8;
    }
    _memmove(ppppppppuVar10,pcVar7,sVar8);
    *(char *)((long)ppppppppuVar10 + sVar8) = '\0';
    std::string::append((char *)&local_458);
    pcVar7 = (char *)CStringManager::GetString(0x284);
    sVar8 = _strlen(pcVar7);
    if (0x7ffffffffffffff6 < sVar8) {
                    /* WARNING: Subroutine does not return */
      FUN_100009bf0();
    }
    if (sVar8 < 0x17) {
      local_4b0 = CONCAT17((char)sVar8,(undefined7)local_4b0);
      pppppppuVar11 = &local_4c0;
    }
    else {
      uVar1 = (sVar8 & 0x7ffffffffffffff8) + 8;
      uVar2 = 0x19;
      if (uVar1 != 0x18) {
        uVar2 = uVar1;
      }
      pppppppuVar11 = operator_new(uVar2);
      local_4b0 = uVar2 | 0x8000000000000000;
      local_4c0 = pppppppuVar11;
    }
    _memmove(pppppppuVar11,pcVar7,sVar8);
    *(undefined1 *)((long)pppppppuVar11 + sVar8) = 0;
    if (*(Game **)puVar4 != (Game *)0x0) {
      ppppppppuVar10 = local_458;
      if (-1 < (long)uStack_448) {
        ppppppppuVar10 = (undefined ********)&local_458;
      }
      Game::SetWarning(*(Game **)puVar4,(char *)ppppppppuVar10,false,true,0,false);
    }
  }
  if ((long)local_4b0 < 0) {
    operator_delete(local_4c0);
  }
  if ((long)uStack_448 < 0) {
    operator_delete(local_458);
  }
LAB_1002e3fdc:
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

// ==== onClicked @ 100221e84 ====

/* DlgGoodsDesc::onClicked(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void DlgGoodsDesc::onClicked(char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  uint uVar1;
  undefined8 ****ppppuVar2;
  uint uVar3;
  undefined1 auVar4 [16];
  undefined1 auVar5 [16];
  undefined1 auVar6 [16];
  undefined1 auVar7 [16];
  undefined1 auVar8 [16];
  undefined *puVar9;
  bool bVar10;
  uint uVar11;
  int iVar12;
  undefined8 *puVar13;
  undefined8 uVar14;
  undefined4 *puVar15;
  ulong uVar16;
  DlgAuction *this;
  Hero *pHVar17;
  char *pcVar18;
  undefined8 extraout_x1;
  uint *puVar19;
  long lVar20;
  DlgStore *pDVar21;
  long lVar22;
  undefined1 auVar23 [16];
  undefined8 in_stack_fffffffffffffed0;
  void *local_f0 [2];
  char local_d9;
  undefined8 ***local_d8;
  undefined8 uStack_d0;
  long local_c8;
  long local_58;
  
  auVar23._8_8_ = param_2;
  auVar23._0_8_ = param_1;
  uVar16 = (ulong)(uint)param_3;
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (uVar16 != 0) {
    auVar23 = (**(code **)(*(long *)param_1 + 0xa0))();
    if (auVar23._0_4_ != 0) {
      auVar6._8_8_ = 0;
      auVar6._0_8_ = auVar23._8_8_;
      auVar23 = auVar6 << 0x40;
      if (((*(long **)(param_1 + 0x20) == (long *)0x0) ||
          (auVar23 = (**(code **)(**(long **)(param_1 + 0x20) + 0x60))(), auVar23._0_4_ != 0)) &&
         (param_1[0x5ec] == '\x01')) {
        if (*(int *)(param_1 + 0x5e8) == 1) {
          auVar7._8_8_ = 0;
          auVar7._0_8_ = auVar23._8_8_;
          auVar23 = auVar7 << 0x40;
          if ((*(DlgBuy **)(*(long *)PTR_s_instance_100f7db78 + 0x380) == (DlgBuy *)0x0) ||
             (auVar23 = DlgBuy::IsCurrentGoods
                                  (*(DlgBuy **)(*(long *)PTR_s_instance_100f7db78 + 0x380),
                                   (Item *)(param_1 + 0x4e8),*(ulonglong *)(param_1 + 0x600),
                                   *(uint *)(param_1 + 0x5f0),*(int *)(param_1 + 0x5f4),
                                   *(int *)(param_1 + 0x5f8)), (auVar23._0_8_ & 1) == 0)) {
            if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
              CloseImmediately((DlgGoodsDesc *)param_1);
              return;
            }
            goto LAB_100222620;
          }
        }
        bVar10 = SUB81(param_1,0);
        if (*(ulong *)(param_1 + 0x418) == uVar16) {
          if (*(int *)(param_1 + 0x514) != 10) {
            auVar23 = Item::GetProto((Item *)(param_1 + 0x4e8));
            if ((*(byte *)(auVar23._0_8_ + 0x18) & 1) == 0) {
              auVar4._8_8_ = 0;
              auVar4._0_8_ = auVar23._8_8_;
              auVar23 = auVar4 << 0x40;
              if ((*(DlgSell **)(*(long *)PTR_s_instance_100f7db78 + 0x388) != (DlgSell *)0x0) &&
                 (auVar23 = DlgSell::RequestSellItem
                                      (*(DlgSell **)(*(long *)PTR_s_instance_100f7db78 + 0x388),
                                       (Item *)(param_1 + 0x4e8),*(ulonglong *)(param_1 + 0x600)),
                 auVar23._0_4_ != 0)) goto LAB_100222400;
              goto LAB_1002221d4;
            }
          }
          ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
          iVar12 = 0x305;
LAB_10022218c:
          auVar23 = CStringManager::GetString(iVar12);
          if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
            Hero::ReportError(auVar23._0_8_,0);
            return;
          }
          goto LAB_100222620;
        }
        if (*(ulong *)(param_1 + 0x298) == uVar16) {
          if (*(int *)(param_1 + 0x5e8) != 8) {
            lVar22 = *(long *)(*(long *)PTR_s_instance_100f7db78 + 0x380);
            if (*(char *)(lVar22 + 0x261) == '\x01') {
              uVar16 = FUN_100222724(param_1 + 0x5ac);
              if ((uVar16 & 1) == 0) {
                _Close(bVar10);
                auVar23._8_8_ = extraout_x1;
                auVar23._0_8_ = *(CGameSession **)PTR_s_instance_100f7da70;
                if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
                  CGameSession::RefreshNickShopQuote(*(CGameSession **)PTR_s_instance_100f7da70);
                  return;
                }
                goto LAB_100222620;
              }
              puVar19 = (uint *)(param_1 + 0x5b8);
            }
            else {
              puVar19 = (uint *)(lVar22 + 0x5c8);
            }
            puVar9 = PTR_s_instance_100f7dbe0;
            uVar3 = *puVar19;
            pHVar17 = (Hero *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
            uVar11 = Hero::GetMoney(pHVar17,uVar3);
            uVar1 = DlgStore::s_heroStone;
            if (uVar3 != 5) {
              uVar1 = uVar11;
            }
            if ((*(byte *)(lVar22 + 0x261) & 1) == 0) {
              if (uVar3 == 0) {
                uVar11 = *(int *)(param_1 + 1000) * 10000 + *(int *)(param_1 + 0x3ec) * 100 +
                         *(int *)(param_1 + 0x3f0);
              }
              else if (uVar3 < 4) {
                uVar11 = *(uint *)(param_1 + 0x308);
              }
              else {
                if (uVar3 != 5) goto LAB_1002223c4;
                uVar11 = *(uint *)(param_1 + 0x328);
              }
              if (uVar1 < uVar11) {
                lVar22 = FUN_10007cca8();
                pDVar21 = *(DlgStore **)(lVar22 + 0x240);
                auVar23 = SfxUI::Play2DSfx(0x2d,0,0);
                if (uVar3 == 5) {
                  if (pDVar21 != (DlgStore *)0x0) {
                    pcVar18 = (char *)CStringManager::GetString(0x8cf);
                    _sprintf((char *)&local_d8,pcVar18);
                    auVar23 = DlgStore::ShowMsgToOpenStore(pDVar21,&local_d8,2);
                  }
                }
                else {
                  if (uVar3 - 1 < 3) {
                    ObjectMgr::GetHero(*(ObjectMgr **)puVar9);
                    iVar12 = 0x2074;
                    goto LAB_10022218c;
                  }
                  if (pDVar21 != (DlgStore *)0x0) {
                    pcVar18 = (char *)CStringManager::GetString(0x2093);
                    _sprintf((char *)&local_d8,pcVar18);
                    auVar23 = DlgStore::ShowMsgToOpenStore(pDVar21,&local_d8,3);
                  }
                }
                goto LAB_1002221d4;
              }
            }
LAB_1002223c4:
            puVar19 = (uint *)(param_1 + 0x5f4);
            if (*(int *)(param_1 + 0x5e8) != 1) {
              puVar19 = (uint *)(lVar22 + 0x444);
            }
            auVar23 = CGameSession::SendBuyItem
                                (*(CGameSession **)PTR_s_instance_100f7da70,
                                 *(ulonglong *)(param_1 + 0x600),*puVar19,*(uint *)(param_1 + 0x508)
                                 ,*(uint *)(param_1 + 0x50c),1,(Item *)(param_1 + 0x4e8));
LAB_100222400:
            param_1[0x4e4] = '\0';
            param_1[0x4e5] = '\0';
            param_1[0x4e6] = '\0';
            param_1[0x4e7] = '\0';
LAB_100222404:
            if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
              _Close(bVar10);
              return;
            }
            goto LAB_100222620;
          }
        }
        else if (*(ulong *)(param_1 + 0x2a0) != uVar16) {
          if (*(ulong *)(param_1 + 0x2a8) == uVar16) {
            if (*(int *)(param_1 + 0x5e8) != 8) {
              auVar23 = DlgFittingRoom::Show
                                  (*(DlgFittingRoom **)(*(long *)PTR_s_instance_100f7db78 + 0x2f0),
                                   true,(Item *)(param_1 + 0x4e8),true);
              goto LAB_100222400;
            }
            this = *(DlgAuction **)(*(long *)PTR_s_instance_100f7db78 + 0x448);
            auVar8._8_8_ = 0;
            auVar8._0_8_ = auVar23._8_8_;
            auVar23 = auVar8 << 0x40;
            if (this != (DlgAuction *)0x0) {
              auVar23 = DlgAuction::BidItem(this,*(uint *)(param_1 + 0x600));
            }
            goto LAB_100222404;
          }
          if (*(ulong *)(param_1 + 0x278) == uVar16) goto LAB_100222400;
          if (*(ulong *)(param_1 + 0x4c8) == uVar16) {
            auVar5._8_8_ = 0;
            auVar5._0_8_ = auVar23._8_8_;
            auVar23 = auVar5 << 0x40;
            if (*(DlgAuction **)(*(long *)PTR_s_instance_100f7db78 + 0x448) != (DlgAuction *)0x0) {
              auVar23 = DlgAuction::FixedBuyItem
                                  (*(DlgAuction **)(*(long *)PTR_s_instance_100f7db78 + 0x448),
                                   *(uint *)(param_1 + 0x600));
            }
            goto LAB_100222404;
          }
          if (*(ulong *)(param_1 + 0x4a8) != uVar16) goto LAB_1002221d4;
          iVar12 = *(int *)(param_1 + 0x5e8);
          if (iVar12 < 7) {
            if (iVar12 == 4) {
              lVar22 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
              iVar12 = *(int *)(param_1 + 0x508);
              if (*(int *)(lVar22 + 0x892c) == iVar12) {
                lVar20 = 0;
LAB_1002225e0:
                *(undefined4 *)(lVar22 + 0x892c + lVar20 * 4) = 0xffffffff;
              }
              else {
                if (*(int *)(lVar22 + 0x8930) == iVar12) {
                  lVar20 = 1;
                  goto LAB_1002225e0;
                }
                if (*(int *)(lVar22 + 0x8934) == iVar12) {
                  lVar20 = 2;
                  goto LAB_1002225e0;
                }
                if (*(int *)(lVar22 + 0x8938) == iVar12) {
                  lVar20 = 3;
                  goto LAB_1002225e0;
                }
                if (*(int *)(lVar22 + 0x893c) == iVar12) {
                  lVar20 = 4;
                  goto LAB_1002225e0;
                }
                if (*(int *)(lVar22 + 0x8940) == iVar12) {
                  lVar20 = 5;
                  goto LAB_1002225e0;
                }
              }
              CGameSession::SendPlayerTradeUpdate(*(CGameSession **)PTR_s_instance_100f7da70);
              if (*(DlgTrade **)(*(long *)PTR_s_instance_100f7db78 + 0x440) != (DlgTrade *)0x0) {
                DlgTrade::UpdateItem(*(DlgTrade **)(*(long *)PTR_s_instance_100f7db78 + 0x440));
              }
            }
            else if (iVar12 == 5) {
              DlgFittingRoom::Show
                        (*(DlgFittingRoom **)(*(long *)PTR_s_instance_100f7db78 + 0x2f0),true,
                         (Item *)(param_1 + 0x4e8),true);
              param_1[0x4e4] = '\0';
              param_1[0x4e5] = '\0';
              param_1[0x4e6] = '\0';
              param_1[0x4e7] = '\0';
              _Close(bVar10);
            }
            else if ((iVar12 == 6) &&
                    (lVar22 = *(long *)(*(long *)PTR_s_instance_100f7db78 + 0x3d0), lVar22 != 0)) {
              puVar13 = operator_new(0x20);
              *puVar13 = &PTR_FUN_100e82538;
              puVar13[1] = MsgBoxCallback;
              puVar13[2] = 0;
              puVar13[3] = param_1;
              local_d8 = (undefined8 ****)0x0;
              uStack_d0 = 0;
              local_c8 = 0;
              uVar14 = Item::GetName((Item *)(param_1 + 0x4e8));
              FUN_10001e3dc(local_f0,uVar14);
              puVar15 = (undefined4 *)GetQualityColor(*(uint *)(param_1 + 0x51c));
              GetHtmlString(local_f0,&local_d8,0,*puVar15);
              CStringManager::GetString(0x372);
              std::string::assign((char *)local_f0);
              std::string::append((char *)local_f0);
              ppppuVar2 = (undefined8 ****)local_d8;
              if (-1 < local_c8) {
                ppppuVar2 = &local_d8;
              }
              std::string::append((char *)local_f0,(ulong)ppppuVar2);
              GetHtmlStringNColor((string *)local_f0,(string *)&local_d8,false);
              ppppuVar2 = (undefined8 ****)local_d8;
              if (-1 < local_c8) {
                ppppuVar2 = &local_d8;
              }
              DlgMsgBox::ShowMsg(lVar22,ppppuVar2,puVar13,6,2,0,1,0,
                                 CONCAT62((uint6)((ulong)in_stack_fffffffffffffed0 >> 0x10) &
                                          0xffffffffff00,1),"","",0,0x10,DAT_100fe7990,DAT_100fe7990
                                 ,0);
              if (local_d9 < '\0') {
                operator_delete(local_f0[0]);
              }
              if (local_c8 < 0) {
                operator_delete(local_d8);
              }
            }
          }
          else if (iVar12 == 7) {
            if (*(DlgAuction **)(*(long *)PTR_s_instance_100f7db78 + 0x448) != (DlgAuction *)0x0) {
              DlgAuction::SetAuction
                        (*(DlgAuction **)(*(long *)PTR_s_instance_100f7db78 + 0x448),
                         (Item *)(param_1 + 0x4e8));
            }
          }
          else if (iVar12 == 8) {
            if (*(DlgAuction **)(*(long *)PTR_s_instance_100f7db78 + 0x448) != (DlgAuction *)0x0) {
              DlgAuction::BidItem(*(DlgAuction **)(*(long *)PTR_s_instance_100f7db78 + 0x448),
                                  *(uint *)(param_1 + 0x600));
            }
          }
          else if ((iVar12 == 9) &&
                  (*(DlgAuction **)(*(long *)PTR_s_instance_100f7db78 + 0x448) != (DlgAuction *)0x0)
                  ) {
            DlgAuction::FixedBuyItem
                      (*(DlgAuction **)(*(long *)PTR_s_instance_100f7db78 + 0x448),
                       *(uint *)(param_1 + 0x600));
          }
          auVar23 = _Close(bVar10);
        }
      }
    }
  }
LAB_1002221d4:
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
    return;
  }
LAB_100222620:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail(auVar23._0_8_,auVar23._8_8_);
}

// ==== StartInteractive @ 1001126f8 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Hero::StartInteractive(unsigned long long) */

void __thiscall Hero::StartInteractive(Hero *this,ulonglong param_1)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  bool bVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  ulong uVar8;
  StaticObject *this_00;
  Unit *this_01;
  long *plVar9;
  DlgPVPSetting *this_02;
  CTableCache *pCVar10;
  char *pcVar11;
  IGM *this_03;
  long lVar12;
  Unit *pUVar13;
  ulonglong uVar14;
  Hero *pHVar15;
  byte bVar16;
  undefined4 uVar17;
  uint *puVar18;
  uint *puVar19;
  uint *puVar20;
  uint uVar21;
  uint uVar22;
  uint uVar23;
  ulong uVar24;
  DlgStoreDeathMsg *this_04;
  undefined1 extraout_b0;
  undefined1 extraout_var;
  undefined1 extraout_var_00;
  undefined1 extraout_var_01;
  float fVar25;
  void *local_1f0 [2];
  char local_1d9;
  void *local_1d8;
  undefined8 uStack_1d0;
  long local_1c8;
  undefined **local_1c0;
  undefined8 uStack_1b8;
  undefined8 uStack_1b0;
  undefined8 uStack_1a8;
  undefined8 local_1a0;
  undefined8 uStack_198;
  undefined8 local_190;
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
  long local_68;
  
  local_68 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (((param_1 ^ 0xffffffffffffffff) & 0x1200000000) == 0) {
    if ((((*(long *)PTR_s_instance_100f7dba0 == 0) ||
         (uVar8 = (**(code **)(**(long **)(*(long *)PTR_s_instance_100f7dba0 + 0x240) + 0xa0))(),
         (uVar8 & 1) == 0)) &&
        (this_00 = (StaticObject *)
                   ObjectMgr::GetStaticObject(*(ObjectMgr **)PTR_s_instance_100f7dbe0,param_1),
        this_00 != (StaticObject *)0x0)) &&
       ((iVar5 = StaticObject::CanInteractive(this_00), iVar5 != 0 &&
        (*(int *)(this_00 + 0xb8) != 3)))) {
      iVar5 = (**(code **)(*(long *)this_00 + 0x310))(this_00);
      if (iVar5 != 0) {
        if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
          SendGetQuests(this,(Object *)this_00,0);
          return;
        }
        goto LAB_100113298;
      }
      iVar5 = *(int *)(this_00 + 0x64c);
      if (iVar5 < 9) {
        if (iVar5 < 4) {
          if (iVar5 == 1) {
LAB_100112d58:
            if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
              CastSpell(this,*(uint *)(this_00 + 0x650),0);
              return;
            }
            goto LAB_100113298;
          }
          if (iVar5 == 2) {
            if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
                    /* WARNING: Could not recover jumptable at 0x000100112bd8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
              (**(code **)(*(long *)this_00 + 0x350))(this_00);
              return;
            }
            goto LAB_100113298;
          }
        }
        else {
          if (iVar5 == 4 || iVar5 == 7) goto LAB_100112818;
          if (iVar5 == 8) {
            DlgMailBox::StartRequestMail
                      (*(DlgMailBox **)(*(long *)PTR_s_instance_100f7db78 + 0x4b8),
                       *(ulonglong *)(this_00 + 8));
            if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
              MailSystem::SendGetMailListRequest
                        (*(MailSystem **)(*(long *)PTR_s_instance_100f7db88 + 400),false);
              return;
            }
            goto LAB_100113298;
          }
        }
      }
      else {
        if (0xb < iVar5) {
          if (iVar5 == 0xc) {
            if ((*(long *)PTR_s_instance_100f7db78 == 0) ||
               (uVar8 = (**(code **)(**(long **)(*(long *)PTR_s_instance_100f7db78 + 0x3b0) + 0xa0))
                                  (), (uVar8 & 1) == 0)) {
              if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
                CGameSession::SendArenaGetTopPlayerData
                          (*(CGameSession **)PTR_s_instance_100f7da70,0,0,0x14);
                return;
              }
              goto LAB_100113298;
            }
          }
          else {
            if (iVar5 == 0xd) {
              if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
                CGameSession::SendLeaderboardGetData
                          (*(CGameSession **)PTR_s_instance_100f7da70,0,'\0');
                return;
              }
              goto LAB_100113298;
            }
            if (iVar5 != 0x69) goto LAB_100112ed4;
            plVar9 = *(long **)(*(long *)PTR_s_instance_100f7db78 + 0x528);
            if (plVar9 != (long *)0x0) {
              plVar9[0x1b] = *(long *)(this_00 + 8);
              if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
                    /* WARNING: Could not recover jumptable at 0x000100112b84. Too many branches */
                    /* WARNING: Treating indirect jump as call */
                (**(code **)(*plVar9 + 0x88))(plVar9,1,1);
                return;
              }
              goto LAB_100113298;
            }
          }
          goto LAB_100112818;
        }
        if (iVar5 == 9) {
          uVar14 = *(ulonglong *)(this_00 + 8);
          *(ulonglong *)(*(long *)(*(long *)PTR_s_instance_100f7db78 + 0x518) + 0xd8) = uVar14;
          if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
            CGameSession::SendItemStorageOpenBank(*(CGameSession **)PTR_s_instance_100f7da70,uVar14)
            ;
            return;
          }
          goto LAB_100113298;
        }
        if (iVar5 == 0xb) {
          if (*(int *)(this_00 + 0x688) != 0) {
            uVar14 = *(ulonglong *)(this_00 + 8);
            *(ulonglong *)(*(long *)(*(long *)PTR_s_instance_100f7db78 + 0x408) + 0xd8) = uVar14;
            if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
              CGameSession::SendGossipHello(*(CGameSession **)PTR_s_instance_100f7da70,uVar14);
              return;
            }
            goto LAB_100113298;
          }
          goto LAB_100112d58;
        }
      }
LAB_100112ed4:
      uVar7 = *(uint *)(this_00 + 0x650);
      SpellPrototype::SpellPrototype((SpellPrototype *)&local_1c0);
      pCVar10 = DatabaseMgr::GetTable<SpellPrototype>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
      if ((pCVar10 == (CTableCache *)0x0) ||
         (iVar6 = (**(code **)(*(long *)pCVar10 + 0x18))(pCVar10,uVar7,&local_1c0), iVar6 == 0)) {
        bVar16 = 1;
      }
      else {
        bVar16 = uStack_e8._2_1_ >> 2 & 1;
      }
      puVar18 = *(uint **)(this + 0x87a0);
      puVar20 = *(uint **)(this + 0x87a8);
      if (puVar18 != puVar20) {
        uVar8 = (long)puVar20 + (-4 - (long)puVar18);
        uVar22 = (uint)uVar8;
        if ((~uVar22 & 0xc) != 0) {
          uVar24 = (ulong)((uVar22 >> 2) + 1) & 3;
          puVar19 = puVar18;
          do {
            puVar18 = puVar19 + 1;
            if (*puVar19 == uVar7) goto LAB_100112f80;
            uVar24 = uVar24 - 1;
            puVar19 = puVar18;
          } while (uVar24 != 0);
        }
        if (0xb < uVar8) {
          do {
            if ((((*puVar18 == uVar7) || (puVar18[1] == uVar7)) || (puVar18[2] == uVar7)) ||
               (puVar18[3] == uVar7)) goto LAB_100112f80;
            puVar18 = puVar18 + 4;
          } while (puVar18 != puVar20);
        }
      }
      if (bVar16 == 0) {
        lVar12 = ItemStorage::FindItemWithSpell(*(ItemStorage **)(this + 0x8900),uVar7);
        if (lVar12 == 0) {
          if (iVar5 == 5) {
            CastSpell(this,uVar7,0);
          }
        }
        else {
          UseItem(this,*(int *)(lVar12 + 0x20));
        }
      }
      else {
LAB_100112f80:
        CastSpell(this,uVar7,0);
      }
      FUN_10004d0d4(&local_1c0);
    }
  }
  else {
    this_01 = (Unit *)ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,param_1);
    puVar2 = PTR_s_instance_100f7db78;
    if ((this_01 != (Unit *)0x0) && (*(int *)(this_01 + 0xb8) != 3)) {
      DlgTopBar::DisplayTargetName(*(DlgTopBar **)(*(long *)PTR_s_instance_100f7db78 + 0x298));
      uVar8 = (**(code **)(*(long *)this_01 + 0x240))(this_01);
      if ((uVar8 & 1) == 0) {
        iVar5 = (**(code **)(*(long *)this + 0x148))(this,this_01);
        if ((iVar5 == 0) ||
           (uVar8 = Unit::IsBlockedFromTarget((Unit *)this,(LocatableObject *)this_01,1.5),
           (uVar8 & 1) != 0)) {
          uVar8 = (**(code **)(*(long *)this + 0x148))(this,this_01);
          if (((uVar8 & 1) == 0) &&
             ((*(long *)PTR_s_instance_100f7dba0 == 0 ||
              (uVar8 = (**(code **)(**(long **)(*(long *)PTR_s_instance_100f7dba0 + 0x240) + 0xa0))
                                 (), (uVar8 & 1) == 0)))) {
            puVar1 = PTR_s_instance_100f7da70;
            CGameSession::SendChangeTarget(*(CGameSession **)PTR_s_instance_100f7da70,this_01);
            LocatableObject::GetDistanceFrom((LocatableObject *)this_01,(LocatableObject *)this);
            if (((**(uint **)(this_01 + 0x18) ^ 0xffffffff) & 0x40a) == 0) {
              (**(code **)(*(long *)this + 0x2d8))(this,0x8a,500,0);
              iVar5 = (**(code **)(*(long *)this_01 + 0x310))(this_01);
              puVar3 = PTR_s_instance_100f7dbe0;
              if (iVar5 == 0) {
                uVar7 = 0;
              }
              else {
                uVar7 = (uint)(((byte)this_01[0xb8] & 1) == 0);
              }
              uVar22 = *(uint *)(this_01 + 0x630);
              if ((uVar22 & 1) == 0) {
                bVar4 = false;
                uVar21 = 1;
                if (uVar7 != 0) {
                  uVar21 = 2;
                }
                uVar23 = uVar7;
                if ((uVar22 & 4) != 0) {
                  uVar23 = uVar21;
                }
              }
              else {
                bVar4 = (*(uint *)(this_01 + 0xb8) & 2) == 0;
                uVar23 = 1;
                if (uVar7 != 0) {
                  uVar23 = 2;
                }
                uVar21 = uVar7;
                if ((uVar22 & 4) != 0) {
                  uVar21 = uVar23;
                }
                uVar23 = ((*(uint *)(this_01 + 0xb8) & 2) >> 1 ^ 1) + uVar21;
              }
              if ((uVar22 >> 0x15 & 1) == 0) {
                if ((uVar22 & 0x40000) == 0 || uVar7 != 0) {
                  if ((uVar22 >> 0x19 & 1) == 0) {
                    uVar21 = *(uint *)(this_01 + 0x824);
                    if ((uVar21 >> 0x19 & 1) == 0) {
                      if ((uVar21 >> 0x1d & 1) == 0) {
                        if ((int)uVar21 < 0) {
                          plVar9 = *(long **)(*(long *)puVar2 + 0x5a0);
                          if (plVar9 != (long *)0x0) {
                            (**(code **)(*plVar9 + 0x88))(plVar9,1,1);
                          }
                        }
                        else if (((byte)this_01[0x8b0] & 1) == 0) {
                          if (uVar23 < 2) {
                            if (uVar7 == 0) {
                              if (((uVar22 >> 2 & 1) == 0) && (uVar21 >> 0x1e == 0)) {
                                if (bVar4) {
                                  uVar14 = *(ulonglong *)(this_01 + 8);
                                  *(ulonglong *)(*(long *)(*(long *)puVar2 + 0x408) + 0xd8) = uVar14
                                  ;
                                  CGameSession::SendGossipHello(*(CGameSession **)puVar1,uVar14);
                                }
                              }
                              else {
                                lVar12 = ObjectMgr::GetUnit(*(ObjectMgr **)PTR_s_instance_100f7dbe0,
                                                            *(ulonglong *)(this_01 + 8));
                                if (((*(byte *)(lVar12 + 0x631) & 1) == 0) ||
                                   (((byte)this_01[0x827] >> 6 & 1) != 0)) {
                                  iVar5 = IGM::SetVenderGuid(*(IGM **)puVar2,
                                                             *(ulonglong *)(this_01 + 8));
                                }
                                else {
                                  iVar5 = IGM::SetVenderGuid(*(IGM **)puVar2,
                                                             *(ulonglong *)(this_01 + 8));
                                  lVar12 = *(long *)puVar2;
                                  if (*(long *)(lVar12 + 0x380) != 0) {
                                    pUVar13 = (Unit *)ObjectMgr::GetUnit(*(ObjectMgr **)puVar3,
                                                                         *(ulonglong *)
                                                                          (*(long *)(lVar12 + 0x380)
                                                                          + 0xd8));
                                    if (pUVar13 != (Unit *)0x0) {
                                      uVar7 = _rand();
                                      uVar17 = 10;
                                      if ((uVar7 & 1) == 0) {
                                        uVar17 = 1;
                                      }
                                      uVar7 = Unit::GetSoundIDByState(pUVar13,uVar17);
                                      if (0 < (int)uVar7) {
                                        CSoundUtility::PlaySoundItem
                                                  (uVar7,(vector3d *)0x0,0,true,1.0);
                                      }
                                    }
                                    lVar12 = *(long *)puVar2;
                                  }
                                  if ((lVar12 != 0) && (*(long *)(lVar12 + 0x380) != 0)) {
                                    *(undefined1 *)(*(long *)(lVar12 + 0x380) + 0x260) = 1;
                                  }
                                }
                                if (iVar5 != 0) {
                                  CGameSession::SendHelloProfiteer
                                            (*(CGameSession **)puVar1,*(ulonglong *)(this_01 + 8));
                                }
                              }
                            }
                            else {
                              SendGetQuests(this,(Object *)this_01,0);
                            }
                          }
                          else {
                            DlgTopBar::StartMenuInteractive
                                      (*(DlgTopBar **)(*(long *)puVar2 + 0x298));
                          }
                        }
                        else {
                          CGameSession::SendGetBlackMarketGoods(*(CGameSession **)puVar1);
                        }
                      }
                      else {
                        CGameSession::SendGetOutwardInfo(*(CGameSession **)puVar1);
                      }
                    }
                    else {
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
                      local_190 = 0;
                      uStack_1b8 = 0;
                      local_1c0 = (undefined **)0x0;
                      uStack_1a8 = 0;
                      uStack_1b0 = 0;
                      local_1d8 = (void *)0x0;
                      uStack_1d0 = 0;
                      local_1c8 = 0;
                      pHVar15 = this + 0x1d8;
                      if ((char)this[0x1ef] < '\0') {
                        pHVar15 = *(Hero **)pHVar15;
                      }
                      FUN_10001e3dc(local_1f0,pHVar15);
                      GetHtmlString(local_1f0,&local_1d8,0,_DAT_100fe1694);
                      if (local_1d9 < '\0') {
                        operator_delete(local_1f0[0]);
                      }
                      pcVar11 = (char *)CStringManager::GetString(0x6b8);
                      _snprintf((char *)&local_1c0,0x100,pcVar11);
                      this_03 = *(IGM **)puVar2;
                      if ((*(long *)(this_03 + 0x540) != 0) &&
                         (this_04 = *(DlgStoreDeathMsg **)(this_03 + 1000),
                         this_04 != (DlgStoreDeathMsg *)0x0)) {
                        *(undefined4 *)(this_04 + 0x328) = 2;
                        *(undefined1 *)(*(long *)(this_04 + 0x278) + 0x103) = 0;
                        DlgStoreDeathMsg::SetMsg(this_04,(char *)&local_1c0,"");
                        (**(code **)(*(long *)this_04 + 0x88))(this_04,1,1);
                        this_03 = *(IGM **)puVar2;
                      }
                      IGM::SetVenderGuid(this_03,*(ulonglong *)(this_01 + 8));
                      if (*(long *)(*(long *)puVar2 + 0x380) != 0) {
                        SfxUI::PlayNpcInteractiveSound
                                  (*(ulonglong *)(*(long *)(*(long *)puVar2 + 0x380) + 0xd8),true,
                                   500);
                      }
                      if (local_1c8 < 0) {
                        operator_delete(local_1d8);
                      }
                    }
                  }
                  else if (*(DlgAreaMap **)(*(long *)puVar2 + 0x360) != (DlgAreaMap *)0x0) {
                    DlgAreaMap::ShowMapTeleport(*(DlgAreaMap **)(*(long *)puVar2 + 0x360));
                  }
                }
                else if ((*(long *)puVar2 != 0) &&
                        (this_02 = *(DlgPVPSetting **)(*(long *)puVar2 + 0x478),
                        this_02 != (DlgPVPSetting *)0x0)) {
                  DlgPVPSetting::Show(this_02,true);
                }
              }
              else {
                uStack_198 = 0;
                local_1a0 = 0;
                uStack_1a8 = 0;
                uStack_1b0 = 0;
                uStack_1b8 = 0;
                local_190 = CONCAT62(local_190._2_6_,0x806);
                INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
                local_1c0 = &PTR_FUN_100e709f8;
                CClientSession::SendPacket(*(CClientSession **)puVar1,(INetPacket *)&local_1c0);
                FUN_10001c84c(&local_1c0);
              }
              if (*(long *)(this_01 + 0x6f0) != 0) {
                Creature::FaceTowards((Creature *)this_01,(Unit *)this);
              }
            }
            else if (((**(uint **)(this_01 + 0x18) ^ 0xffffffff) & 0x20a) == 0) {
              if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
                DlgTopBar::StartMenuInteractive(*(DlgTopBar **)(*(long *)puVar2 + 0x298));
                return;
              }
              goto LAB_100113298;
            }
          }
        }
        else if ((*(int *)(this + 0x574) != 1) || (*(ulonglong *)(this + 0x748) != param_1)) {
          *(ulonglong *)(this + 0x748) = param_1;
          puVar2 = PTR_s_instance_100f7da70;
          CGameSession::SendChangeTarget(*(CGameSession **)PTR_s_instance_100f7da70,this_01);
          if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
            CGameSession::SendStartAttack(*(CGameSession **)puVar2);
            return;
          }
          goto LAB_100113298;
        }
      }
      else {
        CGameSession::SendChangeTarget(*(CGameSession **)PTR_s_instance_100f7da70,this_01);
        fVar25 = *(float *)(this + 0x7f18);
        LocatableObject::GetDistanceFrom((LocatableObject *)this,(LocatableObject *)this_01);
        if ((float)CONCAT13(extraout_var_01,
                            CONCAT12(extraout_var_00,CONCAT11(extraout_var,extraout_b0))) <
            ABS(fVar25)) {
          if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
            PersonalLoot::Interact(*(ulonglong *)(this_01 + 8));
            return;
          }
          goto LAB_100113298;
        }
      }
    }
  }
LAB_100112818:
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
    return;
  }
LAB_100113298:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

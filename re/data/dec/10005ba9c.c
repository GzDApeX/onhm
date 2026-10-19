// ==== HandleChatMessage @ 10005ba9c ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CGameSession::HandleChatMessage(INetPacket&) */

void __thiscall CGameSession::HandleChatMessage(CGameSession *this,INetPacket *param_1)

{
  bool bVar1;
  undefined8 *****pppppuVar2;
  undefined8 *****pppppuVar3;
  char *****pppppcVar4;
  uint uVar5;
  undefined *puVar6;
  bool bVar7;
  bool bVar8;
  int iVar9;
  int iVar10;
  ulong uVar11;
  CTableCache *pCVar12;
  undefined8 uVar13;
  void *pvVar14;
  undefined8 *****pppppuVar15;
  uint uVar16;
  ulong uVar17;
  long lVar18;
  uint uVar19;
  undefined4 uVar20;
  long lVar21;
  ulong uVar22;
  ulong uVar23;
  ulong uVar24;
  TextParserImpl *unaff_x19;
  TextParserImpl *pTVar25;
  void *unaff_x21;
  void *unaff_x24;
  uint uVar26;
  void *unaff_x25;
  undefined4 uVar27;
  MapInfo aMStack_ee0 [48];
  void *local_eb0;
  char local_e99;
  void *local_e98;
  char local_e81;
  undefined1 auStack_e60 [8];
  int local_e58;
  int local_e54;
  CreatureAppearance aCStack_d1c [4];
  undefined4 local_d18;
  undefined8 ****local_d00;
  undefined8 uStack_cf8;
  ulong local_cf0;
  void *local_ce8;
  undefined1 local_ce0;
  char local_cd1;
  undefined8 ****local_cd0;
  undefined8 local_cc8;
  ulong local_cc0;
  undefined8 ****local_cb8;
  undefined8 local_cb0;
  ulong local_ca8;
  char ****local_ca0;
  undefined8 local_c98;
  ulong local_c90;
  undefined8 ****local_c88;
  undefined8 uStack_c80;
  ulong local_c78;
  undefined1 auStack_c70 [1024];
  undefined8 local_870;
  undefined8 uStack_868;
  undefined8 local_860;
  undefined8 uStack_858;
  undefined8 local_850;
  undefined8 uStack_848;
  undefined8 local_840;
  undefined8 uStack_838;
  undefined8 local_830;
  undefined8 uStack_828;
  undefined8 local_820;
  undefined8 uStack_818;
  undefined8 local_810;
  undefined8 uStack_808;
  undefined8 local_800;
  undefined8 uStack_7f8;
  undefined1 auStack_468 [1024];
  long local_68;
  
  local_68 = *(long *)PTR____stack_chk_guard_100f7c500;
  uStack_c80 = 0;
  local_c88 = (undefined8 *****)0x0;
  local_c78 = 0;
  local_c98 = 0;
  local_ca0 = (char ****)0x0;
  local_c90 = 0;
  local_cb0 = 0;
  local_cb8 = (undefined8 *****)0x0;
  local_ca8 = 0;
  local_cc8 = 0;
  local_cd0 = (undefined8 *****)0x0;
  local_cc0 = 0;
  uVar11 = *(long *)(param_1 + 0x18) + 8;
  if (uVar11 <= *(ulong *)(param_1 + 0x28)) {
    unaff_x19 = *(TextParserImpl **)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar11;
  }
  uVar11 = DlgChatControl::IsPlayerMaskOff((ulonglong)unaff_x19);
  if ((uVar11 & 1) != 0) goto LAB_10005c73c;
  uVar19 = (uint)((ulong)unaff_x19 >> 0x20);
  if (((uVar19 ^ 0xffffffff) & 0x20a) == 0) {
    uVar11 = *(long *)(param_1 + 0x18) + 2;
    if (*(ulong *)(param_1 + 0x28) < uVar11) {
      uVar19 = 0;
      if ((long)local_c78 < 0) goto LAB_10005bbc8;
LAB_10005bb60:
      local_c88 = (undefined8 ****)((ulong)local_c88 & 0xffffffffffffff00);
      local_c78 = local_c78 & 0xffffffffffffff;
    }
    else {
      uVar19 = (uint)*(ushort *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
      *(ulong *)(param_1 + 0x18) = uVar11;
      if (-1 < (long)local_c78) goto LAB_10005bb60;
LAB_10005bbc8:
      *(undefined1 *)local_c88 = 0;
      uStack_c80 = 0;
    }
    if ((uVar19 != 0) &&
       (uVar11 = (ulong)uVar19,
       uVar11 <= (ulong)(*(long *)(param_1 + 0x28) - *(long *)(param_1 + 0x18)))) {
      if ((long)local_c78 < 0) {
        *(undefined1 *)local_c88 = 0;
        uStack_c80 = 0;
      }
      else {
        local_c88 = (undefined8 ****)((ulong)local_c88 & 0xffffffffffffff00);
        local_c78 = local_c78 & 0xffffffffffffff;
      }
      unaff_x21 = operator_new__(uVar11);
      unaff_x24 = (void *)(*(long *)(param_1 + 0x18) + uVar11);
      if (unaff_x24 <= *(void **)(param_1 + 0x28)) {
        _memcpy(unaff_x21,(void *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),uVar11);
        *(void **)(param_1 + 0x18) = unaff_x24;
      }
      std::string::append((char *)&local_c88,(ulong)unaff_x21);
      operator_delete__(unaff_x21);
    }
    if ((int)unaff_x19 == -1) {
      uStack_7f8 = 0;
      local_800 = 0;
      uStack_808 = 0;
      local_810 = 0;
      uStack_818 = 0;
      local_820 = 0;
      uStack_828 = 0;
      local_830 = 0;
      uStack_838 = 0;
      local_840 = 0;
      uStack_848 = 0;
      local_850 = 0;
      uStack_858 = 0;
      local_860 = 0;
      uStack_868 = 0;
      local_870 = 0;
      iVar9 = CDbStringMgr<String_Mail>::GetUtf8String
                        (0x200,&local_870,*(undefined4 *)PTR_m_curLang_100f7d578);
      if (iVar9 != 0) {
        std::string::assign((char *)&local_c88);
      }
    }
  }
  else if (((uVar19 ^ 0xffffffff) & 0x40a) == 0) {
    unaff_x21 = (void *)(ulong)*(uint *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 4;
    CDbStringMgr<String_Creature>::GetUtf8String
              (unaff_x21,auStack_468,*(undefined4 *)PTR_m_curLang_100f7d650);
    std::string::assign((char *)&local_c88);
  }
  pTVar25 = *(TextParserImpl **)PTR_s_instance_100f7db10;
  if (pTVar25 != (TextParserImpl *)0x0) {
    local_cd1 = '\b';
    local_ce8 = (void *)0x656d614e6d6f7266;
    local_ce0 = 0;
    if ((long)local_c78 < 0) {
      FUN_10000f614(&local_d00,local_c88,uStack_c80);
    }
    else {
      uStack_cf8 = uStack_c80;
      local_d00 = local_c88;
      local_cf0 = local_c78;
    }
    TextParserImpl::SetLocalMsg(pTVar25,&local_ce8,&local_d00);
    if ((long)local_cf0 < 0) {
      operator_delete(local_d00);
    }
    if (local_cd1 < '\0') {
      operator_delete(local_ce8);
    }
  }
  lVar21 = *(long *)(param_1 + 0x18);
  uVar11 = lVar21 + 8;
  uVar23 = *(ulong *)(param_1 + 0x28);
  if (uVar11 <= uVar23) {
    lVar18 = *(long *)(param_1 + 0x10);
    pTVar25 = *(TextParserImpl **)(lVar18 + lVar21);
    *(ulong *)(param_1 + 0x18) = uVar11;
    uVar19 = (uint)((ulong)pTVar25 >> 0x20);
    if (((uVar19 ^ 0xffffffff) & 0x20a) == 0) {
      if (uVar23 < lVar21 + 10U) {
        uVar19 = 0;
        if ((long)local_c90 < 0) goto LAB_10005bea4;
LAB_10005bd94:
        local_ca0 = (char ****)((ulong)local_ca0 & 0xffffffffffffff00);
        local_c90 = local_c90 & 0xffffffffffffff;
      }
      else {
        uVar19 = (uint)*(ushort *)(lVar18 + uVar11);
        *(ulong *)(param_1 + 0x18) = lVar21 + 10U;
        if (-1 < (long)local_c90) goto LAB_10005bd94;
LAB_10005bea4:
        *(char *)local_ca0 = '\0';
        local_c98 = 0;
      }
      if ((uVar19 != 0) &&
         (unaff_x21 = (void *)(ulong)uVar19,
         unaff_x21 <= (void *)(*(long *)(param_1 + 0x28) - *(long *)(param_1 + 0x18)))) {
        if ((long)local_c90 < 0) {
          *(char *)local_ca0 = '\0';
          local_c98 = 0;
        }
        else {
          local_ca0 = (char ****)((ulong)local_ca0 & 0xffffffffffffff00);
          local_c90 = local_c90 & 0xffffffffffffff;
        }
        unaff_x24 = operator_new__((ulong)unaff_x21);
        unaff_x25 = (void *)(*(long *)(param_1 + 0x18) + (long)unaff_x21);
        if (unaff_x25 <= *(void **)(param_1 + 0x28)) {
          _memcpy(unaff_x24,(void *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),
                  (size_t)unaff_x21);
          *(void **)(param_1 + 0x18) = unaff_x25;
        }
        std::string::append((char *)&local_ca0,(ulong)unaff_x24);
        operator_delete__(unaff_x24);
      }
      if ((int)pTVar25 == -1) {
        uStack_7f8 = 0;
        local_800 = 0;
        uStack_808 = 0;
        local_810 = 0;
        uStack_818 = 0;
        local_820 = 0;
        uStack_828 = 0;
        local_830 = 0;
        uStack_838 = 0;
        local_840 = 0;
        uStack_848 = 0;
        local_850 = 0;
        uStack_858 = 0;
        local_860 = 0;
        uStack_868 = 0;
        local_870 = 0;
        iVar9 = CDbStringMgr<String_Mail>::GetUtf8String
                          (0x200,&local_870,*(undefined4 *)PTR_m_curLang_100f7d578);
        if (iVar9 != 0) {
          std::string::assign((char *)&local_ca0);
        }
      }
    }
    else if (((uVar19 ^ 0xffffffff) & 0x40a) == 0) {
      if (lVar21 + 0xcU <= uVar23) {
        unaff_x21 = (void *)(ulong)*(uint *)(lVar18 + uVar11);
        *(ulong *)(param_1 + 0x18) = lVar21 + 0xcU;
      }
      CDbStringMgr<String_Creature>::GetUtf8String
                (unaff_x21,auStack_468,*(undefined4 *)PTR_m_curLang_100f7d650);
      std::string::assign((char *)&local_ca0);
    }
  }
  uVar17 = *(ulong *)(param_1 + 0x18);
  uVar11 = uVar17 + 4;
  uVar23 = *(ulong *)(param_1 + 0x28);
  if (uVar11 <= uVar23) {
    unaff_x21 = (void *)(ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar17);
    *(ulong *)(param_1 + 0x18) = uVar11;
    uVar17 = uVar11;
  }
  uVar11 = uVar17 + 2;
  if (uVar23 < uVar11) {
    uVar19 = 0;
    uVar11 = uVar17;
    if ((long)local_ca8 < 0) goto LAB_10005bdf4;
LAB_10005bdcc:
    local_cb8 = (undefined8 ****)((ulong)local_cb8 & 0xffffffffffffff00);
    local_ca8 = local_ca8 & 0xffffffffffffff;
  }
  else {
    uVar19 = (uint)*(ushort *)(*(long *)(param_1 + 0x10) + uVar17);
    *(ulong *)(param_1 + 0x18) = uVar11;
    if (-1 < (long)local_ca8) goto LAB_10005bdcc;
LAB_10005bdf4:
    *(undefined1 *)local_cb8 = 0;
    local_cb0 = 0;
    uVar23 = *(ulong *)(param_1 + 0x28);
    uVar11 = *(ulong *)(param_1 + 0x18);
  }
  if ((uVar19 != 0) && (unaff_x24 = (void *)(ulong)uVar19, unaff_x24 <= (void *)(uVar23 - uVar11)))
  {
    if ((long)local_ca8 < 0) {
      *(undefined1 *)local_cb8 = 0;
      local_cb0 = 0;
    }
    else {
      local_cb8 = (undefined8 ****)((ulong)local_cb8 & 0xffffffffffffff00);
      local_ca8 = local_ca8 & 0xffffffffffffff;
    }
    unaff_x25 = operator_new__((ulong)unaff_x24);
    uVar11 = *(long *)(param_1 + 0x18) + (long)unaff_x24;
    if (uVar11 <= *(ulong *)(param_1 + 0x28)) {
      _memcpy(unaff_x25,(void *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),
              (size_t)unaff_x24);
      *(ulong *)(param_1 + 0x18) = uVar11;
    }
    std::string::append((char *)&local_cb8,(ulong)unaff_x25);
    operator_delete__(unaff_x25);
    uVar23 = *(ulong *)(param_1 + 0x28);
    uVar11 = *(ulong *)(param_1 + 0x18);
  }
  uVar19 = (uint)unaff_x21;
  if ((uVar23 - uVar11 < 4) || (uVar17 = uVar11 + 4, uVar23 < uVar17)) {
    uVar27 = 0;
    uVar17 = uVar11;
    if (pTVar25 == (TextParserImpl *)0x0 && unaff_x19 == (TextParserImpl *)0x0) goto LAB_10005bf84;
LAB_10005bff0:
    if ((pTVar25 == (TextParserImpl *)0x0 && unaff_x19 == (TextParserImpl *)0x0) && (uVar19 == 0xe))
    {
      if (uVar23 - uVar11 == 0x18) {
        uVar17 = uVar11 + 4;
        if (uVar23 < uVar17) {
          bVar8 = uVar23 < uVar17;
          uVar26 = 0;
          uVar22 = uVar17;
          uVar24 = uVar17;
          uVar17 = uVar11;
          uVar16 = 0;
          if (bVar8) goto LAB_10005c1d8;
LAB_10005c024:
          iVar9 = *(int *)(*(long *)(param_1 + 0x10) + uVar17);
          *(ulong *)(param_1 + 0x18) = uVar24;
          uVar11 = (ulong)(iVar9 == 1);
          uVar22 = uVar24 + 4;
          if (uVar23 < uVar22) goto LAB_10005c1e8;
LAB_10005c044:
          uVar16 = (uint)uVar11;
          unaff_x25 = (void *)(ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar24);
          *(ulong *)(param_1 + 0x18) = uVar22;
          uVar11 = uVar22 + 4;
          uVar24 = uVar22;
          uVar22 = uVar11;
          if (uVar23 < uVar11) goto LAB_10005c1f8;
LAB_10005c05c:
          this = (CGameSession *)(ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar24);
          *(ulong *)(param_1 + 0x18) = uVar11;
          uVar22 = uVar11 + 4;
          uVar17 = uVar22;
          uVar24 = uVar11;
          if (uVar23 < uVar22) goto LAB_10005c208;
LAB_10005c074:
          unaff_x24 = (void *)(ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar24);
          *(ulong *)(param_1 + 0x18) = uVar17;
          uVar22 = uVar17 + 4;
          if (uVar23 < uVar22) goto LAB_10005c218;
LAB_10005c08c:
          uVar5 = *(uint *)(*(long *)(param_1 + 0x10) + uVar17);
          uVar23 = (ulong)uVar5;
          *(ulong *)(param_1 + 0x18) = uVar22;
          if ((int)uVar5 < 0x78) {
            if (uVar5 == 0x1e) {
              iVar9 = 0x2117;
            }
            else if (uVar5 == 0x3c) {
              iVar9 = 0x2116;
            }
            else {
LAB_10005c544:
              iVar9 = 0;
            }
          }
          else if (uVar5 == 0x78) {
            iVar9 = 0x2115;
          }
          else if (uVar5 == 0xf0) {
            iVar9 = 0x2113;
          }
          else {
            if (uVar5 != 0xb4) goto LAB_10005c544;
            iVar9 = 0x2114;
          }
        }
        else {
          iVar9 = *(int *)(*(long *)(param_1 + 0x10) + uVar11);
          *(ulong *)(param_1 + 0x18) = uVar17;
          bVar8 = iVar9 == 0x31434257;
          uVar26 = (uint)bVar8;
          uVar22 = uVar11 + 8;
          uVar24 = uVar22;
          uVar16 = (uint)bVar8;
          if (uVar22 <= uVar23) goto LAB_10005c024;
LAB_10005c1d8:
          uVar26 = uVar16;
          uVar24 = uVar17;
          if (uVar22 <= uVar23) goto LAB_10005c044;
LAB_10005c1e8:
          uVar16 = (uint)uVar11;
          uVar11 = uVar22;
          if (uVar22 <= uVar23) goto LAB_10005c05c;
LAB_10005c1f8:
          uVar17 = uVar22;
          uVar11 = uVar24;
          if (uVar22 <= uVar23) goto LAB_10005c074;
LAB_10005c208:
          uVar17 = uVar11;
          if (uVar22 <= uVar23) goto LAB_10005c08c;
LAB_10005c218:
          iVar9 = 0;
        }
        if ((uVar26 & uVar16) != 0) {
          pppppuVar15 = (undefined8 *****)0x0;
          uVar20 = 0xffffffff;
          uVar26 = (int)unaff_x25 - 0xef8;
          if ((uVar26 < 0xd) && ((1 << (ulong)(uVar26 & 0x1f) & 0x1809U) != 0)) {
            pppppuVar15 = (undefined8 *****)0x0;
            iVar10 = (int)uVar23;
            if (iVar10 < 0x78) {
              if ((iVar10 == 0x1e) || (iVar10 == 0x3c)) goto LAB_10005c3ec;
            }
            else if ((iVar10 == 0x78) || ((iVar10 == 0xf0 || (iVar10 == 0xb4)))) {
LAB_10005c3ec:
              iVar10 = CStringManager::TestString(iVar9);
              if (iVar10 != 0) {
                CreatureAppearance::CreatureAppearance(aCStack_d1c);
                FUN_1000459c4(auStack_e60);
                MapInfo::MapInfo(aMStack_ee0);
                _bzero(&local_870,0x400);
                _bzero(auStack_c70,0x400);
                puVar6 = PTR_s_instance_100f7da60;
                pCVar12 = DatabaseMgr::GetTable<CreatureAppearance>
                                    (*(DatabaseMgr **)PTR_s_instance_100f7da60);
                iVar10 = (**(code **)(*(long *)pCVar12 + 0x18))(pCVar12,unaff_x25,aCStack_d1c);
                if (iVar10 != 0) {
                  pCVar12 = DatabaseMgr::GetTable<Zone>(*(DatabaseMgr **)puVar6);
                  iVar10 = (**(code **)(*(long *)pCVar12 + 0x18))(pCVar12,this,auStack_e60);
                  if (iVar10 != 0) {
                    pCVar12 = DatabaseMgr::GetTable<MapInfo>(*(DatabaseMgr **)puVar6);
                    iVar10 = (**(code **)(*(long *)pCVar12 + 0x18))(pCVar12,unaff_x24,aMStack_ee0);
                    if ((((iVar10 != 0) && (local_e54 == (int)unaff_x24)) && (local_e58 == -1)) &&
                       ((iVar10 = CDbStringMgr<String_Creature>::GetUtf8String
                                            (local_d18,&local_870,0x400,
                                             *(undefined4 *)PTR_m_curLang_100f7d650), iVar10 != 0 &&
                        (iVar10 = CDbStringMgr<String_Zones>::GetUtf8String
                                            (this,auStack_c70,0x400,
                                             *(undefined4 *)PTR_m_curLang_100f7d5f0), iVar10 != 0)))
                       ) {
                      uVar13 = CStringManager::GetString(iVar9);
                      FUN_10005cbf8(uVar13,&local_870,auStack_c70,&local_cb8);
                    }
                  }
                }
                if (local_e81 < '\0') {
                  operator_delete(local_e98);
                }
                if (local_e99 < '\0') {
                  operator_delete(local_eb0);
                }
                FUN_1000458e8(auStack_e60);
              }
              goto LAB_10005c694;
            }
          }
          goto LAB_10005c69c;
        }
      }
LAB_10005c694:
      pppppuVar15 = (undefined8 *****)0x0;
      uVar20 = 0xffffffff;
    }
    else {
      if (0xe < uVar19) goto LAB_10005c73c;
      if ((uVar19 == 0xc) || (uVar19 == 5)) {
        uVar17 = uVar11 + 2;
        if (uVar23 < uVar17) {
          uVar22 = 0;
          uVar17 = uVar11;
        }
        else {
          uVar22 = (ulong)*(ushort *)(*(long *)(param_1 + 0x10) + uVar11);
          *(ulong *)(param_1 + 0x18) = uVar17;
        }
        if ((long)local_cc0 < 0) {
          *(undefined1 *)local_cd0 = 0;
          local_cc8 = 0;
          uVar17 = *(ulong *)(param_1 + 0x18);
          uVar23 = *(ulong *)(param_1 + 0x28);
        }
        else {
          local_cd0 = (undefined8 ****)((ulong)local_cd0 & 0xffffffffffffff00);
          local_cc0 = local_cc0 & 0xffffffffffffff;
        }
        if (((int)uVar22 != 0) && (uVar22 <= uVar23 - uVar17)) {
          if ((long)local_cc0 < 0) {
            *(undefined1 *)local_cd0 = 0;
            local_cc8 = 0;
          }
          else {
            local_cd0 = (undefined8 ****)((ulong)local_cd0 & 0xffffffffffffff00);
            local_cc0 = local_cc0 & 0xffffffffffffff;
          }
          pvVar14 = operator_new__(uVar22);
          uVar11 = *(long *)(param_1 + 0x18) + uVar22;
          if (uVar11 <= *(ulong *)(param_1 + 0x28)) {
            _memcpy(pvVar14,(void *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),uVar22);
            *(ulong *)(param_1 + 0x18) = uVar11;
          }
          std::string::append((char *)&local_cd0,(ulong)pvVar14);
          operator_delete__(pvVar14);
          uVar17 = *(ulong *)(param_1 + 0x18);
          uVar23 = *(ulong *)(param_1 + 0x28);
        }
        pppppuVar15 = (undefined8 *****)local_cd0;
        if (-1 < (long)local_cc0) {
          pppppuVar15 = &local_cd0;
        }
        uVar11 = uVar17 + 4;
        if (uVar23 < uVar11) {
          uVar20 = 0xffffffff;
          uVar11 = uVar17;
        }
        else {
          uVar20 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar17);
          *(ulong *)(param_1 + 0x18) = uVar11;
        }
      }
      else {
        pppppuVar15 = (undefined8 *****)0x0;
        uVar20 = 0xffffffff;
      }
      if ((uVar19 == 6) && (uVar11 + 4 <= uVar23)) {
        uVar20 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar11);
        *(ulong *)(param_1 + 0x18) = uVar11 + 4;
      }
    }
  }
  else {
    uVar27 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar11);
    *(ulong *)(param_1 + 0x18) = uVar17;
    uVar11 = uVar17;
    if (pTVar25 != (TextParserImpl *)0x0 || unaff_x19 != (TextParserImpl *)0x0) goto LAB_10005bff0;
LAB_10005bf84:
    uVar11 = uVar17;
    if (uVar19 != 9) goto LAB_10005bff0;
    if (uVar23 - uVar17 != 0x10) goto LAB_10005c694;
    uVar11 = uVar17 + 4;
    if (uVar23 < uVar11) {
      bVar1 = uVar23 < uVar11;
      bVar8 = false;
      uVar22 = uVar11;
      uVar24 = uVar11;
      uVar11 = uVar17;
      bVar7 = false;
      if (bVar1) goto LAB_10005c114;
LAB_10005bfb4:
      bVar8 = bVar7;
      iVar9 = *(int *)(*(long *)(param_1 + 0x10) + uVar11);
      *(ulong *)(param_1 + 0x18) = uVar24;
      uVar17 = (ulong)(iVar9 != 1);
      uVar22 = uVar24 + 4;
      if (uVar23 < uVar22) goto LAB_10005c124;
LAB_10005bfd4:
      uVar26 = (uint)uVar17;
      unaff_x24 = (void *)(ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar24);
      *(ulong *)(param_1 + 0x18) = uVar22;
      uVar11 = uVar22 + 4;
      uVar24 = uVar22;
    }
    else {
      iVar9 = *(int *)(*(long *)(param_1 + 0x10) + uVar17);
      *(ulong *)(param_1 + 0x18) = uVar11;
      bVar8 = iVar9 != 0x314e544d;
      uVar22 = uVar17 + 8;
      uVar24 = uVar22;
      bVar7 = bVar8;
      if (uVar22 <= uVar23) goto LAB_10005bfb4;
LAB_10005c114:
      uVar24 = uVar11;
      if (uVar22 <= uVar23) goto LAB_10005bfd4;
LAB_10005c124:
      uVar26 = (uint)uVar17;
      uVar11 = uVar22;
    }
    if (uVar11 <= uVar23) {
      unaff_x25 = (void *)(ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar24);
      *(ulong *)(param_1 + 0x18) = uVar11;
    }
    pppppuVar15 = (undefined8 *****)0x0;
    uVar20 = 0xffffffff;
    if ((!bVar8 && (uVar26 & 1) == 0) && (uVar26 = (uint)unaff_x25, uVar26 < 0x93a81)) {
      iVar9 = (int)unaff_x24;
      if (iVar9 - 0x2111U < 2) {
        if (uVar26 != 0) goto LAB_10005c3d4;
        if (iVar9 == 0x2112) {
          unaff_x25 = (void *)0x0;
          *(undefined2 *)(this + 0x5c8) = 0x100;
        }
        else {
          unaff_x25 = (void *)0x0;
        }
      }
      else if (iVar9 == 0x2110) {
        if (uVar26 == 0) goto LAB_10005c3d4;
      }
      else {
        if ((iVar9 != 0x210f) || (uVar26 == 0)) {
LAB_10005c3d4:
          pppppuVar15 = (undefined8 *****)0x0;
          goto LAB_10005c69c;
        }
        uVar16 = (uint)(((ulong)unaff_x25 & 0xffffffff) / 0x3c);
        if (uVar26 + uVar16 * -0x3c != 0) {
          uVar16 = (int)(((ulong)unaff_x25 & 0xffffffff) / 0x3c) + 1;
        }
        unaff_x25 = (void *)(ulong)uVar16;
      }
      iVar10 = CStringManager::TestString(iVar9);
      if (iVar10 != 0) {
        _snprintf((char *)&local_870,0x10,"%u");
        uVar13 = CStringManager::GetString(iVar9);
        iVar9 = FUN_10005c9f0(unaff_x24,unaff_x25,uVar13,&local_870,&local_cb8);
        if ((iVar9 != 0) &&
           (lVar21 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0), lVar21 != 0)) {
          pppppuVar15 = (undefined8 *****)local_cb8;
          if (-1 < (long)local_ca8) {
            pppppuVar15 = &local_cb8;
          }
          Hero::ReportError(pppppuVar15,ram0x000100fdb7f8,1,5000);
        }
      }
      goto LAB_10005c694;
    }
  }
LAB_10005c69c:
  puVar6 = PTR_s_instance_100f7db78;
  if (*(long *)PTR_s_instance_100f7db78 != 0) {
    pppppuVar2 = (undefined8 *****)local_c88;
    if (-1 < (long)local_c78) {
      pppppuVar2 = &local_c88;
    }
    pppppcVar4 = (char *****)local_ca0;
    if (-1 < (long)local_c90) {
      pppppcVar4 = &local_ca0;
    }
    pppppuVar3 = (undefined8 *****)local_cb8;
    if (-1 < (long)local_ca8) {
      pppppuVar3 = &local_cb8;
    }
    IGM::ReceiveMsg(*(long *)PTR_s_instance_100f7db78,unaff_x21,unaff_x19,pppppuVar2,pTVar25,
                    pppppcVar4,pppppuVar3,pppppuVar15,CONCAT44(uVar27,uVar20));
  }
  if (uVar19 == 2) {
    pppppcVar4 = (char *****)local_ca0;
    if (-1 < (long)local_c90) {
      pppppcVar4 = &local_ca0;
    }
    if (unaff_x19 != *(TextParserImpl **)(*(long *)PTR_s_instance_100f7dbe0 + 0x88)) {
      pTVar25 = unaff_x19;
    }
    DlgChatExpand::SetLastWhisper
              (*(DlgChatExpand **)(*(long *)puVar6 + 0x538),(ulonglong)pTVar25,(char *)pppppcVar4);
  }
LAB_10005c73c:
  if ((long)local_cc0 < 0) {
    operator_delete(local_cd0);
  }
  if ((long)local_ca8 < 0) {
    operator_delete(local_cb8);
  }
  if ((long)local_c90 < 0) {
    operator_delete(local_ca0);
  }
  if ((long)local_c78 < 0) {
    operator_delete(local_c88);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_68) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}

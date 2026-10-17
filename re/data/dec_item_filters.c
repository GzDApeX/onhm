// ==== _GetReqLevelString @ 10011da94 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Item::_GetReqLevelString(std::string&) */

void __thiscall Item::_GetReqLevelString(Item *this,string *param_1)

{
  undefined8 ****ppppuVar1;
  int iVar2;
  CTableCache *pCVar3;
  long lVar4;
  char *pcVar5;
  uint uVar6;
  undefined8 ***local_170;
  undefined8 uStack_168;
  long local_160;
  void *local_158;
  undefined8 uStack_150;
  long local_148;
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
  undefined8 local_60;
  undefined8 uStack_58;
  undefined8 uStack_50;
  undefined8 uStack_48;
  long local_38;
  
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  pCVar3 = DatabaseMgr::GetTable<ItemPrototype>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
  iVar2 = (**(code **)(*(long *)pCVar3 + 0x18))(pCVar3,*(undefined4 *)(this + 0x24),&_s_itemProto);
  if (iVar2 != 0) {
    uVar6 = DAT_100fd5a00;
    if (DAT_100fd5a00 == 0) {
      if (2 < *(int *)(this + 0x2c) - 2U) goto LAB_10011dc78;
      uVar6 = 1;
    }
    uStack_58 = 0;
    local_60 = 0;
    uStack_48 = 0;
    uStack_50 = 0;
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
    local_158 = (void *)0x0;
    uStack_150 = 0;
    local_148 = 0;
    local_170 = (undefined8 ****)0x0;
    uStack_168 = 0;
    local_160 = 0;
    lVar4 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    if (*(uint *)(*(long *)(lVar4 + 0x18) + 0xc) < uVar6) {
      CStringManager::GetString(0x123);
      std::string::assign((char *)&local_158);
      std::string::append((char *)&local_158);
      GetHtmlString(&local_158,&local_170,1,DAT_100fe1814);
      ppppuVar1 = (undefined8 ****)local_170;
      if (-1 < local_160) {
        ppppuVar1 = &local_170;
      }
      std::string::append((char *)param_1,(ulong)ppppuVar1);
      pcVar5 = (char *)CStringManager::GetString(0x124);
      _sprintf((char *)&local_140,pcVar5);
      std::string::assign((char *)&local_158);
      GetHtmlString(&local_158,&local_170,0,ram0x000100fe17e0);
    }
    else {
      pcVar5 = (char *)CStringManager::GetString(0x122);
      _sprintf((char *)&local_140,pcVar5);
      std::string::assign((char *)&local_158);
      GetHtmlString(&local_158,&local_170,1,DAT_100fe1814);
    }
    ppppuVar1 = (undefined8 ****)local_170;
    if (-1 < local_160) {
      ppppuVar1 = &local_170;
    }
    std::string::append((char *)param_1,(ulong)ppppuVar1);
    if (local_160 < 0) {
      operator_delete(local_170);
    }
    if (local_148 < 0) {
      operator_delete(local_158);
    }
  }
LAB_10011dc78:
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_38) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ==== _GetAllowableClassString @ 10011dd00 ====

/* Item::_GetAllowableClassString(std::string&) */

void __thiscall Item::_GetAllowableClassString(Item *this,string *param_1)

{
  ulong uVar1;
  ulong uVar2;
  undefined4 *puVar3;
  uint uVar4;
  uint uVar5;
  undefined8 ***pppuVar6;
  undefined *puVar7;
  uint uVar8;
  int iVar9;
  CTableCache *pCVar10;
  long lVar11;
  char *pcVar12;
  size_t sVar13;
  undefined1 **ppuVar14;
  undefined1 *local_90;
  ulong local_88;
  undefined8 local_80;
  undefined8 **local_78;
  undefined8 uStack_70;
  long local_68;
  
  ppuVar14 = &local_90;
  pCVar10 = DatabaseMgr::GetTable<ItemPrototype>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
  iVar9 = (**(code **)(*(long *)pCVar10 + 0x18))(pCVar10,*(undefined4 *)(this + 0x24),&_s_itemProto)
  ;
  uVar8 = DAT_100fd59f4;
  puVar7 = PTR_s_instance_100f7dbe0;
  if ((iVar9 != 0) && (DAT_100fd59f4 != 0)) {
    local_78 = (undefined8 ***)0x0;
    uStack_70 = 0;
    local_68 = 0;
    lVar11 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    uVar4 = *(uint *)(*(long *)(lVar11 + 0x18) + 0x84);
    lVar11 = ObjectMgr::GetHero(*(ObjectMgr **)puVar7);
    uVar5 = *(uint *)(*(long *)(lVar11 + 0x18) + 0x84);
    pcVar12 = (char *)CStringManager::GetString(0x35);
    sVar13 = _strlen(pcVar12);
    if (0x7ffffffffffffff6 < sVar13) {
                    /* WARNING: Subroutine does not return */
      FUN_100009bf0();
    }
    if (sVar13 < 0x17) {
      local_80 = CONCAT17((char)sVar13,(undefined7)local_80);
    }
    else {
      uVar1 = (sVar13 & 0x7ffffffffffffff8) + 8;
      uVar2 = 0x19;
      if (uVar1 != 0x18) {
        uVar2 = uVar1;
      }
      ppuVar14 = operator_new(uVar2);
      local_80 = uVar2 | 0x8000000000000000;
      local_90 = (undefined1 *)ppuVar14;
      local_88 = sVar13;
    }
    _memmove(ppuVar14,pcVar12,sVar13);
    *(undefined1 *)((long)ppuVar14 + sVar13) = 0;
    GetHtmlString(&local_90,&local_78,1,DAT_100fe1814);
    if ((long)local_80 < 0) {
      operator_delete(local_90);
    }
    pppuVar6 = (undefined8 ***)local_78;
    if (-1 < local_68) {
      pppuVar6 = &local_78;
    }
    std::string::append((char *)param_1,(ulong)pppuVar6);
    local_90 = (undefined1 *)0x0;
    local_88 = 0;
    local_80 = 0;
    std::string::assign((char *)&local_90);
    if ((DAT_100fd59f4 >> 1 & 1) != 0) {
      CStringManager::GetString(0x2e);
      std::string::append((char *)&local_90);
    }
    if ((DAT_100fd59f4 >> 2 & 1) != 0) {
      uVar1 = local_88;
      if (-1 < (long)local_80) {
        uVar1 = local_80 >> 0x38;
      }
      if (uVar1 != 0) {
        std::string::append((char *)&local_90);
      }
      CStringManager::GetString(0x2f);
      std::string::append((char *)&local_90);
    }
    if ((DAT_100fd59f4 >> 3 & 1) != 0) {
      uVar1 = local_88;
      if (-1 < (long)local_80) {
        uVar1 = local_80 >> 0x38;
      }
      if (uVar1 != 0) {
        std::string::append((char *)&local_90);
      }
      CStringManager::GetString(0x32);
      std::string::append((char *)&local_90);
    }
    if ((DAT_100fd59f4 >> 4 & 1) != 0) {
      uVar1 = local_88;
      if (-1 < (long)local_80) {
        uVar1 = local_80 >> 0x38;
      }
      if (uVar1 != 0) {
        std::string::append((char *)&local_90);
      }
      CStringManager::GetString(0x33);
      std::string::append((char *)&local_90);
    }
    puVar3 = &DAT_100fe181c;
    if ((1 << (ulong)(uVar4 & 0x1f) & uVar8) != 1 << (ulong)(uVar5 & 0x1f)) {
      puVar3 = (undefined4 *)((long)&DAT_100fe17df + 1);
    }
    GetHtmlString(&local_90,&local_78,1,*puVar3);
    pppuVar6 = (undefined8 ***)local_78;
    if (-1 < local_68) {
      pppuVar6 = &local_78;
    }
    std::string::append((char *)param_1,(ulong)pppuVar6);
    if ((long)local_80 < 0) {
      operator_delete(local_90);
    }
    if (local_68 < 0) {
      operator_delete(local_78);
    }
  }
  return;
}



// ==== GetDesc @ 10011e274 ====

/* WARNING: Removing unreachable block (ram,0x00010011ead8) */
/* WARNING: Removing unreachable block (ram,0x00010011e7e4) */
/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Item::GetDesc(std::string&, gameswf::character*, bool) */

void __thiscall Item::GetDesc(Item *this,string *param_1,character *param_2,bool param_3)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined8 *******pppppppuVar3;
  ulong uVar4;
  uint uVar5;
  bool bVar6;
  byte bVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  Item *this_00;
  CTableCache *pCVar11;
  char *******pppppppcVar12;
  char *******pppppppcVar13;
  char *pcVar14;
  size_t sVar15;
  Item *pIVar16;
  CTableCache *pCVar17;
  undefined8 uVar18;
  ItemPrototype *pIVar19;
  string *psVar20;
  uint uVar21;
  char *******pppppppcVar22;
  uint uVar23;
  ulong uVar24;
  char *******pppppppcVar25;
  char *******pppppppcVar26;
  long lVar27;
  undefined4 *puVar28;
  ulong uVar29;
  uint uVar30;
  undefined1 auVar31 [16];
  int local_1c34;
  char *******local_1c30 [2];
  char local_1c19;
  SpellPrototype aSStack_1c18 [16];
  void *local_1c08;
  char local_1bf1;
  undefined4 local_1bec;
  int local_1be8;
  undefined4 local_1be4;
  void *local_1bd8;
  char local_1bc1;
  void *local_1ac8;
  undefined8 uStack_1ac0;
  long local_1ab8;
  undefined8 *******local_1ab0;
  undefined8 uStack_1aa8;
  long local_1aa0;
  undefined8 *******local_1a98;
  undefined8 local_1a90;
  long lStack_1a88;
  void *local_1a80;
  undefined8 local_1a78;
  long local_1a70;
  undefined8 *******local_1a68;
  undefined8 local_1a60;
  long lStack_1a58;
  char *******local_1a50;
  char *******local_1a48;
  ulong local_1a40;
  char *******local_1a38;
  char *******local_1a30;
  ulong local_1a28;
  ItemPrototype aIStack_1a20 [4];
  uint local_1a1c;
  uint local_1a18;
  uint local_19f4;
  int local_19ec;
  uint local_19e0;
  int local_19d4;
  int local_19d0;
  int local_19c4;
  int local_19c0;
  uint local_19b0 [22];
  uint local_1958;
  float local_1950;
  int local_194c;
  int local_1948;
  undefined4 local_1944;
  int local_1938;
  int local_1920;
  uint local_1908;
  undefined4 local_1904;
  int local_18f4;
  int local_18dc;
  void *local_1898;
  char local_1881;
  void *local_1870;
  char local_1859;
  void *local_1830;
  char local_1819;
  void *local_1808;
  char local_17f1;
  void *local_17f0;
  void *local_17e8;
  char *******local_17b0;
  size_t local_17a8;
  undefined8 local_17a0;
  undefined8 local_1730;
  undefined8 uStack_1728;
  undefined8 uStack_1720;
  undefined8 uStack_1718;
  undefined8 local_1710;
  undefined8 uStack_1708;
  undefined8 uStack_1700;
  undefined8 uStack_16f8;
  undefined8 local_16f0;
  undefined8 uStack_16e8;
  undefined8 uStack_16e0;
  undefined8 uStack_16d8;
  undefined8 local_16d0;
  undefined8 uStack_16c8;
  undefined8 uStack_16c0;
  undefined8 uStack_16b8;
  char acStack_16b0 [256];
  char *******local_15b0 [2];
  char local_1599;
  char *******local_11b0;
  size_t local_11a8;
  undefined8 local_11a0;
  undefined8 local_1b0;
  undefined8 uStack_1a8;
  undefined8 local_1a0;
  undefined8 uStack_198;
  undefined8 local_190;
  undefined8 uStack_188;
  undefined8 local_180;
  undefined8 uStack_178;
  undefined8 local_170;
  undefined8 uStack_168;
  undefined8 local_160;
  undefined8 uStack_158;
  undefined8 local_150;
  undefined8 uStack_148;
  undefined8 local_140;
  undefined8 uStack_138;
  undefined8 local_130;
  undefined8 uStack_128;
  undefined8 local_120;
  undefined8 uStack_118;
  undefined8 local_110;
  undefined8 uStack_108;
  undefined8 local_100;
  undefined8 uStack_f8;
  undefined8 local_f0;
  undefined8 uStack_e8;
  undefined8 local_e0;
  undefined8 uStack_d8;
  undefined8 local_d0;
  undefined8 uStack_c8;
  undefined8 local_c0;
  undefined8 uStack_b8;
  long local_a8;
  
  uVar21 = (uint)param_3;
  auVar31 = (*(code *)PTR____chkstk_darwin_100f7c490)();
  psVar20 = auVar31._8_8_;
  this_00 = auVar31._0_8_;
  local_a8 = *(long *)PTR____stack_chk_guard_100f7c500;
  if ((char)psVar20[0x17] < '\0') {
    **(undefined1 **)psVar20 = 0;
    *(undefined8 *)(psVar20 + 8) = 0;
  }
  else {
    *psVar20 = (string)0x0;
    psVar20[0x17] = (string)0x0;
  }
  std::string::assign((char *)psVar20);
  pCVar11 = DatabaseMgr::GetTable<ItemPrototype>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
  iVar8 = (**(code **)(*(long *)pCVar11 + 0x18))
                    (pCVar11,*(undefined4 *)(this_00 + 0x24),&_s_itemProto);
  ItemPrototype::ItemPrototype(aIStack_1a20);
  if (iVar8 == 0) goto LAB_10011ffa4;
  FUN_1000548d8(aIStack_1a20,&_s_itemProto);
  lVar27 = 0;
  local_1a30 = (char *******)0x0;
  local_1a28 = 0;
  local_1a40 = 0;
  local_1a38 = (char *******)&local_1a30;
  local_1a48 = (char *******)0x0;
  local_1a50 = (char *******)&local_1a48;
  do {
    uVar23 = local_19b0[lVar27 * 2 + 1];
    if (0 < (int)uVar23) {
      uVar5 = local_19b0[lVar27 * 2];
      pppppppcVar22 = (char *******)&local_1a48;
      pppppppcVar26 = local_1a48;
      pppppppcVar25 = (char *******)&local_1a30;
      pppppppcVar13 = local_1a30;
      if (uVar5 < 0xf && (1 << (ulong)(uVar5 & 0x1f) & 0x7bfaU) != 0) {
        while (pppppppcVar22 = pppppppcVar25, pppppppcVar13 != (char *******)0x0) {
          while (pppppppcVar12 = pppppppcVar13, *(uint *)((long)pppppppcVar12 + 0x1c) <= uVar5) {
            if (uVar5 <= *(uint *)((long)pppppppcVar12 + 0x1c)) goto LAB_10011e3ac;
            pppppppcVar13 = (char *******)pppppppcVar12[1];
            if ((char *******)pppppppcVar12[1] == (char *******)0x0) {
              pppppppcVar25 = pppppppcVar12 + 1;
              pppppppcVar22 = pppppppcVar12;
              goto LAB_10011e42c;
            }
          }
          pppppppcVar25 = pppppppcVar12;
          pppppppcVar13 = (char *******)*pppppppcVar12;
        }
LAB_10011e42c:
        pppppppcVar12 = operator_new(0x28);
        *(uint *)((long)pppppppcVar12 + 0x1c) = uVar5;
        *(undefined4 *)(pppppppcVar12 + 4) = 0;
        *pppppppcVar12 = (char ******)0x0;
        pppppppcVar12[1] = (char ******)0x0;
        pppppppcVar12[2] = (char ******)pppppppcVar22;
        *pppppppcVar25 = (char ******)pppppppcVar12;
        if ((char *******)*local_1a38 != (char *******)0x0) {
          local_1a38 = (char *******)*local_1a38;
        }
        FUN_10000b484(local_1a30,pppppppcVar12);
        local_1a28 = local_1a28 + 1;
      }
      else {
        while (pppppppcVar25 = pppppppcVar22, pppppppcVar26 != (char *******)0x0) {
          while (pppppppcVar12 = pppppppcVar26, *(uint *)((long)pppppppcVar12 + 0x1c) <= uVar5) {
            if (uVar5 <= *(uint *)((long)pppppppcVar12 + 0x1c)) goto LAB_10011e3ac;
            pppppppcVar26 = (char *******)pppppppcVar12[1];
            if ((char *******)pppppppcVar12[1] == (char *******)0x0) {
              pppppppcVar22 = pppppppcVar12 + 1;
              pppppppcVar25 = pppppppcVar12;
              goto LAB_10011e4a0;
            }
          }
          pppppppcVar22 = pppppppcVar12;
          pppppppcVar26 = (char *******)*pppppppcVar12;
        }
LAB_10011e4a0:
        pppppppcVar12 = operator_new(0x28);
        *(uint *)((long)pppppppcVar12 + 0x1c) = uVar5;
        *(undefined4 *)(pppppppcVar12 + 4) = 0;
        *pppppppcVar12 = (char ******)0x0;
        pppppppcVar12[1] = (char ******)0x0;
        pppppppcVar12[2] = (char ******)pppppppcVar25;
        *pppppppcVar22 = (char ******)pppppppcVar12;
        if ((char *******)*local_1a50 != (char *******)0x0) {
          local_1a50 = (char *******)*local_1a50;
        }
        FUN_10000b484(local_1a48,pppppppcVar12);
        local_1a40 = local_1a40 + 1;
      }
LAB_10011e3ac:
      *(uint *)(pppppppcVar12 + 4) = uVar23;
    }
    lVar27 = lVar27 + 1;
  } while (lVar27 != 9);
  uVar23 = *(uint *)(this_00 + 0x58);
  if (0 < (int)uVar23) {
    uVar29 = 0;
    do {
      pIVar16 = this_00 + uVar29 * 8 + 0x5c;
      if (local_1a28 != 0) {
        uVar24 = 0;
        do {
          if (local_1a30 != (char *******)0x0) {
            pppppppcVar25 = local_1a30;
            do {
              while (*(uint *)((long)pppppppcVar25 + 0x1c) <= *(uint *)pIVar16) {
                if (*(uint *)pIVar16 <= *(uint *)((long)pppppppcVar25 + 0x1c)) {
                  if ((char ********)pppppppcVar25 != &local_1a30) {
                    *(uint *)(pppppppcVar25 + 4) =
                         *(int *)(pppppppcVar25 + 4) + *(uint *)(pIVar16 + 4);
                    bVar6 = true;
                    goto joined_r0x00010011e628;
                  }
                  goto LAB_10011e568;
                }
                pppppppcVar25 = (char *******)pppppppcVar25[1];
                if (pppppppcVar25 == (char *******)0x0) goto LAB_10011e568;
              }
              pppppppcVar25 = (char *******)*pppppppcVar25;
            } while (pppppppcVar25 != (char *******)0x0);
          }
LAB_10011e568:
          uVar24 = (ulong)((int)uVar24 + 1);
        } while (uVar24 < local_1a28);
      }
      bVar6 = false;
joined_r0x00010011e628:
      if (local_1a40 != 0) {
        uVar24 = 0;
        do {
          if (local_1a48 != (char *******)0x0) {
            pppppppcVar25 = local_1a48;
            do {
              while (*(uint *)((long)pppppppcVar25 + 0x1c) <= *(uint *)pIVar16) {
                if (*(uint *)pIVar16 <= *(uint *)((long)pppppppcVar25 + 0x1c)) {
                  if ((char ********)pppppppcVar25 != &local_1a48) {
                    *(uint *)(pppppppcVar25 + 4) =
                         *(int *)(pppppppcVar25 + 4) + *(uint *)(pIVar16 + 4);
                    goto LAB_10011e53c;
                  }
                  goto LAB_10011e5cc;
                }
                pppppppcVar25 = (char *******)pppppppcVar25[1];
                if (pppppppcVar25 == (char *******)0x0) goto LAB_10011e5cc;
              }
              pppppppcVar25 = (char *******)*pppppppcVar25;
            } while (pppppppcVar25 != (char *******)0x0);
          }
LAB_10011e5cc:
          uVar24 = (ulong)((int)uVar24 + 1);
        } while (uVar24 < local_1a40);
      }
      if (!bVar6) {
        uVar5 = *(uint *)pIVar16;
        if (uVar5 < 0xf && (1 << (ulong)(uVar5 & 0x1f) & 0x7bfaU) != 0) {
          uVar30 = *(uint *)(pIVar16 + 4);
          pppppppcVar25 = (char *******)&local_1a30;
          pppppppcVar22 = local_1a30;
          while (pppppppcVar26 = pppppppcVar25, pppppppcVar22 != (char *******)0x0) {
            while (pppppppcVar13 = pppppppcVar22, *(uint *)((long)pppppppcVar13 + 0x1c) <= uVar5) {
              if (uVar5 <= *(uint *)((long)pppppppcVar13 + 0x1c)) goto LAB_10011e534;
              pppppppcVar22 = (char *******)pppppppcVar13[1];
              if ((char *******)pppppppcVar13[1] == (char *******)0x0) {
                pppppppcVar25 = pppppppcVar13 + 1;
                pppppppcVar26 = pppppppcVar13;
                goto LAB_10011e694;
              }
            }
            pppppppcVar25 = pppppppcVar13;
            pppppppcVar22 = (char *******)*pppppppcVar13;
          }
LAB_10011e694:
          pppppppcVar13 = operator_new(0x28);
          *(uint *)((long)pppppppcVar13 + 0x1c) = uVar5;
          *(undefined4 *)(pppppppcVar13 + 4) = 0;
          *pppppppcVar13 = (char ******)0x0;
          pppppppcVar13[1] = (char ******)0x0;
          pppppppcVar13[2] = (char ******)pppppppcVar26;
          *pppppppcVar25 = (char ******)pppppppcVar13;
          if ((char *******)*local_1a38 != (char *******)0x0) {
            local_1a38 = (char *******)*local_1a38;
          }
          FUN_10000b484(local_1a30,pppppppcVar13);
          local_1a28 = local_1a28 + 1;
        }
        else {
          uVar30 = *(uint *)(pIVar16 + 4);
          pppppppcVar25 = (char *******)&local_1a48;
          pppppppcVar22 = local_1a48;
          while (pppppppcVar26 = pppppppcVar25, pppppppcVar22 != (char *******)0x0) {
            while (pppppppcVar13 = pppppppcVar22, *(uint *)((long)pppppppcVar13 + 0x1c) <= uVar5) {
              if (uVar5 <= *(uint *)((long)pppppppcVar13 + 0x1c)) goto LAB_10011e534;
              pppppppcVar22 = (char *******)pppppppcVar13[1];
              if ((char *******)pppppppcVar13[1] == (char *******)0x0) {
                pppppppcVar25 = pppppppcVar13 + 1;
                pppppppcVar26 = pppppppcVar13;
                goto LAB_10011e720;
              }
            }
            pppppppcVar25 = pppppppcVar13;
            pppppppcVar22 = (char *******)*pppppppcVar13;
          }
LAB_10011e720:
          pppppppcVar13 = operator_new(0x28);
          *(uint *)((long)pppppppcVar13 + 0x1c) = uVar5;
          *(undefined4 *)(pppppppcVar13 + 4) = 0;
          *pppppppcVar13 = (char ******)0x0;
          pppppppcVar13[1] = (char ******)0x0;
          pppppppcVar13[2] = (char ******)pppppppcVar26;
          *pppppppcVar25 = (char ******)pppppppcVar13;
          if ((char *******)*local_1a50 != (char *******)0x0) {
            local_1a50 = (char *******)*local_1a50;
          }
          FUN_10000b484(local_1a48,pppppppcVar13);
          local_1a40 = local_1a40 + 1;
        }
LAB_10011e534:
        *(uint *)(pppppppcVar13 + 4) = uVar30;
      }
LAB_10011e53c:
      uVar29 = uVar29 + 1;
    } while (uVar29 != uVar23);
  }
  local_1a90 = 0;
  lStack_1a88 = 0;
  local_1ab0 = (undefined8 *******)0x0;
  uStack_1aa8 = 0;
  local_1aa0 = 0;
  local_1a98 = (undefined8 *******)0x0;
  if ((char)psVar20[0x17] < '\0') {
    **(undefined1 **)psVar20 = 0;
    *(undefined8 *)(psVar20 + 8) = 0;
  }
  else {
    *psVar20 = (string)0x0;
    psVar20[0x17] = (string)0x0;
  }
  local_1a68 = (undefined8 *******)0x0;
  lStack_1a58 = 0;
  local_1a60 = 0;
  local_1a80 = (void *)0x0;
  local_1a70 = 0;
  local_1a78 = 0;
  uStack_b8 = 0;
  local_c0 = 0;
  uStack_c8 = 0;
  local_d0 = 0;
  uStack_d8 = 0;
  local_e0 = 0;
  uStack_e8 = 0;
  local_f0 = 0;
  uStack_f8 = 0;
  local_100 = 0;
  uStack_108 = 0;
  local_110 = 0;
  uStack_118 = 0;
  local_120 = 0;
  uStack_128 = 0;
  local_130 = 0;
  uStack_138 = 0;
  local_140 = 0;
  uStack_148 = 0;
  local_150 = 0;
  uStack_158 = 0;
  local_160 = 0;
  uStack_168 = 0;
  local_170 = 0;
  uStack_178 = 0;
  local_180 = 0;
  uStack_188 = 0;
  local_190 = 0;
  uStack_198 = 0;
  local_1a0 = 0;
  uStack_1a8 = 0;
  local_1b0 = 0;
  uVar29 = *(ulong *)PTR_s_instance_100f7db58;
  if (*(int *)(this_00 + 0x2c) - 2U < 3) {
    puVar28 = (undefined4 *)0x7ffffffffffffff6;
    if (local_19c0 == 0) {
      if (local_19c4 != 0) {
        pcVar14 = (char *)CStringManager::GetString(0x61d);
        sVar15 = _strlen(pcVar14);
        if (0x7ffffffffffffff6 < sVar15) {
                    /* WARNING: Subroutine does not return */
          FUN_100009bf0();
        }
        if (sVar15 < 0x17) {
          local_11a0 = CONCAT17((char)sVar15,(undefined7)local_11a0);
          pppppppcVar25 = (char *******)&local_11b0;
        }
        else {
          uVar24 = (sVar15 & 0x7ffffffffffffff8) + 8;
          uVar4 = 0x19;
          if (uVar24 != 0x18) {
            uVar4 = uVar24;
          }
          pppppppcVar25 = operator_new(uVar4);
          local_11a0 = uVar4 | 0x8000000000000000;
          local_11b0 = pppppppcVar25;
          local_11a8 = sVar15;
        }
        _memmove(pppppppcVar25,pcVar14,sVar15);
        *(char *)((long)pppppppcVar25 + sVar15) = '\0';
        GetHtmlString(&local_11b0,&local_1a68,1,DAT_100fe1814);
        goto LAB_10011eb80;
      }
    }
    else {
      pcVar14 = (char *)CStringManager::GetString(0x616);
      sVar15 = _strlen(pcVar14);
      if (0x7ffffffffffffff6 < sVar15) {
                    /* WARNING: Subroutine does not return */
        FUN_100009bf0();
      }
      if (sVar15 < 0x17) {
        local_11a0 = CONCAT17((char)sVar15,(undefined7)local_11a0);
        pppppppcVar25 = (char *******)&local_11b0;
      }
      else {
        uVar24 = (sVar15 & 0x7ffffffffffffff8) + 8;
        uVar4 = 0x19;
        if (uVar24 != 0x18) {
          uVar4 = uVar24;
        }
        pppppppcVar25 = operator_new(uVar4);
        local_11a0 = uVar4 | 0x8000000000000000;
        local_11b0 = pppppppcVar25;
        local_11a8 = sVar15;
      }
      _memmove(pppppppcVar25,pcVar14,sVar15);
      *(char *)((long)pppppppcVar25 + sVar15) = '\0';
      GetHtmlString(&local_11b0,&local_1a68,1,DAT_100fe1814);
LAB_10011eb80:
      if ((long)local_11a0 < 0) {
        operator_delete(local_11b0);
      }
      pppppppuVar3 = local_1a68;
      if (-1 < lStack_1a58) {
        pppppppuVar3 = &local_1a68;
      }
      std::string::append((char *)psVar20,(ulong)pppppppuVar3);
    }
    if (local_1908 != 0) {
      if (*(int *)(*(long *)(this_00 + 0x18) + 0x1c) == 1) {
        pcVar14 = (char *)CStringManager::GetString(0x558);
        sVar15 = _strlen(pcVar14);
        if (0x7ffffffffffffff6 < sVar15) {
                    /* WARNING: Subroutine does not return */
          FUN_100009bf0();
        }
        if (sVar15 < 0x17) {
          local_11a0 = CONCAT17((char)sVar15,(undefined7)local_11a0);
          pppppppcVar25 = (char *******)&local_11b0;
        }
        else {
          uVar24 = (sVar15 & 0x7ffffffffffffff8) + 8;
          uVar4 = 0x19;
          if (uVar24 != 0x18) {
            uVar4 = uVar24;
          }
          pppppppcVar25 = operator_new(uVar4);
          local_11a0 = uVar4 | 0x8000000000000000;
          local_11b0 = pppppppcVar25;
          local_11a8 = sVar15;
        }
        _memmove(pppppppcVar25,pcVar14,sVar15);
        *(char *)((long)pppppppcVar25 + sVar15) = '\0';
        GetHtmlString(&local_11b0,&local_1a68,1,DAT_100fe1814);
      }
      else {
        pcVar14 = *(char **)(*(long *)(uVar29 + 0x1b8) + (ulong)local_1908 * 8);
        sVar15 = _strlen(pcVar14);
        if (0x7ffffffffffffff6 < sVar15) {
                    /* WARNING: Subroutine does not return */
          FUN_100009bf0();
        }
        if (sVar15 < 0x17) {
          local_11a0 = CONCAT17((char)sVar15,(undefined7)local_11a0);
          pppppppcVar25 = (char *******)&local_11b0;
        }
        else {
          uVar24 = (sVar15 & 0x7ffffffffffffff8) + 8;
          uVar4 = 0x19;
          if (uVar24 != 0x18) {
            uVar4 = uVar24;
          }
          pppppppcVar25 = operator_new(uVar4);
          local_11a0 = uVar4 | 0x8000000000000000;
          local_11b0 = pppppppcVar25;
          local_11a8 = sVar15;
        }
        _memmove(pppppppcVar25,pcVar14,sVar15);
        *(char *)((long)pppppppcVar25 + sVar15) = '\0';
        GetHtmlString(&local_11b0,&local_1a68,1,DAT_100fe1814);
      }
      if ((long)local_11a0 < 0) {
        operator_delete(local_11b0);
      }
      pppppppuVar3 = local_1a68;
      if (-1 < lStack_1a58) {
        pppppppuVar3 = &local_1a68;
      }
      std::string::append((char *)psVar20,(ulong)pppppppuVar3);
    }
    Fill2ProtoToLine(*(undefined8 *)(*(long *)(uVar29 + 0x188) + (ulong)local_19f4 * 8),
                     *(undefined8 *)
                      (*(long *)(uVar29 + (ulong)local_1a1c * 0x18 + 0x20) + (ulong)local_1a18 * 8),
                     &local_1a68,param_2,ram0x000100fe17dc,ram0x000100fe17dc,uVar21);
    pppppppuVar3 = local_1a68;
    if (-1 < lStack_1a58) {
      pppppppuVar3 = &local_1a68;
    }
    std::string::append((char *)psVar20,(ulong)pppppppuVar3);
    iVar8 = local_1948;
    if (local_1a1c != 3) {
      if (local_1a1c == 4) {
        if (local_1948 != 0) {
          pcVar14 = (char *)CStringManager::GetString(299);
          _sprintf((char *)&local_1b0,pcVar14);
          std::string::assign((char *)&local_1a80);
          puVar2 = &DAT_100fe1814;
          if (iVar8 != local_1948) {
            puVar2 = &DAT_100fe181c;
          }
          GetHtmlString(&local_1a80,&local_1a68,1,*puVar2);
          pppppppuVar3 = local_1a68;
          if (-1 < lStack_1a58) {
            pppppppuVar3 = &local_1a68;
          }
          std::string::append((char *)psVar20,(ulong)pppppppuVar3);
        }
      }
      else {
        _sprintf((char *)&local_1b0,*(char **)(*(long *)(uVar29 + 0x1d0) + (ulong)local_1958 * 8));
        std::string::assign((char *)&local_1a98);
        pcVar14 = (char *)CStringManager::GetString(0x125);
        NEON_ucvtf(local_1944);
        _sprintf((char *)&local_1b0,pcVar14);
        std::string::assign((char *)&local_1ab0);
        puVar28 = &CStringManager::m_nLanguage;
        if ((8 < CStringManager::m_nLanguage) ||
           ((1 << (ulong)(CStringManager::m_nLanguage & 0x1f) & 0x1c1U) == 0)) {
          lVar27 = FUN_10005e464(&local_1ab0,".",0);
          if (lVar27 != -1) {
            pppppppuVar3 = local_1ab0;
            if (-1 < local_1aa0) {
              pppppppuVar3 = &local_1ab0;
            }
            *(undefined1 *)((long)pppppppuVar3 + lVar27) = 0x2c;
          }
        }
        puVar2 = &DAT_100fe1814;
        if (local_1958 != 0) {
          puVar2 = &DAT_100fe181c;
        }
        GetHtmlString(&local_1a98,&local_1a68,1,*puVar2);
        pppppppuVar3 = local_1a68;
        if (-1 < lStack_1a58) {
          pppppppuVar3 = &local_1a68;
        }
        std::string::append((char *)psVar20,(ulong)pppppppuVar3);
        puVar2 = &DAT_100fe1814;
        if (local_1958 != 0) {
          puVar2 = &DAT_100fe181c;
        }
        GetHtmlString(&local_1ab0,&local_1a68,1,*puVar2);
        pppppppuVar3 = local_1a68;
        if (-1 < lStack_1a58) {
          pppppppuVar3 = &local_1a68;
        }
        std::string::append((char *)psVar20,(ulong)pppppppuVar3);
        if (0.0 < local_1950) {
          local_11a0 = CONCAT17(2,(undefined7)local_11a0);
          local_11b0 = (char *******)CONCAT53(local_11b0._3_5_,0x202b);
          std::string::append((char *)&local_11b0);
          pppppppcVar25 = local_11b0;
          if (-1 < (long)local_11a0) {
            pppppppcVar25 = (char *******)&local_11b0;
          }
          _sprintf((char *)&local_1b0,(char *)pppppppcVar25);
          std::string::assign((char *)&local_1a98);
          puVar2 = &DAT_100fe1814;
          if (local_194c != 0) {
            puVar2 = &DAT_100fe181c;
          }
          GetHtmlString(&local_1a98,&local_1a68,1,*puVar2);
          pppppppuVar3 = local_1a68;
          if (-1 < lStack_1a58) {
            pppppppuVar3 = &local_1a68;
          }
          std::string::append((char *)psVar20,(ulong)pppppppuVar3);
          if ((long)local_11a0 < 0) {
            operator_delete(local_11b0);
          }
        }
        pcVar14 = (char *)CStringManager::GetString(0x126);
        _sprintf((char *)&local_1b0,pcVar14);
        std::string::assign((char *)&local_1a98);
        if ((8 < CStringManager::m_nLanguage) ||
           ((1 << (ulong)(CStringManager::m_nLanguage & 0x1f) & 0x1c1U) == 0)) {
          lVar27 = FUN_10005e464(&local_1a98,".",0);
          if (lVar27 != -1) {
            pppppppuVar3 = local_1a98;
            if (-1 < lStack_1a88) {
              pppppppuVar3 = &local_1a98;
            }
            *(undefined1 *)((long)pppppppuVar3 + lVar27) = 0x2c;
          }
        }
        GetHtmlString(&local_1a98,&local_1a68,1,DAT_100fe1814);
        pppppppuVar3 = local_1a68;
        if (-1 < lStack_1a58) {
          pppppppuVar3 = &local_1a68;
        }
        std::string::append((char *)psVar20,(ulong)pppppppuVar3);
      }
    }
    if ((char ********)local_1a38 != &local_1a30) {
      pppppppcVar25 = local_1a38;
      do {
        _sprintf((char *)&local_1b0,
                 *(char **)(*(long *)(uVar29 + 0x1a0) +
                           (ulong)*(uint *)((long)pppppppcVar25 + 0x1c) * 8));
        std::string::assign((char *)&local_1a98);
        puVar28 = (undefined4 *)((ulong)puVar28 & 0xffffffff00000000 | (ulong)DAT_100fe1814);
        GetHtmlString(&local_1a98,&local_1a68,1,puVar28);
        pppppppuVar3 = local_1a68;
        if (-1 < lStack_1a58) {
          pppppppuVar3 = &local_1a68;
        }
        std::string::append((char *)psVar20,(ulong)pppppppuVar3);
        pppppppcVar22 = (char *******)pppppppcVar25[1];
        pppppppcVar26 = pppppppcVar25;
        if ((char *******)pppppppcVar25[1] == (char *******)0x0) {
          do {
            pppppppcVar25 = (char *******)pppppppcVar26[2];
            bVar6 = pppppppcVar26 != (char *******)*pppppppcVar25;
            pppppppcVar26 = pppppppcVar25;
          } while (bVar6);
        }
        else {
          do {
            pppppppcVar25 = pppppppcVar22;
            pppppppcVar22 = (char *******)*pppppppcVar25;
          } while ((char *******)*pppppppcVar25 != (char *******)0x0);
        }
      } while ((char ********)pppppppcVar25 != &local_1a30);
    }
    if (1 < local_19e0) {
      _GetReqLevelString(this_00,psVar20);
    }
    if (local_19ec != 0) {
      _GetAllowableClassString(this_00,psVar20);
    }
    if ((char ********)local_1a50 == &local_1a48) {
      iVar8 = 0;
    }
    else {
      pppppppcVar25 = local_1a50;
      iVar10 = 0;
      do {
        iVar8 = *(int *)(pppppppcVar25 + 4);
        if (*(uint *)((long)pppppppcVar25 + 0x1c) != 0x15) {
          _sprintf((char *)&local_1b0,
                   *(char **)(*(long *)(uVar29 + 0x1a0) +
                             (ulong)*(uint *)((long)pppppppcVar25 + 0x1c) * 8));
          std::string::assign((char *)&local_1a98);
          puVar28 = (undefined4 *)((ulong)puVar28 & 0xffffffff00000000 | (ulong)DAT_100fe181c);
          GetHtmlString(&local_1a98,&local_1a68,1,puVar28);
          pppppppuVar3 = local_1a68;
          if (-1 < lStack_1a58) {
            pppppppuVar3 = &local_1a68;
          }
          std::string::append((char *)psVar20,(ulong)pppppppuVar3);
          iVar8 = iVar10;
        }
        pppppppcVar22 = (char *******)pppppppcVar25[1];
        pppppppcVar26 = pppppppcVar25;
        if ((char *******)pppppppcVar25[1] == (char *******)0x0) {
          do {
            pppppppcVar25 = (char *******)pppppppcVar26[2];
            bVar6 = pppppppcVar26 != (char *******)*pppppppcVar25;
            pppppppcVar26 = pppppppcVar25;
          } while (bVar6);
        }
        else {
          do {
            pppppppcVar25 = pppppppcVar22;
            pppppppcVar22 = (char *******)*pppppppcVar25;
          } while ((char *******)*pppppppcVar25 != (char *******)0x0);
        }
        iVar10 = iVar8;
      } while ((char ********)pppppppcVar25 != &local_1a48);
    }
    if (local_18dc + iVar8 != 0) {
      pcVar14 = (char *)CStringManager::GetString(0xe7);
      _sprintf((char *)&local_1b0,pcVar14);
      std::string::assign((char *)&local_1a98);
      GetHtmlString(&local_1a98,&local_1a68,1,DAT_100fe181c);
      pppppppuVar3 = local_1a68;
      if (-1 < lStack_1a58) {
        pppppppuVar3 = &local_1a68;
      }
      std::string::append((char *)psVar20,(ulong)pppppppuVar3);
    }
  }
  else {
    iVar8 = CanUse(this_00,false);
    if (iVar8 == 0) {
      pCVar11 = DatabaseMgr::GetTable<ItemPrototype>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
      pIVar16 = (Item *)(**(code **)(*(long *)pCVar11 + 0x18))
                                  (pCVar11,*(undefined4 *)(this_00 + 0x24),&_s_itemProto);
      if (((int)pIVar16 == 0) || (*(int *)(this_00 + 0x2c) != 10)) {
        pCVar11 = DatabaseMgr::GetTable<ItemPrototype>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
        iVar8 = (**(code **)(*(long *)pCVar11 + 0x18))
                          (pCVar11,*(undefined4 *)(this_00 + 0x24),&_s_itemProto);
        if ((iVar8 == 0) || (*(int *)(this_00 + 0x2c) != 6)) {
          pCVar11 = DatabaseMgr::GetTable<ItemPrototype>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
          iVar8 = (**(code **)(*(long *)pCVar11 + 0x18))
                            (pCVar11,*(undefined4 *)(this_00 + 0x24),&_s_itemProto);
          if (((iVar8 == 0) || (*(int *)(this_00 + 0x2c) != 0xc)) || (*(int *)(this_00 + 0x30) != 0)
             ) goto LAB_10011f5a8;
        }
        if (local_1908 != 0) {
          if (*(int *)(*(long *)(this_00 + 0x18) + 0x1c) == 1) {
            pcVar14 = (char *)CStringManager::GetString(0x558);
            uVar29 = _strlen(pcVar14);
            if (0x7ffffffffffffff6 < uVar29) {
                    /* WARNING: Subroutine does not return */
              FUN_100009bf0();
            }
            if (uVar29 < 0x17) {
              local_11a0 = CONCAT17((char)uVar29,(undefined7)local_11a0);
              pppppppcVar25 = (char *******)&local_11b0;
            }
            else {
              uVar24 = (uVar29 & 0x7ffffffffffffff8) + 8;
              uVar4 = 0x19;
              if (uVar24 != 0x18) {
                uVar4 = uVar24;
              }
              pppppppcVar25 = operator_new(uVar4);
              local_11a0 = uVar4 | 0x8000000000000000;
              local_11b0 = pppppppcVar25;
              local_11a8 = uVar29;
            }
            _memmove(pppppppcVar25,pcVar14,uVar29);
            *(char *)((long)pppppppcVar25 + uVar29) = '\0';
            GetHtmlString(&local_11b0,&local_1a68,1,DAT_100fe1814);
          }
          else {
            pcVar14 = *(char **)(*(long *)(uVar29 + 0x1b8) + (ulong)local_1908 * 8);
            uVar29 = _strlen(pcVar14);
            if (0x7ffffffffffffff6 < uVar29) {
                    /* WARNING: Subroutine does not return */
              FUN_100009bf0();
            }
            if (uVar29 < 0x17) {
              local_11a0 = CONCAT17((char)uVar29,(undefined7)local_11a0);
              pppppppcVar25 = (char *******)&local_11b0;
            }
            else {
              uVar24 = (uVar29 & 0x7ffffffffffffff8) + 8;
              uVar4 = 0x19;
              if (uVar24 != 0x18) {
                uVar4 = uVar24;
              }
              pppppppcVar25 = operator_new(uVar4);
              local_11a0 = uVar4 | 0x8000000000000000;
              local_11b0 = pppppppcVar25;
              local_11a8 = uVar29;
            }
            _memmove(pppppppcVar25,pcVar14,uVar29);
            *(char *)((long)pppppppcVar25 + uVar29) = '\0';
            GetHtmlString(&local_11b0,&local_1a68,1,DAT_100fe1814);
          }
          if ((long)local_11a0 < 0) {
            operator_delete(local_11b0);
          }
          pppppppuVar3 = local_1a68;
          if (-1 < lStack_1a58) {
            pppppppuVar3 = &local_1a68;
          }
          std::string::append((char *)psVar20,(ulong)pppppppuVar3);
        }
      }
      else {
        _GetQuestString(pIVar16,psVar20);
      }
    }
    else {
      pCVar11 = DatabaseMgr::GetTable<ItemPrototype>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
      pIVar16 = (Item *)(**(code **)(*(long *)pCVar11 + 0x18))
                                  (pCVar11,*(undefined4 *)(this_00 + 0x24),&_s_itemProto);
      if (((int)pIVar16 != 0) && (*(int *)(this_00 + 0x2c) == 10)) {
        _GetQuestString(pIVar16,psVar20);
      }
      if (local_1908 != 0) {
        if (*(int *)(*(long *)(this_00 + 0x18) + 0x1c) == 1) {
          pcVar14 = (char *)CStringManager::GetString(0x558);
          uVar29 = _strlen(pcVar14);
          if (0x7ffffffffffffff6 < uVar29) {
                    /* WARNING: Subroutine does not return */
            FUN_100009bf0();
          }
          if (uVar29 < 0x17) {
            local_11a0 = CONCAT17((char)uVar29,(undefined7)local_11a0);
            pppppppcVar25 = (char *******)&local_11b0;
          }
          else {
            uVar24 = (uVar29 & 0x7ffffffffffffff8) + 8;
            uVar4 = 0x19;
            if (uVar24 != 0x18) {
              uVar4 = uVar24;
            }
            pppppppcVar25 = operator_new(uVar4);
            local_11a0 = uVar4 | 0x8000000000000000;
            local_11b0 = pppppppcVar25;
            local_11a8 = uVar29;
          }
          _memmove(pppppppcVar25,pcVar14,uVar29);
          *(char *)((long)pppppppcVar25 + uVar29) = '\0';
          GetHtmlString(&local_11b0,&local_1a68,1,DAT_100fe1814);
        }
        else {
          pcVar14 = *(char **)(*(long *)(uVar29 + 0x1b8) + (ulong)local_1908 * 8);
          uVar29 = _strlen(pcVar14);
          if (0x7ffffffffffffff6 < uVar29) {
                    /* WARNING: Subroutine does not return */
            FUN_100009bf0();
          }
          if (uVar29 < 0x17) {
            local_11a0 = CONCAT17((char)uVar29,(undefined7)local_11a0);
            pppppppcVar25 = (char *******)&local_11b0;
          }
          else {
            uVar24 = (uVar29 & 0x7ffffffffffffff8) + 8;
            uVar4 = 0x19;
            if (uVar24 != 0x18) {
              uVar4 = uVar24;
            }
            pppppppcVar25 = operator_new(uVar4);
            local_11a0 = uVar4 | 0x8000000000000000;
            local_11b0 = pppppppcVar25;
            local_11a8 = uVar29;
          }
          _memmove(pppppppcVar25,pcVar14,uVar29);
          *(char *)((long)pppppppcVar25 + uVar29) = '\0';
          GetHtmlString(&local_11b0,&local_1a68,1,DAT_100fe1814);
        }
        if ((long)local_11a0 < 0) {
          operator_delete(local_11b0);
        }
        pppppppuVar3 = local_1a68;
        if (-1 < lStack_1a58) {
          pppppppuVar3 = &local_1a68;
        }
        std::string::append((char *)psVar20,(ulong)pppppppuVar3);
      }
      if (1 < local_19e0) {
        _GetReqLevelString(this_00,psVar20);
      }
      if (local_19ec != 0) {
        _GetAllowableClassString(this_00,psVar20);
      }
    }
  }
LAB_10011f5a8:
  local_1ac8 = (void *)0x0;
  uStack_1ac0 = 0;
  local_1ab8 = 0;
  pCVar11 = DatabaseMgr::GetTable<SpellPrototype>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
  SpellPrototype::SpellPrototype(aSStack_1c18);
  if (((local_1938 != 0) &&
      (iVar8 = (**(code **)(*(long *)pCVar11 + 0x18))(pCVar11,local_1938,aSStack_1c18), iVar8 != 0))
     && (iVar8 = CDbStringMgr<String_Spell>::GetUtf8String
                           (local_1be4,&local_11b0,*(undefined4 *)PTR_m_curLang_100f7d5c0),
        iVar8 != 0)) {
    std::string::assign((char *)&local_1a80);
    TextParserImpl::Parse
              (*(TextParserImpl **)PTR_s_instance_100f7db10,(string *)&local_1a80,
               (string *)&local_1ac8);
    uVar29 = (ulong)DAT_100fe181c;
    GetHtmlString(&local_1ac8,&local_1a68,1,uVar29);
    pppppppuVar3 = local_1a68;
    if (-1 < lStack_1a58) {
      pppppppuVar3 = &local_1a68;
    }
    std::string::append((char *)psVar20,(ulong)pppppppuVar3);
  }
  if (((local_1920 != 0) &&
      (iVar8 = (**(code **)(*(long *)pCVar11 + 0x18))(pCVar11,local_1920,aSStack_1c18), iVar8 != 0))
     && (iVar8 = CDbStringMgr<String_Spell>::GetUtf8String
                           (local_1be4,&local_11b0,*(undefined4 *)PTR_m_curLang_100f7d5c0),
        iVar8 != 0)) {
    std::string::assign((char *)&local_1a80);
    TextParserImpl::Parse
              (*(TextParserImpl **)PTR_s_instance_100f7db10,(string *)&local_1a80,
               (string *)&local_1ac8);
    GetHtmlString(&local_1ac8,&local_1a68,1,uVar29 & 0xffffffff00000000 | (ulong)DAT_100fe181c);
    pppppppuVar3 = local_1a68;
    if (-1 < lStack_1a58) {
      pppppppuVar3 = &local_1a68;
    }
    std::string::append((char *)psVar20,(ulong)pppppppuVar3);
  }
  iVar8 = CDbStringMgr<String_Item>::GetUtf8String
                    (local_1904,&local_11b0,*(undefined4 *)PTR_m_curLang_100f7d560);
  if (iVar8 != 0) {
    std::string::assign((char *)&local_1a68);
    TextParserImpl::Parse
              (*(TextParserImpl **)PTR_s_instance_100f7db10,(string *)&local_1a68,
               (string *)&local_1a80);
    bVar7 = CanUse(this_00,false);
    uVar1 = 0xff226aff;
    if ((bVar7 & local_18f4 != 0) == 0) {
      uVar1 = DAT_100fe1818;
    }
    GetHtmlString(&local_1a80,&local_1a68,1,uVar1);
    pppppppuVar3 = local_1a68;
    if (-1 < lStack_1a58) {
      pppppppuVar3 = &local_1a68;
    }
    std::string::append((char *)psVar20,(ulong)pppppppuVar3);
  }
  pCVar17 = DatabaseMgr::GetTable<ItemPrototype>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
  iVar8 = (**(code **)(*(long *)pCVar17 + 0x18))
                    (pCVar17,*(undefined4 *)(this_00 + 0x24),&_s_itemProto);
  if (((iVar8 == 0) || (*(int *)(this_00 + 0x2c) != 0)) || (*(int *)(this_00 + 0x30) != 9)) {
    pCVar17 = DatabaseMgr::GetTable<ItemPrototype>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
    iVar8 = (**(code **)(*(long *)pCVar17 + 0x18))
                      (pCVar17,*(undefined4 *)(this_00 + 0x24),&_s_itemProto);
    if (((iVar8 != 0) && (*(int *)(this_00 + 0x2c) == 0xe)) && (*(int *)(this_00 + 0x30) == 1))
    goto LAB_10011f888;
    pCVar17 = DatabaseMgr::GetTable<ItemPrototype>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
    iVar9 = (**(code **)(*(long *)pCVar17 + 0x18))
                      (pCVar17,*(undefined4 *)(this_00 + 0x24),&_s_itemProto);
    iVar10 = *(int *)(this_00 + 0x2c);
    iVar8 = 0;
    if (iVar10 == 0xe) {
      iVar8 = iVar9;
    }
    if (iVar8 == 1) {
      if (*(int *)(this_00 + 0x30) != 0) goto LAB_10011ff24;
      goto LAB_10011f888;
    }
    if (2 < iVar10 - 2U) {
      if (iVar10 != 7) goto LAB_10011ff24;
      local_1c34 = 0;
      iVar8 = BusinessSkillData::BusinessSkillLearnState
                        (*(BusinessSkillData **)PTR_s_instance_100f7db40,aIStack_1a20,&local_1c34);
      if (((iVar8 != 2) || (local_19d4 == 0 && local_19d0 == 0)) ||
         (((uVar29 = (**(code **)(*(long *)pCVar11 + 0x18))(pCVar11,local_19d4,aSStack_1c18),
           (uVar29 & 1) == 0 &&
           (iVar8 = (**(code **)(*(long *)pCVar11 + 0x18))(pCVar11,local_19d0,aSStack_1c18),
           iVar8 == 0)) ||
          (iVar8 = CDbStringMgr<String_Spell>::GetUtf8String
                             (local_1bec,local_15b0,*(undefined4 *)PTR_m_curLang_100f7d5c0),
          iVar8 == 0)))) goto LAB_10011ff24;
      std::string::assign((char *)&local_1a80);
      TextParserImpl::Parse
                (*(TextParserImpl **)PTR_s_instance_100f7db10,(string *)&local_1a80,
                 (string *)&local_1a68);
      FUN_10001e3dc(&local_17b0,"%s");
      pppppppcVar25 = local_17b0;
      if (-1 < (long)local_17a0) {
        pppppppcVar25 = (char *******)&local_17b0;
      }
      _sprintf(acStack_16b0,(char *)pppppppcVar25);
      uVar18 = CStringManager::GetString(0x527);
      FUN_10001e3dc(local_1c30,uVar18);
      GetHtmlString(local_1c30,&local_1a68,1,DAT_100fe1814);
      pppppppuVar3 = local_1a68;
      if (-1 < lStack_1a58) {
        pppppppuVar3 = &local_1a68;
      }
      std::string::append((char *)psVar20,(ulong)pppppppuVar3);
      std::string::assign((char *)local_1c30);
      pIVar19 = (ItemPrototype *)GetProto(this_00);
      bVar7 = IsItemRequireSpellLearned(pIVar19);
      puVar28 = &DAT_100fe1814;
      if ((bVar7 & local_1c34 < 1) == 0) {
        puVar28 = (undefined4 *)((long)&DAT_100fe17df + 1);
      }
      GetHtmlString(local_1c30,&local_1a68,1,*puVar28);
      pppppppuVar3 = local_1a68;
      if (-1 < lStack_1a58) {
        pppppppuVar3 = &local_1a68;
      }
      std::string::append((char *)psVar20,(ulong)pppppppuVar3);
      if (0 < local_1c34) {
        uStack_16c8 = 0;
        local_16d0 = 0;
        uStack_16b8 = 0;
        uStack_16c0 = 0;
        uStack_16e8 = 0;
        local_16f0 = 0;
        uStack_16d8 = 0;
        uStack_16e0 = 0;
        uStack_1708 = 0;
        local_1710 = 0;
        uStack_16f8 = 0;
        uStack_1700 = 0;
        uStack_1728 = 0;
        local_1730 = 0;
        uStack_1718 = 0;
        uStack_1720 = 0;
        _sprintf((char *)&local_1730," %d");
        std::string::assign((char *)local_1c30);
        GetHtmlString(local_1c30,&local_1a68,0,ram0x000100fe17e0);
        pppppppuVar3 = local_1a68;
        if (-1 < lStack_1a58) {
          pppppppuVar3 = &local_1a68;
        }
        std::string::append((char *)psVar20,(ulong)pppppppuVar3);
      }
      if (local_1c19 < '\0') {
        operator_delete(local_1c30[0]);
      }
      goto LAB_10011fdbc;
    }
    if (((*(int *)(this_00 + 0xf4) == 0) ||
        (iVar8 = (**(code **)(*(long *)pCVar11 + 0x18))
                           (pCVar11,*(int *)(this_00 + 0xf4),aSStack_1c18), iVar8 == 0)) ||
       (iVar8 = CDbStringMgr<String_Spell>::GetUtf8String
                          (local_1bec,&local_1730,*(undefined4 *)PTR_m_curLang_100f7d5c0),
       iVar8 == 0)) goto LAB_10011ff24;
    if (local_1be8 == 0) {
      _sprintf(acStack_16b0,(char *)&local_1730);
    }
    else {
      FUN_10001e3dc(local_15b0,"%s %s");
      pppppppcVar25 = local_15b0[0];
      if (-1 < local_1599) {
        pppppppcVar25 = (char *******)local_15b0;
      }
      _sprintf(acStack_16b0,(char *)pppppppcVar25);
      if (local_1599 < '\0') {
        operator_delete(local_15b0[0]);
      }
    }
    iVar8 = *(int *)(this_00 + 0xf8);
    iVar10 = System::CurrentTimeMillis();
    uVar21 = iVar8 - iVar10 & (iVar8 - iVar10 >> 0x1f ^ 0xffffffffU);
    uVar23 = uVar21 / 60000;
    CStringManager::UniformTime
              ((char *)&local_17b0,0x80,-1,-1,-1,(uint)((ulong)uVar21 * 0x4a90be59 >> 0x34),
               uVar23 + (uVar23 * 0x8889 >> 0x15) * -0x3c & 0xffff,-1);
    pcVar14 = (char *)CStringManager::GetString(0x530);
    _sprintf((char *)local_15b0,pcVar14);
    FUN_10001e3dc(local_1c30,local_15b0);
    GetHtmlString(local_1c30,&local_1a68,1,DAT_100fe17f8);
    pppppppuVar3 = local_1a68;
    if (-1 < lStack_1a58) {
      pppppppuVar3 = &local_1a68;
    }
    std::string::append((char *)psVar20,(ulong)pppppppuVar3);
    if (-1 < local_1c19) goto LAB_10011ff24;
LAB_10011ff20:
    operator_delete(local_1c30[0]);
  }
  else {
LAB_10011f888:
    iVar8 = SpellLearnState(aIStack_1a20);
    if (((iVar8 == 2) && (local_19d4 != 0 || local_19d0 != 0)) &&
       (((uVar29 = (**(code **)(*(long *)pCVar11 + 0x18))(pCVar11,local_19d4,aSStack_1c18),
         (uVar29 & 1) != 0 ||
         (iVar8 = (**(code **)(*(long *)pCVar11 + 0x18))(pCVar11,local_19d0,aSStack_1c18),
         iVar8 != 0)) &&
        (iVar8 = CDbStringMgr<String_Spell>::GetUtf8String
                           (local_1bec,local_15b0,*(undefined4 *)PTR_m_curLang_100f7d5c0),
        iVar8 != 0)))) {
      std::string::assign((char *)&local_1a80);
      TextParserImpl::Parse
                (*(TextParserImpl **)PTR_s_instance_100f7db10,(string *)&local_1a80,
                 (string *)&local_1a68);
      uStack_1720 = CONCAT17(5,(undefined7)uStack_1720);
      local_1730 = CONCAT26(local_1730._6_2_,0x7325207325);
      _sprintf(acStack_16b0,(char *)&local_1730);
      pcVar14 = (char *)CStringManager::GetString(0x527);
      sVar15 = _strlen(pcVar14);
      if (0x7ffffffffffffff6 < sVar15) {
                    /* WARNING: Subroutine does not return */
        FUN_100009bf0();
      }
      if (sVar15 < 0x17) {
        local_17a0 = CONCAT17((char)sVar15,(undefined7)local_17a0);
        pppppppcVar25 = (char *******)&local_17b0;
      }
      else {
        uVar29 = (sVar15 & 0x7ffffffffffffff8) + 8;
        uVar24 = 0x19;
        if (uVar29 != 0x18) {
          uVar24 = uVar29;
        }
        pppppppcVar25 = operator_new(uVar24);
        local_17a0 = uVar24 | 0x8000000000000000;
        local_17b0 = pppppppcVar25;
        local_17a8 = sVar15;
      }
      _memmove(pppppppcVar25,pcVar14,sVar15);
      *(char *)((long)pppppppcVar25 + sVar15) = '\0';
      GetHtmlString(&local_17b0,&local_1a68,1,DAT_100fe1814);
      pppppppuVar3 = local_1a68;
      if (-1 < lStack_1a58) {
        pppppppuVar3 = &local_1a68;
      }
      std::string::append((char *)psVar20,(ulong)pppppppuVar3);
      std::string::assign((char *)&local_17b0);
      pCVar11 = DatabaseMgr::GetTable<ItemPrototype>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
      pIVar19 = (ItemPrototype *)&_s_itemProto;
      iVar8 = (**(code **)(*(long *)pCVar11 + 0x18))
                        (pCVar11,*(undefined4 *)(this_00 + 0x24),&_s_itemProto);
      if (iVar8 == 0) {
        pIVar19 = (ItemPrototype *)0x0;
      }
      iVar8 = IsItemRequireSpellLearned(pIVar19);
      puVar28 = &DAT_100fe1814;
      if (iVar8 == 0) {
        puVar28 = (undefined4 *)((long)&DAT_100fe17df + 1);
      }
      GetHtmlString(&local_17b0,&local_1a68,1,*puVar28);
      pppppppuVar3 = local_1a68;
      if (-1 < lStack_1a58) {
        pppppppuVar3 = &local_1a68;
      }
      std::string::append((char *)psVar20,(ulong)pppppppuVar3);
LAB_10011fdbc:
      local_1c30[0] = local_17b0;
      if ((long)local_17a0 < 0) goto LAB_10011ff20;
    }
  }
LAB_10011ff24:
  uVar29 = *(ulong *)(psVar20 + 8);
  if (-1 < (char)psVar20[0x17]) {
    uVar29 = (ulong)(byte)psVar20[0x17];
  }
  if (uVar29 == 0) {
    std::string::assign((char *)psVar20);
  }
  if (local_1bc1 < '\0') {
    operator_delete(local_1bd8);
  }
  if (local_1bf1 < '\0') {
    operator_delete(local_1c08);
  }
  if (local_1ab8 < 0) {
    operator_delete(local_1ac8);
  }
  if (local_1aa0 < 0) {
    operator_delete(local_1ab0);
  }
  if (lStack_1a88 < 0) {
    operator_delete(local_1a98);
  }
  if (local_1a70 < 0) {
    operator_delete(local_1a80);
  }
  if (lStack_1a58 < 0) {
    operator_delete(local_1a68);
  }
  local_11b0 = (char *******)&local_1a48;
  FUN_10000b79c(&local_11b0,local_1a48);
  local_11b0 = (char *******)&local_1a30;
  FUN_10000b79c(&local_11b0,local_1a30);
LAB_10011ffa4:
  if (local_17f0 != (void *)0x0) {
    local_17e8 = local_17f0;
    operator_delete(local_17f0);
  }
  if (local_17f1 < '\0') {
    operator_delete(local_1808);
  }
  if (local_1819 < '\0') {
    operator_delete(local_1830);
  }
  if (local_1859 < '\0') {
    operator_delete(local_1870);
  }
  if (local_1881 < '\0') {
    operator_delete(local_1898);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_a8) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}




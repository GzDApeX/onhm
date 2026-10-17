// ==== DisplayItemProto @ 10033f690 ====

/* WARNING: Heritage AFTER dead removal. Example location: x0 : 0x000100342388 */
/* WARNING: Removing unreachable block (ram,0x00010033fd64) */
/* WARNING: Removing unreachable block (ram,0x00010033fd70) */
/* WARNING: Removing unreachable block (ram,0x00010033fd78) */
/* WARNING: Removing unreachable block (ram,0x00010033fd84) */
/* WARNING: Removing unreachable block (ram,0x00010033fef0) */
/* WARNING: Removing unreachable block (ram,0x0001003426a4) */
/* WARNING: Removing unreachable block (ram,0x00010033ff18) */
/* WARNING: Removing unreachable block (ram,0x0001003408cc) */
/* WARNING: Removing unreachable block (ram,0x0001003408dc) */
/* WARNING: Removing unreachable block (ram,0x00010033ff28) */
/* WARNING: Removing unreachable block (ram,0x0001003408fc) */
/* WARNING: Removing unreachable block (ram,0x00010033fd90) */
/* WARNING: Removing unreachable block (ram,0x0001003426ac) */
/* WARNING: Removing unreachable block (ram,0x00010033fdb4) */
/* WARNING: Removing unreachable block (ram,0x00010034092c) */
/* WARNING: Removing unreachable block (ram,0x00010034093c) */
/* WARNING: Removing unreachable block (ram,0x00010033fdc0) */
/* WARNING: Removing unreachable block (ram,0x00010034095c) */
/* WARNING: Removing unreachable block (ram,0x000100340988) */
/* WARNING: Removing unreachable block (ram,0x000100340990) */
/* WARNING: Removing unreachable block (ram,0x000100340998) */
/* WARNING: Removing unreachable block (ram,0x0001003409ac) */
/* WARNING: Removing unreachable block (ram,0x0001003409b0) */
/* WARNING: Removing unreachable block (ram,0x0001003409bc) */
/* WARNING: Removing unreachable block (ram,0x0001003409cc) */
/* WARNING: Removing unreachable block (ram,0x0001003409dc) */
/* WARNING: Removing unreachable block (ram,0x0001003409e8) */
/* WARNING: Removing unreachable block (ram,0x0001003409f4) */
/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Restarted to delay deadcode elimination for space: register */
/* ItemProtoDisplayImpl::DisplayItemProto(Item&, ItemPrototype const&) */

void __thiscall
ItemProtoDisplayImpl::DisplayItemProto
          (ItemProtoDisplayImpl *this,Item *param_1,ItemPrototype *param_2)

{
  Item *pIVar1;
  uint *puVar2;
  undefined8 *******pppppppuVar3;
  ulong uVar4;
  TextParserImpl TVar5;
  uint uVar6;
  undefined8 uVar7;
  undefined *puVar8;
  undefined *puVar9;
  float fVar10;
  bool bVar11;
  int extraout_w0;
  ItemProtoDisplayImpl *this_00;
  ItemProtoDisplayImpl *this_01;
  uint *puVar12;
  string *psVar13;
  Item *pIVar14;
  size_t sVar15;
  char *pcVar16;
  CTableCache *pCVar17;
  CTableCache *pCVar18;
  TextParserImpl *this_02;
  ItemPrototype *pIVar19;
  Hero *this_03;
  BusinessSkillData *this_04;
  char *pcVar20;
  ItemStorage *this_05;
  undefined7 *puVar21;
  character *pcVar22;
  undefined8 *puVar23;
  uint uVar24;
  string *psVar25;
  long *plVar26;
  string *psVar27;
  long *plVar28;
  int *piVar29;
  bool bVar30;
  uint uVar31;
  char *******pppppppcVar32;
  ulong uVar33;
  string *psVar34;
  long lVar35;
  string *psVar36;
  string *psVar37;
  undefined8 uVar38;
  Item *pIVar39;
  int iVar40;
  ulong uVar41;
  uint uVar42;
  int iVar43;
  long lVar44;
  float fVar45;
  double dVar46;
  float fVar47;
  undefined4 uVar48;
  float fVar49;
  undefined1 auVar50 [16];
  ulong local_1b70;
  int local_1b34;
  void *local_1b30 [2];
  char local_1b19;
  SpellPrototype aSStack_1b18 [16];
  void *local_1b08;
  char local_1af1;
  void *local_1ad8;
  char local_1ac1;
  uint local_19c8 [4];
  void *local_19b8;
  char local_19a1;
  undefined4 local_199c;
  int local_1998;
  undefined4 local_1994;
  void *local_1988;
  char local_1971;
  void *local_1878;
  undefined8 uStack_1870;
  long local_1868;
  undefined8 *******local_1860;
  undefined8 uStack_1858;
  long local_1850;
  undefined8 *******local_1848;
  ulong local_1840;
  ulong uStack_1838;
  char *******local_1830;
  undefined7 local_1828;
  undefined1 uStack_1821;
  undefined7 local_1820;
  TextParserImpl TStack_1819;
  undefined8 *******local_1818;
  undefined8 local_1810;
  long lStack_1808;
  undefined8 *******local_1800;
  ulong local_17f8;
  undefined8 local_17f0;
  string *local_17e8;
  string *local_17e0;
  ulong local_17d8;
  string *local_17d0;
  string *local_17c8;
  ulong local_17c0;
  float local_17b4;
  undefined7 local_17b0;
  undefined1 uStack_17a9;
  float local_17a8;
  float local_17a4;
  undefined8 local_17a0;
  void *local_1730;
  undefined8 uStack_1728;
  undefined8 local_1720;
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
  void *local_16b0;
  undefined8 uStack_16a8;
  undefined8 uStack_16a0;
  undefined8 uStack_1698;
  undefined8 local_1690;
  undefined8 uStack_1688;
  undefined8 uStack_1680;
  undefined8 uStack_1678;
  undefined8 local_1670;
  undefined8 uStack_1668;
  undefined8 uStack_1660;
  undefined8 uStack_1658;
  undefined8 local_1650;
  undefined8 uStack_1648;
  undefined8 uStack_1640;
  undefined8 uStack_1638;
  undefined8 local_1630;
  undefined8 uStack_1628;
  undefined8 uStack_1620;
  undefined8 uStack_1618;
  undefined8 local_1610;
  undefined8 uStack_1608;
  undefined8 uStack_1600;
  undefined8 uStack_15f8;
  undefined8 local_15f0;
  undefined8 uStack_15e8;
  undefined8 uStack_15e0;
  undefined8 uStack_15d8;
  undefined8 local_15d0;
  undefined8 uStack_15c8;
  undefined8 uStack_15c0;
  undefined8 uStack_15b8;
  undefined8 local_15b0;
  undefined8 uStack_15a8;
  undefined8 local_15a0;
  ulong local_1598;
  undefined8 local_1590;
  undefined8 uStack_1588;
  undefined8 uStack_1580;
  undefined8 uStack_1578;
  undefined8 local_1570;
  undefined8 uStack_1568;
  undefined8 uStack_1560;
  undefined8 uStack_1558;
  undefined8 local_1550;
  undefined8 uStack_1548;
  undefined8 uStack_1540;
  undefined8 uStack_1538;
  undefined8 local_1530;
  undefined8 uStack_1528;
  undefined8 uStack_1520;
  undefined8 uStack_1518;
  undefined8 local_1510;
  undefined8 uStack_1508;
  undefined8 uStack_1500;
  undefined8 uStack_14f8;
  undefined8 local_14f0;
  undefined8 uStack_14e8;
  undefined8 uStack_14e0;
  undefined8 uStack_14d8;
  undefined8 local_14d0;
  undefined8 uStack_14c8;
  undefined8 uStack_14c0;
  undefined8 uStack_14b8;
  void *local_1428;
  char local_1411;
  void *local_1400;
  char local_13e9;
  void *local_13c0;
  char local_13a9;
  void *local_1398;
  char local_1381;
  void *local_1380;
  void *local_1378;
  string *local_11b0;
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
  
  auVar50 = (*(code *)PTR____chkstk_darwin_100f7c490)();
  puVar9 = PTR_s_instance_100f7db78;
  puVar8 = PTR_s_instance_100f7db58;
  pIVar39 = auVar50._8_8_;
  this_00 = auVar50._0_8_;
  local_a8 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (*(long *)(*(long *)PTR_s_instance_100f7db78 + 0x28) == 0) goto LAB_100342588;
  if (*(long *)(this_00 + 0x58) != 0) {
    *(undefined1 *)(*(long *)(this_00 + 0x58) + 0x103) = 0;
  }
  lVar44 = *(long *)puVar8;
  *(undefined1 *)(*(long *)(this_00 + 0x40) + 0x103) = 0;
  *(undefined1 *)(*(long *)(this_00 + 0x48) + 0x103) = 0;
  iVar43 = *(int *)(param_2 + 4);
  if ((iVar43 == 0) && (*(uint *)(param_2 + 8) == 9)) {
LAB_10033f73c:
    SpellLearnState(param_2);
    this_01 = this_00;
LAB_10033f780:
    if ((int)this_01 == 1) {
      *(undefined1 *)(*(long *)(this_00 + 0x40) + 0x103) = 1;
      *(undefined1 *)(*(long *)(this_00 + 0x48) + 0x103) = 1;
      CStringManager::GetString(0x308);
      _sprintf((char *)&local_11b0,"%s\n ");
      BaseMenu::SetSWFText
                ((BaseMenu *)(*(long *)puVar9 + 8),*(undefined8 *)(this_00 + 0x40),&local_11b0,
                 ram0x000100fef7e0,0,0);
    }
  }
  else {
    if (iVar43 == 7) {
      local_11b0 = (string *)((ulong)local_11b0 & 0xffffffff00000000);
      this_01 = *(ItemProtoDisplayImpl **)PTR_s_instance_100f7db40;
      BusinessSkillData::BusinessSkillLearnState
                ((BusinessSkillData *)this_01,param_2,(int *)&local_11b0);
      goto LAB_10033f780;
    }
    if ((iVar43 == 0xe) && (*(uint *)(param_2 + 8) < 2)) goto LAB_10033f73c;
  }
  puVar12 = (uint *)GetQualityColor(*(uint *)(param_2 + 0x14));
  uVar6 = *(uint *)(param_2 + 0x14) - 2;
  if (uVar6 < 3) {
    puVar12 = (uint *)(&PTR_DAT_100fef80e_2_100e8f448)[uVar6];
  }
  uVar6 = *puVar12;
  lVar35 = *(long *)puVar9;
  uVar38 = *(undefined8 *)(this_00 + 0x30);
  psVar13 = (string *)Item::GetName(pIVar39);
  psVar27 = psVar13;
  BaseMenu::SetSWFText((BaseMenu *)(lVar35 + 8),uVar38,psVar13,uVar6,0,0);
  local_17b4 = 0.0;
  _AdjustCharacter(this_00,&local_17b4);
  lVar35 = 0;
  local_17c0 = 0;
  local_17c8 = (string *)0x0;
  local_17e0 = (string *)0x0;
  local_17d8 = 0;
  pIVar14 = (Item *)0x0;
  local_17e8 = (string *)&local_17e0;
  local_17d0 = (string *)&local_17c8;
  do {
    uVar24 = *(uint *)(param_2 + lVar35 * 8 + 0x70 + 4);
    if (0 < (int)uVar24) {
      uVar31 = *(uint *)(param_2 + lVar35 * 8 + 0x70);
      psVar34 = local_17e0;
      psVar25 = local_17c8;
      psVar37 = (string *)&local_17e0;
      psVar36 = (string *)&local_17c8;
      if (uVar31 < 0xf && (1 << (ulong)(uVar31 & 0x1f) & 0x7bfaU) != 0) {
        while (psVar34 = psVar36, psVar25 != (string *)0x0) {
          while (psVar36 = psVar25, *(uint *)(psVar36 + 0x1c) <= uVar31) {
            psVar37 = psVar36;
            if (uVar31 <= *(uint *)(psVar36 + 0x1c)) goto LAB_10033f8ac;
            psVar25 = *(string **)(psVar36 + 8);
            if (*(string **)(psVar36 + 8) == (string *)0x0) {
              psVar34 = psVar36 + 8;
              goto LAB_10033f920;
            }
          }
          psVar25 = *(string **)psVar36;
        }
LAB_10033f920:
        psVar13 = operator_new(0x28);
        *(uint *)(psVar13 + 0x1c) = uVar31;
        *(undefined4 *)(psVar13 + 0x20) = 0;
        *(undefined8 *)psVar13 = 0;
        *(undefined8 *)(psVar13 + 8) = 0;
        *(string **)(psVar13 + 0x10) = psVar36;
        *(string **)psVar34 = psVar13;
        if (*(string **)local_17d0 != (string *)0x0) {
          local_17d0 = *(string **)local_17d0;
        }
        FUN_10000b484(local_17c8,psVar13);
        local_17c0 = local_17c0 + 1;
        psVar37 = psVar13;
      }
      else {
        while (psVar25 = psVar37, psVar34 != (string *)0x0) {
          while (psVar37 = psVar34, *(uint *)(psVar37 + 0x1c) <= uVar31) {
            if (uVar31 <= *(uint *)(psVar37 + 0x1c)) goto LAB_10033f8ac;
            psVar34 = *(string **)(psVar37 + 8);
            if (*(string **)(psVar37 + 8) == (string *)0x0) {
              psVar25 = psVar37 + 8;
              goto LAB_10033f990;
            }
          }
          psVar34 = *(string **)psVar37;
        }
LAB_10033f990:
        psVar13 = operator_new(0x28);
        *(uint *)(psVar13 + 0x1c) = uVar31;
        *(undefined4 *)(psVar13 + 0x20) = 0;
        *(undefined8 *)psVar13 = 0;
        *(undefined8 *)(psVar13 + 8) = 0;
        *(string **)(psVar13 + 0x10) = psVar37;
        *(string **)psVar25 = psVar13;
        if (*(string **)local_17e8 != (string *)0x0) {
          local_17e8 = *(string **)local_17e8;
        }
        FUN_10000b484(local_17e0,psVar13);
        local_17d8 = local_17d8 + 1;
        psVar37 = psVar13;
      }
LAB_10033f8ac:
      *(uint *)(psVar37 + 0x20) = uVar24;
    }
    iVar43 = (int)psVar13;
    lVar35 = lVar35 + 1;
  } while (lVar35 != 9);
  uVar24 = *(uint *)(pIVar39 + 0x58);
  if (0 < (int)uVar24) {
    uVar41 = 0;
    pIVar14 = pIVar39 + 0x5c;
    do {
      pIVar1 = pIVar14 + uVar41 * 8;
      if (local_17c0 != 0) {
        uVar33 = 0;
        do {
          if (local_17c8 != (string *)0x0) {
            psVar34 = local_17c8;
            do {
              while (*(uint *)pIVar1 < *(uint *)(psVar34 + 0x1c)) {
                psVar34 = *(string **)psVar34;
                if (psVar34 == (string *)0x0) goto LAB_10033fa5c;
              }
              if (*(uint *)pIVar1 <= *(uint *)(psVar34 + 0x1c)) {
                if (psVar34 != (string *)&local_17c8) {
                  *(uint *)(psVar34 + 0x20) = *(int *)(psVar34 + 0x20) + *(uint *)(pIVar1 + 4);
                  bVar11 = true;
                  goto joined_r0x00010033fad8;
                }
                break;
              }
              psVar34 = *(string **)(psVar34 + 8);
            } while (psVar34 != (string *)0x0);
          }
LAB_10033fa5c:
          uVar33 = (ulong)((int)uVar33 + 1);
        } while (uVar33 < local_17c0);
      }
      bVar11 = false;
joined_r0x00010033fad8:
      if (local_17d8 != 0) {
        uVar33 = 0;
        do {
          if (local_17e0 != (string *)0x0) {
            psVar34 = local_17e0;
            do {
              while (*(uint *)pIVar1 < *(uint *)(psVar34 + 0x1c)) {
                psVar34 = *(string **)psVar34;
                if (psVar34 == (string *)0x0) goto LAB_10033faf0;
              }
              if (*(uint *)pIVar1 <= *(uint *)(psVar34 + 0x1c)) {
                if (psVar34 != (string *)&local_17e0) {
                  *(uint *)(psVar34 + 0x20) = *(int *)(psVar34 + 0x20) + *(uint *)(pIVar1 + 4);
                  goto LAB_10033fa2c;
                }
                break;
              }
              psVar34 = *(string **)(psVar34 + 8);
            } while (psVar34 != (string *)0x0);
          }
LAB_10033faf0:
          uVar33 = (ulong)((int)uVar33 + 1);
        } while (uVar33 < local_17d8);
      }
      if (!bVar11) {
        uVar31 = *(uint *)pIVar1;
        if (uVar31 - 0xb < 4 || uVar31 == 1) {
          uVar42 = *(uint *)(pIVar1 + 4);
          psVar34 = local_17c8;
          psVar25 = (string *)&local_17c8;
          while (psVar37 = psVar25, psVar34 != (string *)0x0) {
            while (psVar25 = psVar34, *(uint *)(psVar25 + 0x1c) <= uVar31) {
              if (uVar31 <= *(uint *)(psVar25 + 0x1c)) goto LAB_10033fa24;
              psVar34 = *(string **)(psVar25 + 8);
              if (*(string **)(psVar25 + 8) == (string *)0x0) {
                psVar37 = psVar25 + 8;
                goto LAB_10033fb8c;
              }
            }
            psVar34 = *(string **)psVar25;
          }
LAB_10033fb8c:
          psVar13 = operator_new(0x28);
          *(uint *)(psVar13 + 0x1c) = uVar31;
          *(undefined4 *)(psVar13 + 0x20) = 0;
          *(undefined8 *)psVar13 = 0;
          *(undefined8 *)(psVar13 + 8) = 0;
          *(string **)(psVar13 + 0x10) = psVar25;
          *(string **)psVar37 = psVar13;
          if (*(string **)local_17d0 != (string *)0x0) {
            local_17d0 = *(string **)local_17d0;
          }
          FUN_10000b484(local_17c8,psVar13);
          local_17c0 = local_17c0 + 1;
          psVar25 = psVar13;
        }
        else {
          uVar42 = *(uint *)(pIVar1 + 4);
          psVar34 = local_17e0;
          psVar25 = (string *)&local_17e0;
          while (psVar37 = psVar25, psVar34 != (string *)0x0) {
            while (psVar25 = psVar34, *(uint *)(psVar25 + 0x1c) <= uVar31) {
              if (uVar31 <= *(uint *)(psVar25 + 0x1c)) goto LAB_10033fa24;
              psVar34 = *(string **)(psVar25 + 8);
              if (*(string **)(psVar25 + 8) == (string *)0x0) {
                psVar37 = psVar25 + 8;
                goto LAB_10033fc14;
              }
            }
            psVar34 = *(string **)psVar25;
          }
LAB_10033fc14:
          psVar13 = operator_new(0x28);
          *(uint *)(psVar13 + 0x1c) = uVar31;
          *(undefined4 *)(psVar13 + 0x20) = 0;
          *(undefined8 *)psVar13 = 0;
          *(undefined8 *)(psVar13 + 8) = 0;
          *(string **)(psVar13 + 0x10) = psVar25;
          *(string **)psVar37 = psVar13;
          if (*(string **)local_17e8 != (string *)0x0) {
            local_17e8 = *(string **)local_17e8;
          }
          FUN_10000b484(local_17e0,psVar13);
          local_17d8 = local_17d8 + 1;
          psVar25 = psVar13;
        }
LAB_10033fa24:
        *(uint *)(psVar25 + 0x20) = uVar42;
      }
LAB_10033fa2c:
      iVar43 = (int)psVar13;
      uVar41 = uVar41 + 1;
    } while (uVar41 != uVar24);
  }
  plVar26 = *(long **)(this_00 + 0x28);
  local_17f8 = 0;
  local_1810 = 0;
  local_1828 = 0;
  uStack_1821 = 0;
  local_1820 = 0;
  local_1840 = 0;
  uStack_1838 = 0;
  local_1860 = (undefined8 *******)0x0;
  uStack_1858 = 0;
  local_1850 = 0;
  local_1848 = (undefined8 *******)0x0;
  local_1800 = (undefined8 *******)0x0;
  local_17f0 = 0;
  local_1818 = (undefined8 *******)0x0;
  lStack_1808 = 0;
  local_1830 = (char *******)0x0;
  TStack_1819 = (TextParserImpl)0x0;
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
  Item::CanEquip(pIVar39);
  if (iVar43 == 0) {
    Item::CanUse(pIVar39,false);
    auVar50 = Item::IsQuest(pIVar39);
    psVar13 = (string *)&local_17c8;
    if (auVar50._0_4_ == 0) {
      uVar24 = Item::IsResgents(pIVar39);
      if ((((uVar24 & 1) != 0) || (Item::IsJunk(pIVar39), uVar24 != 0)) &&
         (*(int *)(param_2 + 0x118) != 0)) {
        Item::IsBinded(pIVar39);
        if (uVar24 == 0) {
          FUN_10001e3dc(&local_11b0,
                        *(undefined8 *)
                         (*(long *)(lVar44 + 0x1b8) + (ulong)*(uint *)(param_2 + 0x118) * 8));
          GetHtmlString(&local_11b0,&local_1818,1,ram0x000100fef810);
        }
        else {
          uVar38 = CStringManager::GetString(0x558);
          FUN_10001e3dc(&local_11b0,uVar38);
          GetHtmlString(&local_11b0,&local_1818,1,ram0x000100fef810);
        }
        if ((long)local_11a0 < 0) {
          operator_delete(local_11b0);
        }
        pppppppuVar3 = local_1818;
        if (-1 < lStack_1808) {
          pppppppuVar3 = &local_1818;
        }
        std::string::append((char *)&local_1800,(ulong)pppppppuVar3);
      }
    }
    else {
      _GetQuestString(auVar50._0_8_,auVar50._8_8_,psVar27);
    }
  }
  else {
    if (*(int *)(param_2 + 0x60) == 0) {
      if (*(int *)(param_2 + 0x5c) != 0) {
        pIVar14 = (Item *)CStringManager::GetString(0x61d);
        sVar15 = _strlen((char *)pIVar14);
        if (0x7ffffffffffffff6 < sVar15) {
                    /* WARNING: Subroutine does not return */
          FUN_100009bf0();
        }
        if (sVar15 < 0x17) {
          local_11a0 = CONCAT17((char)sVar15,(undefined7)local_11a0);
          psVar27 = (string *)&local_11b0;
        }
        else {
          uVar41 = (sVar15 & 0x7ffffffffffffff8) + 8;
          uVar33 = 0x19;
          if (uVar41 != 0x18) {
            uVar33 = uVar41;
          }
          psVar27 = operator_new(uVar33);
          local_11a0 = uVar33 | 0x8000000000000000;
          local_11b0 = psVar27;
          local_11a8 = sVar15;
        }
        _memmove(psVar27,pIVar14,sVar15);
        psVar27[sVar15] = (string)0x0;
        GetHtmlString(&local_11b0,&local_1818,1,ram0x000100fef810);
        goto LAB_10033ff98;
      }
    }
    else {
      pIVar14 = (Item *)CStringManager::GetString(0x616);
      sVar15 = _strlen((char *)pIVar14);
      if (0x7ffffffffffffff6 < sVar15) {
                    /* WARNING: Subroutine does not return */
        FUN_100009bf0();
      }
      if (sVar15 < 0x17) {
        local_11a0 = CONCAT17((char)sVar15,(undefined7)local_11a0);
        psVar27 = (string *)&local_11b0;
      }
      else {
        uVar41 = (sVar15 & 0x7ffffffffffffff8) + 8;
        uVar33 = 0x19;
        if (uVar41 != 0x18) {
          uVar33 = uVar41;
        }
        psVar27 = operator_new(uVar33);
        local_11a0 = uVar33 | 0x8000000000000000;
        local_11b0 = psVar27;
        local_11a8 = sVar15;
      }
      _memmove(psVar27,pIVar14,sVar15);
      psVar27[sVar15] = (string)0x0;
      GetHtmlString(&local_11b0,&local_1818,1,ram0x000100fef810);
LAB_10033ff98:
      if ((long)local_11a0 < 0) {
        operator_delete(local_11b0);
      }
      pppppppuVar3 = local_1818;
      if (-1 < lStack_1808) {
        pppppppuVar3 = &local_1818;
      }
      std::string::append((char *)&local_1800,(ulong)pppppppuVar3);
    }
    auVar50 = Item::IsBinded(pIVar39);
    if (auVar50._0_4_ == 0) {
      if (*(uint *)(param_2 + 0x118) != 0) {
        pIVar14 = *(Item **)(*(long *)(lVar44 + 0x1b8) + (ulong)*(uint *)(param_2 + 0x118) * 8);
        sVar15 = _strlen((char *)pIVar14);
        if (0x7ffffffffffffff6 < sVar15) {
                    /* WARNING: Subroutine does not return */
          FUN_100009bf0();
        }
        if (sVar15 < 0x17) {
          local_11a0 = CONCAT17((char)sVar15,(undefined7)local_11a0);
          psVar27 = (string *)&local_11b0;
        }
        else {
          uVar41 = (sVar15 & 0x7ffffffffffffff8) + 8;
          uVar33 = 0x19;
          if (uVar41 != 0x18) {
            uVar33 = uVar41;
          }
          psVar27 = operator_new(uVar33);
          local_11a0 = uVar33 | 0x8000000000000000;
          local_11b0 = psVar27;
          local_11a8 = sVar15;
        }
        _memmove(psVar27,pIVar14,sVar15);
        psVar27[sVar15] = (string)0x0;
        GetHtmlString(&local_11b0,&local_1818,1,ram0x000100fef810);
        goto LAB_100340128;
      }
    }
    else {
      pIVar14 = (Item *)CStringManager::GetString(0x558);
      sVar15 = _strlen((char *)pIVar14);
      if (0x7ffffffffffffff6 < sVar15) {
                    /* WARNING: Subroutine does not return */
        FUN_100009bf0();
      }
      if (sVar15 < 0x17) {
        local_11a0 = CONCAT17((char)sVar15,(undefined7)local_11a0);
        psVar27 = (string *)&local_11b0;
      }
      else {
        uVar41 = (sVar15 & 0x7ffffffffffffff8) + 8;
        uVar33 = 0x19;
        if (uVar41 != 0x18) {
          uVar33 = uVar41;
        }
        psVar27 = operator_new(uVar33);
        local_11a0 = uVar33 | 0x8000000000000000;
        local_11b0 = psVar27;
        local_11a8 = sVar15;
      }
      _memmove(psVar27,pIVar14,sVar15);
      psVar27[sVar15] = (string)0x0;
      GetHtmlString(&local_11b0,&local_1818,1,ram0x000100fef810);
LAB_100340128:
      if ((long)local_11a0 < 0) {
        operator_delete(local_11b0);
      }
      pppppppuVar3 = local_1818;
      if (-1 < lStack_1808) {
        pppppppuVar3 = &local_1818;
      }
      auVar50 = std::string::append((char *)&local_1800,(ulong)pppppppuVar3);
    }
    if (*(uint *)(param_2 + 4) == 3) {
LAB_100340274:
      iVar43 = *(int *)(param_2 + 0x20c);
      if (iVar43 < 2) {
        if (iVar43 != 0) {
          if (iVar43 == 1) {
            iVar43 = 0x7b5;
            goto LAB_1003405ac;
          }
          goto LAB_1003405c0;
        }
      }
      else {
        if (iVar43 == 2) {
          iVar43 = 0x7b6;
        }
        else {
          if (iVar43 != 3) goto LAB_1003405c0;
          iVar43 = 0x7b7;
        }
LAB_1003405ac:
        pcVar16 = (char *)CStringManager::GetString(iVar43);
        _sprintf((char *)&local_1b0,pcVar16);
LAB_1003405c0:
        std::string::assign((char *)&local_1830);
        GetHtmlString(&local_1830,&local_1818,1,ram0x000100fef810);
        pppppppuVar3 = local_1818;
        if (-1 < lStack_1808) {
          pppppppuVar3 = &local_1818;
        }
        auVar50 = std::string::append((char *)&local_1800,(ulong)pppppppuVar3);
      }
      if (*(int *)(param_2 + 0x208) != 0) {
        CStringManager::GetString(0x7c6);
        _sprintf((char *)&local_1b0,"%s %d");
        std::string::assign((char *)&local_1830);
        GetHtmlString(&local_1830,&local_1818,1,ram0x000100fef810);
        pppppppuVar3 = local_1818;
        if (-1 < lStack_1808) {
          pppppppuVar3 = &local_1818;
        }
        auVar50 = std::string::append((char *)&local_1800,(ulong)pppppppuVar3);
      }
    }
    else {
      Fill2ProtoToLine(*(undefined8 *)
                        (*(long *)(lVar44 + 0x188) + (ulong)*(uint *)(param_2 + 0x2c) * 8),
                       *(undefined8 *)
                        (*(long *)(lVar44 + (ulong)*(uint *)(param_2 + 4) * 0x18 + 0x20) +
                        (ulong)*(uint *)(param_2 + 8) * 8),&local_1818,plVar26);
      pppppppuVar3 = local_1818;
      if (-1 < lStack_1808) {
        pppppppuVar3 = &local_1818;
      }
      auVar50 = std::string::append((char *)&local_1800,(ulong)pppppppuVar3);
      if (*(int *)(param_2 + 4) == 3) goto LAB_100340274;
      if (*(int *)(param_2 + 4) == 4) {
        iVar43 = *(int *)(param_2 + 0xd8);
        if (iVar43 != 0) {
          pcVar16 = (char *)CStringManager::GetString(299);
          _sprintf((char *)&local_1b0,pcVar16);
          std::string::assign((char *)&local_1830);
          puVar12 = (uint *)((long)&DAT_100fef80e + 2);
          if (iVar43 != *(int *)(param_2 + 0xd8)) {
            puVar12 = &DAT_100fef81c;
          }
          GetHtmlString(&local_1830,&local_1818,1,*puVar12);
          pppppppuVar3 = local_1818;
          if (-1 < lStack_1808) {
            pppppppuVar3 = &local_1818;
          }
          auVar50 = std::string::append((char *)&local_1800,(ulong)pppppppuVar3);
        }
      }
      else {
        fVar47 = *(float *)(param_2 + 0xc0);
        fVar45 = *(float *)(param_2 + 0xc4);
        _sprintf((char *)&local_1b0,
                 *(char **)(*(long *)(lVar44 + 0x1d0) + (ulong)*(uint *)(param_2 + 200) * 8));
        if ((fVar47 != 0.0) || (fVar45 != 0.0)) {
          std::string::assign((char *)&local_1848);
        }
        uVar48 = *(undefined4 *)(param_2 + 0xdc);
        pcVar16 = (char *)CStringManager::GetString(0x125);
        NEON_ucvtf(uVar48);
        _sprintf((char *)&local_1b0,pcVar16);
        std::string::assign((char *)&local_1860);
        if ((8 < CStringManager::m_nLanguage) ||
           ((1 << (ulong)(CStringManager::m_nLanguage & 0x1f) & 0x1c1U) == 0)) {
          lVar35 = FUN_10005e464(&local_1860,".",0);
          if (lVar35 != -1) {
            pppppppuVar3 = local_1860;
            if (-1 < local_1850) {
              pppppppuVar3 = &local_1860;
            }
            *(undefined1 *)((long)pppppppuVar3 + lVar35) = 0x2c;
          }
        }
        uVar41 = local_1840;
        if (-1 < (long)uStack_1838) {
          uVar41 = uStack_1838 >> 0x38;
        }
        puVar12 = (uint *)((long)&DAT_100fef80e + 2);
        if (uVar41 != 0) {
          puVar2 = puVar12;
          if (*(int *)(param_2 + 200) != 0) {
            puVar2 = &DAT_100fef81c;
          }
          GetHtmlString(&local_1848,&local_1818,1,*puVar2);
          pppppppuVar3 = local_1818;
          if (-1 < lStack_1808) {
            pppppppuVar3 = &local_1818;
          }
          std::string::append((char *)&local_1800,(ulong)pppppppuVar3);
        }
        puVar2 = puVar12;
        if (*(int *)(param_2 + 200) != 0) {
          puVar2 = &DAT_100fef81c;
        }
        GetHtmlString(&local_1860,&local_1818,1,*puVar2);
        pppppppuVar3 = local_1818;
        if (-1 < lStack_1808) {
          pppppppuVar3 = &local_1818;
        }
        std::string::append((char *)&local_1800,(ulong)pppppppuVar3);
        if (0.0 < *(float *)(param_2 + 0xd0)) {
          local_11a0 = CONCAT17(2,(undefined7)local_11a0);
          local_11b0 = (string *)CONCAT53(local_11b0._3_5_,0x202b);
          std::string::append((char *)&local_11b0);
          psVar27 = local_11b0;
          if (-1 < (long)local_11a0) {
            psVar27 = (string *)&local_11b0;
          }
          _sprintf((char *)&local_1b0,(char *)psVar27);
          std::string::assign((char *)&local_1848);
          if (*(int *)(param_2 + 0xd4) != 0) {
            puVar12 = &DAT_100fef81c;
          }
          GetHtmlString(&local_1848,&local_1818,1,*puVar12);
          pppppppuVar3 = local_1818;
          if (-1 < lStack_1808) {
            pppppppuVar3 = &local_1818;
          }
          std::string::append((char *)&local_1800,(ulong)pppppppuVar3);
          if ((long)local_11a0 < 0) {
            operator_delete(local_11b0);
          }
        }
        pcVar16 = (char *)CStringManager::GetString(0x126);
        _sprintf((char *)&local_1b0,pcVar16);
        std::string::assign((char *)&local_1848);
        if ((8 < CStringManager::m_nLanguage) ||
           ((1 << (ulong)(CStringManager::m_nLanguage & 0x1f) & 0x1c1U) == 0)) {
          lVar35 = FUN_10005e464(&local_1848,".",0);
          if (lVar35 != -1) {
            pppppppuVar3 = local_1848;
            if (-1 < (long)uStack_1838) {
              pppppppuVar3 = &local_1848;
            }
            *(undefined1 *)((long)pppppppuVar3 + lVar35) = 0x2c;
          }
        }
        GetHtmlString(&local_1848,&local_1818,1,ram0x000100fef810);
        pppppppuVar3 = local_1818;
        if (-1 < lStack_1808) {
          pppppppuVar3 = &local_1818;
        }
        auVar50 = std::string::append((char *)&local_1800,(ulong)pppppppuVar3);
      }
    }
    if (local_17d0 != (string *)&local_17c8) {
      psVar27 = local_17d0;
      do {
        _sprintf((char *)&local_1b0,
                 *(char **)(*(long *)(lVar44 + 0x1a0) + (ulong)*(uint *)(psVar27 + 0x1c) * 8));
        std::string::assign((char *)&local_1848);
        pIVar14 = (Item *)((ulong)pIVar14 & 0xffffffff00000000 | (ulong)ram0x000100fef810);
        GetHtmlString(&local_1848,&local_1818,1,pIVar14);
        pppppppuVar3 = local_1818;
        if (-1 < lStack_1808) {
          pppppppuVar3 = &local_1818;
        }
        auVar50 = std::string::append((char *)&local_1800,(ulong)pppppppuVar3);
        psVar13 = *(string **)(psVar27 + 8);
        psVar34 = psVar27;
        if (*(string **)(psVar27 + 8) == (string *)0x0) {
          do {
            psVar27 = *(string **)(psVar34 + 0x10);
            bVar11 = psVar34 != *(string **)psVar27;
            psVar34 = psVar27;
          } while (bVar11);
        }
        else {
          do {
            psVar27 = psVar13;
            psVar13 = *(string **)psVar27;
          } while (*(string **)psVar27 != (string *)0x0);
        }
      } while (psVar27 != (string *)&local_17c8);
    }
    if (1 < *(uint *)(param_2 + 0x40)) {
      auVar50 = _GetReqLevelString(auVar50._0_8_,pIVar39,param_2,(string *)&local_1800);
    }
    if (*(int *)(param_2 + 0x34) != 0) {
      _GetAllowableClassString(auVar50._0_8_,auVar50._8_8_,param_2,(string *)&local_1800);
    }
    psVar13 = local_17e8;
    if (local_17e8 == (string *)&local_17e0) {
      iVar43 = 0;
    }
    else {
      iVar40 = 0;
      do {
        iVar43 = *(int *)(psVar13 + 0x20);
        if (*(uint *)(psVar13 + 0x1c) != 0x15) {
          _sprintf((char *)&local_1b0,
                   *(char **)(*(long *)(lVar44 + 0x1a0) + (ulong)*(uint *)(psVar13 + 0x1c) * 8));
          std::string::assign((char *)&local_1848);
          pIVar14 = (Item *)((ulong)pIVar14 & 0xffffffff00000000 | (ulong)DAT_100fef81c);
          GetHtmlString(&local_1848,&local_1818,1,pIVar14);
          pppppppuVar3 = local_1818;
          if (-1 < lStack_1808) {
            pppppppuVar3 = &local_1818;
          }
          std::string::append((char *)&local_1800,(ulong)pppppppuVar3);
          iVar43 = iVar40;
        }
        psVar27 = *(string **)(psVar13 + 8);
        psVar34 = psVar13;
        if (*(string **)(psVar13 + 8) == (string *)0x0) {
          do {
            psVar13 = *(string **)(psVar34 + 0x10);
            bVar11 = psVar34 != *(string **)psVar13;
            psVar34 = psVar13;
          } while (bVar11);
        }
        else {
          do {
            psVar13 = psVar27;
            psVar27 = *(string **)psVar13;
          } while (*(string **)psVar13 != (string *)0x0);
        }
        iVar40 = iVar43;
      } while (psVar13 != (string *)&local_17e0);
    }
    if (*(int *)(param_2 + 0x144) + iVar43 != 0) {
      pcVar16 = (char *)CStringManager::GetString(0xe7);
      _sprintf((char *)&local_1b0,pcVar16);
      std::string::assign((char *)&local_1848);
      GetHtmlString(&local_1848,&local_1818,1,DAT_100fef81c);
      pppppppuVar3 = local_1818;
      if (-1 < lStack_1808) {
        pppppppuVar3 = &local_1818;
      }
      std::string::append((char *)&local_1800,(ulong)pppppppuVar3);
    }
  }
  local_1878 = (void *)0x0;
  uStack_1870 = 0;
  local_1868 = 0;
  pCVar17 = DatabaseMgr::GetTable<SpellPrototype>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
  SpellPrototype::SpellPrototype((SpellPrototype *)local_19c8);
  SpellPrototype::SpellPrototype(aSStack_1b18);
  pCVar18 = pCVar17;
  if (*(int *)(param_2 + 0xe8) == 0) {
    iVar43 = *(int *)(param_2 + 0x100);
  }
  else {
    (**(code **)(*(long *)pCVar17 + 0x18))(pCVar17,*(int *)(param_2 + 0xe8),local_19c8);
    if (((int)pCVar17 != 0) &&
       (CDbStringMgr<String_Spell>::GetUtf8String
                  (local_1994,&local_11b0,*(undefined4 *)PTR_m_curLang_100f7d5c0), (int)pCVar17 != 0
       )) {
      std::string::assign((char *)&local_1830);
      pCVar18 = *(CTableCache **)PTR_s_instance_100f7db10;
      TextParserImpl::Parse((TextParserImpl *)pCVar18,(string *)&local_1830,(string *)&local_1878);
      psVar13 = (string *)(ulong)DAT_100fef820;
      GetHtmlString(&local_1878,&local_1818,1,psVar13);
      pppppppuVar3 = local_1818;
      if (-1 < lStack_1808) {
        pppppppuVar3 = &local_1818;
      }
      std::string::append((char *)&local_1800,(ulong)pppppppuVar3);
    }
    iVar43 = *(int *)(param_2 + 0x100);
  }
  if (iVar43 != 0) {
    (**(code **)(*(long *)pCVar17 + 0x18))(pCVar17,iVar43,local_19c8);
    if (((int)pCVar18 != 0) &&
       (CDbStringMgr<String_Spell>::GetUtf8String
                  (local_1994,&local_11b0,*(undefined4 *)PTR_m_curLang_100f7d5c0), (int)pCVar18 != 0
       )) {
      std::string::assign((char *)&local_1830);
      pCVar18 = *(CTableCache **)PTR_s_instance_100f7db10;
      TextParserImpl::Parse((TextParserImpl *)pCVar18,(string *)&local_1830,(string *)&local_1878);
      GetHtmlString(&local_1878,&local_1818,1,
                    (ulong)psVar13 & 0xffffffff00000000 | (ulong)DAT_100fef820);
      pppppppuVar3 = local_1818;
      if (-1 < lStack_1808) {
        pppppppuVar3 = &local_1818;
      }
      std::string::append((char *)&local_1800,(ulong)pppppppuVar3);
    }
  }
  CDbStringMgr<String_Item>::GetUtf8String
            (*(undefined4 *)(param_2 + 0x11c),&local_11b0,*(undefined4 *)PTR_m_curLang_100f7d560);
  if ((int)pCVar18 != 0) {
    std::string::assign((char *)&local_1818);
    this_02 = *(TextParserImpl **)PTR_s_instance_100f7db10;
    TextParserImpl::Parse(this_02,(string *)&local_1818,(string *)&local_1830);
    if ((char)TStack_1819 < '\0') {
      pppppppcVar32 = local_1830;
      if (CONCAT17(uStack_1821,local_1828) != 0) goto LAB_100340be4;
    }
    else if (TStack_1819 != (TextParserImpl)0x0) {
      pppppppcVar32 = (char *******)&local_1830;
LAB_100340be4:
      if (*(char *)pppppppcVar32 == ' ') {
        if (*(char *)((long)pppppppcVar32 + 1) != '\0') {
LAB_100340c0c:
          uStack_16a0 = CONCAT17(1,(undefined7)uStack_16a0);
          local_16b0 = (void *)CONCAT62(local_16b0._2_6_,0x22);
          pppppppcVar32 = local_1830;
          if (-1 < (char)TStack_1819) {
            pppppppcVar32 = (char *******)&local_1830;
          }
          puVar23 = (undefined8 *)std::string::append((char *)&local_16b0,(ulong)pppppppcVar32);
          uStack_15a8 = puVar23[1];
          local_15b0 = (char *)*puVar23;
          local_15a0 = (char *)puVar23[2];
          puVar23[1] = 0;
          puVar23[2] = 0;
          *puVar23 = 0;
          local_1720 = CONCAT17(1,(undefined7)local_1720);
          local_1730 = (void *)CONCAT62(local_1730._2_6_,0x22);
          this_02 = (TextParserImpl *)std::string::append((char *)&local_15b0,(ulong)&local_1730);
          pppppppcVar32 = *(char ********)this_02;
          local_17b0 = (undefined7)*(undefined8 *)(this_02 + 8);
          uVar38 = *(undefined8 *)(this_02 + 0xf);
          uStack_17a9 = (undefined1)uVar38;
          local_17a8 = (float)((ulong)uVar38 >> 8);
          local_17a4._0_3_ = (undefined3)((ulong)uVar38 >> 0x28);
          TVar5 = this_02[0x17];
          *(undefined8 *)(this_02 + 8) = 0;
          *(undefined8 *)(this_02 + 0x10) = 0;
          *(undefined8 *)this_02 = 0;
          if ((char)TStack_1819 < '\0') {
            operator_delete(local_1830);
          }
          local_1828 = local_17b0;
          uStack_1821 = uStack_17a9;
          local_1820 = (undefined7)
                       (CONCAT35(local_17a4._0_3_,CONCAT41(local_17a8,uStack_17a9)) >> 8);
          local_1830 = pppppppcVar32;
          TStack_1819 = TVar5;
          if (local_1720 < 0) {
            operator_delete(local_1730);
          }
          if ((long)local_15a0 < 0) {
            operator_delete(local_15b0);
          }
          if (uStack_16a0 < 0) {
            operator_delete(local_16b0);
          }
        }
      }
      else if (*(char *)pppppppcVar32 != ' ') goto LAB_100340c0c;
    }
    Item::CanUse(pIVar39,false);
    uVar38 = 0xff226aff;
    if (((uint)this_02 & (uint)(*(int *)(param_2 + 300) != 0)) == 0) {
      uVar38 = 0xff182658;
    }
    GetHtmlString(&local_1830,&local_1818,1,uVar38);
    pppppppuVar3 = local_1818;
    if (-1 < lStack_1808) {
      pppppppuVar3 = &local_1818;
    }
    std::string::append((char *)&local_1800,(ulong)pppppppuVar3);
  }
  pIVar19 = (ItemPrototype *)Item::IsMagicBook(pIVar39);
  if ((((ulong)pIVar19 & 1) == 0) &&
     (pIVar19 = (ItemPrototype *)Item::GetProto(pIVar39), *(int *)(pIVar19 + 4) != 0xe)) {
    Item::CanEquip(pIVar39);
    extraout_w0 = (int)pIVar19;
    if (extraout_w0 == 0) {
      if (*(int *)(pIVar39 + 0x2c) == 7) {
        local_1b34 = 0;
        this_04 = *(BusinessSkillData **)PTR_s_instance_100f7db40;
        BusinessSkillData::BusinessSkillLearnState(this_04,param_2,&local_1b34);
        if (((((int)this_04 == 2) &&
             (*(int *)(param_2 + 0x4c) != 0 || *(int *)(param_2 + 0x50) != 0)) &&
            ((uVar24 = (**(code **)(*(long *)pCVar17 + 0x18))
                                 (pCVar17,*(int *)(param_2 + 0x4c),local_19c8), (uVar24 & 1) != 0 ||
             ((**(code **)(*(long *)pCVar17 + 0x18))
                        (pCVar17,*(undefined4 *)(param_2 + 0x50),local_19c8), uVar24 != 0)))) &&
           (CDbStringMgr<String_Spell>::GetUtf8String
                      (local_199c,&local_15b0,*(undefined4 *)PTR_m_curLang_100f7d5c0), uVar24 != 0))
        {
          std::string::assign((char *)&local_1830);
          TextParserImpl::Parse
                    (*(TextParserImpl **)PTR_s_instance_100f7db10,(string *)&local_1830,
                     (string *)&local_1818);
          FUN_10001e3dc(&local_17b0,"%s");
          pcVar16 = (char *)CONCAT17(uStack_17a9,local_17b0);
          if (-1 < (long)local_17a0) {
            pcVar16 = (char *)&local_17b0;
          }
          _sprintf((char *)&local_16b0,pcVar16);
          uVar38 = CStringManager::GetString(0x527);
          FUN_10001e3dc(local_1b30,uVar38);
          GetHtmlString(local_1b30,&local_1818,1,ram0x000100fef810);
          pppppppuVar3 = local_1818;
          if (-1 < lStack_1808) {
            pppppppuVar3 = &local_1818;
          }
          std::string::append((char *)&local_1800,(ulong)pppppppuVar3);
          std::string::assign((char *)local_1b30);
          pIVar19 = (ItemPrototype *)Item::GetProto(pIVar39);
          IsItemRequireSpellLearned(pIVar19);
          lVar44 = 0xc;
          if (((uint)pIVar19 & (uint)(local_1b34 < 1)) == 0) {
            lVar44 = 0x10;
          }
          GetHtmlString(local_1b30,&local_1818,1,*(undefined4 *)((long)&DAT_100fef7d0 + lVar44));
          pppppppuVar3 = local_1818;
          if (-1 < lStack_1808) {
            pppppppuVar3 = &local_1818;
          }
          std::string::append((char *)&local_1800,(ulong)pppppppuVar3);
          if (0 < local_1b34) {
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
            local_1730 = (void *)0x0;
            uStack_1718 = 0;
            local_1720 = 0;
            _sprintf((char *)&local_1730," %d");
            std::string::assign((char *)local_1b30);
            GetHtmlString(local_1b30,&local_1818,0,ram0x000100fef7e0);
            pppppppuVar3 = local_1818;
            if (-1 < lStack_1808) {
              pppppppuVar3 = &local_1818;
            }
            std::string::append((char *)&local_1800,(ulong)pppppppuVar3);
          }
          if (local_1b19 < '\0') {
            operator_delete(local_1b30[0]);
          }
          if ((long)local_17a0 < 0) {
            local_1b30[0] = (void *)CONCAT17(uStack_17a9,local_17b0);
            goto LAB_1003414a8;
          }
        }
      }
    }
    else if (((*(int *)(pIVar39 + 0xf4) != 0) &&
             ((**(code **)(*(long *)pCVar17 + 0x18))(pCVar17,*(int *)(pIVar39 + 0xf4),local_19c8),
             extraout_w0 != 0)) &&
            (CDbStringMgr<String_Spell>::GetUtf8String
                       (local_199c,&local_1730,*(undefined4 *)PTR_m_curLang_100f7d5c0),
            extraout_w0 != 0)) {
      if (local_1998 == 0) {
        _sprintf((char *)&local_16b0,(char *)&local_1730);
      }
      else {
        FUN_10001e3dc(&local_15b0,"%s %s");
        pcVar16 = local_15b0;
        if (-1 < (long)local_15a0) {
          pcVar16 = (char *)&local_15b0;
        }
        _sprintf((char *)&local_16b0,pcVar16);
        if ((long)local_15a0 < 0) {
          operator_delete(local_15b0);
        }
      }
      iVar43 = *(int *)(pIVar39 + 0xf8);
      System::CurrentTimeMillis();
      uVar24 = iVar43 - extraout_w0 & (iVar43 - extraout_w0 >> 0x1f ^ 0xffffffffU);
      uVar31 = uVar24 / 60000;
      CStringManager::UniformTime
                ((char *)&local_17b0,0x80,-1,-1,-1,(uint)((ulong)uVar24 * 0x4a90be59 >> 0x34),
                 uVar31 + (uVar31 * 0x8889 >> 0x15) * -0x3c & 0xffff,-1);
      pcVar16 = (char *)CStringManager::GetString(0x530);
      _sprintf((char *)&local_15b0,pcVar16);
      FUN_10001e3dc(local_1b30,&local_15b0);
      GetHtmlString(local_1b30,&local_1818,1,DAT_100fef7f8);
      pppppppuVar3 = local_1818;
      if (-1 < lStack_1808) {
        pppppppuVar3 = &local_1818;
      }
      std::string::append((char *)&local_1800,(ulong)pppppppuVar3);
      if (local_1b19 < '\0') {
LAB_1003414a8:
        operator_delete(local_1b30[0]);
      }
    }
  }
  else {
    SpellLearnState(param_2);
    puVar9 = PTR_s_instance_100f7dbe0;
    puVar8 = PTR_m_curLang_100f7d5c0;
    if (((int)pIVar19 == 2) && (*(int *)(param_2 + 0x4c) != 0 || *(int *)(param_2 + 0x50) != 0)) {
      lVar44 = 0;
      bVar11 = true;
      do {
        bVar30 = bVar11;
        (**(code **)(*(long *)pCVar17 + 0x18))
                  (pCVar17,*(undefined4 *)(param_2 + 0x4c + lVar44 * 4),local_19c8);
        if ((int)pIVar19 != 0) {
          this_03 = (Hero *)ObjectMgr::GetHero(*(ObjectMgr **)puVar9);
          pIVar19 = (ItemPrototype *)Hero::HasSpell(this_03,local_19c8[0]);
          if ((((ulong)pIVar19 & 1) == 0) &&
             (CDbStringMgr<String_Spell>::GetUtf8String
                        (local_199c,&local_15b0,*(undefined4 *)puVar8), (int)pIVar19 != 0)) {
            std::string::assign((char *)&local_1830);
            TextParserImpl::Parse
                      (*(TextParserImpl **)PTR_s_instance_100f7db10,(string *)&local_1830,
                       (string *)&local_1818);
            local_1720 = CONCAT17(5,(undefined7)local_1720);
            local_1730 = (void *)CONCAT26(local_1730._6_2_,0x7325207325);
            _sprintf((char *)&local_16b0,(char *)&local_1730);
            pcVar16 = (char *)CStringManager::GetString(0x527);
            sVar15 = _strlen(pcVar16);
            if (0x7ffffffffffffff6 < sVar15) {
                    /* WARNING: Subroutine does not return */
              FUN_100009bf0();
            }
            if (sVar15 < 0x17) {
              local_17a0 = CONCAT17((char)sVar15,(undefined7)local_17a0);
              puVar21 = &local_17b0;
            }
            else {
              uVar41 = (sVar15 & 0x7ffffffffffffff8) + 8;
              uVar33 = 0x19;
              if (uVar41 != 0x18) {
                uVar33 = uVar41;
              }
              puVar21 = operator_new(uVar33);
              local_17a0 = uVar33 | 0x8000000000000000;
              local_17b0 = SUB87(puVar21,0);
              uStack_17a9 = (undefined1)((ulong)puVar21 >> 0x38);
              local_17a8 = (float)sVar15;
              local_17a4 = (float)(sVar15 >> 0x20);
            }
            _memmove(puVar21,pcVar16,sVar15);
            *(undefined1 *)((long)puVar21 + sVar15) = 0;
            local_1b70 = local_1b70 & 0xffffffff00000000;
            GetHtmlString(&local_17b0,&local_1818,1);
            pppppppuVar3 = local_1818;
            if (-1 < lStack_1808) {
              pppppppuVar3 = &local_1818;
            }
            std::string::append((char *)&local_1800,(ulong)pppppppuVar3);
            std::string::assign((char *)&local_17b0);
            pIVar19 = (ItemPrototype *)Item::GetProto(pIVar39);
            IsItemRequireSpellLearned(pIVar19);
            GetHtmlString(&local_17b0,&local_1818,1);
            pppppppuVar3 = local_1818;
            if (-1 < lStack_1808) {
              pppppppuVar3 = &local_1818;
            }
            std::string::append((char *)&local_1800,(ulong)pppppppuVar3);
            if ((long)local_17a0 < 0) {
              operator_delete((void *)CONCAT17(uStack_17a9,local_17b0));
            }
          }
        }
        lVar44 = 1;
        bVar11 = false;
      } while (bVar30);
    }
  }
  uVar38 = Item::GetExpireDuration(pIVar39);
  if ((uint)uVar38 != 0) {
    uStack_14c8 = 0;
    local_14d0 = 0;
    uStack_14b8 = 0;
    uStack_14c0 = 0;
    uStack_14e8 = 0;
    local_14f0 = 0;
    uStack_14d8 = 0;
    uStack_14e0 = 0;
    uStack_1508 = 0;
    local_1510 = 0;
    uStack_14f8 = 0;
    uStack_1500 = 0;
    uStack_1528 = 0;
    local_1530 = 0;
    uStack_1518 = 0;
    uStack_1520 = 0;
    uStack_1548 = 0;
    local_1550 = 0;
    uStack_1538 = 0;
    uStack_1540 = 0;
    uStack_1568 = 0;
    local_1570 = 0;
    uStack_1558 = 0;
    uStack_1560 = 0;
    uStack_1588 = 0;
    local_1590 = 0;
    uStack_1578 = 0;
    uStack_1580 = 0;
    uStack_15a8 = 0;
    local_15b0 = (char *)0x0;
    local_1598 = 0;
    local_15a0 = (char *)0x0;
    uStack_15c8 = 0;
    local_15d0 = 0;
    uStack_15b8 = 0;
    uStack_15c0 = 0;
    uStack_15e8 = 0;
    local_15f0 = 0;
    uStack_15d8 = 0;
    uStack_15e0 = 0;
    uStack_1608 = 0;
    local_1610 = 0;
    uStack_15f8 = 0;
    uStack_1600 = 0;
    uStack_1628 = 0;
    local_1630 = 0;
    uStack_1618 = 0;
    uStack_1620 = 0;
    uStack_1648 = 0;
    local_1650 = 0;
    uStack_1638 = 0;
    uStack_1640 = 0;
    uStack_1668 = 0;
    local_1670 = 0;
    uStack_1658 = 0;
    uStack_1660 = 0;
    uStack_1688 = 0;
    local_1690 = 0;
    uStack_1678 = 0;
    uStack_1680 = 0;
    uStack_16a8 = 0;
    local_16b0 = (void *)0x0;
    uStack_1698 = 0;
    uStack_16a0 = 0;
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
    local_1730 = (void *)0x0;
    uStack_1718 = 0;
    local_1720 = 0;
    if ((uint)uVar38 < 0xe10) {
      pcVar16 = (char *)CStringManager::GetString(0x656);
      _snprintf((char *)&local_1730,0x80,pcVar16);
    }
    else {
      TranslateTime(uVar38,&local_1730,0x80,4);
    }
    pcVar16 = (char *)CStringManager::GetString(0x65a);
    _snprintf((char *)&local_15b0,0x100,pcVar16);
    _snprintf((char *)&local_16b0,0x100,"\n\n%s");
    std::string::assign((char *)&local_1830);
    GetHtmlString(&local_1830,&local_1818,0,DAT_100fef7f8);
    pppppppuVar3 = local_1818;
    if (-1 < lStack_1808) {
      pppppppuVar3 = &local_1818;
    }
    std::string::append((char *)&local_1800,(ulong)pppppppuVar3);
  }
  plVar28 = (long *)PTR_s_instance_100f7db78;
  if (((*(int *)(*(long *)(*(long *)PTR_s_instance_100f7db78 + 0x380) + 0x5c8) == 7) &&
      (0 < *(int *)(param_2 + 0x248))) && (0 < *(int *)(param_2 + 0x25c))) {
    std::string::append((char *)&local_1800);
    pcVar16 = (char *)CStringManager::GetString(0x776);
    sVar15 = _strlen(pcVar16);
    if (0x7ffffffffffffff6 < sVar15) {
                    /* WARNING: Subroutine does not return */
      FUN_100009bf0();
    }
    if (sVar15 < 0x17) {
      local_15a0 = (char *)CONCAT17((char)sVar15,(undefined7)local_15a0);
      pcVar20 = (char *)&local_15b0;
    }
    else {
      uVar41 = (sVar15 & 0x7ffffffffffffff8) + 8;
      uVar33 = 0x19;
      if (uVar41 != 0x18) {
        uVar33 = uVar41;
      }
      pcVar20 = operator_new(uVar33);
      local_15a0 = (char *)(uVar33 | 0x8000000000000000);
      local_15b0 = pcVar20;
      uStack_15a8 = sVar15;
    }
    _memmove(pcVar20,pcVar16,sVar15);
    pcVar20[sVar15] = '\0';
    GetHtmlString(&local_15b0,&local_1818,1,ram0x000100fef810);
    plVar28 = (long *)PTR_s_instance_100f7db78;
    if ((long)local_15a0 < 0) {
      operator_delete(local_15b0);
    }
    pppppppuVar3 = local_1818;
    if (-1 < lStack_1808) {
      pppppppuVar3 = &local_1818;
    }
    std::string::append((char *)&local_1800,(ulong)pppppppuVar3);
    pCVar18 = DatabaseMgr::GetTable<ItemPrototype>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
    uVar41 = 0;
    puVar23 = (undefined8 *)PTR_s_instance_100f7dbe0;
LAB_100341734:
    do {
      iVar43 = (int)uVar41;
      if ((4 < iVar43) || (*(int *)(param_2 + (long)iVar43 * 4 + 0x248) < 1)) break;
      uVar41 = (ulong)iVar43;
      pIVar19 = param_2 + uVar41 * 4 + 0x248;
      while ((int)*(uint *)(pIVar19 + 0x14) < 1) {
        if (3 < (long)uVar41) goto LAB_100341aa0;
        uVar41 = uVar41 + 1;
        pIVar19 = pIVar19 + 4;
        if ((int)*(uint *)pIVar19 < 1) goto LAB_100341aa0;
      }
      ItemPrototype::ItemPrototype((ItemPrototype *)&local_15b0);
      uVar33 = (**(code **)(*(long *)pCVar18 + 0x18))(pCVar18,*(uint *)pIVar19,&local_15b0);
      if ((uVar33 & 1) == 0) {
LAB_100341a1c:
        bVar11 = false;
        uVar41 = (ulong)((int)uVar41 + 1);
      }
      else {
        uStack_15c8 = 0;
        local_15d0 = 0;
        uStack_15b8 = 0;
        uStack_15c0 = 0;
        uStack_15e8 = 0;
        local_15f0 = 0;
        uStack_15d8 = 0;
        uStack_15e0 = 0;
        uStack_1608 = 0;
        local_1610 = 0;
        uStack_15f8 = 0;
        uStack_1600 = 0;
        uStack_1628 = 0;
        local_1630 = 0;
        uStack_1618 = 0;
        uStack_1620 = 0;
        uStack_1648 = 0;
        local_1650 = 0;
        uStack_1638 = 0;
        uStack_1640 = 0;
        uStack_1668 = 0;
        local_1670 = 0;
        uStack_1658 = 0;
        uStack_1660 = 0;
        uStack_1688 = 0;
        local_1690 = 0;
        uStack_1678 = 0;
        uStack_1680 = 0;
        uStack_16a8 = 0;
        local_16b0 = (void *)0x0;
        uStack_1698 = 0;
        uStack_16a0 = 0;
        uVar33 = CDbStringMgr<String_Item>::GetUtf8String
                           (uStack_15a8._4_4_,&local_16b0,*(undefined4 *)PTR_m_curLang_100f7d560);
        if ((uVar33 & 1) == 0) goto LAB_100341a1c;
        lVar44 = ObjectMgr::GetHero((ObjectMgr *)*puVar23);
        this_05 = *(ItemStorage **)(lVar44 + 0x8900);
        if (this_05 != (ItemStorage *)0x0) {
          ItemStorage::GetItemCount(this_05,*(uint *)pIVar19,false);
          uVar24 = *(uint *)(pIVar19 + 0x14);
          uStack_1728 = 0;
          local_1730 = (void *)0x0;
          uStack_1718 = 0;
          local_1720 = 0;
          _snprintf((char *)&local_1730,0x20,"%d ");
          sVar15 = _strlen((char *)&local_1730);
          if (0x7ffffffffffffff6 < sVar15) {
                    /* WARNING: Subroutine does not return */
            FUN_100009bf0();
          }
          if (sVar15 < 0x17) {
            local_17a0 = CONCAT17((char)sVar15,(undefined7)local_17a0);
            puVar21 = &local_17b0;
          }
          else {
            uVar33 = (sVar15 & 0x7ffffffffffffff8) + 8;
            uVar4 = 0x19;
            if (uVar33 != 0x18) {
              uVar4 = uVar33;
            }
            puVar21 = operator_new(uVar4);
            local_17a0 = uVar4 | 0x8000000000000000;
            local_17b0 = SUB87(puVar21,0);
            uStack_17a9 = (undefined1)((ulong)puVar21 >> 0x38);
            local_17a8 = (float)sVar15;
            local_17a4 = (float)(sVar15 >> 0x20);
          }
          _memcpy(puVar21,&local_1730,sVar15);
          *(undefined1 *)((long)puVar21 + sVar15) = 0;
          uVar31 = uVar6;
          if ((int)this_05 < 1 || (int)this_05 < (int)uVar24) {
            uVar31 = ram0x000100fef7e0;
          }
          local_1b70 = local_1b70 & 0xffffffff00000000 | (ulong)uVar31;
          GetHtmlString(&local_17b0,&local_1818,1,local_1b70);
          plVar28 = (long *)PTR_s_instance_100f7db78;
          if ((long)local_17a0 < 0) {
            operator_delete((void *)CONCAT17(uStack_17a9,local_17b0));
          }
          pppppppuVar3 = local_1818;
          if (-1 < lStack_1808) {
            pppppppuVar3 = &local_1818;
          }
          std::string::append((char *)&local_1800,(ulong)pppppppuVar3);
          sVar15 = _strlen((char *)&local_16b0);
          if (0x7ffffffffffffff6 < sVar15) {
                    /* WARNING: Subroutine does not return */
            FUN_100009bf0();
          }
          if (sVar15 < 0x17) {
            local_17a0 = CONCAT17((char)sVar15,(undefined7)local_17a0);
            puVar21 = &local_17b0;
          }
          else {
            uVar33 = (sVar15 & 0x7ffffffffffffff8) + 8;
            uVar4 = 0x19;
            if (uVar33 != 0x18) {
              uVar4 = uVar33;
            }
            puVar21 = operator_new(uVar4);
            local_17a0 = uVar4 | 0x8000000000000000;
            local_17b0 = SUB87(puVar21,0);
            uStack_17a9 = (undefined1)((ulong)puVar21 >> 0x38);
            local_17a8 = (float)sVar15;
            local_17a4 = (float)(sVar15 >> 0x20);
          }
          _memcpy(puVar21,&local_16b0,sVar15);
          *(undefined1 *)((long)puVar21 + sVar15) = 0;
          GetHtmlString(&local_17b0,&local_1818,0);
          puVar23 = (undefined8 *)PTR_s_instance_100f7dbe0;
          if ((long)local_17a0 < 0) {
            operator_delete((void *)CONCAT17(uStack_17a9,local_17b0));
          }
          pppppppuVar3 = local_1818;
          if (-1 < lStack_1808) {
            pppppppuVar3 = &local_1818;
          }
          std::string::append((char *)&local_1800,(ulong)pppppppuVar3);
          goto LAB_100341a1c;
        }
        bVar11 = true;
      }
      if (local_1380 != (void *)0x0) {
        local_1378 = local_1380;
        operator_delete(local_1380);
      }
      if (local_1381 < '\0') {
        operator_delete(local_1398);
        if (local_13a9 < '\0') goto LAB_100341a74;
LAB_100341a4c:
        if (-1 < local_13e9) goto LAB_100341a54;
LAB_100341a84:
        operator_delete(local_1400);
        if (local_1411 < '\0') goto LAB_100341a94;
LAB_100341a5c:
        if (bVar11) break;
        goto LAB_100341734;
      }
      if (-1 < local_13a9) goto LAB_100341a4c;
LAB_100341a74:
      operator_delete(local_13c0);
      if (local_13e9 < '\0') goto LAB_100341a84;
LAB_100341a54:
      if (-1 < local_1411) goto LAB_100341a5c;
LAB_100341a94:
      operator_delete(local_1428);
    } while (!bVar11);
  }
LAB_100341aa0:
  uVar6 = *(uint *)(pIVar39 + 0xa8);
  uVar41 = (ulong)uVar6;
  if (uVar6 == 0) {
    BaseMenu::SetSWFText((BaseMenu *)(*plVar28 + 8),**(undefined8 **)(this_00 + 0x90),"",0,0,0);
    *(undefined1 *)(**(long **)(this_00 + 0x78) + 0x103) = 0;
    BaseMenu::SetSWFText
              ((BaseMenu *)(*plVar28 + 8),*(undefined8 *)(*(long *)(this_00 + 0x90) + 8),"",0,0,0);
    *(undefined1 *)(*(long *)(*(long *)(this_00 + 0x78) + 8) + 0x103) = 0;
    BaseMenu::SetSWFText
              ((BaseMenu *)(*plVar28 + 8),*(undefined8 *)(*(long *)(this_00 + 0x90) + 0x10),"",0,0,0
              );
    *(undefined1 *)(*(long *)(*(long *)(this_00 + 0x78) + 0x10) + 0x103) = 0;
  }
  else {
    plVar28 = *(long **)(this_00 + 0x78);
    *(undefined1 *)(*plVar28 + 0x103) = 1;
    *(undefined1 *)(plVar28[1] + 0x103) = 1;
    *(undefined1 *)(plVar28[2] + 0x103) = 1;
    if (0 < (int)uVar6) {
      iVar43 = 0;
      pIVar39 = pIVar39 + 0xac;
      uVar33 = uVar41;
      do {
        uStack_15a8 = 0;
        local_15b0 = (char *)0x0;
        local_15a0 = (char *)0x0;
        _ProcessGemInfo(this_00,iVar43,*(uint *)pIVar39,*(uint *)(pIVar39 + 0xc),
                        (string *)&local_15b0);
        uVar24 = (uint)(char)local_15a0._7_1_;
        sVar15 = uStack_15a8;
        if (-1 < (int)uVar24) {
          sVar15 = (ulong)local_15a0._7_1_;
        }
        if (sVar15 != 0) {
          pcVar16 = local_15b0;
          if (-1 < (int)uVar24) {
            pcVar16 = (char *)&local_15b0;
          }
          std::string::append((char *)&local_1800,(ulong)pcVar16);
          uVar24 = (uint)local_15a0._7_1_;
        }
        if ((uVar24 >> 7 & 1) != 0) {
          operator_delete(local_15b0);
        }
        pIVar39 = pIVar39 + 4;
        iVar43 = iVar43 + 1;
        uVar33 = uVar33 - 1;
      } while (uVar33 != 0);
    }
  }
  puVar8 = PTR_s_instance_100f7db78;
  uVar33 = local_17f8;
  if (-1 < local_17f0) {
    uVar33 = (ulong)local_17f0._7_1_;
  }
  if (uVar33 == 0) {
    std::string::assign((char *)&local_1800);
  }
  pppppppuVar3 = local_1800;
  if (-1 < (char)local_17f0._7_1_) {
    pppppppuVar3 = &local_1800;
  }
  BaseMenu::SetSWFText((BaseMenu *)(*(long *)puVar8 + 8),plVar26,pppppppuVar3,0,1,0);
  if (uVar6 != 0) {
    local_16b0 = (void *)((ulong)local_16b0 & 0xffffffffffff0000);
    plVar28 = *(long **)(this_00 + 0x28);
    local_15b0 = (char *)CONCAT62(local_15b0._2_6_,1);
    gameswf::tu_string::resize((tu_string *)&local_15b0,10);
    uVar38 = s_textHeight_100c97b75._0_8_;
    pcVar16 = local_15a0;
    if (local_15b0._0_1_ != (ItemPrototype)0xff) {
      pcVar16 = (char *)((ulong)&local_15b0 | 1);
    }
    *(undefined8 *)pcVar16 = s_textHeight_100c97b75._0_8_;
    pcVar16[7] = 'g';
    pcVar16[8] = 'h';
    pcVar16[9] = 't';
    pcVar16[10] = '\0';
    local_1598 = local_1598 & 0xfffffffffe000000 | 0xffffff;
    (**(code **)(*plVar28 + 0x40))(plVar28,&local_15b0,&local_16b0);
    if (local_15b0._0_1_ == (ItemPrototype)0xff) {
      gameswf::free_internal(local_15a0,(long)(int)(float)uStack_15a8);
    }
    dVar46 = (double)gameswf::as_value::to_number((as_value *)&local_16b0);
    fVar47 = (float)dVar46 + 10.0;
    gameswf::as_value::set_double((as_value *)&local_16b0,(double)fVar47);
    if (0 < (int)uVar6) {
      lVar44 = 0;
      do {
        plVar28 = *(long **)(*(long *)(this_00 + 0x78) + lVar44);
        local_15b0 = (char *)CONCAT62(local_15b0._2_6_,1);
        gameswf::tu_string::resize((tu_string *)&local_15b0,2);
        pcVar16 = local_15a0;
        if (local_15b0._0_1_ != (ItemPrototype)0xff) {
          pcVar16 = (char *)((ulong)&local_15b0 | 1);
        }
        pcVar16[2] = '\0';
        pcVar16[0] = '_';
        pcVar16[1] = 'y';
        local_1598 = local_1598 & 0xfffffffffe000000 | 0xffffff;
        (**(code **)(*plVar28 + 0x38))(plVar28,&local_15b0,&local_16b0);
        if (local_15b0._0_1_ == (ItemPrototype)0xff) {
          gameswf::free_internal(local_15a0,(long)(int)(float)uStack_15a8);
        }
        plVar28 = *(long **)(*(long *)(this_00 + 0x90) + lVar44);
        local_15b0 = (char *)CONCAT62(local_15b0._2_6_,1);
        gameswf::tu_string::resize((tu_string *)&local_15b0,10);
        pcVar16 = local_15a0;
        if (local_15b0._0_1_ != (ItemPrototype)0xff) {
          pcVar16 = (char *)((ulong)&local_15b0 | 1);
        }
        *(undefined8 *)pcVar16 = uVar38;
        pcVar16[7] = 'g';
        pcVar16[8] = 'h';
        pcVar16[9] = 't';
        pcVar16[10] = '\0';
        local_1598 = local_1598 & 0xfffffffffe000000 | 0xffffff;
        (**(code **)(*plVar28 + 0x40))(plVar28,&local_15b0,&local_16b0);
        if (local_15b0._0_1_ == (ItemPrototype)0xff) {
          gameswf::free_internal(local_15a0,(long)(int)(float)uStack_15a8);
        }
        dVar46 = (double)gameswf::as_value::to_number((as_value *)&local_16b0);
        fVar47 = fVar47 + (float)dVar46 + 15.0;
        gameswf::as_value::set_double((as_value *)&local_16b0,(double)fVar47);
        lVar44 = lVar44 + 8;
      } while (uVar41 * 8 - lVar44 != 0);
    }
    gameswf::as_value::drop_refs((as_value *)&local_16b0);
  }
  if (*(long *)(this_00 + 0x50) != 0) {
    local_16b0 = (void *)((ulong)local_16b0 & 0xffffffffffff0000);
    gameswf::as_value::set_double((as_value *)&local_16b0,(double)*(float *)(this_00 + 0x118));
    plVar28 = *(long **)(this_00 + 0x50);
    local_15b0 = (char *)CONCAT62(local_15b0._2_6_,1);
    gameswf::tu_string::resize((tu_string *)&local_15b0,7);
    pcVar16 = local_15a0;
    if (local_15b0._0_1_ != (ItemPrototype)0xff) {
      pcVar16 = (char *)((ulong)&local_15b0 | 1);
    }
    builtin_strncpy(pcVar16,"_height",8);
    local_1598 = local_1598 & 0xfffffffffe000000 | 0xffffff;
    (**(code **)(*plVar28 + 0x38))(plVar28,&local_15b0,&local_16b0);
    if (local_15b0._0_1_ == (ItemPrototype)0xff) {
      gameswf::free_internal(local_15a0,(long)(int)(float)uStack_15a8);
    }
    gameswf::as_value::set_double((as_value *)&local_16b0,(double)*(float *)(this_00 + 0x11c));
    plVar28 = *(long **)this_00;
    local_15b0 = (char *)CONCAT62(local_15b0._2_6_,1);
    gameswf::tu_string::resize((tu_string *)&local_15b0,7);
    pcVar16 = local_15a0;
    if (local_15b0._0_1_ != (ItemPrototype)0xff) {
      pcVar16 = (char *)((ulong)&local_15b0 | 1);
    }
    builtin_strncpy(pcVar16,"_height",8);
    local_1598 = local_1598 & 0xfffffffffe000000 | 0xffffff;
    (**(code **)(*plVar28 + 0x38))(plVar28,&local_15b0,&local_16b0);
    if (local_15b0._0_1_ == (ItemPrototype)0xff) {
      gameswf::free_internal(local_15a0,(long)(int)(float)uStack_15a8);
    }
    plVar28 = plVar26;
    if (uVar6 != 0) {
      plVar28 = *(long **)(*(long *)(this_00 + 0x90) + (ulong)(uVar6 - 1) * 8);
    }
    local_15b0 = (char *)CONCAT62(local_15b0._2_6_,1);
    gameswf::tu_string::resize((tu_string *)&local_15b0,10);
    pcVar16 = local_15a0;
    if (local_15b0._0_1_ != (ItemPrototype)0xff) {
      pcVar16 = (char *)((ulong)&local_15b0 | 1);
    }
    *(undefined8 *)pcVar16 = s_textHeight_100c97b75._0_8_;
    pcVar16[7] = 'g';
    pcVar16[8] = 'h';
    pcVar16[9] = 't';
    pcVar16[10] = '\0';
    local_1598 = local_1598 & 0xfffffffffe000000 | 0xffffff;
    (**(code **)(*plVar28 + 0x40))(plVar28,&local_15b0,&local_16b0);
    if (local_15b0._0_1_ == (ItemPrototype)0xff) {
      gameswf::free_internal(local_15a0,(long)(int)(float)uStack_15a8);
    }
    dVar46 = (double)gameswf::as_value::to_number((as_value *)&local_16b0);
    (**(code **)(*plVar28 + 0x260))(plVar28,&local_17b0);
    pcVar22 = (character *)plVar28[0xf];
    if ((pcVar22 != (character *)0x0) &&
       (piVar29 = (int *)plVar28[0xe], (*(byte *)(piVar29 + 1) & 1) == 0)) {
      iVar43 = *piVar29;
      *piVar29 = iVar43 + -1;
      if (iVar43 + -1 == 0) {
        gameswf::free_internal(piVar29,0);
      }
      pcVar22 = (character *)0x0;
      plVar28[0xe] = 0;
      plVar28[0xf] = 0;
    }
    puVar23 = (undefined8 *)gameswf::character::get_world_matrix(pcVar22);
    uStack_1728 = puVar23[1];
    local_1730 = (void *)*puVar23;
    local_1720 = puVar23[2];
    gameswf::matrix::transform((matrix *)&local_1730,(rect *)&local_17b0);
    gameswf::rect::twips_to_pixels((rect *)&local_17b0);
    fVar47 = local_17a8;
    (**(code **)(**(long **)(this_00 + 0x50) + 0x260))(*(long **)(this_00 + 0x50),&local_17b0);
    lVar44 = *(long *)(this_00 + 0x50);
    pcVar22 = *(character **)(lVar44 + 0x78);
    if ((pcVar22 != (character *)0x0) &&
       (piVar29 = *(int **)(lVar44 + 0x70), (*(byte *)(piVar29 + 1) & 1) == 0)) {
      iVar43 = *piVar29;
      *piVar29 = iVar43 + -1;
      if (iVar43 + -1 == 0) {
        gameswf::free_internal(piVar29,0);
      }
      pcVar22 = (character *)0x0;
      *(undefined8 *)(lVar44 + 0x70) = 0;
      *(undefined8 *)(lVar44 + 0x78) = 0;
    }
    puVar23 = (undefined8 *)gameswf::character::get_world_matrix(pcVar22);
    uStack_1728 = puVar23[1];
    local_1730 = (void *)*puVar23;
    local_1720 = puVar23[2];
    gameswf::matrix::transform((matrix *)&local_1730,(rect *)&local_17b0);
    gameswf::rect::twips_to_pixels((rect *)&local_17b0);
    fVar45 = local_17a4;
    plVar28 = *(long **)(this_00 + 0x58);
    *(undefined1 *)((long)plVar28 + 0x103) = 1;
    (**(code **)(*plVar28 + 0x260))(plVar28,&local_17b0);
    gameswf::rect::twips_to_pixels((rect *)&local_17b0);
    if (uVar6 == 0) {
      fVar49 = local_17a4 - local_17a8;
    }
    else {
      if ((int)uVar6 < 1) {
        fVar49 = 0.0;
      }
      else {
        lVar44 = 0;
        fVar49 = 0.0;
        do {
          (**(code **)(**(long **)(*(long *)(this_00 + 0x90) + lVar44) + 0x260))
                    (*(long **)(*(long *)(this_00 + 0x90) + lVar44),&local_15b0);
          lVar44 = lVar44 + 8;
          fVar49 = fVar49 + (uStack_15a8._4_4_ - (float)uStack_15a8);
        } while (uVar41 * 8 - lVar44 != 0);
      }
      (**(code **)(*plVar26 + 0x260))(plVar26,&local_15b0);
      fVar49 = fVar49 + (uStack_15a8._4_4_ - (float)uStack_15a8);
    }
    fVar10 = local_17b4;
    if ((fVar45 + -10.0) - fVar49 <= fVar47 + (float)dVar46) {
      gameswf::as_value::set_double((as_value *)&local_16b0,(double)*(float *)(this_00 + 0x118));
      plVar26 = *(long **)(this_00 + 0x50);
      local_15b0 = (char *)CONCAT62(local_15b0._2_6_,1);
      gameswf::tu_string::resize((tu_string *)&local_15b0,7);
      pcVar16 = local_15a0;
      if (local_15b0._0_1_ != (ItemPrototype)0xff) {
        pcVar16 = (char *)((ulong)&local_15b0 | 1);
      }
      builtin_strncpy(pcVar16,"_height",8);
      local_1598 = local_1598 & 0xfffffffffe000000 | 0xffffff;
      (**(code **)(*plVar26 + 0x38))(plVar26,&local_15b0,&local_16b0);
      if (local_15b0._0_1_ == (ItemPrototype)0xff) {
        gameswf::free_internal(local_15a0,(long)(int)(float)uStack_15a8);
      }
      *(undefined1 *)(*(long *)(this_00 + 0x58) + 0x103) = 0;
      gameswf::as_value::set_double((as_value *)&local_16b0,(double)*(float *)(this_00 + 0x11c));
      plVar26 = *(long **)this_00;
      local_15b0 = (char *)CONCAT62(local_15b0._2_6_,1);
      gameswf::tu_string::resize((tu_string *)&local_15b0,7);
      pcVar16 = local_15a0;
      if (local_15b0._0_1_ != (ItemPrototype)0xff) {
        pcVar16 = (char *)((ulong)&local_15b0 | 1);
      }
      builtin_strncpy(pcVar16,"_height",8);
      local_1598 = local_1598 & 0xfffffffffe000000 | 0xffffff;
      (**(code **)(*plVar26 + 0x38))(plVar26,&local_15b0,&local_16b0);
      if (local_15b0._0_1_ == (ItemPrototype)0xff) {
        gameswf::free_internal(local_15a0,(long)(int)(float)uStack_15a8);
      }
    }
    else {
      fVar47 = fVar49 + local_17b4 + (float)dVar46 + 10.0;
      gameswf::as_value::set_double((as_value *)&local_16b0,(double)fVar47);
      plVar26 = *(long **)(this_00 + 0x50);
      local_15b0 = (char *)CONCAT62(local_15b0._2_6_,1);
      gameswf::tu_string::resize((tu_string *)&local_15b0,7);
      pcVar16 = local_15a0;
      if (local_15b0._0_1_ != (ItemPrototype)0xff) {
        pcVar16 = (char *)((ulong)&local_15b0 | 1);
      }
      builtin_strncpy(pcVar16,"_height",8);
      local_1598 = local_1598 & 0xfffffffffe000000 | 0xffffff;
      (**(code **)(*plVar26 + 0x38))(plVar26,&local_15b0,&local_16b0);
      if (local_15b0._0_1_ == (ItemPrototype)0xff) {
        gameswf::free_internal(local_15a0,(long)(int)(float)uStack_15a8);
      }
      gameswf::as_value::set_double((as_value *)&local_16b0,(double)(fVar47 - fVar10));
      plVar26 = *(long **)this_00;
      local_15b0 = (char *)CONCAT62(local_15b0._2_6_,1);
      gameswf::tu_string::resize((tu_string *)&local_15b0,7);
      pcVar16 = local_15a0;
      if (local_15b0._0_1_ != (ItemPrototype)0xff) {
        pcVar16 = (char *)((ulong)&local_15b0 | 1);
      }
      builtin_strncpy(pcVar16,"_height",8);
      local_1598 = local_1598 & 0xfffffffffe000000 | 0xffffff;
      (**(code **)(*plVar26 + 0x38))(plVar26,&local_15b0,&local_16b0);
      if (local_15b0._0_1_ == (ItemPrototype)0xff) {
        gameswf::free_internal(local_15a0,(long)(int)(float)uStack_15a8);
      }
      local_15b0 = (char *)((ulong)(uint)(fVar47 - fVar49) << 0x20);
      gameswf::point::pixels_to_twips((point *)&local_15b0);
      fVar47 = (float)local_15b0 + local_15b0._4_4_ * 0.0 + 0.0;
      if (3.4028235e+38 < ABS(fVar47)) {
        fVar47 = 0.0;
      }
      fVar45 = local_15b0._4_4_ + (float)local_15b0 * 0.0 + 0.0;
      if (3.4028235e+38 < ABS(fVar45)) {
        fVar45 = 0.0;
      }
      lVar44 = *(long *)(this_00 + 0x58);
      puVar23 = *(undefined8 **)(lVar44 + 0xb8);
      if (puVar23 == (undefined8 *)0x0) {
        puVar23 = operator_new(0,0);
        uVar7 = _UNK_100d11bd8;
        uVar38 = _DAT_100d11bd0;
        puVar23[1] = _UNK_100d11bd8;
        *puVar23 = uVar38;
        puVar23[3] = uVar7;
        puVar23[2] = uVar38;
        *(undefined8 *)((long)puVar23 + 0x2c) = 0;
        *(undefined8 *)((long)puVar23 + 0x24) = 0;
        *(undefined8 *)((long)puVar23 + 0x34) = 0;
        *(undefined4 *)(puVar23 + 4) = 0x3f800000;
        *(undefined4 *)(puVar23 + 6) = 0x3f800000;
        puVar23[8] = 0;
        puVar23[9] = 0;
        *(undefined1 *)(puVar23 + 10) = 0;
        puVar23[0xc] = 0;
        puVar23[0xd] = 0;
        puVar23[0xb] = 0;
        *(undefined8 **)(lVar44 + 0xb8) = puVar23;
      }
      puVar23[4] = DAT_100d09398;
      *(float *)(puVar23 + 5) = fVar47;
      *(undefined8 *)((long)puVar23 + 0x2c) = DAT_100d092c0;
      *(float *)((long)puVar23 + 0x34) = fVar45;
      *(long *)(lVar44 + 0xa8) = *(long *)(lVar44 + 0xb8) + 0x20;
      *(undefined1 *)(lVar44 + 0x101) = 1;
    }
    gameswf::as_value::drop_refs((as_value *)&local_16b0);
  }
  if (local_1ac1 < '\0') {
    operator_delete(local_1ad8);
  }
  if (local_1af1 < '\0') {
    operator_delete(local_1b08);
  }
  if (local_1971 < '\0') {
    operator_delete(local_1988);
  }
  if (local_19a1 < '\0') {
    operator_delete(local_19b8);
  }
  if (local_1868 < 0) {
    operator_delete(local_1878);
  }
  if (local_1850 < 0) {
    operator_delete(local_1860);
  }
  if ((long)uStack_1838 < 0) {
    operator_delete(local_1848);
  }
  if ((char)TStack_1819 < '\0') {
    operator_delete(local_1830);
  }
  if (lStack_1808 < 0) {
    operator_delete(local_1818);
  }
  if (local_17f0 < 0) {
    operator_delete(local_1800);
  }
  local_11b0 = (string *)&local_17e0;
  FUN_10000b79c(&local_11b0,local_17e0);
  local_11b0 = (string *)&local_17c8;
  FUN_10000b79c(&local_11b0,local_17c8);
LAB_100342588:
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_a8) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}



// ==== DisplaySuitItemProto @ 10033df0c ====

/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* ItemProtoDisplayImpl::DisplaySuitItemProto(Item&, ItemPrototype const&) */

void __thiscall
ItemProtoDisplayImpl::DisplaySuitItemProto
          (ItemProtoDisplayImpl *this,Item *param_1,ItemPrototype *param_2)

{
  ulong uVar1;
  undefined4 uVar2;
  uint uVar3;
  undefined *puVar4;
  undefined *puVar5;
  Item *this_00;
  Item *this_01;
  Item *this_02;
  int iVar6;
  CTableCache *pCVar7;
  long lVar8;
  long lVar9;
  ulong uVar10;
  char *pcVar11;
  size_t sVar12;
  undefined8 *******pppppppuVar13;
  uint *puVar14;
  int *piVar15;
  Item *pIVar16;
  long lVar17;
  undefined8 uVar18;
  int *piVar19;
  Item *this_03;
  int iVar20;
  undefined8 *******local_9c0;
  undefined8 uStack_9b8;
  undefined8 local_9b0;
  void *local_838;
  char local_821;
  void *local_810;
  char local_7f9;
  void *local_7d0;
  char local_7b9;
  void *local_7a8;
  char local_791;
  void *local_790;
  void *local_788;
  int local_750 [4];
  void *local_740;
  char local_729;
  undefined4 local_71c;
  void *local_710;
  char local_6f9;
  void *local_600;
  undefined8 local_5f8;
  long local_5f0;
  undefined8 *******local_5e8;
  undefined8 local_5e0;
  long local_5d8;
  undefined8 *******local_5d0;
  ulong local_5c8;
  undefined8 local_5c0;
  float local_5b8;
  int local_5b4;
  int local_5b0 [19];
  undefined4 local_564;
  int aiStack_560 [20];
  undefined8 local_510;
  undefined8 uStack_508;
  undefined8 local_500;
  undefined8 uStack_4f8;
  undefined8 local_4f0;
  undefined8 uStack_4e8;
  undefined8 local_4e0;
  undefined8 uStack_4d8;
  undefined8 local_4d0;
  undefined8 uStack_4c8;
  undefined8 local_4c0;
  undefined8 uStack_4b8;
  undefined8 local_4b0;
  undefined8 uStack_4a8;
  undefined8 local_4a0;
  undefined8 uStack_498;
  undefined8 local_490;
  undefined8 uStack_488;
  undefined8 local_480;
  undefined8 uStack_478;
  undefined8 local_470;
  undefined8 uStack_468;
  undefined8 local_460;
  undefined8 uStack_458;
  undefined8 local_450;
  undefined8 uStack_448;
  undefined8 local_440;
  undefined8 uStack_438;
  undefined8 local_430;
  undefined8 uStack_428;
  undefined8 local_420;
  undefined8 uStack_418;
  undefined8 local_410;
  undefined8 uStack_408;
  undefined8 local_400;
  undefined8 uStack_3f8;
  undefined8 local_3f0;
  undefined8 uStack_3e8;
  undefined8 local_3e0;
  undefined8 uStack_3d8;
  undefined8 local_3d0;
  undefined8 uStack_3c8;
  undefined8 local_3c0;
  undefined8 uStack_3b8;
  undefined8 local_3b0;
  undefined8 uStack_3a8;
  undefined8 local_3a0;
  undefined8 uStack_398;
  undefined8 local_390;
  undefined8 uStack_388;
  undefined8 local_380;
  undefined8 uStack_378;
  undefined8 local_370;
  undefined8 uStack_368;
  undefined8 local_360;
  undefined8 uStack_358;
  undefined8 local_350;
  undefined8 uStack_348;
  undefined8 local_340;
  undefined8 uStack_338;
  undefined8 local_330;
  undefined8 uStack_328;
  undefined8 local_320;
  undefined8 uStack_318;
  undefined8 local_310;
  undefined8 uStack_308;
  undefined8 local_300;
  undefined8 uStack_2f8;
  undefined8 local_2f0;
  undefined8 uStack_2e8;
  undefined8 local_2e0;
  undefined8 uStack_2d8;
  undefined8 local_2d0;
  undefined8 uStack_2c8;
  undefined8 local_2c0;
  undefined8 uStack_2b8;
  undefined8 local_2b0;
  undefined8 uStack_2a8;
  undefined8 local_2a0;
  undefined8 uStack_298;
  undefined8 local_290;
  undefined8 uStack_288;
  undefined8 local_280;
  undefined8 uStack_278;
  undefined8 local_270;
  undefined8 uStack_268;
  undefined8 local_260;
  undefined8 uStack_258;
  undefined8 local_250;
  undefined8 uStack_248;
  undefined8 local_240;
  undefined8 uStack_238;
  undefined8 local_230;
  undefined8 uStack_228;
  undefined8 local_220;
  undefined8 uStack_218;
  undefined8 local_210;
  undefined8 uStack_208;
  undefined8 local_200;
  undefined8 uStack_1f8;
  undefined8 local_1f0;
  undefined8 uStack_1e8;
  undefined8 local_1e0;
  undefined8 uStack_1d8;
  undefined8 local_1d0;
  undefined8 uStack_1c8;
  undefined8 local_1c0;
  undefined8 uStack_1b8;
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
  Item *local_110 [20];
  long local_70;
  
  puVar5 = PTR_s_instance_100f7db78;
  puVar4 = PTR_s_instance_100f7da60;
  local_70 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (*(long *)(*(long *)PTR_s_instance_100f7db78 + 0x28) != 0) {
    uVar2 = *(undefined4 *)(param_2 + 0x1d0);
    pCVar7 = DatabaseMgr::GetTable<ItemSet>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
    FUN_10034454c(&local_5b4);
    (**(code **)(*(long *)pCVar7 + 0x18))(pCVar7,uVar2,&local_5b4);
    if (((local_5b4 != 0) &&
        (lVar8 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0), lVar8 != 0)) &&
       (lVar8 = *(long *)(lVar8 + 0x8900), lVar8 != 0)) {
      lVar17 = 0;
      iVar6 = 0;
      local_110[0x11] = (Item *)0x0;
      local_110[0x10] = (Item *)0x0;
      local_110[0x13] = (Item *)0x0;
      local_110[0x12] = (Item *)0x0;
      local_110[0xd] = (Item *)0x0;
      local_110[0xc] = (Item *)0x0;
      local_110[0xf] = (Item *)0x0;
      local_110[0xe] = (Item *)0x0;
      local_110[9] = (Item *)0x0;
      local_110[8] = (Item *)0x0;
      local_110[0xb] = (Item *)0x0;
      local_110[10] = (Item *)0x0;
      local_110[5] = (Item *)0x0;
      local_110[4] = (Item *)0x0;
      local_110[7] = (Item *)0x0;
      local_110[6] = (Item *)0x0;
      local_110[1] = (Item *)0x0;
      local_110[0] = (Item *)0x0;
      local_110[3] = (Item *)0x0;
      local_110[2] = (Item *)0x0;
      do {
        pIVar16 = *(Item **)(lVar8 + 0x70 + lVar17);
        if ((pIVar16 != (Item *)0x0) &&
           (lVar9 = Item::GetProto(pIVar16), *(int *)(lVar9 + 0x1d0) == local_5b4)) {
          *(Item **)((long)local_110 + lVar17) = pIVar16;
          iVar6 = iVar6 + 1;
        }
        lVar17 = lVar17 + 8;
      } while (lVar17 != 0xa0);
      pCVar7 = DatabaseMgr::GetTable<SpellPrototype>(*(DatabaseMgr **)puVar4);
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
      uStack_1b8 = 0;
      local_1c0 = 0;
      uStack_1c8 = 0;
      local_1d0 = 0;
      uStack_1d8 = 0;
      local_1e0 = 0;
      uStack_1e8 = 0;
      local_1f0 = 0;
      uStack_1f8 = 0;
      local_200 = 0;
      uStack_208 = 0;
      local_210 = 0;
      uStack_218 = 0;
      local_220 = 0;
      uStack_228 = 0;
      local_230 = 0;
      uStack_238 = 0;
      local_240 = 0;
      uStack_248 = 0;
      local_250 = 0;
      uStack_258 = 0;
      local_260 = 0;
      uStack_268 = 0;
      local_270 = 0;
      uStack_278 = 0;
      local_280 = 0;
      uStack_288 = 0;
      local_290 = 0;
      uStack_298 = 0;
      local_2a0 = 0;
      uStack_2a8 = 0;
      local_2b0 = 0;
      uStack_2b8 = 0;
      local_2c0 = 0;
      uStack_2c8 = 0;
      local_2d0 = 0;
      uStack_2d8 = 0;
      local_2e0 = 0;
      uStack_2e8 = 0;
      local_2f0 = 0;
      uStack_2f8 = 0;
      local_300 = 0;
      uStack_308 = 0;
      local_310 = 0;
      uVar10 = CDbStringMgr<String_Item>::GetUtf8String
                         (local_564,&local_310,*(undefined4 *)PTR_m_curLang_100f7d560);
      if ((uVar10 & 1) != 0) {
        BaseMenu::SetSWFText
                  ((BaseMenu *)(*(long *)puVar5 + 8),*(undefined8 *)(this + 0x30),&local_310,
                   DAT_100fef824,0,0);
      }
      *(undefined1 *)(*(long *)(this + 0x40) + 0x103) = 0;
      *(undefined1 *)(*(long *)(this + 0x48) + 0x103) = 0;
      local_5b8 = 0.0;
      _AdjustCharacter(this,&local_5b8);
      uVar18 = *(undefined8 *)(this + 0x28);
      local_5c8 = 0;
      local_5e0 = 0;
      local_5f8 = 0;
      local_600 = (void *)0x0;
      local_5f0 = 0;
      local_5d0 = (undefined8 *******)0x0;
      local_5c0 = 0;
      local_5e8 = (undefined8 *******)0x0;
      local_5d8 = 0;
      uStack_318 = 0;
      local_320 = 0;
      uStack_328 = 0;
      local_330 = 0;
      uStack_338 = 0;
      local_340 = 0;
      uStack_348 = 0;
      local_350 = 0;
      uStack_358 = 0;
      local_360 = 0;
      uStack_368 = 0;
      local_370 = 0;
      uStack_378 = 0;
      local_380 = 0;
      uStack_388 = 0;
      local_390 = 0;
      uStack_398 = 0;
      local_3a0 = 0;
      uStack_3a8 = 0;
      local_3b0 = 0;
      uStack_3b8 = 0;
      local_3c0 = 0;
      uStack_3c8 = 0;
      local_3d0 = 0;
      uStack_3d8 = 0;
      local_3e0 = 0;
      uStack_3e8 = 0;
      local_3f0 = 0;
      uStack_3f8 = 0;
      local_400 = 0;
      uStack_408 = 0;
      local_410 = 0;
      uStack_418 = 0;
      local_420 = 0;
      uStack_428 = 0;
      local_430 = 0;
      uStack_438 = 0;
      local_440 = 0;
      uStack_448 = 0;
      local_450 = 0;
      uStack_458 = 0;
      local_460 = 0;
      uStack_468 = 0;
      local_470 = 0;
      uStack_478 = 0;
      local_480 = 0;
      uStack_488 = 0;
      local_490 = 0;
      uStack_498 = 0;
      local_4a0 = 0;
      uStack_4a8 = 0;
      local_4b0 = 0;
      uStack_4b8 = 0;
      local_4c0 = 0;
      uStack_4c8 = 0;
      local_4d0 = 0;
      uStack_4d8 = 0;
      local_4e0 = 0;
      uStack_4e8 = 0;
      local_4f0 = 0;
      uStack_4f8 = 0;
      local_500 = 0;
      uStack_508 = 0;
      local_510 = 0;
      CStringManager::GetString(0x5fa);
      std::string::assign((char *)&local_600);
      GetHtmlString(&local_600,&local_5e8,1,DAT_100fef81c);
      pppppppuVar13 = local_5e8;
      if (-1 < local_5d8) {
        pppppppuVar13 = &local_5e8;
      }
      std::string::append((char *)&local_5d0,(ulong)pppppppuVar13);
      SpellPrototype::SpellPrototype((SpellPrototype *)local_750);
      puVar4 = PTR_m_curLang_100f7d5c0;
      lVar8 = 0;
      piVar19 = local_5b0;
      do {
        uVar3 = ram0x000100fef7e4;
        if (((piVar19[lVar8] != 0) &&
            ((**(code **)(*(long *)pCVar7 + 0x18))(pCVar7,piVar19[lVar8],local_750),
            local_750[0] != 0)) &&
           (uVar10 = CDbStringMgr<String_Spell>::GetUtf8String
                               (local_71c,&local_510,*(undefined4 *)puVar4), (uVar10 & 1) != 0)) {
          std::string::assign((char *)&local_600);
          pcVar11 = (char *)CStringManager::GetString(0x605);
          _snprintf((char *)&local_510,0x200,pcVar11);
          sVar12 = _strlen((char *)&local_510);
          if (0x7ffffffffffffff6 < sVar12) {
                    /* WARNING: Subroutine does not return */
            FUN_100009bf0();
          }
          if (sVar12 < 0x17) {
            local_9b0 = CONCAT17((char)sVar12,(undefined7)local_9b0);
            pppppppuVar13 = &local_9c0;
          }
          else {
            uVar10 = (sVar12 & 0x7ffffffffffffff8) + 8;
            uVar1 = 0x19;
            if (uVar10 != 0x18) {
              uVar1 = uVar10;
            }
            pppppppuVar13 = operator_new(uVar1);
            local_9b0 = uVar1 | 0x8000000000000000;
            local_9c0 = pppppppuVar13;
            uStack_9b8 = sVar12;
          }
          _memcpy(pppppppuVar13,&local_510,sVar12);
          *(undefined1 *)((long)pppppppuVar13 + sVar12) = 0;
          _snprintf((char *)&local_510,0x200,"%s%s");
          std::string::assign((char *)&local_600);
          if (lVar8 <= iVar6 + -2) {
            uVar3 = DAT_100fef81c;
          }
          GetHtmlString(&local_600,&local_5e8,1,uVar3);
          pppppppuVar13 = local_5e8;
          if (-1 < local_5d8) {
            pppppppuVar13 = &local_5e8;
          }
          std::string::append((char *)&local_5d0,(ulong)pppppppuVar13);
          if ((long)local_9b0 < 0) {
            operator_delete(local_9c0);
          }
        }
        uVar10 = 0x100fef000;
        lVar8 = lVar8 + 1;
      } while (lVar8 != 0x13);
      CStringManager::GetString(0x5fb);
      std::string::assign((char *)&local_600);
      GetHtmlString(&local_600,&local_5e8,1,ram0x000100fef810);
      pppppppuVar13 = local_5e8;
      if (-1 < local_5d8) {
        pppppppuVar13 = &local_5e8;
      }
      std::string::append((char *)&local_5d0,(ulong)pppppppuVar13);
      pCVar7 = DatabaseMgr::GetTable<ItemPrototype>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
      this_02 = local_110[0xb];
      this_01 = local_110[10];
      this_00 = local_110[9];
      pIVar16 = local_110[8];
      lVar8 = 0;
      do {
        this_03 = local_110[lVar8];
        if (this_03 == (Item *)0x0) {
          iVar6 = aiStack_560[lVar8];
          iVar20 = (int)lVar8;
          if (iVar20 < 10) {
            if (iVar20 == 8) {
              if (iVar6 != 0 && this_00 != (Item *)0x0) {
                piVar15 = (int *)Item::GetProto(this_00);
                goto LAB_10033e580;
              }
            }
            else if (((iVar20 == 9) && (iVar6 != 0)) && (pIVar16 != (Item *)0x0)) {
              piVar15 = (int *)Item::GetProto(pIVar16);
LAB_10033e580:
              iVar6 = aiStack_560[lVar8];
              if (*piVar15 == iVar6) goto LAB_10033e474;
            }
          }
          else if (iVar20 == 10) {
            if (iVar6 != 0 && this_02 != (Item *)0x0) {
              piVar15 = (int *)Item::GetProto(this_02);
              goto LAB_10033e580;
            }
          }
          else if (((iVar20 == 0xb) && (iVar6 != 0)) && (this_01 != (Item *)0x0)) {
            piVar15 = (int *)Item::GetProto(this_01);
            goto LAB_10033e580;
          }
          ItemPrototype::ItemPrototype((ItemPrototype *)&local_9c0);
          iVar6 = (**(code **)(*(long *)pCVar7 + 0x18))(pCVar7,iVar6,&local_9c0);
          if (iVar6 != 0) {
            iVar6 = CDbStringMgr<String_Item>::GetUtf8String
                              (uStack_9b8._4_4_,&local_510,*(undefined4 *)PTR_m_curLang_100f7d560);
            if (iVar6 != 0) {
              std::string::assign((char *)&local_600);
              uVar10 = uVar10 & 0xffffffff00000000 | (ulong)ram0x000100fef7e4;
              GetHtmlString(&local_600,&local_5e8,1,uVar10);
              pppppppuVar13 = local_5e8;
              if (-1 < local_5d8) {
                pppppppuVar13 = &local_5e8;
              }
              std::string::append((char *)&local_5d0,(ulong)pppppppuVar13);
            }
          }
          if (local_790 != (void *)0x0) {
            local_788 = local_790;
            operator_delete(local_790);
          }
          if (local_791 < '\0') {
            operator_delete(local_7a8);
          }
          if (local_7b9 < '\0') {
            operator_delete(local_7d0);
          }
          if (local_7f9 < '\0') {
            operator_delete(local_810);
          }
          if (local_821 < '\0') {
            operator_delete(local_838);
          }
        }
        else {
          lVar17 = Item::GetProto(this_03);
          puVar14 = (uint *)GetQualityColor(*(uint *)(lVar17 + 0x14));
          uVar3 = *puVar14;
          Item::GetName(this_03);
          std::string::assign((char *)&local_600);
          piVar19 = (int *)((ulong)piVar19 & 0xffffffff00000000 | (ulong)uVar3);
          GetHtmlString(&local_600,&local_5e8,1,piVar19);
          pppppppuVar13 = local_5e8;
          if (-1 < local_5d8) {
            pppppppuVar13 = &local_5e8;
          }
          std::string::append((char *)&local_5d0,(ulong)pppppppuVar13);
        }
LAB_10033e474:
        lVar8 = lVar8 + 1;
      } while (lVar8 != 0x14);
      uVar10 = local_5c8;
      if (-1 < local_5c0) {
        uVar10 = (ulong)local_5c0._7_1_;
      }
      if (uVar10 == 0) {
        std::string::assign((char *)&local_5d0);
      }
      pppppppuVar13 = local_5d0;
      if (-1 < (char)local_5c0._7_1_) {
        pppppppuVar13 = &local_5d0;
      }
      BaseMenu::SetSWFText
                ((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),uVar18,pppppppuVar13,0,1,0);
      if (local_6f9 < '\0') {
        operator_delete(local_710);
      }
      if (local_729 < '\0') {
        operator_delete(local_740);
      }
      if (local_5f0 < 0) {
        operator_delete(local_600);
      }
      if (local_5d8 < 0) {
        operator_delete(local_5e8);
      }
      if (local_5c0 < 0) {
        operator_delete(local_5d0);
      }
    }
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_70) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}




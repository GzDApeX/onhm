// ==== SetChat @ 100281a40 ====

/* WARNING: Removing unreachable block (ram,0x000100282420) */
/* WARNING: Removing unreachable block (ram,0x000100282410) */
/* WARNING: Removing unreachable block (ram,0x0001002822f0) */
/* WARNING: Removing unreachable block (ram,0x00010028232c) */
/* WARNING: Removing unreachable block (ram,0x0001002822e4) */
/* WARNING: Removing unreachable block (ram,0x000100281e8c) */
/* WARNING: Removing unreachable block (ram,0x000100281e98) */
/* WARNING: Removing unreachable block (ram,0x0001002821b8) */
/* WARNING: Removing unreachable block (ram,0x0001002822a8) */
/* WARNING: Removing unreachable block (ram,0x000100282430) */
/* WARNING: Removing unreachable block (ram,0x0001002823cc) */
/* WARNING: Type propagation algorithm not settling */
/* DlgNPCChat::SetChat(char const*) */

void __thiscall DlgNPCChat::SetChat(DlgNPCChat *this,char *param_1)

{
  uint uVar1;
  byte bVar2;
  size_t sVar3;
  undefined8 *******pppppppuVar4;
  int *piVar5;
  undefined8 *******pppppppuVar6;
  short *psVar7;
  int *piVar8;
  long lVar9;
  undefined8 *puVar10;
  Unit *pUVar11;
  void *pvVar12;
  undefined8 *puVar13;
  ulonglong uVar14;
  ulong uVar15;
  ulong uVar16;
  undefined8 *puVar17;
  long ******pppppplVar18;
  ulong uVar19;
  long ******pppppplVar20;
  long *plVar21;
  long *******ppppppplVar22;
  void *pvVar23;
  ulong uVar24;
  void *pvVar25;
  long lVar26;
  undefined8 *puVar27;
  long *******ppppppplVar28;
  long *****ppppplVar29;
  long *****ppppplVar30;
  long *****ppppplVar31;
  undefined1 auStack_1c0 [8];
  void *local_1b8;
  undefined8 local_1b0;
  long lStack_1a8;
  undefined4 local_1a0;
  undefined8 *local_198;
  undefined2 local_190;
  void *local_188;
  undefined8 uStack_180;
  long local_178;
  long *****ppppplStack_170;
  undefined4 local_168;
  void *local_160;
  void *pvStack_158;
  undefined8 uStack_150;
  undefined8 uStack_148;
  undefined8 local_140;
  undefined8 uStack_138;
  undefined8 local_130;
  undefined8 local_128;
  undefined8 uStack_120;
  undefined8 local_118;
  undefined4 local_110;
  undefined8 local_108;
  ulong local_100;
  ulong uStack_f8;
  undefined1 local_f0;
  undefined8 local_e8;
  undefined8 local_e0;
  undefined8 uStack_d8;
  undefined4 local_d0;
  long *******local_c8;
  long *******local_c0;
  long local_b8;
  undefined8 *******local_b0;
  undefined8 local_a8;
  undefined8 local_a0;
  undefined8 local_98;
  undefined8 uStack_90;
  undefined8 local_88;
  undefined8 *******local_80;
  ulong local_78;
  undefined8 local_70;
  
  if (param_1 == (char *)0x0) {
    return;
  }
  sVar3 = _strlen(param_1);
  if (0x7ffffffffffffff6 < sVar3) {
                    /* WARNING: Subroutine does not return */
    FUN_100009bf0();
  }
  if (sVar3 < 0x17) {
    local_70 = CONCAT17((char)sVar3,(undefined7)local_70);
    pppppppuVar4 = &local_80;
  }
  else {
    uVar16 = (sVar3 & 0x7ffffffffffffff8) + 8;
    uVar19 = 0x19;
    if (uVar16 != 0x18) {
      uVar19 = uVar16;
    }
    pppppppuVar4 = operator_new(uVar19);
    local_70 = uVar19 | 0x8000000000000000;
    local_80 = pppppppuVar4;
    local_78 = sVar3;
  }
  _memcpy(pppppppuVar4,param_1,sVar3);
  *(undefined1 *)((long)pppppppuVar4 + sVar3) = 0;
  uVar16 = local_70;
  uVar19 = (ulong)local_70._7_1_;
  if ((long)uVar19 < 0) {
    pppppppuVar4 = local_80;
    uVar15 = local_78;
    if ((int)local_78 < 1) goto LAB_100281b54;
  }
  else {
    if (local_70._7_1_ == '\0') {
LAB_100281b54:
      (**(code **)(*(long *)this + 0x88))(this,0,1);
      return;
    }
    pppppppuVar4 = &local_80;
    uVar15 = uVar19;
  }
  if (3 < (long)uVar15) {
    piVar8 = (int *)((long)pppppppuVar4 + uVar15);
    pppppppuVar6 = pppppppuVar4;
    while (piVar5 = _memchr(pppppppuVar6,0xd,uVar15 - 3), piVar5 != (int *)0x0) {
      if (*piVar5 == 0xa0d0a0d) {
        if ((piVar5 != piVar8) &&
           (uVar15 = (long)piVar5 - (long)pppppppuVar4, uVar15 != 0xffffffffffffffff)) {
          goto LAB_100281c1c;
        }
        break;
      }
      pppppppuVar6 = (undefined8 *******)((long)piVar5 + 1);
      uVar15 = (long)piVar8 - (long)pppppppuVar6;
      if ((long)uVar15 < 4) break;
    }
  }
  uVar24 = local_78;
  pppppppuVar4 = local_80;
  if (-1 < (long)uVar16) {
    uVar24 = uVar19;
    pppppppuVar4 = &local_80;
  }
LAB_100281ba8:
  if (1 < (long)uVar24) {
    pppppppuVar6 = pppppppuVar4;
    uVar16 = uVar24;
    while (psVar7 = _memchr(pppppppuVar6,0xd,uVar16 - 1), psVar7 != (short *)0x0) {
      if (*psVar7 == 0xa0d) {
        if ((psVar7 != (short *)((long)pppppppuVar4 + uVar24)) &&
           (uVar16 = (long)psVar7 - (long)pppppppuVar4, uVar16 != 0xffffffffffffffff)) {
          goto LAB_100281cb4;
        }
        break;
      }
      pppppppuVar6 = (undefined8 *******)((long)psVar7 + 1);
      uVar16 = (long)((long)pppppppuVar4 + uVar24) - (long)pppppppuVar6;
      if ((long)uVar16 < 2) break;
    }
  }
LAB_100281d3c:
  if (0 < (int)uVar24) {
    uVar16 = 0;
    do {
      if (*(char *)((long)&local_80 + uVar16) == '\r') {
        *(undefined1 *)((long)&local_80 + uVar16) = 0x20;
      }
      uVar16 = uVar16 + 1;
    } while ((uVar24 & 0x7fffffff) != uVar16);
  }
  local_98 = 0;
  uStack_90 = 0;
  local_88 = 0;
  if (*(ulonglong *)(this + 0x290) == 0) {
    pUVar11 = (Unit *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    lVar9 = Unit::GetTarget(pUVar11);
  }
  else {
    lVar9 = ObjectMgr::GetUnit(*(ObjectMgr **)PTR_s_instance_100f7dbe0,*(ulonglong *)(this + 0x290))
    ;
  }
  if (((lVar9 != 0) && (((**(uint **)(lVar9 + 0x18) ^ 0xffffffff) & 10) == 0)) &&
     ((**(uint **)(lVar9 + 0x18) & 0x20a) != 0x20a)) {
    std::string::assign((char *)&local_98);
  }
  if (*(CScrollTextCtrl **)(this + 0x288) != (CScrollTextCtrl *)0x0) {
    CScrollTextCtrl::StopAnim(*(CScrollTextCtrl **)(this + 0x288));
    CScrollTextCtrl::SetTextUTF8(*(CScrollTextCtrl **)(this + 0x288),&local_98,1,0);
    CScrollTextCtrl::StartAnim(*(CScrollTextCtrl **)(this + 0x288));
  }
  local_b0 = (undefined8 *******)0x0;
  local_a8 = 0;
  local_a0 = 0;
  local_c8 = (long *******)&local_c8;
  local_b8 = 0;
  local_c0 = local_c8;
  TextParserImpl::Parse
            (*(TextParserImpl **)PTR_s_instance_100f7db10,(string *)&local_80,(string *)&local_b0,
             (list *)&local_c8);
  while ((local_a0._7_1_ != '\0' &&
         (((local_b0._0_1_ == (string)0xa || (local_b0._0_1_ == (string)0x20)) ||
          (local_b0._0_1_ == (string)0xd))))) {
    std::string::erase((ulong)&local_b0,0);
  }
  while( true ) {
    uVar1 = (uint)local_a8;
    if (-1 < (long)local_a0) {
      uVar1 = (uint)local_a0._7_1_;
    }
    if ((int)uVar1 < 1) break;
    pppppppuVar4 = local_b0;
    if (-1 < (long)local_a0) {
      pppppppuVar4 = &local_b0;
    }
    bVar2 = *(byte *)((long)pppppppuVar4 + (ulong)(uVar1 - 1));
    if (0x20 < bVar2 || (1L << ((ulong)bVar2 & 0x3f) & 0x100002400U) == 0) break;
    std::string::erase((ulong)&local_b0,(ulong)(uVar1 - 1));
  }
  local_128 = 0;
  uStack_120 = 0;
  local_110 = 0;
  local_118 = 0;
  local_100 = 0;
  uStack_f8 = 0;
  local_108 = 0;
  local_f0 = 0;
  local_e0 = 0;
  uStack_d8 = 0;
  local_e8 = 0;
  local_d0 = 0;
  local_198 = (undefined8 *)0x0;
  local_1b0 = 0;
  lStack_1a8 = 0;
  local_1b8 = (void *)0x0;
  local_1a0 = 0;
  local_190 = 1;
  uStack_180 = 0;
  local_188 = (void *)0x0;
  ppppplStack_170 = (long *****)0x0;
  local_178 = 0;
  local_168 = 0;
  pvStack_158 = (void *)0x0;
  local_160 = (void *)0x0;
  uStack_148 = 0;
  uStack_150 = 0;
  uStack_138 = 0;
  local_140 = 0;
  local_130 = 0;
  puVar10 = operator_new(0x18);
  *puVar10 = 0;
  puVar10[1] = 0;
  puVar10[2] = 0;
  *(undefined8 **)(this + 0x2a8) = puVar10;
  puVar10 = operator_new(0x18);
  *puVar10 = 0;
  puVar10[1] = 0;
  puVar10[2] = 0;
  *(undefined8 **)(this + 0x2b0) = puVar10;
  std::string::operator=((string *)&local_128,(string *)&local_b0);
  local_f0 = 1;
  ppppppplVar28 = local_c0;
  do {
    if ((long ********)ppppppplVar28 == &local_c8) {
      if (local_b8 != 0) {
        pppppplVar20 = local_c8[1];
        pppppplVar18 = *local_c0;
        pppppplVar18[1] = (long *****)pppppplVar20;
        *pppppplVar20 = (long *****)pppppplVar18;
        local_b8 = 0;
        ppppppplVar28 = local_c0;
        while ((long ********)ppppppplVar28 != &local_c8) {
          ppppppplVar22 = (long *******)ppppppplVar28[1];
          operator_delete(ppppppplVar28);
          ppppppplVar28 = ppppppplVar22;
        }
      }
      local_b0 = (undefined8 *******)((ulong)local_b0 & 0xffffffffffffff00);
      local_a0 = local_a0 & 0xffffffffffffff;
      CHyperlinkImpl::ClearItem(*(CHyperlinkImpl **)(this + 0x278));
      CHyperlinkImpl::AddItem(*(CHyperlinkImpl **)(this + 0x278),(tag_TextItem *)&local_128);
      (**(code **)(**(long **)(this + 0x278) + 0x90))();
      if ((*(long **)(this + 0x2a8))[1] == **(long **)(this + 0x2a8)) {
        (**(code **)(*(long *)this + 0x88))(this,1,1);
        plVar21 = *(long **)(this + 0x2b0);
        lVar9 = *plVar21;
        for (lVar26 = plVar21[1]; lVar9 != lVar26; lVar26 = lVar26 + -0x98) {
          pvVar23 = *(void **)(lVar26 + -0x38);
          if (pvVar23 != (void *)0x0) {
            *(void **)(lVar26 + -0x30) = pvVar23;
            operator_delete(pvVar23);
          }
        }
        plVar21[1] = lVar9;
        plVar21 = *(long **)(this + 0x2a8);
        puVar10 = (undefined8 *)*plVar21;
        puVar27 = (undefined8 *)plVar21[1];
        while (puVar10 != puVar27) {
          puVar27 = puVar27 + -10;
          (**(code **)*puVar27)(puVar27);
        }
        plVar21[1] = (long)puVar10;
        puVar10 = *(undefined8 **)(this + 0x2b0);
        if (puVar10 != (undefined8 *)0x0) {
          pvVar23 = (void *)*puVar10;
          if (pvVar23 != (void *)0x0) {
            pvVar25 = (void *)puVar10[1];
            pvVar12 = pvVar23;
            if (pvVar23 != pvVar25) {
              do {
                pvVar12 = *(void **)((long)pvVar25 + -0x38);
                if (pvVar12 != (void *)0x0) {
                  *(void **)((long)pvVar25 + -0x30) = pvVar12;
                  operator_delete(pvVar12);
                }
                pvVar25 = (void *)((long)pvVar25 + -0x98);
              } while (pvVar25 != pvVar23);
              pvVar12 = (void *)*puVar10;
            }
            puVar10[1] = pvVar23;
            operator_delete(pvVar12);
          }
          operator_delete(puVar10);
        }
        *(undefined8 *)(this + 0x2b0) = 0;
        puVar10 = *(undefined8 **)(this + 0x2a8);
        if (puVar10 != (undefined8 *)0x0) {
          puVar27 = (undefined8 *)*puVar10;
          if (puVar27 != (undefined8 *)0x0) {
            puVar17 = (undefined8 *)puVar10[1];
            puVar13 = puVar27;
            if (puVar27 != puVar17) {
              do {
                puVar17 = puVar17 + -10;
                (**(code **)*puVar17)(puVar17);
              } while (puVar17 != puVar27);
              puVar13 = (undefined8 *)*puVar10;
            }
            puVar10[1] = puVar27;
            operator_delete(puVar13);
          }
          operator_delete(puVar10);
        }
        *(undefined8 *)(this + 0x2a8) = 0;
      }
      else {
        pUVar11 = (Unit *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
        lVar9 = Unit::GetTarget(pUVar11);
        *(undefined8 *)(this + 0x2a0) = 0;
        if (lVar9 == 0) {
          uVar14 = 0;
        }
        else {
          uVar14 = *(ulonglong *)(lVar9 + 8);
          *(ulonglong *)(this + 0x2a0) = uVar14;
        }
        CGameSession::SendTeleportRequest(*(CGameSession **)PTR_s_instance_100f7da70,uVar14);
      }
      if (local_160 != (void *)0x0) {
        pvStack_158 = local_160;
        operator_delete(local_160);
      }
      if (local_178 < 0) {
        operator_delete(local_188);
      }
      if (lStack_1a8 < 0) {
        operator_delete(local_1b8);
      }
      FUN_10019bfe8(&local_128);
      if (local_b8 != 0) {
        pppppplVar20 = local_c8[1];
        pppppplVar18 = *local_c0;
        pppppplVar18[1] = (long *****)pppppplVar20;
        *pppppplVar20 = (long *****)pppppplVar18;
        local_b8 = 0;
        ppppppplVar28 = local_c0;
        while ((long ********)ppppppplVar28 != &local_c8) {
          ppppppplVar22 = (long *******)ppppppplVar28[1];
          operator_delete(ppppppplVar28);
          ppppppplVar28 = ppppppplVar22;
        }
      }
      return;
    }
    pppppplVar20 = ppppppplVar28[2];
    if (*(int *)(pppppplVar20 + 1) == 0xf) {
      lVar9 = *(long *)(this + 0x2a8);
      puVar10 = *(undefined8 **)(lVar9 + 8);
      if (puVar10 < *(undefined8 **)(lVar9 + 0x10)) {
        *puVar10 = &PTR_FUN_100e7d4a8;
        *(undefined4 *)(puVar10 + 1) = 0xf;
        if (*(char *)((long)pppppplVar20 + 0x27) < '\0') {
          FUN_10000f614(puVar10 + 2,pppppplVar20[2],pppppplVar20[3]);
        }
        else {
          ppppplVar30 = pppppplVar20[3];
          ppppplVar29 = pppppplVar20[2];
          puVar10[4] = pppppplVar20[4];
          puVar10[3] = ppppplVar30;
          puVar10[2] = ppppplVar29;
        }
        puVar10[5] = pppppplVar20[5];
        *puVar10 = &PTR_FUN_100e7d568;
        ppppplVar29 = pppppplVar20[6];
        ppppplVar31 = pppppplVar20[9];
        ppppplVar30 = pppppplVar20[8];
        puVar10[7] = pppppplVar20[7];
        puVar10[6] = ppppplVar29;
        puVar10[9] = ppppplVar31;
        puVar10[8] = ppppplVar30;
        puVar10 = puVar10 + 10;
LAB_100282014:
        *(undefined8 **)(lVar9 + 8) = puVar10;
      }
      else {
        puVar10 = (undefined8 *)FUN_100282a48(lVar9,pppppplVar20);
      }
LAB_100282018:
      *(undefined8 **)(lVar9 + 8) = puVar10;
      (*(code *)(*pppppplVar20)[1])(pppppplVar20);
    }
    else if (*(int *)(pppppplVar20 + 1) == 0xe) {
      std::string::operator=((string *)&local_1b8,(string *)(pppppplVar20 + 2));
      ppppplStack_170 = pppppplVar20[6];
      std::string::operator=((string *)&local_188,(string *)(pppppplVar20 + 0xb));
      local_168 = *(undefined4 *)(pppppplVar20 + 7);
      pvStack_158 = local_160;
      if (0 < (int)((long)pppppplVar20[9] - (long)pppppplVar20[8] >> 2)) {
        FUN_1001f4d94(&local_160);
      }
      local_198 = operator_new(0x20);
      uVar16 = local_100;
      *local_198 = &PTR_FUN_100e87408;
      local_198[1] = HyperlinkCallback;
      local_198[2] = 0;
      local_198[3] = this;
      if (local_100 < uStack_f8) {
        FUN_10019c470(local_100,auStack_1c0);
        local_100 = uVar16 + 0x98;
      }
      else {
        local_100 = FUN_100282798(&local_108,auStack_1c0);
      }
      lVar9 = *(long *)(this + 0x2b0);
      uVar16 = *(ulong *)(lVar9 + 8);
      if (uVar16 < *(ulong *)(lVar9 + 0x10)) {
        FUN_10019c470(uVar16,auStack_1c0);
        puVar10 = (undefined8 *)(uVar16 + 0x98);
        goto LAB_100282014;
      }
      puVar10 = (undefined8 *)FUN_100282798(lVar9,auStack_1c0);
      goto LAB_100282018;
    }
    ppppppplVar28 = (long *******)ppppppplVar28[1];
  } while( true );
LAB_100281c1c:
  std::string::replace((ulong)&local_80,uVar15,(char *)0x4);
  uVar24 = local_78;
  pppppppuVar4 = local_80;
  if (-1 < (long)local_70) {
    uVar24 = local_70 >> 0x38;
    pppppppuVar4 = &local_80;
  }
  lVar9 = uVar24 - uVar15;
  if ((uVar24 < uVar15) || (lVar9 < 4)) goto LAB_100281ba8;
  pvVar23 = (void *)((long)pppppppuVar4 + uVar15);
  while( true ) {
    piVar8 = _memchr(pvVar23,0xd,lVar9 - 3);
    if (piVar8 == (int *)0x0) goto LAB_100281ba8;
    if (*piVar8 == 0xa0d0a0d) break;
    pvVar23 = (void *)((long)piVar8 + 1);
    lVar9 = (long)((long)pppppppuVar4 + uVar24) - (long)pvVar23;
    if (lVar9 < 4) goto LAB_100281ba8;
  }
  if ((piVar8 == (int *)((long)pppppppuVar4 + uVar24)) ||
     (uVar15 = (long)piVar8 - (long)pppppppuVar4, uVar15 == 0xffffffffffffffff)) goto LAB_100281ba8;
  goto LAB_100281c1c;
LAB_100281cb4:
  std::string::replace((ulong)&local_80,uVar16,(char *)0x2);
  uVar24 = local_78;
  pppppppuVar4 = local_80;
  if (-1 < (long)local_70) {
    uVar24 = local_70 >> 0x38;
    pppppppuVar4 = &local_80;
  }
  lVar9 = uVar24 - uVar16;
  if ((uVar24 < uVar16) || (lVar9 < 2)) goto LAB_100281d3c;
  pvVar23 = (void *)((long)pppppppuVar4 + uVar16);
  while( true ) {
    psVar7 = _memchr(pvVar23,0xd,lVar9 - 1);
    if (psVar7 == (short *)0x0) goto LAB_100281d3c;
    if (*psVar7 == 0xa0d) break;
    pvVar23 = (void *)((long)psVar7 + 1);
    lVar9 = (long)((long)pppppppuVar4 + uVar24) - (long)pvVar23;
    if (lVar9 < 2) goto LAB_100281d3c;
  }
  if ((psVar7 == (short *)((long)pppppppuVar4 + uVar24)) ||
     (uVar16 = (long)psVar7 - (long)pppppppuVar4, uVar16 == 0xffffffffffffffff)) goto LAB_100281d3c;
  goto LAB_100281cb4;
}

// ==== Refresh @ 1002607d8 ====

/* WARNING: Heritage AFTER dead removal. Example location: x0 : 0x000100260c90 */
/* WARNING: Removing unreachable block (ram,0x000100261350) */
/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Restarted to delay deadcode elimination for space: register */
/* DlgPersonalLoot::Refresh(bool) */

void __thiscall DlgPersonalLoot::Refresh(DlgPersonalLoot *this,bool param_1)

{
  ulong uVar1;
  Item *this_00;
  char *******pppppppcVar2;
  long *******ppppppplVar3;
  DlgPersonalLoot DVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  bool bVar9;
  bool bVar10;
  bool bVar11;
  ulonglong uVar12;
  undefined8 *puVar13;
  long *plVar14;
  undefined8 *puVar15;
  long *plVar16;
  CTableCache *pCVar17;
  DlgPersonalLoot *pDVar18;
  long lVar19;
  character *pcVar20;
  size_t sVar21;
  character *pcVar22;
  string *psVar23;
  undefined4 uVar24;
  byte bVar25;
  long lVar26;
  long ******pppppplVar27;
  long ******pppppplVar28;
  undefined8 uVar29;
  int iVar30;
  DlgPersonalLoot *pDVar31;
  char *pcVar32;
  char *pcVar33;
  DlgPersonalLoot DVar34;
  DlgBase *pDVar35;
  long lVar36;
  string *this_01;
  DlgPersonalLoot *pDVar37;
  int iVar38;
  uint uVar39;
  ulong uVar40;
  RenderFX *this_02;
  int iVar41;
  uint uVar42;
  uint uVar43;
  uint uVar44;
  int *piVar45;
  long *****ppppplVar46;
  float fVar47;
  float fVar48;
  float fVar49;
  float fVar50;
  float fVar51;
  undefined1 auVar52 [16];
  ulong local_708;
  char *******local_698;
  ulong local_690;
  ulong local_688;
  char *******local_680;
  undefined8 uStack_678;
  long local_670;
  undefined6 uStack_668;
  undefined2 local_662;
  undefined6 uStack_660;
  void *local_658;
  undefined8 uStack_650;
  long local_648;
  void *pvStack_640;
  undefined8 local_638;
  long lStack_630;
  void *local_628;
  undefined8 uStack_620;
  long local_618;
  void *pvStack_610;
  undefined8 local_608;
  long lStack_600;
  long ******local_5f8;
  long ******local_5f0;
  long ******local_5e8;
  undefined8 local_5e0;
  undefined8 uStack_5d8;
  undefined8 uStack_5d0;
  undefined4 uStack_5c8;
  undefined4 uStack_5c4;
  DlgPersonalLoot DStack_5c0;
  undefined8 uStack_5bf;
  undefined4 local_5b4;
  undefined3 local_5b0;
  undefined8 *local_5a8;
  undefined8 *local_5a0;
  undefined8 *puStack_598;
  undefined2 local_590;
  undefined6 uStack_588;
  undefined2 local_582;
  undefined6 uStack_580;
  void *local_578;
  undefined8 uStack_570;
  long local_568;
  void *pvStack_560;
  undefined8 local_558;
  long lStack_550;
  void *local_548;
  undefined8 uStack_540;
  long local_538;
  void *pvStack_530;
  undefined8 local_528;
  long lStack_520;
  undefined2 local_518;
  undefined2 uStack_516;
  undefined1 uStack_514;
  undefined4 local_510;
  char acStack_500 [16];
  uint local_4f0;
  undefined8 local_4ec;
  char acStack_4e4 [100];
  char acStack_480 [80];
  long ******local_430;
  ulong uStack_428;
  undefined4 local_420;
  long *******local_328;
  undefined8 local_320;
  long ******local_318;
  uint local_310;
  void *local_1a0;
  char local_189;
  void *local_178;
  char local_161;
  void *local_138;
  char local_121;
  void *local_110;
  char local_f9;
  void *local_f8;
  void *local_f0;
  long local_b8;
  
  local_b8 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (*(long *)(this + 8) == 0) goto LAB_10026292c;
  uVar12 = PersonalLoot::Current();
  puVar13 = (undefined8 *)PersonalLoot::Find(uVar12);
  if ((*(character **)(this + 8) != (character *)0x0) &&
     (plVar14 = (long *)RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),"btnClose",
                                       *(character **)(this + 8)), plVar14 != (long *)0x0)) {
    local_328 = (long *******)CONCAT62(local_328._2_6_,1);
    gameswf::tu_string::resize((tu_string *)&local_328,7);
    pppppplVar27 = local_318;
    if (local_328._0_1_ != (tu_string)0xff) {
      pppppplVar27 = (long ******)((ulong)&local_328 | 1);
    }
    *pppppplVar27 = (long *****)0x64656c62616e65;
    local_310 = local_310 & 0xfe000000 | 0xffffff;
    PersonalLoot::CanClose();
    local_430 = (long ******)CONCAT62(local_430._2_6_,0x100);
    uStack_428 = CONCAT71(uStack_428._1_7_,(char)plVar14);
    (**(code **)(*plVar14 + 0x38))(plVar14,&local_328,&local_430);
    gameswf::as_value::drop_refs((as_value *)&local_430);
    if (local_328._0_1_ == (tu_string)0xff) {
      gameswf::free_internal(local_318,(long)(int)(float)local_320);
    }
  }
  uStack_580 = 0;
  uStack_588 = 0;
  local_582 = 0;
  uStack_5d8 = 0;
  local_5e0 = 0;
  uStack_5d0 = 0;
  uStack_5bf = 0;
  uStack_5c8 = 0;
  uStack_5c4 = 0;
  DStack_5c0 = (DlgPersonalLoot)0x0;
  local_5b4 = 0;
  local_5b0 = 0;
  local_5a0 = (undefined8 *)0x0;
  puStack_598 = (undefined8 *)0x0;
  local_5a8 = (undefined8 *)0x0;
  local_590 = 0;
  uStack_570 = 0;
  local_578 = (void *)0x0;
  pvStack_560 = (void *)0x0;
  local_568 = 0;
  lStack_550 = 0;
  local_558 = 0;
  uStack_540 = 0;
  local_548 = (void *)0x0;
  pvStack_530 = (void *)0x0;
  local_538 = 0;
  lStack_520 = 0;
  local_528 = 0;
  local_518 = 0;
  uStack_516 = 5;
  uStack_514 = 0;
  local_510 = 0;
  if (this[0xc34] == (DlgPersonalLoot)0x1) {
    uStack_5bf = 0x101000000010000;
    DStack_5c0 = this[0xc34];
    local_5a8 = operator_new(0x14);
    *(undefined4 *)(local_5a8 + 2) = 0;
    uVar7 = _DAT_100d13528;
    local_5a8[1] = _UNK_100d13530;
    *local_5a8 = uVar7;
    local_5a0 = (undefined8 *)((long)local_5a8 + 0x14);
    puStack_598 = (undefined8 *)((long)local_5a8 + 0x14);
    uStack_5c4 = 0x27e5;
    puVar13 = &local_5e0;
LAB_1002609a8:
    lVar26 = puVar13[1];
    local_5a0 = puStack_598;
    if (((lVar26 != *(long *)(this + 600)) ||
        (*(int *)((long)puVar13 + 0x2c) != *(int *)(this + 0x260))) &&
       (this[0x256] == (DlgPersonalLoot)0x1)) {
      this[0x256] = (DlgPersonalLoot)0x0;
      pDVar35 = *(DlgBase **)(*(long *)(this + 0x60) + 0x318);
      if (pDVar35 != (DlgBase *)0x0) {
        DlgBase::RemoveDependence((DlgBase *)this,pDVar35);
        DlgItemInfo::HideInfo(SUB81(pDVar35,0),true);
        lVar26 = puVar13[1];
      }
    }
    *(long *)(this + 600) = lVar26;
    *(undefined4 *)(this + 0x260) = *(undefined4 *)((long)puVar13 + 0x2c);
    if ((((*(char *)(puVar13 + 5) == '\x01') && (*(char *)(puVar13 + 4) == '\x02')) &&
        ((*(char *)(puVar13 + 6) == '\x03' &&
         ((puVar13[7] == puVar13[8] && (*(int *)((long)puVar13 + 0x1c) == 0)))))) &&
       (((byte)this[0xc20] & 1) == 0)) {
      (**(code **)(*(long *)this + 0x88))(this,0,0);
    }
    else {
      if (param_1) {
        this[0xc20] = (DlgPersonalLoot)0x0;
        *(undefined4 *)(this + 0xbb4) = 0;
        *(undefined4 *)(this + 0xc24) = 0;
      }
      plVar14 = (long *)PersonalLoot::GetCatalog();
      lVar36 = plVar14[3];
      lVar26 = PersonalLoot::Current();
      if (((lVar36 == lVar26) && (plVar14[4] == puVar13[1])) &&
         (*(char *)((long)plVar14 + 0x34) != '\x01')) {
        pppppplVar27 = (long ******)0x0;
        bVar9 = *(char *)((long)plVar14 + 0x35) == '\0';
        local_5f8 = (long ******)0x0;
        local_5f0 = (long ******)0x0;
        local_5e8 = (long ******)0x0;
        if ((this[0xc20] == (DlgPersonalLoot)0x1) && (*(char *)((long)plVar14 + 0x35) == '\0')) {
          lVar26 = *plVar14;
          lVar36 = plVar14[1];
          if (lVar36 == lVar26) {
            pppppplVar27 = (long ******)0x0;
            bVar9 = true;
          }
          else {
            lVar19 = 0;
            uVar40 = 0;
            pppppplVar28 = (long ******)0x0;
            do {
              ppppplVar46 = (long *****)(lVar26 + lVar19);
              pppppplVar27 = pppppplVar28;
              if (*(char *)(ppppplVar46 + 1) == '\0') {
                uStack_668 = SUB86(ppppplVar46,0);
                local_662 = (undefined2)((ulong)ppppplVar46 >> 0x30);
                local_430 = pppppplVar28;
                local_328 = &local_430;
                local_320 = &uStack_668;
                local_318 = (long ******)&local_5f8;
                if (pppppplVar28 < local_5e8) {
                  pppppplVar27 = pppppplVar28 + 1;
                  *pppppplVar28 = ppppplVar46;
                }
                else {
                  FUN_100015a00(&local_328);
                  pppppplVar27 = local_430;
                }
                lVar26 = *plVar14;
                lVar36 = plVar14[1];
                local_5f0 = pppppplVar27;
              }
              uVar40 = uVar40 + 1;
              lVar19 = lVar19 + 0x70;
              pppppplVar28 = pppppplVar27;
            } while (uVar40 < (ulong)((lVar36 - lVar26 >> 4) * 0x6db6db6db6db6db7));
            bVar9 = true;
          }
        }
      }
      else {
        pppppplVar27 = (long ******)0x0;
        bVar9 = false;
        local_5f8 = (long ******)0x0;
        local_5f0 = (long ******)0x0;
        local_5e8 = (long ******)0x0;
      }
      pDVar31 = this + 0xc20;
      if (*pDVar31 == (DlgPersonalLoot)0x1) {
        iVar38 = (int)((ulong)((long)pppppplVar27 - (long)local_5f8) >> 3);
        pcVar22 = *(character **)(this + 8);
        if (pcVar22 == (character *)0x0) goto LAB_100260b58;
LAB_100260b1c:
        plVar16 = (long *)RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),
                                         "groupwinlist.mask",pcVar22);
        if (plVar16 == (long *)0x0) goto LAB_100260b58;
        (**(code **)(*plVar16 + 0x260))(plVar16,&local_328);
        fVar50 = local_320._4_4_ - (float)local_320;
        fVar47 = *(float *)(this + 0xbbc);
      }
      else {
        iVar38 = (int)((ulong)(puVar13[8] - puVar13[7]) >> 2) * -0x33333333;
        if (*(int *)((long)puVar13 + 0x1c) != 0) {
          iVar38 = iVar38 + 1;
        }
        pcVar22 = *(character **)(this + 8);
        if (pcVar22 != (character *)0x0) goto LAB_100260b1c;
LAB_100260b58:
        fVar47 = *(float *)(this + 0xbbc);
        fVar50 = fVar47 + fVar47;
      }
      fVar50 = (float)iVar38 * fVar47 - fVar50;
      fVar49 = 0.0;
      if (0.0 <= fVar50) {
        fVar49 = fVar50;
      }
      *(float *)(this + 3000) = fVar49;
      fVar50 = *(float *)(this + 0xbb4);
      if (fVar49 < *(float *)(this + 0xbb4)) {
        *(float *)(this + 0xbb4) = fVar49;
        fVar50 = fVar49;
      }
      uVar8 = _UNK_100d11bd8;
      uVar7 = _DAT_100d11bd0;
      iVar41 = (int)(fVar50 / fVar47);
      lVar26 = 0xbc0;
      uVar40 = 0;
      do {
        uVar1 = uVar40 + 1;
        _sprintf((char *)&local_328,"groupwinlist.bar%02d");
        if ((*(character **)(this + 8) != (character *)0x0) &&
           (lVar36 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),(char *)&local_328
                                    ,*(character **)(this + 8)), lVar36 != 0)) {
          pDVar18 = this + lVar26;
          uStack_428 = *(ulong *)(pDVar18 + 8);
          local_430 = *(long *******)pDVar18;
          local_420 = *(undefined4 *)(pDVar18 + 0x10);
          fVar48 = *(float *)(this + 0xbd4) +
                   *(float *)(this + 0xbbc) * (float)(uVar40 & 0xffffffff);
          fVar51 = *(float *)(this + 0xbb4) -
                   *(float *)(this + 0xbbc) * (float)(int)(fVar50 / fVar47);
          fVar49 = fVar48 - fVar51;
          if (3.4028235e+38 < ABS(fVar48 - fVar51)) {
            fVar49 = 0.0;
          }
          puVar15 = *(undefined8 **)(lVar36 + 0xb8);
          if (puVar15 == (undefined8 *)0x0) {
            puVar15 = operator_new(0,0);
            puVar15[1] = uVar8;
            *puVar15 = uVar7;
            puVar15[3] = uVar8;
            puVar15[2] = uVar7;
            *(undefined8 *)((long)puVar15 + 0x2c) = 0;
            *(undefined8 *)((long)puVar15 + 0x24) = 0;
            *(undefined8 *)((long)puVar15 + 0x34) = 0;
            *(undefined4 *)(puVar15 + 4) = 0x3f800000;
            *(undefined4 *)(puVar15 + 6) = 0x3f800000;
            puVar15[8] = 0;
            puVar15[9] = 0;
            *(undefined1 *)(puVar15 + 10) = 0;
            puVar15[0xc] = 0;
            puVar15[0xd] = 0;
            puVar15[0xb] = 0;
            *(undefined8 **)(lVar36 + 0xb8) = puVar15;
          }
          puVar15[5] = uStack_428;
          puVar15[4] = local_430;
          *(undefined4 *)(puVar15 + 6) = local_420;
          *(float *)((long)puVar15 + 0x34) = fVar49;
          *(long *)(lVar36 + 0xa8) = *(long *)(lVar36 + 0xb8) + 0x20;
          *(undefined1 *)(lVar36 + 0x101) = 1;
        }
        lVar26 = lVar26 + 0x18;
        uVar40 = uVar1;
      } while (uVar1 != 4);
      iVar30 = iVar38 - iVar41;
      if (3 < iVar30) {
        iVar30 = 4;
      }
      *(int *)(this + 0xc30) = iVar30;
      lVar26 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),"grouplootlist",
                              *(character **)(this + 8));
      if (lVar26 != 0) {
        *(undefined1 *)(lVar26 + 0x103) = 0;
      }
      lVar26 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),"grouplootyouwin",
                              *(character **)(this + 8));
      if (lVar26 != 0) {
        *(undefined1 *)(lVar26 + 0x103) = 0;
      }
      lVar26 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),"groupwinlist",
                              *(character **)(this + 8));
      if (lVar26 != 0) {
        *(undefined1 *)(lVar26 + 0x103) = 1;
      }
      DVar34 = this[0xc34];
      lVar26 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),"btnlist",
                              *(character **)(this + 8));
      if (lVar26 != 0) {
        *(byte *)(lVar26 + 0x103) = ((byte)DVar34 ^ 1) & 1;
      }
      if ((*(character **)(this + 8) != (character *)0x0) &&
         (plVar16 = (long *)RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),"btnlist",
                                           *(character **)(this + 8)), plVar16 != (long *)0x0)) {
        local_328 = (long *******)CONCAT62(local_328._2_6_,1);
        gameswf::tu_string::resize((tu_string *)&local_328,7);
        pppppplVar27 = local_318;
        if (local_328._0_1_ != (tu_string)0xff) {
          pppppplVar27 = (long ******)((ulong)&local_328 | 1);
        }
        *pppppplVar27 = (long *****)0x64656c62616e65;
        local_310 = local_310 & 0xfe000000 | 0xffffff;
        if (((byte)this[0xc34] & 1) == 0) {
          bVar25 = (byte)*pDVar31 ^ 1;
        }
        else {
          bVar25 = 0;
        }
        local_430 = (long ******)CONCAT62(local_430._2_6_,0x100);
        uStack_428 = CONCAT71(uStack_428._1_7_,bVar25) & 0xffffffffffffff01;
        (**(code **)(*plVar16 + 0x38))(plVar16,&local_328,&local_430);
        gameswf::as_value::drop_refs((as_value *)&local_430);
        if (local_328._0_1_ == (tu_string)0xff) {
          gameswf::free_internal(local_318,(long)(int)(float)local_320);
        }
      }
      if (((((((byte)this[0xc34] & 1) == 0) && (((byte)*pDVar31 & 1) == 0)) &&
           (*(char *)(puVar13 + 0x19) == '\x01')) &&
          ((*(char *)(puVar13 + 5) == '\x01' && (*(char *)(puVar13 + 4) == '\x01')))) &&
         ((*(byte *)(puVar13 + 10) & 1) == 0)) {
        bVar11 = *(char *)((long)puVar13 + 0xc9) == '\0';
      }
      else {
        bVar11 = false;
      }
      lVar26 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),"groupwinlist.btnreroll"
                              ,*(character **)(this + 8));
      if (lVar26 != 0) {
        *(bool *)(lVar26 + 0x103) = bVar11;
      }
      lVar26 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),
                              "groupwinlist.textreroll",*(character **)(this + 8));
      if (lVar26 != 0) {
        *(bool *)(lVar26 + 0x103) = bVar11;
      }
      lVar26 = RerollCurrencyIcon(this);
      if (lVar26 != 0) {
        *(undefined1 *)(lVar26 + 0x103) = 0;
      }
      piVar45 = &CStringManager::m_nLanguage;
      if ((*(char *)((long)puVar13 + 0xcb) == '\x02') && (*(char *)((long)puVar13 + 0x25) == '\x01')
         ) {
        pcVar32 = "Rerolling...";
        pcVar33 = s__100c9c35c;
      }
      else {
        pcVar32 = "Reroll: 30 Hero Emblems";
        pcVar33 = s_30_100c9c381;
      }
      if (CStringManager::m_nLanguage != 8) {
        pcVar33 = pcVar32;
      }
      if (*(character **)(this + 8) != (character *)0x0) {
        lVar26 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),
                                "groupwinlist.textreroll",*(character **)(this + 8));
        if (lVar26 != 0) {
          BaseMenu::SetSWFText(*(BaseMenu **)(this + 0x60),lVar26,pcVar33,0,0,0);
        }
        if ((*(character **)(this + 8) != (character *)0x0) &&
           (plVar16 = (long *)RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),
                                             "groupwinlist.btnreroll",*(character **)(this + 8)),
           plVar16 != (long *)0x0)) {
          local_328 = (long *******)CONCAT62(local_328._2_6_,1);
          gameswf::tu_string::resize((tu_string *)&local_328,7);
          pppppplVar27 = local_318;
          if (local_328._0_1_ != (tu_string)0xff) {
            pppppplVar27 = (long ******)((ulong)&local_328 | 1);
          }
          *pppppplVar27 = (long *****)0x64656c62616e65;
          local_310 = local_310 & 0xfe000000 | 0xffffff;
          bVar10 = false;
          if (((((bVar11) && (*(int *)((long)puVar13 + 0xc9) == 0x1000000)) &&
               (*(int *)(puVar13 + 0x1a) == 0x1e)) &&
              (((*(int *)((long)puVar13 + 0x2c) != 0 && (puVar13[1] != 0)) &&
               (((*(byte *)(puVar13 + 0x19) & *(byte *)((long)puVar13 + 0x23) & 1) != 0 &&
                (((*(byte *)(puVar13 + 5) & 1) != 0 && (*(char *)(puVar13 + 4) == '\x01')))))))) &&
             (((*(byte *)(puVar13 + 10) & 1) == 0 &&
              (((*(byte *)((long)puVar13 + 0x25) & 1) == 0 &&
               ((*(byte *)((long)puVar13 + 0x26) & 1) == 0)))))) {
            if (puVar13[7] == puVar13[8]) {
              bVar10 = *(int *)((long)puVar13 + 0x1c) != 0;
            }
            else {
              bVar10 = true;
            }
          }
          local_430 = (long ******)CONCAT62(local_430._2_6_,0x100);
          uStack_428 = CONCAT71(uStack_428._1_7_,bVar10);
          (**(code **)(*plVar16 + 0x38))(plVar16,&local_328,&local_430);
          gameswf::as_value::drop_refs((as_value *)&local_430);
          if (local_328._0_1_ == (tu_string)0xff) {
            gameswf::free_internal(local_318,(long)(int)(float)local_320);
          }
        }
      }
      uStack_660 = 0;
      uStack_668 = 0;
      local_662 = 0;
      uStack_650 = 0;
      local_658 = (void *)0x0;
      pvStack_640 = (void *)0x0;
      local_648 = 0;
      lStack_630 = 0;
      local_638 = 0;
      uStack_620 = 0;
      local_628 = (void *)0x0;
      pvStack_610 = (void *)0x0;
      local_618 = 0;
      lStack_600 = 0;
      local_608 = 0;
      if ((((byte)this[0xc34] & 1) == 0) && (((byte)*pDVar31 & 1) == 0)) {
        uVar12 = PersonalLoot::Current();
        PersonalLoot::GetLocalFeatured(uVar12,(CatalogRow *)&uStack_668);
        DVar34 = SUB81(uVar12,0);
      }
      else {
        DVar34 = (DlgPersonalLoot)0x0;
      }
      this[0x368] = DVar34;
      this[0x369] = (DlgPersonalLoot)0x0;
      if ((char)this[0x387] < '\0') {
        **(undefined1 **)(this + 0x370) = 0;
        *(undefined8 *)(this + 0x378) = 0;
        DVar34 = this[0x368];
      }
      else {
        this[0x370] = (DlgPersonalLoot)0x0;
        this[0x387] = (DlgPersonalLoot)0x0;
      }
      lVar26 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),"groupwinlist.mvpbar",
                              *(character **)(this + 8));
      if (lVar26 != 0) {
        *(DlgPersonalLoot *)(lVar26 + 0x103) = DVar34;
      }
      DVar34 = this[0x368];
      lVar26 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),"groupwinlist.mvpGlow",
                              *(character **)(this + 8));
      if (lVar26 != 0) {
        *(DlgPersonalLoot *)(lVar26 + 0x103) = DVar34;
      }
      if (this[0x368] == (DlgPersonalLoot)0x1) {
        *(ulong *)(this + 0x388) = CONCAT26(local_662,uStack_668);
        *(ulong *)(this + 0x38e) = CONCAT62(uStack_660,local_662);
        this_01 = (string *)(this + 0x398);
        std::string::operator=(this_01,(string *)&local_658);
        std::string::operator=((string *)(this + 0x3b0),(string *)&pvStack_640);
        std::string::operator=((string *)(this + 0x3c8),(string *)&local_628);
        std::string::operator=((string *)(this + 0x3e0),(string *)&pvStack_610);
        ItemPrototype::ItemPrototype((ItemPrototype *)&local_328);
        pCVar17 = DatabaseMgr::GetTable<ItemPrototype>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
        (**(code **)(*(long *)pCVar17 + 0x18))(pCVar17,*(undefined4 *)(this + 0x38c),&local_328);
        if ((int)pCVar17 != 0) {
          Item::LoadFromItemProto((Item *)(this + 0x268),(ItemPrototype *)&local_328);
          *(undefined4 *)(this + 0x290) = 0;
          this[0x369] = (DlgPersonalLoot)0x1;
        }
        FUN_100263850(this + 0x3e0);
        if ((int)pCVar17 == 0) {
          if (this[0x369] == (DlgPersonalLoot)0x1) {
            Item::GetIconName((Item *)(this + 0x268),(char *)&local_430);
          }
        }
        else {
          std::string::operator=((string *)(this + 0x370),(string *)(this + 0x3e0));
        }
        if (*(character **)(this + 8) == (character *)0x0) {
          pcVar22 = (character *)0x0;
        }
        else {
          pcVar22 = (character *)
                    RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),
                                   "groupwinlist.mvpbar",*(character **)(this + 8));
        }
        lVar26 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),"hot",pcVar22);
        if (lVar26 != 0) {
          *(undefined1 *)(lVar26 + 0x103) = 0;
        }
        lVar26 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),"btnMoney",pcVar22);
        if (lVar26 != 0) {
          *(undefined1 *)(lVar26 + 0x103) = 0;
        }
        lVar26 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),"cnt",pcVar22);
        if (lVar26 != 0) {
          *(undefined1 *)(lVar26 + 0x103) = 0;
        }
        lVar26 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),"cntback",pcVar22);
        if (lVar26 != 0) {
          *(undefined1 *)(lVar26 + 0x103) = 0;
        }
        lVar26 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),"btnNeedIcon",pcVar22)
        ;
        if (lVar26 != 0) {
          *(undefined1 *)(lVar26 + 0x103) = 1;
        }
        uVar44 = 2;
        if ((byte)this[0x391] < 9) {
          uVar44 = (uint)(byte)this[0x391];
        }
        if (*(character **)(this + 8) != (character *)0x0) {
          pcVar22 = (character *)
                    RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),
                                   "groupwinlist.mvpbar.text02",*(character **)(this + 8));
          if (pcVar22 != (character *)0x0) {
            psVar23 = this_01;
            if ((char)this[0x3af] < '\0') {
              psVar23 = *(string **)this_01;
            }
            if (uVar44 == 2) {
              uVar24 = 0xffffffff;
            }
            else {
              uVar24 = *(undefined4 *)(&DAT_100fe92d0 + (ulong)uVar44 * 4);
            }
            BaseMenu::SetSWFText(*(BaseMenu **)(this + 0x60),pcVar22,psVar23,uVar24,0,0);
            if ((char)this[0x3af] < '\0') {
              this_01 = *(string **)this_01;
            }
            RenderFX::SetText(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),pcVar22,(char *)this_01,
                              false);
            if (uVar44 == 2) {
              uVar24 = 0xffffffff;
            }
            else {
              uVar24 = *(undefined4 *)(&DAT_100fe92d0 + (ulong)uVar44 * 4);
            }
            BaseMenu::SetSWFTextColor(*(BaseMenu **)(this + 0x60),pcVar22,uVar24);
          }
          pcVar32 = s__100c9c3fd;
          if (CStringManager::m_nLanguage != 8) {
            pcVar32 = "A Chance to Get";
          }
          if ((*(character **)(this + 8) != (character *)0x0) &&
             (lVar26 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),
                                      "groupwinlist.mvpbar.text01",*(character **)(this + 8)),
             lVar26 != 0)) {
            BaseMenu::SetSWFText(*(BaseMenu **)(this + 0x60),lVar26,pcVar32,0,0,0);
          }
        }
        if (local_f8 != (void *)0x0) {
          local_f0 = local_f8;
          operator_delete(local_f8);
        }
        if (local_f9 < '\0') {
          operator_delete(local_110);
        }
        if (local_121 < '\0') {
          operator_delete(local_138);
        }
        if (local_161 < '\0') {
          operator_delete(local_178);
        }
        if (local_189 < '\0') {
          operator_delete(local_1a0);
        }
      }
      pcVar32 = s__100c9c421;
      if (CStringManager::m_nLanguage != 8) {
        pcVar32 = "Drop list";
      }
      pcVar33 = s__100c9c437;
      if (CStringManager::m_nLanguage != 8) {
        pcVar33 = "You Win!";
      }
      if (this[0xc20] == (DlgPersonalLoot)0x0) {
        pcVar32 = pcVar33;
      }
      if ((*(character **)(this + 8) != (character *)0x0) &&
         (lVar26 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),"texttitle",
                                  *(character **)(this + 8)), lVar26 != 0)) {
        BaseMenu::SetSWFText(*(BaseMenu **)(this + 0x60),lVar26,pcVar32,0,0,0);
      }
      if (*pDVar31 == (DlgPersonalLoot)0x1) {
        pcVar32 = "Back";
        pcVar33 = s__100c9c45d;
LAB_10026162c:
        if (CStringManager::m_nLanguage != 8) {
          pcVar33 = pcVar32;
        }
        pcVar22 = *(character **)(this + 8);
      }
      else {
        if (*(char *)((long)puVar13 + 0x26) == '\x01') {
          pcVar32 = "Sync pending";
          pcVar33 = s__100c9c471;
          goto LAB_10026162c;
        }
        if (*(char *)((long)puVar13 + 0x25) == '\x01') {
          if (*(char *)((long)puVar13 + 0xcb) == '\x02') {
            pcVar32 = "Rerolling...";
            pcVar33 = s__100c9c35c;
          }
          else {
            pcVar32 = "Claiming...";
            pcVar33 = s__100c9c48a;
          }
          goto LAB_10026162c;
        }
        pcVar33 = (char *)CStringManager::GetString(0x12f);
        pcVar22 = *(character **)(this + 8);
      }
      if (pcVar22 != (character *)0x0) {
        lVar26 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),
                                "groupwinlist.textclaim",pcVar22);
        if (lVar26 != 0) {
          BaseMenu::SetSWFText(*(BaseMenu **)(this + 0x60),lVar26,pcVar33,0,0,0);
        }
        if ((*(character **)(this + 8) != (character *)0x0) &&
           (plVar16 = (long *)RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),
                                             "groupwinlist.btnclaim",*(character **)(this + 8)),
           plVar16 != (long *)0x0)) {
          local_328 = (long *******)CONCAT62(local_328._2_6_,1);
          gameswf::tu_string::resize((tu_string *)&local_328,7);
          pppppplVar27 = local_318;
          if (local_328._0_1_ != (tu_string)0xff) {
            pppppplVar27 = (long ******)((ulong)&local_328 | 1);
          }
          *pppppplVar27 = (long *****)0x64656c62616e65;
          local_310 = local_310 & 0xfe000000 | 0xffffff;
          if (((byte)*pDVar31 & 1) == 0) {
            if ((((((byte)this[0xc34] & 1) == 0) && (*(char *)(puVar13 + 5) == '\x01')) &&
                (*(char *)(puVar13 + 4) == '\x01')) &&
               (((*(byte *)((long)puVar13 + 0x25) & 1) == 0 &&
                ((*(byte *)((long)puVar13 + 0x26) & 1) == 0)))) {
              bVar11 = *(char *)((long)puVar13 + 0xcb) == '\0';
            }
            else {
              bVar11 = false;
            }
          }
          else {
            bVar11 = true;
          }
          local_430 = (long ******)CONCAT62(local_430._2_6_,0x100);
          uStack_428 = CONCAT71(uStack_428._1_7_,bVar11);
          (**(code **)(*plVar16 + 0x38))(plVar16,&local_328,&local_430);
          gameswf::as_value::drop_refs((as_value *)&local_430);
          if (local_328._0_1_ == (tu_string)0xff) {
            gameswf::free_internal(local_318,(long)(int)(float)local_320);
          }
        }
      }
      _sprintf((char *)&local_328,"%s.bar%02d");
      iVar30 = *(int *)(this + 0xc30);
      lVar26 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),(char *)&local_328,
                              *(character **)(this + 8));
      if (lVar26 != 0) {
        *(bool *)(lVar26 + 0x103) = 0 < iVar30;
      }
      _sprintf((char *)&local_328,"%s.bar%02d");
      iVar30 = *(int *)(this + 0xc30);
      lVar26 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),(char *)&local_328,
                              *(character **)(this + 8));
      if (lVar26 != 0) {
        *(bool *)(lVar26 + 0x103) = 1 < iVar30;
      }
      _sprintf((char *)&local_328,"%s.bar%02d");
      iVar30 = *(int *)(this + 0xc30);
      lVar26 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),(char *)&local_328,
                              *(character **)(this + 8));
      if (lVar26 != 0) {
        *(bool *)(lVar26 + 0x103) = 2 < iVar30;
      }
      _sprintf((char *)&local_328,"%s.bar%02d");
      iVar30 = *(int *)(this + 0xc30);
      lVar26 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),(char *)&local_328,
                              *(character **)(this + 8));
      if (lVar26 != 0) {
        *(bool *)(lVar26 + 0x103) = 3 < iVar30;
      }
      _sprintf((char *)&local_328,"%s.lineTop");
      fVar47 = *(float *)(this + 0xbb4);
      lVar26 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),(char *)&local_328,
                              *(character **)(this + 8));
      if (lVar26 != 0) {
        *(bool *)(lVar26 + 0x103) = 0.0 < fVar47;
      }
      _sprintf((char *)&local_328,"%s.lineBottom");
      fVar47 = *(float *)(this + 0xbb4);
      fVar50 = *(float *)(this + 3000);
      lVar26 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),(char *)&local_328,
                              *(character **)(this + 8));
      if (lVar26 != 0) {
        *(bool *)(lVar26 + 0x103) = fVar47 < fVar50;
      }
      _sprintf((char *)&local_328,"%s.bar%02d");
      lVar26 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),(char *)&local_328,
                              *(character **)(this + 8));
      if (lVar26 != 0) {
        *(undefined1 *)(lVar26 + 0x103) = 0;
      }
      _sprintf((char *)&local_328,"%s.bar%02d");
      lVar26 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),(char *)&local_328,
                              *(character **)(this + 8));
      if (lVar26 != 0) {
        *(undefined1 *)(lVar26 + 0x103) = 0;
      }
      _sprintf((char *)&local_328,"%s.bar%02d");
      lVar26 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),(char *)&local_328,
                              *(character **)(this + 8));
      if (lVar26 != 0) {
        *(undefined1 *)(lVar26 + 0x103) = 0;
      }
      _sprintf((char *)&local_328,"%s.bar%02d");
      lVar26 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),(char *)&local_328,
                              *(character **)(this + 8));
      if (lVar26 != 0) {
        *(undefined1 *)(lVar26 + 0x103) = 0;
      }
      _sprintf((char *)&local_328,"%s.bar%02d");
      lVar26 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),(char *)&local_328,
                              *(character **)(this + 8));
      if (lVar26 != 0) {
        *(undefined1 *)(lVar26 + 0x103) = 0;
      }
      _sprintf((char *)&local_328,"%s.lineTop");
      lVar26 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),(char *)&local_328,
                              *(character **)(this + 8));
      if (lVar26 != 0) {
        *(undefined1 *)(lVar26 + 0x103) = 0;
      }
      _sprintf((char *)&local_328,"%s.lineBottom");
      pDVar18 = (DlgPersonalLoot *)
                RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),(char *)&local_328,
                               *(character **)(this + 8));
      if (pDVar18 != (DlgPersonalLoot *)0x0) {
        pDVar18[0x103] = (DlgPersonalLoot)0x0;
      }
      *(undefined4 *)(this + 0x904) = *(undefined4 *)((long)puVar13 + 0x1c);
      this[0x8f8] = (DlgPersonalLoot)0x0;
      this[0x8fd] = (DlgPersonalLoot)0x0;
      if ((char)this[0x91f] < '\0') {
        **(undefined1 **)(this + 0x908) = 0;
        *(undefined8 *)(this + 0x910) = 0;
      }
      else {
        this[0x908] = (DlgPersonalLoot)0x0;
        this[0x91f] = (DlgPersonalLoot)0x0;
      }
      this[0x8f9] = (DlgPersonalLoot)0x0;
      this[0x8fe] = (DlgPersonalLoot)0x0;
      if ((char)this[0x937] < '\0') {
        **(undefined1 **)(this + 0x920) = 0;
        *(undefined8 *)(this + 0x928) = 0;
      }
      else {
        this[0x920] = (DlgPersonalLoot)0x0;
        this[0x937] = (DlgPersonalLoot)0x0;
      }
      this[0x8fa] = (DlgPersonalLoot)0x0;
      this[0x8ff] = (DlgPersonalLoot)0x0;
      if ((char)this[0x94f] < '\0') {
        **(undefined1 **)(this + 0x938) = 0;
        *(undefined8 *)(this + 0x940) = 0;
      }
      else {
        this[0x938] = (DlgPersonalLoot)0x0;
        this[0x94f] = (DlgPersonalLoot)0x0;
      }
      this[0x8fb] = (DlgPersonalLoot)0x0;
      this[0x900] = (DlgPersonalLoot)0x0;
      if ((char)this[0x967] < '\0') {
        **(undefined1 **)(this + 0x950) = 0;
        *(undefined8 *)(this + 0x958) = 0;
      }
      else {
        this[0x950] = (DlgPersonalLoot)0x0;
        this[0x967] = (DlgPersonalLoot)0x0;
      }
      this[0x8fc] = (DlgPersonalLoot)0x0;
      this[0x901] = (DlgPersonalLoot)0x0;
      if ((char)this[0x97f] < '\0') {
        **(undefined1 **)(this + 0x968) = 0;
        *(undefined8 *)(this + 0x970) = 0;
      }
      else {
        this[0x968] = (DlgPersonalLoot)0x0;
        this[0x97f] = (DlgPersonalLoot)0x0;
      }
      uVar6 = DAT_100d09398;
      uVar5 = DAT_100d092c0;
      if (0 < *(int *)(this + 0xc30)) {
        lVar26 = 0;
        do {
          lVar36 = lVar26 + iVar41;
          if (*pDVar31 == (DlgPersonalLoot)0x1) {
            ppppplVar46 = local_5f8[lVar36];
            iVar30 = *(int *)((long)ppppplVar46 + 4);
            pDVar37 = this + lVar26 * 0x70 + 0x980;
            uVar29 = *(undefined8 *)((long)ppppplVar46 + 6);
            *(long *****)pDVar37 = *ppppplVar46;
            *(undefined8 *)(pDVar37 + 6) = uVar29;
            std::string::operator=((string *)(pDVar37 + 0x10),(string *)(ppppplVar46 + 2));
            std::string::operator=((string *)(pDVar37 + 0x28),(string *)(ppppplVar46 + 5));
            std::string::operator=((string *)(pDVar37 + 0x40),(string *)(ppppplVar46 + 8));
            std::string::operator=((string *)(pDVar37 + 0x58),(string *)(ppppplVar46 + 0xb));
            uVar44 = 0;
            uVar24 = 0;
            DVar34 = (DlgPersonalLoot)0x0;
          }
          else if (*(int *)((long)puVar13 + 0x1c) == 0 || lVar36 != 0) {
            DVar34 = (DlgPersonalLoot)0x0;
            ppppplVar46 = (long *****)0x0;
            lVar36 = puVar13[7] +
                     (long)(int)((int)lVar36 - (uint)(*(int *)((long)puVar13 + 0x1c) != 0)) * 0x14;
            iVar30 = *(int *)(lVar36 + 4);
            uVar44 = *(uint *)(lVar36 + 8);
            uVar24 = *(undefined4 *)(lVar36 + 0xc);
          }
          else {
            iVar30 = 0;
            uVar44 = 0;
            uVar24 = 0;
            ppppplVar46 = (long *****)0x0;
            DVar34 = (DlgPersonalLoot)0x1;
          }
          this[lVar26 + 0x8fd] = DVar34;
          ItemPrototype::ItemPrototype((ItemPrototype *)&local_328);
          if (iVar30 != 0) {
            pDVar18 = (DlgPersonalLoot *)
                      DatabaseMgr::GetTable<ItemPrototype>
                                (*(DatabaseMgr **)PTR_s_instance_100f7da60);
            (**(code **)(*(long *)pDVar18 + 0x18))(pDVar18,iVar30,&local_328);
            if ((int)pDVar18 != 0) {
              Item::LoadFromItemProto
                        ((Item *)(this + lVar26 * 0x100 + 0x3f8),(ItemPrototype *)&local_328);
              *(undefined4 *)((Item *)(this + lVar26 * 0x100 + 0x3f8) + 0x28) = uVar24;
              this[lVar26 + 0x8f8] = (DlgPersonalLoot)0x1;
            }
          }
          if ((bool)DVar34) {
            pDVar18 = this + lVar26 * 0x18 + 0x908;
            std::string::assign((char *)pDVar18);
          }
          else if ((ppppplVar46 == (long *****)0x0) ||
                  (FUN_100263850(ppppplVar46 + 0xb), (int)pDVar18 == 0)) {
            if ((this[lVar26 + 0x8f8] == (DlgPersonalLoot)0x1) &&
               (Item::GetIconName((Item *)(this + lVar26 * 0x100 + 0x3f8),(char *)&local_430),
               (int)pDVar18 != 0)) {
              pDVar18 = this + lVar26 * 0x18 + 0x908;
              std::string::assign((char *)pDVar18);
            }
          }
          else {
            pDVar18 = this + lVar26 * 0x18 + 0x908;
            std::string::operator=((string *)pDVar18,(string *)(ppppplVar46 + 0xb));
          }
          lVar36 = lVar26 + 1;
          _sprintf(acStack_480,"%s.bar%02d");
          if (*(character **)(this + 8) != (character *)0x0) {
            pcVar22 = (character *)
                      RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),acStack_480,
                                     *(character **)(this + 8));
            if (pcVar22 == (character *)0x0) {
              pDVar18 = (DlgPersonalLoot *)0x0;
            }
            else {
              lVar19 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),"hot",pcVar22);
              if (lVar19 != 0) {
                *(undefined1 *)(lVar19 + 0x103) = 0;
              }
              lVar19 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),"btnNeedIcon",
                                      pcVar22);
              if (lVar19 != 0) {
                *(undefined1 *)(lVar19 + 0x103) = 1;
              }
              lVar19 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),"btnMoney",
                                      pcVar22);
              if (lVar19 != 0) {
                *(DlgPersonalLoot *)(lVar19 + 0x103) = DVar34;
              }
              DVar4 = this[0xc20];
              lVar19 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),"cnt",pcVar22);
              if (lVar19 != 0) {
                *(byte *)(lVar19 + 0x103) = 1 < uVar44 & (((byte)DVar34 | (byte)DVar4) ^ 0xff);
              }
              DVar4 = this[0xc20];
              lVar19 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),"cntback",
                                      pcVar22);
              if (lVar19 != 0) {
                *(byte *)(lVar19 + 0x103) = 1 < uVar44 & (((byte)DVar34 | (byte)DVar4) ^ 0xff);
              }
              lVar19 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),"text01",pcVar22
                                     );
              if (lVar19 != 0) {
                *(byte *)(lVar19 + 0x103) = (byte)DVar34 ^ 1;
              }
              lVar19 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),"text02",pcVar22
                                     );
              if (lVar19 != 0) {
                *(byte *)(lVar19 + 0x103) = (byte)DVar34 ^ 1;
              }
              _sprintf((char *)&local_430,"%s.cnt");
              _sprintf(acStack_4e4,"%u");
              if ((*(character **)(this + 8) != (character *)0x0) &&
                 (lVar19 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),
                                          (char *)&local_430,*(character **)(this + 8)), lVar19 != 0
                 )) {
                BaseMenu::SetSWFText(*(BaseMenu **)(this + 0x60),lVar19,acStack_4e4,0,0,0);
              }
              local_680 = (char *******)0x0;
              uStack_678 = 0;
              local_670 = 0;
              local_698 = (char *******)0x0;
              local_690 = 0;
              local_688 = 0;
              if (ppppplVar46 == (long *****)0x0) {
                if ((bool)DVar34) {
                  pcVar20 = (character *)
                            RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),"btnMoney",
                                           pcVar22);
                  uVar44 = *(uint *)((long)puVar13 + 0x1c);
                  local_4f0 = uVar44 / 10000;
                  auVar52 = NEON_umull(CONCAT44(uVar44,uVar44 / 100),0x51eb851f51eb851f,4);
                  local_4ec = CONCAT44(uVar44 + (auVar52._12_4_ >> 5) * -100,
                                       uVar44 / 100 + (auVar52._4_4_ >> 5) * -100);
                  if (pcVar20 == (character *)0x0) goto LAB_1002620a4;
                  lVar26 = 0;
                  fVar47 = 0.0;
                  do {
                    lVar19 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),
                                            (&PTR_s_gold_100e85630)[lVar26],pcVar20);
                    if (lVar19 != 0) {
                      *(undefined1 *)(lVar19 + 0x103) = 0;
                    }
                    lVar26 = lVar26 + 1;
                    _sprintf(acStack_500,"text%d");
                    lVar19 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),
                                            acStack_500,pcVar20);
                    _sprintf(acStack_4e4,"%u");
                    if (lVar19 != 0) {
                      fVar49 = (fVar47 + 20.0) * 20.0;
                      fVar50 = fVar49 + 0.0;
                      if (3.4028235e+38 < ABS(fVar50)) {
                        fVar50 = 0.0;
                      }
                      fVar49 = fVar49 * 0.0 + 20.0 + 0.0;
                      if (3.4028235e+38 < ABS(fVar49)) {
                        fVar49 = 0.0;
                      }
                      puVar15 = *(undefined8 **)(lVar19 + 0xb8);
                      if (puVar15 == (undefined8 *)0x0) {
                        puVar15 = operator_new(0,0);
                        puVar15[1] = uVar8;
                        *puVar15 = uVar7;
                        puVar15[3] = uVar8;
                        puVar15[2] = uVar7;
                        *(undefined8 *)((long)puVar15 + 0x2c) = 0;
                        *(undefined8 *)((long)puVar15 + 0x24) = 0;
                        *(undefined8 *)((long)puVar15 + 0x34) = 0;
                        *(undefined4 *)(puVar15 + 4) = 0x3f800000;
                        *(undefined4 *)(puVar15 + 6) = 0x3f800000;
                        puVar15[8] = 0;
                        puVar15[9] = 0;
                        *(undefined1 *)(puVar15 + 10) = 0;
                        puVar15[0xc] = 0;
                        puVar15[0xd] = 0;
                        puVar15[0xb] = 0;
                        *(undefined8 **)(lVar19 + 0xb8) = puVar15;
                      }
                      puVar15[4] = uVar6;
                      *(float *)(puVar15 + 5) = fVar50;
                      *(undefined8 *)((long)puVar15 + 0x2c) = uVar5;
                      *(float *)((long)puVar15 + 0x34) = fVar49;
                      *(long *)(lVar19 + 0xa8) = *(long *)(lVar19 + 0xb8) + 0x20;
                      *(undefined1 *)(lVar19 + 0x101) = 1;
                      *(undefined1 *)(lVar19 + 0x103) = 1;
                      *(undefined4 *)(lVar19 + 0x23c) = 0x43700000;
                      piVar45 = (int *)((ulong)piVar45 | 0xffffffff);
                      BaseMenu::SetSWFText
                                (*(BaseMenu **)(this + 0x60),lVar19,acStack_4e4,piVar45,0,0);
                    }
                    sVar21 = _strlen(acStack_4e4);
                    fVar47 = fVar47 + (float)sVar21 * 8.0 + 20.0 + 8.0;
                  } while (lVar26 != 3);
                  uVar42 = 0xdc00;
                  uVar44 = 0x460000;
                }
                else {
                  if (this[lVar26 + 0x8f8] == (DlgPersonalLoot)0x1) {
                    this_00 = (Item *)(this + lVar26 * 0x100 + 0x3f8);
                    Item::GetName(this_00);
                    std::string::assign((char *)&local_680);
                    uVar44 = *(uint *)(this_00 + 0x34);
                    if (*(uint *)(this_00 + 0x2c) < 0xf) {
                      std::string::assign((char *)&local_698);
                    }
                    if (uVar44 < 9) goto LAB_1002622c0;
                  }
                  else {
                    _sprintf(acStack_4e4,"Item #%u");
                    std::string::assign((char *)&local_680);
                    std::string::assign((char *)&local_698);
                  }
                  uVar42 = 0xff00;
                  uVar44 = 0xff0000;
                }
LAB_1002623dc:
                uVar43 = 0xff000000;
                uVar39 = 0xff;
              }
              else {
                std::string::operator=((string *)&local_680,(string *)(ppppplVar46 + 2));
                std::string::operator=((string *)&local_698,(string *)(ppppplVar46 + 5));
                bVar25 = *(byte *)((long)ppppplVar46 + 9);
                uVar40 = local_690;
                if (-1 < (long)local_688) {
                  uVar40 = local_688 >> 0x38;
                }
                if (((uVar40 == 0) && (this[lVar26 + 0x8f8] == (DlgPersonalLoot)0x1)) &&
                   (*(uint *)(this + lVar26 * 0x100 + 0x424) < 0xf)) {
                  std::string::assign((char *)&local_698);
                }
                uVar44 = 2;
                if (bVar25 < 9) {
                  uVar44 = (uint)bVar25;
                }
                if ((bool)DVar34) {
LAB_1002620a4:
                  uVar42 = 0xdc00;
                  uVar44 = 0x460000;
                  goto LAB_1002623dc;
                }
LAB_1002622c0:
                if (uVar44 == 2) {
                  uVar39 = 0xff;
                  uVar42 = 0xff00;
                  uVar44 = 0xff0000;
                  uVar43 = 0xff000000;
                }
                else {
                  uVar39 = *(uint *)(&DAT_100fe92d0 + (ulong)uVar44 * 4);
                  uVar43 = uVar39 & 0xff000000;
                  uVar44 = uVar39 & 0xff0000;
                  uVar42 = uVar39 & 0xff00;
                  uVar39 = uVar39 & 0xff;
                }
              }
              pcVar22 = (character *)
                        RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),"text01",
                                       pcVar22);
              pDVar18 = (DlgPersonalLoot *)0x0;
              if (pcVar22 != (character *)0x0) {
                pDVar18 = *(DlgPersonalLoot **)(this + 0x60);
                pppppppcVar2 = local_680;
                if (-1 < local_670) {
                  pppppppcVar2 = (char *******)&local_680;
                }
                local_708 = local_708 & 0xffffffff00000000 |
                            (ulong)(uVar44 | uVar43 | uVar42 | uVar39);
                BaseMenu::SetSWFText((BaseMenu *)pDVar18,pcVar22,pppppppcVar2,local_708,0,0);
                if (ppppplVar46 != (long *****)0x0) {
                  pppppppcVar2 = local_680;
                  if (-1 < local_670) {
                    pppppppcVar2 = (char *******)&local_680;
                  }
                  RenderFX::SetText(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),pcVar22,
                                    (char *)pppppppcVar2,false);
                  pDVar18 = *(DlgPersonalLoot **)(this + 0x60);
                  BaseMenu::SetSWFTextColor((BaseMenu *)pDVar18,pcVar22);
                }
              }
              _sprintf((char *)&local_430,"%s.text02");
              pppppppcVar2 = local_698;
              if (-1 < (long)local_688) {
                pppppppcVar2 = (char *******)&local_698;
              }
              if (*(character **)(this + 8) != (character *)0x0) {
                lVar26 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),
                                        (char *)&local_430,*(character **)(this + 8));
                pDVar18 = (DlgPersonalLoot *)0x0;
                if (lVar26 != 0) {
                  pDVar18 = *(DlgPersonalLoot **)(this + 0x60);
                  BaseMenu::SetSWFText((BaseMenu *)pDVar18,lVar26,pppppppcVar2,0,0,0);
                }
              }
              if (((ppppplVar46 != (long *****)0x0) &&
                  (*(character **)(this + 8) != (character *)0x0)) &&
                 (pDVar18 = (DlgPersonalLoot *)
                            RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),
                                           (char *)&local_430,*(character **)(this + 8)),
                 pDVar18 != (DlgPersonalLoot *)0x0)) {
                this_02 = *(RenderFX **)(*(long *)(this + 0x60) + 0x20);
                if (*(character **)(this + 8) == (character *)0x0) {
                  pDVar37 = (DlgPersonalLoot *)0x0;
                }
                else {
                  pDVar37 = (DlgPersonalLoot *)
                            RenderFX::Find(this_02,(char *)&local_430,*(character **)(this + 8));
                  pDVar18 = pDVar37;
                }
                pppppppcVar2 = local_698;
                if (-1 < (long)local_688) {
                  pppppppcVar2 = (char *******)&local_698;
                }
                RenderFX::SetText(this_02,(character *)pDVar37,(char *)pppppppcVar2,false);
              }
              if ((long)local_688 < 0) {
                operator_delete(local_698);
              }
              if (local_670 < 0) {
                operator_delete(local_680);
              }
            }
          }
          if (local_f8 != (void *)0x0) {
            local_f0 = local_f8;
            operator_delete(local_f8);
          }
          if (local_f9 < '\0') {
            operator_delete(local_110);
          }
          if (local_121 < '\0') {
            operator_delete(local_138);
          }
          if (local_161 < '\0') {
            operator_delete(local_178);
          }
          if (local_189 < '\0') {
            operator_delete(local_1a0);
          }
          lVar26 = lVar36;
        } while (lVar36 < *(int *)(this + 0xc30));
      }
      local_320 = (undefined6 *)0x0;
      local_328 = (long *******)0x0;
      local_318 = (long ******)0x0;
      if (((byte)*pDVar31 & 1) == 0) {
        if (((*(char *)((long)puVar13 + 0x26) == '\x01') ||
            (bVar25 = *(byte *)((long)puVar13 + 0x22), bVar25 == 0xd)) ||
           ((bVar25 == 0xe ||
            ((((bVar25 == 0xf || ((bVar25 & 0xfd) == 8)) ||
              (*(char *)((long)puVar13 + 0x31) == '\x01')) || ((bVar25 == 6 || (10 < bVar25))))))))
        goto LAB_100262768;
      }
      else if ((*(char *)((long)plVar14 + 0x34) == '\x01') || ((!bVar9 || (iVar38 == 0)))) {
LAB_100262768:
        std::string::assign((char *)&local_328);
      }
      ppppppplVar3 = local_328;
      if (-1 < (long)local_318) {
        ppppppplVar3 = (long *******)&local_328;
      }
      if ((*(character **)(this + 8) != (character *)0x0) &&
         (lVar26 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),
                                  "groupwinlist.text03",*(character **)(this + 8)), lVar26 != 0)) {
        BaseMenu::SetSWFText(*(BaseMenu **)(this + 0x60),lVar26,ppppppplVar3,0,0,0);
      }
      if ((this[0xc34] == (DlgPersonalLoot)0x1) && (*(character **)(this + 8) != (character *)0x0))
      {
        lVar26 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),"texttitle",
                                *(character **)(this + 8));
        if (lVar26 != 0) {
          BaseMenu::SetSWFText(*(BaseMenu **)(this + 0x60),lVar26,"UI PREVIEW",0,0,0);
        }
        if ((*(character **)(this + 8) != (character *)0x0) &&
           (lVar26 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),
                                    "groupwinlist.text03",*(character **)(this + 8)), lVar26 != 0))
        {
          BaseMenu::SetSWFText
                    (*(BaseMenu **)(this + 0x60),lVar26,"Visual test only - Claim disabled",0,0,0);
        }
      }
      if (param_1) {
        (**(code **)(*(long *)this + 0x88))(this,1,1);
      }
      if ((long)local_318 < 0) {
        operator_delete(local_328);
      }
      if (lStack_600 < 0) {
        operator_delete(pvStack_610);
      }
      if (local_618 < 0) {
        operator_delete(local_628);
      }
      if (lStack_630 < 0) {
        operator_delete(pvStack_640);
      }
      if (local_648 < 0) {
        operator_delete(local_658);
      }
      if (local_5f8 != (long ******)0x0) {
        local_5f0 = local_5f8;
        operator_delete(local_5f8);
      }
    }
  }
  else {
    if ((puVar13 != (undefined8 *)0x0) && ((*(byte *)((long)puVar13 + 0x23) & 1) != 0))
    goto LAB_1002609a8;
    (**(code **)(*(long *)this + 0x88))(this,0,0);
  }
  if (lStack_520 < 0) {
    operator_delete(pvStack_530);
  }
  if (local_538 < 0) {
    operator_delete(local_548);
  }
  if (lStack_550 < 0) {
    operator_delete(pvStack_560);
  }
  if (local_568 < 0) {
    operator_delete(local_578);
  }
  if (local_5a8 != (undefined8 *)0x0) {
    local_5a0 = local_5a8;
    operator_delete(local_5a8);
  }
LAB_10026292c:
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_b8) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}

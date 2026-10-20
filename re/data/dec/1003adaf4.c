// ==== HandlerTag_itemid @ 1003adaf4 ====

/* WARNING: Type propagation algorithm not settling */
/* TextParserImpl::HandlerTag_itemid(bool) */

void __thiscall TextParserImpl::HandlerTag_itemid(TextParserImpl *this,bool param_1)

{
  ulong uVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined1 uVar4;
  bool bVar5;
  undefined *puVar6;
  undefined *puVar7;
  int iVar8;
  TextParserImpl *pTVar9;
  CTableCache *pCVar10;
  ItemPrototype *this_00;
  size_t sVar11;
  undefined8 *******pppppppuVar12;
  ulong uVar13;
  undefined8 *puVar14;
  byte *pbVar15;
  long *plVar16;
  undefined8 *puVar17;
  long lVar18;
  TextParserImpl *pTVar19;
  TextParserImpl *pTVar20;
  void *local_2a0;
  undefined1 local_298;
  char local_289;
  undefined8 *******local_288;
  size_t sStack_280;
  undefined8 local_278;
  char local_270 [8];
  undefined8 uStack_268;
  undefined8 uStack_260;
  undefined8 uStack_258;
  undefined8 local_250;
  undefined8 uStack_248;
  undefined8 uStack_240;
  undefined8 uStack_238;
  undefined8 local_230;
  undefined8 uStack_228;
  undefined8 uStack_220;
  undefined8 uStack_218;
  undefined8 local_210;
  undefined8 uStack_208;
  undefined8 uStack_200;
  undefined8 uStack_1f8;
  undefined8 local_1f0;
  undefined8 uStack_1e8;
  undefined8 uStack_1e0;
  undefined8 uStack_1d8;
  undefined8 local_1d0;
  undefined8 uStack_1c8;
  undefined8 uStack_1c0;
  undefined8 uStack_1b8;
  undefined8 local_1b0;
  undefined8 uStack_1a8;
  undefined8 uStack_1a0;
  undefined8 uStack_198;
  undefined8 local_190;
  undefined8 uStack_188;
  undefined8 uStack_180;
  undefined8 uStack_178;
  undefined8 local_170;
  undefined8 uStack_168;
  undefined8 uStack_160;
  undefined8 uStack_158;
  undefined8 local_150;
  undefined8 uStack_148;
  undefined8 uStack_140;
  undefined8 uStack_138;
  undefined8 local_130;
  undefined8 uStack_128;
  undefined8 uStack_120;
  undefined8 uStack_118;
  undefined8 local_110;
  undefined8 uStack_108;
  undefined8 uStack_100;
  undefined8 uStack_f8;
  undefined8 local_f0;
  undefined8 uStack_e8;
  undefined8 uStack_e0;
  undefined8 uStack_d8;
  undefined8 local_d0;
  undefined8 uStack_c8;
  undefined8 uStack_c0;
  undefined8 uStack_b8;
  undefined8 local_b0;
  undefined8 uStack_a8;
  undefined8 uStack_a0;
  undefined8 uStack_98;
  undefined8 local_90;
  undefined8 uStack_88;
  undefined8 uStack_80;
  undefined8 uStack_78;
  long local_70;
  
  local_70 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (!param_1) {
    uStack_260 = CONCAT17(10,(undefined7)uStack_260);
    uStack_268 = CONCAT53(uStack_268._3_5_,0x6575);
    pTVar20 = this + 0x70;
    local_270 = (char  [8])s_name_value_100ca250d._0_8_;
    for (pTVar19 = *(TextParserImpl **)pTVar20; pTVar19 != (TextParserImpl *)0x0;
        pTVar19 = *(TextParserImpl **)pTVar19) {
      while( true ) {
        pTVar9 = *(TextParserImpl **)(pTVar19 + 0x20);
        uVar13 = *(ulong *)(pTVar19 + 0x28);
        if (-1 < (char)pTVar19[0x37]) {
          pTVar9 = pTVar19 + 0x20;
          uVar13 = (ulong)(byte)pTVar19[0x37];
        }
        sVar11 = uVar13;
        if (9 < uVar13) {
          sVar11 = 10;
        }
        iVar8 = _memcmp(local_270,pTVar9,sVar11);
        bVar5 = 10 < uVar13;
        if (iVar8 != 0) {
          bVar5 = iVar8 < 0;
        }
        if (bVar5) break;
        iVar8 = _memcmp(pTVar9,local_270,sVar11);
        bVar5 = uVar13 < 10;
        if (iVar8 != 0) {
          bVar5 = iVar8 < 0;
        }
        if (!bVar5) {
          if (pTVar19 == pTVar20) goto LAB_1003ae0b8;
          pTVar9 = pTVar19 + 0x38;
          if ((char)pTVar19[0x4f] < '\0') {
            pTVar9 = *(TextParserImpl **)pTVar9;
          }
          iVar8 = _atoi((char *)pTVar9);
          puVar7 = PTR_s_instance_100f7da60;
          pCVar10 = DatabaseMgr::GetTable<ItemPrototype>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
          this_00 = operator_new(0x270);
          ItemPrototype::ItemPrototype(this_00);
          iVar8 = (**(code **)(*(long *)pCVar10 + 0x18))(pCVar10,iVar8,this_00);
          if (iVar8 == 0) goto LAB_1003ae0b8;
          uStack_88 = 0;
          local_90 = 0;
          uStack_78 = 0;
          uStack_80 = 0;
          uStack_a8 = 0;
          local_b0 = 0;
          uStack_98 = 0;
          uStack_a0 = 0;
          uStack_c8 = 0;
          local_d0 = 0;
          uStack_b8 = 0;
          uStack_c0 = 0;
          uStack_e8 = 0;
          local_f0 = 0;
          uStack_d8 = 0;
          uStack_e0 = 0;
          uStack_108 = 0;
          local_110 = 0;
          uStack_f8 = 0;
          uStack_100 = 0;
          uStack_128 = 0;
          local_130 = 0;
          uStack_118 = 0;
          uStack_120 = 0;
          uStack_148 = 0;
          local_150 = 0;
          uStack_138 = 0;
          uStack_140 = 0;
          uStack_168 = 0;
          local_170 = 0;
          uStack_158 = 0;
          uStack_160 = 0;
          uStack_188 = 0;
          local_190 = 0;
          uStack_178 = 0;
          uStack_180 = 0;
          uStack_1a8 = 0;
          local_1b0 = 0;
          uStack_198 = 0;
          uStack_1a0 = 0;
          uStack_1c8 = 0;
          local_1d0 = 0;
          uStack_1b8 = 0;
          uStack_1c0 = 0;
          uStack_1e8 = 0;
          local_1f0 = 0;
          uStack_1d8 = 0;
          uStack_1e0 = 0;
          uStack_208 = 0;
          local_210 = 0;
          uStack_1f8 = 0;
          uStack_200 = 0;
          uStack_228 = 0;
          local_230 = 0;
          uStack_218 = 0;
          uStack_220 = 0;
          uStack_248 = 0;
          local_250 = 0;
          uStack_238 = 0;
          uStack_240 = 0;
          uStack_268 = 0;
          local_270[0] = '\0';
          local_270[1] = '\0';
          local_270[2] = '\0';
          local_270[3] = '\0';
          local_270[4] = '\0';
          local_270[5] = '\0';
          local_270[6] = '\0';
          local_270[7] = '\0';
          uStack_258 = 0;
          uStack_260 = 0;
          iVar8 = CDbStringMgr<String_Item>::GetUtf8String
                            (*(undefined4 *)(this_00 + 0xc),local_270,
                             *(undefined4 *)PTR_m_curLang_100f7d560);
          if (iVar8 == 0) goto LAB_1003ae0b8;
          sVar11 = _strlen(local_270);
          if (0x7ffffffffffffff6 < sVar11) {
                    /* WARNING: Subroutine does not return */
            FUN_100009bf0();
          }
          if (sVar11 < 0x17) {
            local_278 = CONCAT17((char)sVar11,(undefined7)local_278);
            pppppppuVar12 = &local_288;
          }
          else {
            uVar13 = (sVar11 & 0x7ffffffffffffff8) + 8;
            uVar1 = 0x19;
            if (uVar13 != 0x18) {
              uVar1 = uVar13;
            }
            pppppppuVar12 = operator_new(uVar1);
            local_278 = uVar1 | 0x8000000000000000;
            local_288 = pppppppuVar12;
            sStack_280 = sVar11;
          }
          _memcpy(pppppppuVar12,local_270,sVar11);
          *(undefined1 *)((long)pppppppuVar12 + sVar11) = 0;
          local_289 = '\b';
          local_2a0 = (void *)0x6469786966657270;
          local_298 = 0;
          pTVar19 = *(TextParserImpl **)pTVar20;
          goto joined_r0x0001003add48;
        }
        pTVar19 = *(TextParserImpl **)(pTVar19 + 8);
        if (pTVar19 == (TextParserImpl *)0x0) goto LAB_1003ae0b8;
      }
    }
  }
  goto LAB_1003ae0b8;
joined_r0x0001003add48:
  if (pTVar19 != (TextParserImpl *)0x0) {
    pTVar9 = *(TextParserImpl **)(pTVar19 + 0x20);
    uVar13 = *(ulong *)(pTVar19 + 0x28);
    if (-1 < (char)pTVar19[0x37]) {
      pTVar9 = pTVar19 + 0x20;
      uVar13 = (ulong)(byte)pTVar19[0x37];
    }
    sVar11 = uVar13;
    if (7 < uVar13) {
      sVar11 = 8;
    }
    iVar8 = _memcmp(&local_2a0,pTVar9,sVar11);
    bVar5 = 8 < uVar13;
    if (iVar8 != 0) {
      bVar5 = iVar8 < 0;
    }
    if (bVar5) {
      pTVar19 = *(TextParserImpl **)pTVar19;
    }
    else {
      iVar8 = _memcmp(pTVar9,&local_2a0,sVar11);
      puVar6 = PTR_m_curLang_100f7d560;
      bVar5 = uVar13 < 8;
      if (iVar8 != 0) {
        bVar5 = iVar8 < 0;
      }
      if (!bVar5) {
        if (pTVar19 != pTVar20) {
          pTVar20 = pTVar19 + 0x38;
          if ((char)pTVar19[0x4f] < '\0') {
            pTVar20 = *(TextParserImpl **)pTVar20;
          }
          iVar8 = _atoi((char *)pTVar20);
          if (0 < iVar8) {
            pCVar10 = DatabaseMgr::GetTable<Prefix>(*(DatabaseMgr **)puVar7);
            puVar14 = operator_new(0x70);
            puVar14[0xb] = 0;
            puVar14[0xc] = 0;
            puVar14[0xd] = 0;
            puVar14[1] = 0;
            *puVar14 = 0;
            puVar14[3] = 0;
            puVar14[2] = 0;
            puVar14[5] = 0;
            puVar14[4] = 0;
            puVar14[7] = 0;
            puVar14[6] = 0;
            puVar14[9] = 0;
            puVar14[8] = 0;
            *(undefined4 *)(puVar14 + 10) = 0;
            iVar8 = (**(code **)(*(long *)pCVar10 + 0x18))(pCVar10,iVar8,puVar14);
            if ((iVar8 != 0) &&
               (iVar8 = CDbStringMgr<String_Item>::GetUtf8String
                                  (*(undefined4 *)((long)puVar14 + 4),local_270,
                                   *(undefined4 *)puVar6), iVar8 != 0)) {
              FUN_10001e3dc(&local_2a0,local_270);
              uVar13 = FUN_10005e464(&local_2a0,"\x12N\x13",0);
              if (uVar13 != 0xffffffffffffffff) {
                pppppppuVar12 = local_288;
                if (-1 < (long)local_278) {
                  pppppppuVar12 = &local_288;
                }
                std::string::replace((ulong)&local_2a0,uVar13,(char *)0x3,(ulong)pppppppuVar12);
                std::string::operator=((string *)&local_288,(string *)&local_2a0);
              }
              if (local_289 < '\0') {
                operator_delete(local_2a0);
              }
            }
            if (*(char *)((long)puVar14 + 0x6f) < '\0') {
              operator_delete((void *)puVar14[0xb]);
            }
            operator_delete(puVar14);
          }
        }
        goto LAB_1003adf04;
      }
      pTVar19 = *(TextParserImpl **)(pTVar19 + 8);
    }
    goto joined_r0x0001003add48;
  }
LAB_1003adf04:
  puVar14 = operator_new(0x58);
  *(undefined4 *)(puVar14 + 1) = 0;
  *(undefined4 *)((long)puVar14 + 0x2c) = 0;
  puVar14[3] = 0;
  puVar14[4] = 0;
  puVar14[2] = 0;
  *(undefined1 *)(puVar14 + 5) = 0;
  *puVar14 = &PTR_FUN_100e93230;
  puVar14[7] = 0;
  puVar14[6] = 0;
  puVar14[9] = 0;
  puVar14[8] = 0;
  *(undefined2 *)(puVar14 + 10) = 1;
  *(undefined1 *)((long)puVar14 + 0x52) = 0;
  pbVar15 = (byte *)GetQualityColor(*(uint *)(this_00 + 0x14));
  *(uint *)((long)puVar14 + 0x4c) =
       (uint)pbVar15[1] << 8 | (uint)*pbVar15 << 0x10 | (uint)pbVar15[3] << 0x18 | (uint)pbVar15[2];
  *(undefined1 *)(puVar14 + 10) = 0;
  *(undefined4 *)(puVar14 + 1) = 1;
  plVar16 = operator_new(0x18);
  pTVar19 = this + 0x80;
  plVar16[1] = (long)pTVar19;
  plVar16[2] = (long)puVar14;
  lVar18 = *(long *)(this + 0x80);
  *plVar16 = lVar18;
  *(long **)(lVar18 + 8) = plVar16;
  *(long **)(this + 0x80) = plVar16;
  *(long *)(this + 0x90) = *(long *)(this + 0x90) + 1;
  puVar14 = operator_new(0x30);
  *puVar14 = &PTR_FUN_100e7d4a8;
  *(undefined4 *)((long)puVar14 + 0x2c) = 0;
  puVar14[3] = 0;
  puVar14[4] = 0;
  puVar14[2] = 0;
  *(undefined1 *)(puVar14 + 5) = 0;
  *(undefined4 *)(puVar14 + 1) = 0;
  std::operator+("[",(string *)&local_288);
  puVar17 = (undefined8 *)std::string::append((char *)&local_2a0);
  uVar2 = *puVar17;
  uVar3 = puVar17[1];
  *(undefined8 *)((long)puVar14 + 0x1f) = *(undefined8 *)((long)puVar17 + 0xf);
  puVar14[3] = uVar3;
  uVar4 = *(undefined1 *)((long)puVar17 + 0x17);
  *puVar17 = 0;
  puVar17[1] = 0;
  puVar17[2] = 0;
  puVar14[2] = uVar2;
  *(undefined1 *)((long)puVar14 + 0x27) = uVar4;
  if (local_289 < '\0') {
    operator_delete(local_2a0);
  }
  plVar16 = operator_new(0x18);
  plVar16[1] = (long)pTVar19;
  plVar16[2] = (long)puVar14;
  lVar18 = *(long *)(this + 0x80);
  *plVar16 = lVar18;
  *(long **)(lVar18 + 8) = plVar16;
  *(long **)(this + 0x80) = plVar16;
  lVar18 = *(long *)(this + 0x90);
  *(long *)(this + 0x90) = lVar18 + 1;
  puVar14 = operator_new(0x30);
  *puVar14 = &PTR_FUN_100e7d4a8;
  *(undefined4 *)((long)puVar14 + 0x2c) = 0;
  puVar14[3] = 0;
  puVar14[4] = 0;
  puVar14[2] = 0;
  *(undefined4 *)(puVar14 + 1) = 1;
  *(undefined1 *)(puVar14 + 5) = 1;
  puVar17 = operator_new(0x18);
  puVar17[1] = pTVar19;
  puVar17[2] = puVar14;
  *puVar17 = plVar16;
  plVar16[1] = (long)puVar17;
  *(undefined8 **)(this + 0x80) = puVar17;
  *(long *)(this + 0x90) = lVar18 + 2;
  if ((long)local_278 < 0) {
    operator_delete(local_288);
  }
LAB_1003ae0b8:
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_70) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

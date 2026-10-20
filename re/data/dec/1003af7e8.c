// ==== HandlerTag_teleport @ 1003af7e8 ====

/* TextParserImpl::HandlerTag_teleport(bool) */

void __thiscall TextParserImpl::HandlerTag_teleport(TextParserImpl *this,bool param_1)

{
  size_t sVar1;
  TextParserImpl *pTVar2;
  char *****pppppcVar3;
  bool bVar4;
  ulong uVar5;
  int iVar6;
  undefined8 *puVar7;
  long *plVar8;
  int *piVar9;
  TextParserImpl *pTVar10;
  long lVar11;
  TextParserImpl *pTVar12;
  TextParserImpl *pTVar13;
  char cVar14;
  double dVar15;
  char ****local_a0;
  undefined8 local_90;
  undefined2 local_88;
  undefined1 local_86;
  undefined1 local_79;
  char ****local_78;
  undefined8 uStack_70;
  undefined8 local_68;
  
  if (param_1) {
    puVar7 = operator_new(0x30);
    *puVar7 = &PTR_FUN_100e7d4a8;
    *(undefined4 *)((long)puVar7 + 0x2c) = 0;
    puVar7[3] = 0;
    puVar7[4] = 0;
    puVar7[2] = 0;
    *(undefined4 *)(puVar7 + 1) = 0xf;
    *(undefined1 *)(puVar7 + 5) = 1;
  }
  else {
    puVar7 = operator_new(0x50);
    puVar7[2] = 0;
    *(undefined1 *)(puVar7 + 5) = 0;
    puVar7[4] = 0;
    puVar7[3] = 0;
    *puVar7 = &PTR_FUN_100e7d568;
    *(undefined8 *)((long)puVar7 + 0x2c) = 0xffffffff00000000;
    piVar9 = (int *)((long)puVar7 + 0x34);
    piVar9[0] = 0;
    piVar9[1] = 0;
    *(undefined8 *)((long)puVar7 + 0x44) = 0;
    *(undefined8 *)((long)puVar7 + 0x3c) = 0;
    *(undefined4 *)((long)puVar7 + 0x4c) = 0;
    *(undefined4 *)(puVar7 + 1) = 0xf;
    local_78 = (char ****)0x0;
    uStack_70 = 0;
    local_68 = 0;
    local_79 = 10;
    local_88 = 0x6575;
    local_86 = 0;
    pTVar10 = this + 0x70;
    pTVar13 = *(TextParserImpl **)pTVar10;
    local_90 = s_name_value_100ca250d._0_8_;
    for (pTVar12 = pTVar13; pTVar12 != (TextParserImpl *)0x0; pTVar12 = *(TextParserImpl **)pTVar12)
    {
      while( true ) {
        pTVar2 = *(TextParserImpl **)(pTVar12 + 0x20);
        uVar5 = *(ulong *)(pTVar12 + 0x28);
        if (-1 < (char)pTVar12[0x37]) {
          pTVar2 = pTVar12 + 0x20;
          uVar5 = (ulong)(byte)pTVar12[0x37];
        }
        sVar1 = uVar5;
        if (9 < uVar5) {
          sVar1 = 10;
        }
        iVar6 = _memcmp(&local_90,pTVar2,sVar1);
        bVar4 = 10 < uVar5;
        if (iVar6 != 0) {
          bVar4 = iVar6 < 0;
        }
        if (bVar4) break;
        iVar6 = _memcmp(pTVar2,&local_90,sVar1);
        bVar4 = uVar5 < 10;
        if (iVar6 != 0) {
          bVar4 = iVar6 < 0;
        }
        if (!bVar4) {
          if (pTVar12 == pTVar10) goto LAB_1003af9c0;
          std::string::operator=((string *)&local_78,(string *)(pTVar12 + 0x38));
          cVar14 = local_68._7_1_;
          local_a0 = local_78;
          pppppcVar3 = (char *****)local_78;
          if (-1 < local_68) {
            pppppcVar3 = &local_78;
          }
          iVar6 = _atoi((char *)pppppcVar3);
          *(int *)(puVar7 + 6) = iVar6;
          pTVar13 = *(TextParserImpl **)pTVar10;
          goto LAB_1003af9c8;
        }
        pTVar12 = *(TextParserImpl **)(pTVar12 + 8);
        if (pTVar12 == (TextParserImpl *)0x0) goto LAB_1003af9c0;
      }
    }
LAB_1003af9c0:
    local_a0 = (char ****)0x0;
    cVar14 = '\0';
LAB_1003af9c8:
    local_79 = 7;
    local_90 = 0x656e6f7a706f74;
    for (pTVar12 = pTVar13; pTVar12 != (TextParserImpl *)0x0; pTVar12 = *(TextParserImpl **)pTVar12)
    {
      while( true ) {
        pTVar2 = *(TextParserImpl **)(pTVar12 + 0x20);
        uVar5 = *(ulong *)(pTVar12 + 0x28);
        if (-1 < (char)pTVar12[0x37]) {
          pTVar2 = pTVar12 + 0x20;
          uVar5 = (ulong)(byte)pTVar12[0x37];
        }
        sVar1 = uVar5;
        if (6 < uVar5) {
          sVar1 = 7;
        }
        iVar6 = _memcmp(&local_90,pTVar2,sVar1);
        bVar4 = 7 < uVar5;
        if (iVar6 != 0) {
          bVar4 = iVar6 < 0;
        }
        if (bVar4) break;
        iVar6 = _memcmp(pTVar2,&local_90,sVar1);
        bVar4 = uVar5 < 7;
        if (iVar6 != 0) {
          bVar4 = iVar6 < 0;
        }
        if (!bVar4) {
          if (pTVar12 != pTVar10) {
            std::string::operator=((string *)&local_78,(string *)(pTVar12 + 0x38));
            cVar14 = local_68._7_1_;
            local_a0 = local_78;
            pppppcVar3 = (char *****)local_78;
            if (-1 < local_68) {
              pppppcVar3 = &local_78;
            }
            iVar6 = _atoi((char *)pppppcVar3);
            *piVar9 = iVar6;
            pTVar13 = *(TextParserImpl **)pTVar10;
          }
          goto LAB_1003afad4;
        }
        pTVar12 = *(TextParserImpl **)(pTVar12 + 8);
        if (pTVar12 == (TextParserImpl *)0x0) goto LAB_1003afad4;
      }
    }
LAB_1003afad4:
    local_79 = 1;
    local_90._0_2_ = 0x78;
    for (pTVar12 = pTVar13; pTVar12 != (TextParserImpl *)0x0; pTVar12 = *(TextParserImpl **)pTVar12)
    {
      while( true ) {
        pTVar2 = *(TextParserImpl **)(pTVar12 + 0x20);
        uVar5 = *(ulong *)(pTVar12 + 0x28);
        if (-1 < (char)pTVar12[0x37]) {
          pTVar2 = pTVar12 + 0x20;
          uVar5 = (ulong)(byte)pTVar12[0x37];
        }
        iVar6 = _memcmp(&local_90,pTVar2,(ulong)(uVar5 != 0));
        bVar4 = 1 < uVar5;
        if (iVar6 != 0) {
          bVar4 = iVar6 < 0;
        }
        if (bVar4) break;
        iVar6 = _memcmp(pTVar2,&local_90,(ulong)(uVar5 != 0));
        bVar4 = uVar5 == 0;
        if (iVar6 != 0) {
          bVar4 = iVar6 < 0;
        }
        if (!bVar4) {
          if (pTVar12 != pTVar10) {
            std::string::operator=((string *)&local_78,(string *)(pTVar12 + 0x38));
            cVar14 = local_68._7_1_;
            local_a0 = local_78;
            pppppcVar3 = (char *****)local_78;
            if (-1 < local_68) {
              pppppcVar3 = &local_78;
            }
            dVar15 = _atof((char *)pppppcVar3);
            *(float *)(puVar7 + 7) = (float)dVar15;
            pTVar13 = *(TextParserImpl **)pTVar10;
          }
          goto LAB_1003afbcc;
        }
        pTVar12 = *(TextParserImpl **)(pTVar12 + 8);
        if (pTVar12 == (TextParserImpl *)0x0) goto LAB_1003afbcc;
      }
    }
LAB_1003afbcc:
    local_79 = 1;
    local_90._0_2_ = 0x79;
    for (pTVar12 = pTVar13; pTVar12 != (TextParserImpl *)0x0; pTVar12 = *(TextParserImpl **)pTVar12)
    {
      while( true ) {
        pTVar2 = *(TextParserImpl **)(pTVar12 + 0x20);
        uVar5 = *(ulong *)(pTVar12 + 0x28);
        if (-1 < (char)pTVar12[0x37]) {
          pTVar2 = pTVar12 + 0x20;
          uVar5 = (ulong)(byte)pTVar12[0x37];
        }
        iVar6 = _memcmp(&local_90,pTVar2,(ulong)(uVar5 != 0));
        bVar4 = 1 < uVar5;
        if (iVar6 != 0) {
          bVar4 = iVar6 < 0;
        }
        if (bVar4) break;
        iVar6 = _memcmp(pTVar2,&local_90,(ulong)(uVar5 != 0));
        bVar4 = uVar5 == 0;
        if (iVar6 != 0) {
          bVar4 = iVar6 < 0;
        }
        if (!bVar4) {
          if (pTVar12 != pTVar10) {
            std::string::operator=((string *)&local_78,(string *)(pTVar12 + 0x38));
            cVar14 = local_68._7_1_;
            local_a0 = local_78;
            pppppcVar3 = (char *****)local_78;
            if (-1 < local_68) {
              pppppcVar3 = &local_78;
            }
            dVar15 = _atof((char *)pppppcVar3);
            *(float *)((long)puVar7 + 0x3c) = (float)dVar15;
            pTVar13 = *(TextParserImpl **)pTVar10;
          }
          goto LAB_1003afcc0;
        }
        pTVar12 = *(TextParserImpl **)(pTVar12 + 8);
        if (pTVar12 == (TextParserImpl *)0x0) goto LAB_1003afcc0;
      }
    }
LAB_1003afcc0:
    local_79 = 1;
    local_90._0_2_ = 0x7a;
    for (pTVar12 = pTVar13; pTVar12 != (TextParserImpl *)0x0; pTVar12 = *(TextParserImpl **)pTVar12)
    {
      while( true ) {
        pTVar2 = *(TextParserImpl **)(pTVar12 + 0x20);
        uVar5 = *(ulong *)(pTVar12 + 0x28);
        if (-1 < (char)pTVar12[0x37]) {
          pTVar2 = pTVar12 + 0x20;
          uVar5 = (ulong)(byte)pTVar12[0x37];
        }
        iVar6 = _memcmp(&local_90,pTVar2,(ulong)(uVar5 != 0));
        bVar4 = 1 < uVar5;
        if (iVar6 != 0) {
          bVar4 = iVar6 < 0;
        }
        if (bVar4) break;
        iVar6 = _memcmp(pTVar2,&local_90,(ulong)(uVar5 != 0));
        bVar4 = uVar5 == 0;
        if (iVar6 != 0) {
          bVar4 = iVar6 < 0;
        }
        if (!bVar4) {
          if (pTVar12 != pTVar10) {
            std::string::operator=((string *)&local_78,(string *)(pTVar12 + 0x38));
            cVar14 = local_68._7_1_;
            local_a0 = local_78;
            pppppcVar3 = (char *****)local_78;
            if (-1 < local_68) {
              pppppcVar3 = &local_78;
            }
            dVar15 = _atof((char *)pppppcVar3);
            *(float *)(puVar7 + 8) = (float)dVar15;
            pTVar13 = *(TextParserImpl **)pTVar10;
          }
          goto LAB_1003afdb4;
        }
        pTVar12 = *(TextParserImpl **)(pTVar12 + 8);
        if (pTVar12 == (TextParserImpl *)0x0) goto LAB_1003afdb4;
      }
    }
LAB_1003afdb4:
    local_79 = 1;
    local_90 = CONCAT62(local_90._2_6_,0x6f);
    for (pTVar12 = pTVar13; pTVar12 != (TextParserImpl *)0x0; pTVar12 = *(TextParserImpl **)pTVar12)
    {
      while( true ) {
        pTVar2 = *(TextParserImpl **)(pTVar12 + 0x20);
        uVar5 = *(ulong *)(pTVar12 + 0x28);
        if (-1 < (char)pTVar12[0x37]) {
          pTVar2 = pTVar12 + 0x20;
          uVar5 = (ulong)(byte)pTVar12[0x37];
        }
        iVar6 = _memcmp(&local_90,pTVar2,(ulong)(uVar5 != 0));
        bVar4 = 1 < uVar5;
        if (iVar6 != 0) {
          bVar4 = iVar6 < 0;
        }
        if (bVar4) break;
        iVar6 = _memcmp(pTVar2,&local_90,(ulong)(uVar5 != 0));
        bVar4 = uVar5 == 0;
        if (iVar6 != 0) {
          bVar4 = iVar6 < 0;
        }
        if (!bVar4) {
          if (pTVar12 != pTVar10) {
            std::string::operator=((string *)&local_78,(string *)(pTVar12 + 0x38));
            cVar14 = local_68._7_1_;
            local_a0 = local_78;
            pppppcVar3 = (char *****)local_78;
            if (-1 < local_68) {
              pppppcVar3 = &local_78;
            }
            dVar15 = _atof((char *)pppppcVar3);
            *(float *)((long)puVar7 + 0x44) = (float)dVar15;
            pTVar13 = *(TextParserImpl **)pTVar10;
          }
          goto LAB_1003afea8;
        }
        pTVar12 = *(TextParserImpl **)(pTVar12 + 8);
        if (pTVar12 == (TextParserImpl *)0x0) goto LAB_1003afea8;
      }
    }
LAB_1003afea8:
    local_79 = 9;
    local_88 = 0x65;
    local_90 = s_moneytype_100ca25cc._0_8_;
    for (pTVar12 = pTVar13; pTVar12 != (TextParserImpl *)0x0; pTVar12 = *(TextParserImpl **)pTVar12)
    {
      while( true ) {
        pTVar2 = *(TextParserImpl **)(pTVar12 + 0x20);
        uVar5 = *(ulong *)(pTVar12 + 0x28);
        if (-1 < (char)pTVar12[0x37]) {
          pTVar2 = pTVar12 + 0x20;
          uVar5 = (ulong)(byte)pTVar12[0x37];
        }
        sVar1 = uVar5;
        if (8 < uVar5) {
          sVar1 = 9;
        }
        iVar6 = _memcmp(&local_90,pTVar2,sVar1);
        bVar4 = 9 < uVar5;
        if (iVar6 != 0) {
          bVar4 = iVar6 < 0;
        }
        if (bVar4) break;
        iVar6 = _memcmp(pTVar2,&local_90,sVar1);
        bVar4 = uVar5 < 9;
        if (iVar6 != 0) {
          bVar4 = iVar6 < 0;
        }
        if (!bVar4) {
          if (pTVar12 != pTVar10) {
            std::string::operator=((string *)&local_78,(string *)(pTVar12 + 0x38));
            cVar14 = local_68._7_1_;
            local_a0 = local_78;
            pppppcVar3 = (char *****)local_78;
            if (-1 < local_68) {
              pppppcVar3 = &local_78;
            }
            iVar6 = _atoi((char *)pppppcVar3);
            *(int *)(puVar7 + 9) = iVar6;
            pTVar13 = *(TextParserImpl **)pTVar10;
          }
          goto LAB_1003affa8;
        }
        pTVar12 = *(TextParserImpl **)(pTVar12 + 8);
        if (pTVar12 == (TextParserImpl *)0x0) goto LAB_1003affa8;
      }
    }
LAB_1003affa8:
    local_79 = 10;
    local_88 = 0x746e;
    local_86 = 0;
    local_90 = s_moneycount_100ca25d6._0_8_;
    for (; pTVar13 != (TextParserImpl *)0x0; pTVar13 = *(TextParserImpl **)pTVar13) {
      while( true ) {
        pTVar12 = *(TextParserImpl **)(pTVar13 + 0x20);
        uVar5 = *(ulong *)(pTVar13 + 0x28);
        if (-1 < (char)pTVar13[0x37]) {
          pTVar12 = pTVar13 + 0x20;
          uVar5 = (ulong)(byte)pTVar13[0x37];
        }
        sVar1 = uVar5;
        if (9 < uVar5) {
          sVar1 = 10;
        }
        iVar6 = _memcmp(&local_90,pTVar12,sVar1);
        bVar4 = 10 < uVar5;
        if (iVar6 != 0) {
          bVar4 = iVar6 < 0;
        }
        if (bVar4) break;
        iVar6 = _memcmp(pTVar12,&local_90,sVar1);
        bVar4 = uVar5 < 10;
        if (iVar6 != 0) {
          bVar4 = iVar6 < 0;
        }
        if (!bVar4) {
          if (pTVar13 != pTVar10) {
            std::string::operator=((string *)&local_78,(string *)(pTVar13 + 0x38));
            cVar14 = local_68._7_1_;
            local_a0 = local_78;
            pppppcVar3 = (char *****)local_78;
            if (-1 < local_68) {
              pppppcVar3 = &local_78;
            }
            iVar6 = _atoi((char *)pppppcVar3);
            *(int *)((long)puVar7 + 0x4c) = iVar6;
          }
          goto LAB_1003b00a0;
        }
        pTVar13 = *(TextParserImpl **)(pTVar13 + 8);
        if (pTVar13 == (TextParserImpl *)0x0) goto LAB_1003b00a0;
      }
    }
LAB_1003b00a0:
    if (cVar14 < '\0') {
      operator_delete(local_a0);
    }
  }
  plVar8 = operator_new(0x18);
  pTVar12 = this + 0x80;
  lVar11 = *(long *)pTVar12;
  plVar8[1] = (long)pTVar12;
  plVar8[2] = (long)puVar7;
  *plVar8 = lVar11;
  *(long **)(lVar11 + 8) = plVar8;
  *(long **)pTVar12 = plVar8;
  *(long *)(this + 0x90) = *(long *)(this + 0x90) + 1;
  return;
}

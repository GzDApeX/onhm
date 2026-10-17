// ==== UpdateProperty @ 10019f268 ====

/* WARNING: Type propagation algorithm not settling */
/* ChrBasePage::UpdateProperty() */

void __thiscall ChrBasePage::UpdateProperty(ChrBasePage *this)

{
  ulong uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  char cVar5;
  undefined *puVar6;
  bool bVar7;
  undefined8 uVar8;
  char *pcVar9;
  size_t sVar10;
  undefined8 *puVar11;
  character *pcVar12;
  long *plVar13;
  char *******pppppppcVar14;
  undefined8 in_x6;
  undefined8 in_x7;
  uint uVar15;
  undefined8 *******pppppppuVar16;
  ulong uVar17;
  long lVar18;
  float fVar19;
  undefined8 *******pppppppuVar20;
  undefined8 *******local_360;
  size_t sStack_358;
  undefined8 local_350;
  undefined8 *******local_348;
  size_t sStack_340;
  undefined8 local_338;
  undefined8 *******local_330;
  undefined8 uStack_328;
  long local_320;
  char *******local_318;
  undefined7 uStack_310;
  undefined1 uStack_309;
  undefined7 local_308;
  char cStack_301;
  undefined7 local_300;
  undefined1 uStack_2f9;
  undefined7 uStack_2f8;
  undefined8 *******local_2f0 [2];
  char local_2d9;
  char acStack_270 [128];
  char acStack_1f0 [128];
  char acStack_170 [256];
  long local_70;
  
  puVar6 = PTR_s_instance_100f7db78;
  local_70 = *(long *)PTR____stack_chk_guard_100f7c500;
  lVar18 = *(long *)this;
  if (lVar18 == 0) goto LAB_1001a016c;
  plVar13 = (long *)(lVar18 + 0x1d8);
  if (*(char *)(lVar18 + 0x1ef) < '\0') {
    plVar13 = (long *)*plVar13;
  }
  BaseMenu::SetSWFText
            ((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),*(undefined8 *)(this + 0x130),
             plVar13,0,0,0);
  iVar4 = CStringManager::m_nLanguage;
  uVar2 = *(uint *)(*(long *)(lVar18 + 0x18) + 0xc);
  pppppppuVar16 = (undefined8 *******)(ulong)uVar2;
  if (CStringManager::m_nLanguage == 0xb) {
    CStringManager::FormatNumber(uVar2,acStack_1f0,0x80);
    uVar8 = CStringManager::GetString(0x150);
    FUN_1001a0318(local_2f0,uVar8,acStack_1f0);
    pppppppuVar20 = local_2f0[0];
    if (-1 < local_2d9) {
      pppppppuVar20 = local_2f0;
    }
    _snprintf(acStack_170,0x100,"%s");
    if (local_2d9 < '\0') {
      operator_delete(local_2f0[0]);
    }
  }
  else {
    pcVar9 = (char *)CStringManager::GetString(0x150);
    pppppppuVar20 = pppppppuVar16;
    _sprintf(acStack_170,pcVar9);
  }
  BaseMenu::SetSWFText
            ((BaseMenu *)(*(long *)puVar6 + 8),*(undefined8 *)(this + 0x140),acStack_170,0,0,0,in_x6
             ,in_x7,pppppppuVar20);
  BaseMenu::SetSWFText
            ((BaseMenu *)(*(long *)puVar6 + 8),*(undefined8 *)(this + 0x138),
             *(undefined8 *)
              (*(long *)(this + 0x2b8) +
              (ulong)(uint)(*(int *)(*(long *)(lVar18 + 0x18) + 0x10) +
                           *(int *)(*(long *)(lVar18 + 0x18) + 0x84) * 2) * 8),0,0,0);
  if (iVar4 == 0xb) {
    CStringManager::FormatNumber(uVar2,acStack_1f0,0x80);
    uVar8 = CStringManager::GetString(0x150);
    FUN_1001a0318(local_2f0,uVar8,acStack_1f0);
    pppppppuVar16 = local_2f0[0];
    if (-1 < local_2d9) {
      pppppppuVar16 = local_2f0;
    }
    _snprintf(acStack_170,0x100,"%s");
    if (local_2d9 < '\0') {
      operator_delete(local_2f0[0]);
    }
  }
  else {
    pcVar9 = (char *)CStringManager::GetString(0x150);
    _sprintf(acStack_170,pcVar9);
  }
  BaseMenu::SetSWFText
            ((BaseMenu *)(*(long *)puVar6 + 8),*(undefined8 *)(this + 0x140),acStack_170,0,0,0,in_x6
             ,in_x7,pppppppuVar16);
  uVar2 = *(uint *)(*(long *)(lVar18 + 0x18) + 0xe4);
  uVar15 = *(uint *)(*(long *)(lVar18 + 0x18) + 0xe8);
  CStringManager::FormatNumber(uVar2,acStack_1f0,0x80);
  CStringManager::FormatNumber(uVar15,acStack_270,0x80);
  if (iVar4 == 0xb) {
    uVar8 = CStringManager::GetString(0x151);
    FUN_1001a0418(local_2f0,uVar8,acStack_1f0,acStack_270);
    pppppppuVar16 = local_2f0[0];
    if (-1 < local_2d9) {
      pppppppuVar16 = local_2f0;
    }
    _snprintf(acStack_170,0x100,"%s");
    if (local_2d9 < '\0') {
      operator_delete(local_2f0[0]);
    }
  }
  else {
    bVar7 = CStringManager::m_nLanguage == 1;
    pppppppuVar16 = (undefined8 *******)CStringManager::GetString(0x151);
    if (bVar7) {
      pcVar9 = "%s : %s / %s ";
    }
    else {
      pcVar9 = "%s: %s / %s ";
    }
    _sprintf(acStack_170,pcVar9);
  }
  BaseMenu::SetSWFText
            ((BaseMenu *)(*(long *)puVar6 + 8),*(undefined8 *)(this + 0x148),acStack_170,0,0,0,in_x6
             ,in_x7,pppppppuVar16);
  if (*(character **)(this + 0x1f8) != (character *)0x0) {
    if (uVar15 == 0) {
      fVar19 = 1.0;
    }
    else {
      fVar19 = (float)uVar2 / (float)uVar15;
    }
    RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar6 + 0x28),*(character **)(this + 0x1f8),
                        0x32 - (int)(fVar19 * 50.0 + 0.5),false);
  }
  uVar2 = *(uint *)(*(long *)(lVar18 + 0x18) + 0x1c);
  uVar15 = *(uint *)(*(long *)(lVar18 + 0x18) + 0x20);
  CStringManager::FormatNumber(uVar2,acStack_1f0,0x80);
  CStringManager::FormatNumber(uVar15,acStack_270,0x80);
  if (iVar4 == 0xb) {
    FUN_1001a05f4(local_2f0,acStack_1f0,acStack_270);
    pppppppuVar16 = local_2f0[0];
    if (-1 < local_2d9) {
      pppppppuVar16 = local_2f0;
    }
    _snprintf(acStack_170,0x100,"%s");
    if (local_2d9 < '\0') {
      operator_delete(local_2f0[0]);
    }
  }
  else {
    bVar7 = CStringManager::m_nLanguage == 1;
    pppppppuVar16 = (undefined8 *******)CStringManager::GetString(0x152);
    if (bVar7) {
      pcVar9 = "%s : %s / %s ";
    }
    else {
      pcVar9 = "%s: %s / %s ";
    }
    _sprintf(acStack_170,pcVar9);
  }
  BaseMenu::SetSWFText
            ((BaseMenu *)(*(long *)puVar6 + 8),*(undefined8 *)(this + 0x158),acStack_170,0,0,0,in_x6
             ,in_x7,pppppppuVar16);
  local_318 = (char *******)0x0;
  uStack_310 = 0;
  uStack_309 = 0;
  local_308 = 0;
  cStack_301 = '\0';
  if (iVar4 == 0xb) {
    pppppppcVar14 = (char *******)"+%s/8s";
  }
  else {
    pcVar9 = (char *)CStringManager::GetString(0x154);
    CStringManager::GetString(0x152);
    _snprintf((char *)local_2f0,0x80,pcVar9);
    if (CStringManager::m_nLanguage == 1) {
      pcVar9 = (char *)CStringManager::GetString(0x153);
      sVar10 = _strlen(pcVar9);
      if (0x7ffffffffffffff6 < sVar10) {
                    /* WARNING: Subroutine does not return */
        FUN_100009bf0();
      }
      if (sVar10 < 0x17) {
        local_338 = CONCAT17((char)sVar10,(undefined7)local_338);
        pppppppuVar16 = &local_348;
      }
      else {
        uVar17 = (sVar10 & 0x7ffffffffffffff8) + 8;
        uVar1 = 0x19;
        if (uVar17 != 0x18) {
          uVar1 = uVar17;
        }
        pppppppuVar16 = operator_new(uVar1);
        local_338 = uVar1 | 0x8000000000000000;
        local_348 = pppppppuVar16;
        sStack_340 = sVar10;
      }
      _memmove(pppppppuVar16,pcVar9,sVar10);
      *(undefined1 *)((long)pppppppuVar16 + sVar10) = 0;
      puVar11 = (undefined8 *)std::string::append((char *)&local_348);
      uStack_328 = puVar11[1];
      local_330 = (undefined8 *******)*puVar11;
      local_320 = puVar11[2];
      puVar11[1] = 0;
      puVar11[2] = 0;
      *puVar11 = 0;
      sVar10 = _strlen((char *)local_2f0);
      if (0x7ffffffffffffff6 < sVar10) {
                    /* WARNING: Subroutine does not return */
        FUN_100009bf0();
      }
      if (sVar10 < 0x17) {
        local_350 = CONCAT17((char)sVar10,(undefined7)local_350);
        pppppppuVar16 = &local_360;
      }
      else {
        uVar17 = (sVar10 & 0x7ffffffffffffff8) + 8;
        uVar1 = 0x19;
        if (uVar17 != 0x18) {
          uVar1 = uVar17;
        }
        pppppppuVar16 = operator_new(uVar1);
        local_350 = uVar1 | 0x8000000000000000;
        local_360 = pppppppuVar16;
        sStack_358 = sVar10;
      }
      _memcpy(pppppppuVar16,local_2f0,sVar10);
      *(undefined1 *)((long)pppppppuVar16 + sVar10) = 0;
      pppppppuVar16 = local_360;
      if (-1 < (long)local_350) {
        pppppppuVar16 = &local_360;
      }
      puVar11 = (undefined8 *)std::string::append((char *)&local_330,(ulong)pppppppuVar16);
    }
    else {
      pcVar9 = (char *)CStringManager::GetString(0x153);
      sVar10 = _strlen(pcVar9);
      if (0x7ffffffffffffff6 < sVar10) {
                    /* WARNING: Subroutine does not return */
        FUN_100009bf0();
      }
      if (sVar10 < 0x17) {
        local_338 = CONCAT17((char)sVar10,(undefined7)local_338);
        pppppppuVar16 = &local_348;
      }
      else {
        uVar17 = (sVar10 & 0x7ffffffffffffff8) + 8;
        uVar1 = 0x19;
        if (uVar17 != 0x18) {
          uVar1 = uVar17;
        }
        pppppppuVar16 = operator_new(uVar1);
        local_338 = uVar1 | 0x8000000000000000;
        local_348 = pppppppuVar16;
        sStack_340 = sVar10;
      }
      _memmove(pppppppuVar16,pcVar9,sVar10);
      *(undefined1 *)((long)pppppppuVar16 + sVar10) = 0;
      puVar11 = (undefined8 *)std::string::append((char *)&local_348);
      uStack_328 = puVar11[1];
      local_330 = (undefined8 *******)*puVar11;
      local_320 = puVar11[2];
      puVar11[1] = 0;
      puVar11[2] = 0;
      *puVar11 = 0;
      sVar10 = _strlen((char *)local_2f0);
      if (0x7ffffffffffffff6 < sVar10) {
                    /* WARNING: Subroutine does not return */
        FUN_100009bf0();
      }
      if (sVar10 < 0x17) {
        local_350 = CONCAT17((char)sVar10,(undefined7)local_350);
        pppppppuVar16 = &local_360;
      }
      else {
        uVar17 = (sVar10 & 0x7ffffffffffffff8) + 8;
        uVar1 = 0x19;
        if (uVar17 != 0x18) {
          uVar1 = uVar17;
        }
        pppppppuVar16 = operator_new(uVar1);
        local_350 = uVar1 | 0x8000000000000000;
        local_360 = pppppppuVar16;
        sStack_358 = sVar10;
      }
      _memcpy(pppppppuVar16,local_2f0,sVar10);
      *(undefined1 *)((long)pppppppuVar16 + sVar10) = 0;
      pppppppuVar16 = local_360;
      if (-1 < (long)local_350) {
        pppppppuVar16 = &local_360;
      }
      puVar11 = (undefined8 *)std::string::append((char *)&local_330,(ulong)pppppppuVar16);
    }
    pppppppcVar14 = (char *******)*puVar11;
    local_300 = (undefined7)puVar11[1];
    uStack_2f9 = (undefined1)*(undefined8 *)((long)puVar11 + 0xf);
    uStack_2f8 = (undefined7)((ulong)*(undefined8 *)((long)puVar11 + 0xf) >> 8);
    cVar5 = *(char *)((long)puVar11 + 0x17);
    puVar11[1] = 0;
    puVar11[2] = 0;
    *puVar11 = 0;
    if (cStack_301 < '\0') {
      operator_delete(local_318);
    }
    uStack_310 = local_300;
    uStack_309 = uStack_2f9;
    local_308 = uStack_2f8;
    local_318 = pppppppcVar14;
    cStack_301 = cVar5;
    if ((long)local_350 < 0) {
      operator_delete(local_360);
    }
    if (local_320 < 0) {
      operator_delete(local_330);
    }
    if ((long)local_338 < 0) {
      operator_delete(local_348);
    }
    pppppppcVar14 = local_318;
    if (-1 < cStack_301) {
      pppppppcVar14 = (char *******)&local_318;
    }
  }
  IGM::SetSWFAccPropText
            (*(IGM **)puVar6,*(character **)(this + 0x178),*(uint *)(this + 0xc),false,
             (char *)pppppppcVar14);
  if (*(character **)(this + 0x200) != (character *)0x0) {
    if (uVar15 == 0) {
      fVar19 = 1.0;
    }
    else {
      fVar19 = (float)uVar2 / (float)uVar15;
    }
    RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar6 + 0x28),*(character **)(this + 0x200),
                        0x32 - (int)(fVar19 * 50.0 + 0.5),false);
  }
  uVar2 = *(uint *)(*(long *)(lVar18 + 0x18) + 0x28);
  uVar15 = *(uint *)(*(long *)(lVar18 + 0x18) + 0x2c);
  CStringManager::FormatNumber(uVar2,acStack_1f0,0x80);
  CStringManager::FormatNumber(uVar15,acStack_270,0x80);
  iVar3 = *(int *)(*(long *)(lVar18 + 0x18) + 0x84);
  if (iVar4 == 0xb) {
    FUN_1001a05f4(&local_330,acStack_1f0,acStack_270);
    pppppppuVar16 = local_330;
    if (-1 < local_320) {
      pppppppuVar16 = &local_330;
    }
    _snprintf(acStack_170,0x100,"%s");
    if (local_320 < 0) {
      operator_delete(local_330);
    }
  }
  else {
    if (CStringManager::m_nLanguage == 1) {
      pppppppuVar16 = (undefined8 *******)CStringManager::GetString(0x155);
      pcVar9 = "%s : %s / %s ";
    }
    else {
      pppppppuVar16 = (undefined8 *******)CStringManager::GetString(0x155);
      pcVar9 = "%s: %s / %s ";
    }
    _sprintf(acStack_170,pcVar9);
    if (iVar3 == 3) {
      if (CStringManager::m_nLanguage == 1) {
        pppppppuVar16 = (undefined8 *******)CStringManager::GetString(0x157);
        goto LAB_10019fb88;
      }
      pppppppuVar16 = (undefined8 *******)CStringManager::GetString(0x157);
LAB_10019fbb8:
      pcVar9 = "%s: %s / %s ";
    }
    else {
      if (iVar3 != 1) goto LAB_10019fbd8;
      if (CStringManager::m_nLanguage != 1) {
        pppppppuVar16 = (undefined8 *******)CStringManager::GetString(0x156);
        goto LAB_10019fbb8;
      }
      pppppppuVar16 = (undefined8 *******)CStringManager::GetString(0x156);
LAB_10019fb88:
      pcVar9 = "%s : %s / %s ";
    }
    _sprintf(acStack_170,pcVar9);
  }
LAB_10019fbd8:
  BaseMenu::SetSWFText
            ((BaseMenu *)(*(long *)puVar6 + 8),*(undefined8 *)(this + 0x168),acStack_170,0,0,0,in_x6
             ,in_x7,pppppppuVar16);
  if ((iVar3 == 4) || (iVar3 == 2)) {
    if (iVar4 == 0xb) {
      pppppppcVar14 = (char *******)"+%s/8s";
    }
    else {
      pcVar9 = (char *)CStringManager::GetString(0x154);
      CStringManager::GetString(0x155);
      _snprintf((char *)local_2f0,0x80,pcVar9);
      if (CStringManager::m_nLanguage == 1) {
        pcVar9 = (char *)CStringManager::GetString(0x153);
        sVar10 = _strlen(pcVar9);
        if (0x7ffffffffffffff6 < sVar10) {
                    /* WARNING: Subroutine does not return */
          FUN_100009bf0();
        }
        if (sVar10 < 0x17) {
          local_338 = CONCAT17((char)sVar10,(undefined7)local_338);
          pppppppuVar16 = &local_348;
        }
        else {
          uVar17 = (sVar10 & 0x7ffffffffffffff8) + 8;
          uVar1 = 0x19;
          if (uVar17 != 0x18) {
            uVar1 = uVar17;
          }
          pppppppuVar16 = operator_new(uVar1);
          local_338 = uVar1 | 0x8000000000000000;
          local_348 = pppppppuVar16;
          sStack_340 = sVar10;
        }
        _memmove(pppppppuVar16,pcVar9,sVar10);
        *(undefined1 *)((long)pppppppuVar16 + sVar10) = 0;
        puVar11 = (undefined8 *)std::string::append((char *)&local_348);
        uStack_328 = puVar11[1];
        local_330 = (undefined8 *******)*puVar11;
        local_320 = puVar11[2];
        puVar11[1] = 0;
        puVar11[2] = 0;
        *puVar11 = 0;
        sVar10 = _strlen((char *)local_2f0);
        if (0x7ffffffffffffff6 < sVar10) {
                    /* WARNING: Subroutine does not return */
          FUN_100009bf0();
        }
        if (sVar10 < 0x17) {
          local_350 = CONCAT17((char)sVar10,(undefined7)local_350);
          pppppppuVar16 = &local_360;
        }
        else {
          uVar17 = (sVar10 & 0x7ffffffffffffff8) + 8;
          uVar1 = 0x19;
          if (uVar17 != 0x18) {
            uVar1 = uVar17;
          }
          pppppppuVar16 = operator_new(uVar1);
          local_350 = uVar1 | 0x8000000000000000;
          local_360 = pppppppuVar16;
          sStack_358 = sVar10;
        }
        _memcpy(pppppppuVar16,local_2f0,sVar10);
        *(undefined1 *)((long)pppppppuVar16 + sVar10) = 0;
        pppppppuVar16 = local_360;
        if (-1 < (long)local_350) {
          pppppppuVar16 = &local_360;
        }
        puVar11 = (undefined8 *)std::string::append((char *)&local_330,(ulong)pppppppuVar16);
      }
      else {
        pcVar9 = (char *)CStringManager::GetString(0x153);
        sVar10 = _strlen(pcVar9);
        if (0x7ffffffffffffff6 < sVar10) {
                    /* WARNING: Subroutine does not return */
          FUN_100009bf0();
        }
        if (sVar10 < 0x17) {
          local_338 = CONCAT17((char)sVar10,(undefined7)local_338);
          pppppppuVar16 = &local_348;
        }
        else {
          uVar17 = (sVar10 & 0x7ffffffffffffff8) + 8;
          uVar1 = 0x19;
          if (uVar17 != 0x18) {
            uVar1 = uVar17;
          }
          pppppppuVar16 = operator_new(uVar1);
          local_338 = uVar1 | 0x8000000000000000;
          local_348 = pppppppuVar16;
          sStack_340 = sVar10;
        }
        _memmove(pppppppuVar16,pcVar9,sVar10);
        *(undefined1 *)((long)pppppppuVar16 + sVar10) = 0;
        puVar11 = (undefined8 *)std::string::append((char *)&local_348);
        uStack_328 = puVar11[1];
        local_330 = (undefined8 *******)*puVar11;
        local_320 = puVar11[2];
        puVar11[1] = 0;
        puVar11[2] = 0;
        *puVar11 = 0;
        sVar10 = _strlen((char *)local_2f0);
        if (0x7ffffffffffffff6 < sVar10) {
                    /* WARNING: Subroutine does not return */
          FUN_100009bf0();
        }
        if (sVar10 < 0x17) {
          local_350 = CONCAT17((char)sVar10,(undefined7)local_350);
          pppppppuVar16 = &local_360;
        }
        else {
          uVar17 = (sVar10 & 0x7ffffffffffffff8) + 8;
          uVar1 = 0x19;
          if (uVar17 != 0x18) {
            uVar1 = uVar17;
          }
          pppppppuVar16 = operator_new(uVar1);
          local_350 = uVar1 | 0x8000000000000000;
          local_360 = pppppppuVar16;
          sStack_358 = sVar10;
        }
        _memcpy(pppppppuVar16,local_2f0,sVar10);
        *(undefined1 *)((long)pppppppuVar16 + sVar10) = 0;
        pppppppuVar16 = local_360;
        if (-1 < (long)local_350) {
          pppppppuVar16 = &local_360;
        }
        puVar11 = (undefined8 *)std::string::append((char *)&local_330,(ulong)pppppppuVar16);
      }
      pppppppcVar14 = (char *******)*puVar11;
      local_300 = (undefined7)puVar11[1];
      uStack_2f9 = (undefined1)*(undefined8 *)((long)puVar11 + 0xf);
      uStack_2f8 = (undefined7)((ulong)*(undefined8 *)((long)puVar11 + 0xf) >> 8);
      cVar5 = *(char *)((long)puVar11 + 0x17);
      puVar11[1] = 0;
      puVar11[2] = 0;
      *puVar11 = 0;
      if (cStack_301 < '\0') {
        operator_delete(local_318);
      }
      uStack_310 = local_300;
      uStack_309 = uStack_2f9;
      local_308 = uStack_2f8;
      local_318 = pppppppcVar14;
      cStack_301 = cVar5;
      if ((long)local_350 < 0) {
        operator_delete(local_360);
      }
      if (local_320 < 0) {
        operator_delete(local_330);
      }
      if ((long)local_338 < 0) {
        operator_delete(local_348);
      }
      pppppppcVar14 = local_318;
      if (-1 < cStack_301) {
        pppppppcVar14 = (char *******)&local_318;
      }
    }
    IGM::SetSWFAccPropText
              (*(IGM **)puVar6,*(character **)(this + 0x188),*(uint *)(this + 8),false,
               (char *)pppppppcVar14);
  }
  else {
    BaseMenu::SetSWFText
              ((BaseMenu *)(*(long *)puVar6 + 8),*(undefined8 *)(this + 0x188),"",0,0,0,in_x6,in_x7,
               pppppppuVar16);
  }
  iVar4 = *(int *)(*(long *)(lVar18 + 0x18) + 0x84);
  if (*(long *)(this + 0x218) != 0) {
    *(undefined1 *)(*(long *)(this + 0x218) + 0x103) = 0;
  }
  if (*(long *)(this + 0x210) != 0) {
    *(undefined1 *)(*(long *)(this + 0x210) + 0x103) = 0;
  }
  if (*(long *)(this + 0x208) != 0) {
    *(undefined1 *)(*(long *)(this + 0x208) + 0x103) = 0;
  }
  if (iVar4 == 1) {
    pcVar12 = *(character **)(this + 0x218);
  }
  else if (iVar4 == 3) {
    pcVar12 = *(character **)(this + 0x210);
  }
  else {
    pcVar12 = *(character **)(this + 0x208);
  }
  if (pcVar12 != (character *)0x0) {
    pcVar12[0x103] = (character)0x1;
    if (uVar15 == 0) {
      fVar19 = 1.0;
    }
    else {
      fVar19 = (float)uVar2 / (float)uVar15;
    }
    RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar6 + 0x28),pcVar12,
                        0x32 - (int)(fVar19 * 50.0 + 0.5),false);
  }
  IGM::SetSWFAccPropText
            (*(IGM **)puVar6,*(character **)(this + 0x1a0),*(uint *)(this + 0x10),true,(char *)0x0);
  IGM::SetSWFAccPropText
            (*(IGM **)puVar6,*(character **)(this + 0x1b0),*(uint *)(this + 0x18),true,(char *)0x0);
  if ((this[0x2c0] == (ChrBasePage)0x1) && (*(character **)(this + 0x1c0) != (character *)0x0)) {
    IGM::SetSWFAccPropText
              (*(IGM **)puVar6,*(character **)(this + 0x1c0),*(uint *)(this + 0x20),true,(char *)0x0
              );
  }
  IGM::SetSWFAccPropText
            (*(IGM **)puVar6,*(character **)(this + 0x1d0),*(uint *)(this + 0x14),true,(char *)0x0);
  IGM::SetSWFAccPropText
            (*(IGM **)puVar6,*(character **)(this + 0x1e0),*(uint *)(this + 0x1c),true,(char *)0x0);
  uVar15 = (uint)((*(float *)(*(long *)(lVar18 + 0x18) + 0x50) + 1.0) * 100.0 + 0.5);
  uVar2 = uVar15 | 0x80000000;
  if (uVar15 < 0x65) {
    uVar2 = uVar15;
  }
  IGM::SetSWFAccPropText(*(IGM **)puVar6,*(character **)(this + 0x1f0),uVar2,true,(char *)0x0);
  plVar13 = *(long **)(this + 0x220);
  if (plVar13 != (long *)0x0) {
    uVar17 = (ulong)*(uint *)(lVar18 + 0x6f0);
    if (*(uint *)(lVar18 + 0x6f0) == 0) {
      *(undefined1 *)((long)plVar13 + 0x103) = 0;
    }
    else {
      iVar4 = *(int *)(lVar18 + 0x6dc);
      *(undefined1 *)((long)plVar13 + 0x103) = 1;
      (**(code **)(*plVar13 + 0x2a0))(plVar13,iVar4 == 0);
      uVar8 = RenderFX::Find(*(RenderFX **)(*(long *)puVar6 + 0x28),"leveltext",
                             *(character **)(this + 0x220));
      _sprintf(acStack_170,"%d");
      BaseMenu::SetSWFText
                ((BaseMenu *)(*(long *)puVar6 + 8),uVar8,acStack_170,0,0,0,in_x6,in_x7,uVar17);
    }
  }
  if (cStack_301 < '\0') {
    operator_delete(local_318);
  }
LAB_1001a016c:
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_70) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}



// ==== _InitText @ 10019f080 ====

/* ChrBasePage::_InitText() */

void __thiscall ChrBasePage::_InitText(ChrBasePage *this)

{
  undefined *puVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  undefined8 *puVar10;
  long lVar11;
  long lVar12;
  
  uVar2 = CStringManager::GetString(0x18c);
  uVar3 = CStringManager::GetString(0x5c1);
  uVar4 = CStringManager::GetString(0x18d);
  uVar5 = CStringManager::GetString(0x5c2);
  uVar6 = CStringManager::GetString(0x18e);
  uVar7 = CStringManager::GetString(0x5c3);
  uVar8 = CStringManager::GetString(399);
  uVar9 = CStringManager::GetString(0x5c4);
  puVar10 = *(undefined8 **)(this + 0x2b8);
  if (puVar10 == (undefined8 *)0x0) {
    puVar10 = operator_new__(0xd8);
    *(undefined8 **)(this + 0x2b8) = puVar10;
  }
  *puVar10 = "";
  puVar10[1] = "";
  puVar10[2] = uVar2;
  puVar10[3] = uVar3;
  puVar10[4] = uVar4;
  puVar10[5] = uVar5;
  puVar10[6] = uVar6;
  puVar10[7] = uVar7;
  puVar10[8] = uVar8;
  puVar10[9] = uVar9;
  puVar1 = PTR_s_instance_100f7db78;
  lVar11 = *(long *)PTR_s_instance_100f7db78;
  uVar3 = *(undefined8 *)(this + 0x198);
  uVar2 = CStringManager::GetString(0x158);
  BaseMenu::SetSWFText((BaseMenu *)(lVar11 + 8),uVar3,uVar2,0,0,0);
  lVar11 = *(long *)puVar1;
  uVar3 = *(undefined8 *)(this + 0x1a8);
  uVar2 = CStringManager::GetString(0x159);
  BaseMenu::SetSWFText((BaseMenu *)(lVar11 + 8),uVar3,uVar2,0,0,0);
  if ((this[0x2c0] == (ChrBasePage)0x1) && (lVar11 = *(long *)(this + 0x1b8), lVar11 != 0)) {
    lVar12 = *(long *)puVar1;
    uVar2 = CStringManager::GetString(0x73);
    BaseMenu::SetSWFText((BaseMenu *)(lVar12 + 8),lVar11,uVar2,0,0,0);
  }
  lVar11 = *(long *)puVar1;
  uVar3 = *(undefined8 *)(this + 0x1c8);
  uVar2 = CStringManager::GetString(0x15a);
  BaseMenu::SetSWFText((BaseMenu *)(lVar11 + 8),uVar3,uVar2,0,0,0);
  lVar11 = *(long *)puVar1;
  uVar3 = *(undefined8 *)(this + 0x1d8);
  uVar2 = CStringManager::GetString(0x15b);
  BaseMenu::SetSWFText((BaseMenu *)(lVar11 + 8),uVar3,uVar2,0,0,0);
  lVar11 = *(long *)puVar1;
  uVar3 = *(undefined8 *)(this + 0x1e8);
  uVar2 = CStringManager::GetString(0x67e);
  BaseMenu::SetSWFText((BaseMenu *)(lVar11 + 8),uVar3,uVar2,0,0,0);
  return;
}



// ==== GetBlockValue @ 10011d8dc ====

/* WARNING: Type propagation algorithm not settling */
/* Item::GetBlockValue() */

int __thiscall Item::GetBlockValue(Item *this)

{
  int iVar1;
  CTableCache *pCVar2;
  long lVar3;
  undefined1 auStack_2a0 [4];
  int local_29c;
  int iStack_298;
  int local_230;
  int local_22c [52];
  int local_15c;
  void *local_118;
  char local_101;
  void *local_f0;
  char local_d9;
  void *local_b0;
  char local_99;
  void *local_88;
  char local_71;
  void *local_70;
  void *local_68;
  
  pCVar2 = DatabaseMgr::GetTable<ItemPrototype>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
  iVar1 = (**(code **)(*(long *)pCVar2 + 0x18))(pCVar2,*(undefined4 *)(this + 0x24),&_s_itemProto);
  if (iVar1 == 0) {
    return 0;
  }
  FUN_100054800(auStack_2a0,&_s_itemProto);
  if (iStack_298 != 5 || local_29c != 4) {
    local_15c = 0;
  }
  if (local_230 == 0x15) {
    lVar3 = 0;
  }
  else if (local_22c[1] == 0x15) {
    lVar3 = 8;
  }
  else if (local_22c[3] == 0x15) {
    lVar3 = 0x10;
  }
  else if (local_22c[5] == 0x15) {
    lVar3 = 0x18;
  }
  else if (local_22c[7] == 0x15) {
    lVar3 = 0x20;
  }
  else if (local_22c[9] == 0x15) {
    lVar3 = 0x28;
  }
  else if (local_22c[0xb] == 0x15) {
    lVar3 = 0x30;
  }
  else if (local_22c[0xd] == 0x15) {
    lVar3 = 0x38;
  }
  else {
    iVar1 = local_15c;
    if (local_22c[0xf] != 0x15) goto LAB_10011da10;
    lVar3 = 0x40;
  }
  iVar1 = *(int *)((long)local_22c + lVar3) + local_15c;
LAB_10011da10:
  if (local_70 != (void *)0x0) {
    local_68 = local_70;
    operator_delete(local_70);
  }
  if (local_71 < '\0') {
    operator_delete(local_88);
  }
  if (local_99 < '\0') {
    operator_delete(local_b0);
  }
  if (local_d9 < '\0') {
    operator_delete(local_f0);
  }
  if (local_101 < '\0') {
    operator_delete(local_118);
  }
  return iVar1;
}




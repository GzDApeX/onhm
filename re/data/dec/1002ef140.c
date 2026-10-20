// ==== _InitList @ 1002ef140 ====

/* DlgSummon::_InitList() */

bool __thiscall DlgSummon::_InitList(DlgSummon *this)

{
  void *pvVar1;
  bool bVar2;
  long lVar3;
  ButtonUnit *pBVar4;
  undefined8 *puVar5;
  DlgSummon *pDVar6;
  DlgSummon *pDVar7;
  DlgSummon *pDVar8;
  long *plVar9;
  ulong uVar10;
  DlgSummon *pDVar11;
  long lVar12;
  void *pvVar13;
  DlgSummon *pDVar14;
  DlgSummon *pDVar15;
  ulong uVar16;
  long *plVar17;
  long *plVar18;
  DlgSummon *pDVar19;
  undefined4 uVar20;
  long lVar21;
  undefined4 uVar22;
  character *pcVar23;
  undefined8 *puVar24;
  long lVar25;
  ulong local_c0;
  ulong local_b8;
  ulong local_a0;
  undefined8 *local_90;
  undefined8 *puStack_88;
  DlgSummon *local_80;
  undefined8 **local_78;
  DlgSummon *local_70;
  undefined8 *local_68;
  
  lVar3 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  lVar3 = *(long *)(lVar3 + 0x8918);
  *(undefined8 *)(this + 0x2a8) = *(undefined8 *)(this + 0x2a0);
  pDVar19 = this + 0x290;
  local_80 = pDVar19;
  FUN_10000b79c(&local_80,*(undefined8 *)(this + 0x290));
  *(DlgSummon **)(this + 0x288) = pDVar19;
  *(undefined8 *)(this + 0x298) = 0;
  *(undefined8 *)(this + 0x290) = 0;
  *(undefined4 *)(this + 0x2b8) = 0;
  if (lVar3 == 0) goto LAB_1002efd58;
  plVar17 = *(long **)(lVar3 + 0x30);
  if (plVar17 != (long *)(lVar3 + 0x38)) {
    uVar10 = 0;
LAB_1002ef1f4:
    uVar16 = uVar10;
    if (*(char *)((long)plVar17 + 0x6d) != '\0') {
      *(int *)(this + 0x2b8) = *(int *)(this + 0x2b8) + 1;
    }
    puVar24 = (undefined8 *)plVar17[4];
    pcVar23 = *(character **)(this + uVar16 * 8 + 0x270);
    pBVar4 = (ButtonUnit *)ButtonUnitGroup::GetButton((ButtonUnitGroup *)(this + 0x230),pcVar23);
    ButtonUnit::SetVisable(pBVar4,true);
    pDVar11 = *(DlgSummon **)pDVar19;
    for (pDVar15 = pDVar11; pDVar15 != (DlgSummon *)0x0; pDVar15 = *(DlgSummon **)pDVar15) {
      while (*(character **)(pDVar15 + 0x20) <= pcVar23) {
        if (pcVar23 <= *(character **)(pDVar15 + 0x20)) {
          if (pDVar15 != pDVar19) goto LAB_1002ef354;
          goto LAB_1002ef274;
        }
        pDVar15 = *(DlgSummon **)(pDVar15 + 8);
        if (pDVar15 == (DlgSummon *)0x0) goto LAB_1002ef274;
      }
    }
LAB_1002ef274:
    lVar25 = *(long *)(this + 0x2a0);
    if (lVar25 != *(long *)(this + 0x2a8)) {
      lVar21 = 0;
      do {
        pDVar15 = pDVar19;
        if (*(undefined8 **)(lVar25 + lVar21) == puVar24) goto joined_r0x0001002ef464;
        lVar21 = lVar21 + 0x10;
      } while (lVar25 + lVar21 != *(long *)(this + 0x2a8));
    }
    pDVar15 = pDVar19;
    if ((*(char *)((long)plVar17 + 0x6d) == '\0') ||
       (pDVar14 = pDVar19, pDVar6 = pDVar11, *(char *)((long)plVar17 + 0x6b) == '\0')) {
      uVar20 = 2;
    }
    else {
      while (pDVar7 = pDVar14, pDVar6 != (DlgSummon *)0x0) {
        while (pDVar14 = pDVar6, *(character **)(pDVar14 + 0x20) <= pcVar23) {
          if (pcVar23 <= *(character **)(pDVar14 + 0x20)) {
            uVar20 = 0;
            goto joined_r0x0001002ef38c;
          }
          pDVar6 = *(DlgSummon **)(pDVar14 + 8);
          if (*(DlgSummon **)(pDVar14 + 8) == (DlgSummon *)0x0) {
            pDVar7 = pDVar14 + 8;
            goto LAB_1002ef2f8;
          }
        }
        pDVar6 = *(DlgSummon **)pDVar14;
      }
LAB_1002ef2f8:
      puVar5 = operator_new(0x38);
      puVar5[4] = pcVar23;
      puVar5[5] = 0;
      *(undefined4 *)(puVar5 + 6) = 0;
      *puVar5 = 0;
      puVar5[1] = 0;
      puVar5[2] = pDVar14;
      *(undefined8 **)pDVar7 = puVar5;
      if (**(long **)(this + 0x288) != 0) {
        *(long *)(this + 0x288) = **(long **)(this + 0x288);
      }
      FUN_10000b484(*(undefined8 *)(this + 0x290),puVar5);
      uVar20 = 0;
      *(long *)(this + 0x298) = *(long *)(this + 0x298) + 1;
      pDVar11 = *(DlgSummon **)(this + 0x290);
    }
joined_r0x0001002ef38c:
    do {
      pDVar14 = pDVar15;
      if (pDVar11 == (DlgSummon *)0x0) goto LAB_1002ef3c4;
      while (pDVar6 = pDVar11, pDVar15 = pDVar6, *(character **)(pDVar6 + 0x20) <= pcVar23) {
        if (pcVar23 <= *(character **)(pDVar6 + 0x20)) goto LAB_1002ef410;
        pDVar11 = *(DlgSummon **)(pDVar6 + 8);
        if (*(DlgSummon **)(pDVar6 + 8) == (DlgSummon *)0x0) {
          pDVar14 = pDVar6 + 8;
          goto LAB_1002ef3c4;
        }
      }
      pDVar11 = *(DlgSummon **)pDVar6;
    } while( true );
  }
  uVar10 = 0;
LAB_1002efd1c:
  uVar16 = uVar10 & 0xffffffff;
  pDVar19 = this + (uVar10 & 0xffffffff) * 8 + 0x270;
  do {
    uVar16 = uVar16 + 1;
    pBVar4 = (ButtonUnit *)
             ButtonUnitGroup::GetButton((ButtonUnitGroup *)(this + 0x230),*(character **)pDVar19);
    ButtonUnit::SetVisable(pBVar4,false);
    pDVar19 = pDVar19 + 8;
  } while ((int)uVar16 != 3);
  goto LAB_1002efd4c;
  while (pDVar11 = *(DlgSummon **)pDVar15, pDVar14 = pDVar15,
        *(DlgSummon **)pDVar15 != (DlgSummon *)0x0) {
LAB_1002ef354:
    pDVar15 = pDVar11;
    if (*(character **)(pDVar15 + 0x20) <= pcVar23) {
      pDVar11 = pDVar15;
      if (pcVar23 <= *(character **)(pDVar15 + 0x20)) goto LAB_1002ef82c;
      pDVar11 = *(DlgSummon **)(pDVar15 + 8);
      if (*(DlgSummon **)(pDVar15 + 8) == (DlgSummon *)0x0) {
        pDVar14 = pDVar15 + 8;
        break;
      }
      goto LAB_1002ef354;
    }
  }
  pDVar11 = operator_new(0x38);
  *(character **)(pDVar11 + 0x20) = pcVar23;
  *(undefined8 **)(pDVar11 + 0x28) = (undefined8 *)0x0;
  *(undefined4 *)(pDVar11 + 0x30) = 0;
  *(undefined8 **)pDVar11 = (undefined8 *)0x0;
  *(undefined8 **)(pDVar11 + 8) = (undefined8 *)0x0;
  *(DlgSummon **)(pDVar11 + 0x10) = pDVar15;
  *(DlgSummon **)pDVar14 = pDVar11;
  if (**(long **)(this + 0x288) != 0) {
    *(long *)(this + 0x288) = **(long **)(this + 0x288);
  }
  FUN_10000b484(*(undefined8 *)(this + 0x290),pDVar11);
  *(long *)(this + 0x298) = *(long *)(this + 0x298) + 1;
LAB_1002ef82c:
  puStack_88 = *(undefined8 **)(pDVar11 + 0x30);
  local_90 = *(undefined8 **)(pDVar11 + 0x28);
  if (local_90 != puVar24 && local_90 != (undefined8 *)0x0) {
    local_68 = *(undefined8 **)(this + 0x2a8);
    local_80 = (DlgSummon *)&local_68;
    local_78 = &local_90;
    local_70 = this + 0x2a0;
    if (local_68 < *(undefined8 **)(this + 0x2b0)) {
      puVar5 = *(undefined8 **)(pDVar11 + 0x28);
      local_68[1] = *(undefined8 **)(pDVar11 + 0x30);
      *local_68 = puVar5;
      puVar5 = local_68 + 2;
    }
    else {
      FUN_10012d5f0(&local_80);
      puVar5 = local_68;
    }
    *(undefined8 **)(this + 0x2a8) = puVar5;
    pDVar11 = *(DlgSummon **)(this + 0x288);
    pDVar15 = pDVar11;
joined_r0x0001002efa3c:
    if (pDVar15 != pDVar19) {
      if (*(undefined8 **)(pDVar15 + 0x28) != puVar24) goto code_r0x0001002efa60;
      pDVar6 = *(DlgSummon **)pDVar19;
      pDVar14 = pDVar19;
      while (pDVar7 = pDVar14, pDVar6 != (DlgSummon *)0x0) {
        while (pDVar8 = pDVar6, pDVar14 = pDVar8, *(character **)(pDVar8 + 0x20) <= pcVar23) {
          if (pcVar23 <= *(character **)(pDVar8 + 0x20)) goto LAB_1002efc68;
          pDVar6 = *(DlgSummon **)(pDVar8 + 8);
          if (*(DlgSummon **)(pDVar8 + 8) == (DlgSummon *)0x0) {
            pDVar7 = pDVar8 + 8;
            goto LAB_1002efc20;
          }
        }
        pDVar6 = *(DlgSummon **)pDVar8;
      }
LAB_1002efc20:
      pDVar8 = operator_new(0x38);
      *(character **)(pDVar8 + 0x20) = pcVar23;
      *(undefined8 **)(pDVar8 + 0x28) = (undefined8 *)0x0;
      *(undefined4 *)(pDVar8 + 0x30) = 0;
      *(undefined8 **)pDVar8 = (undefined8 *)0x0;
      *(undefined8 **)(pDVar8 + 8) = (undefined8 *)0x0;
      *(DlgSummon **)(pDVar8 + 0x10) = pDVar14;
      *(DlgSummon **)pDVar7 = pDVar8;
      puVar24 = *(undefined8 **)pDVar11;
      if (puVar24 != (undefined8 *)0x0) {
        *(undefined8 **)(this + 0x288) = puVar24;
      }
      FUN_10000b484(*(undefined8 *)(this + 0x290),pDVar8);
      *(long *)(this + 0x298) = *(long *)(this + 0x298) + 1;
LAB_1002efc68:
      puVar24 = *(undefined8 **)(pDVar15 + 0x28);
      *(undefined4 *)(pDVar8 + 0x30) = *(undefined4 *)(pDVar15 + 0x30);
      *(undefined8 **)(pDVar8 + 0x28) = puVar24;
    }
    goto LAB_1002efc7c;
  }
  pDVar11 = *(DlgSummon **)pDVar19;
  pDVar15 = pDVar19;
  while (pDVar14 = pDVar15, pDVar11 != (DlgSummon *)0x0) {
    while (pDVar6 = pDVar11, pDVar15 = pDVar6, *(character **)(pDVar6 + 0x20) <= pcVar23) {
      if (pcVar23 <= *(character **)(pDVar6 + 0x20)) goto LAB_1002ef8d4;
      pDVar11 = *(DlgSummon **)(pDVar6 + 8);
      if (*(DlgSummon **)(pDVar6 + 8) == (DlgSummon *)0x0) {
        pDVar14 = pDVar6 + 8;
        goto LAB_1002ef888;
      }
    }
    pDVar11 = *(DlgSummon **)pDVar6;
  }
LAB_1002ef888:
  pDVar6 = operator_new(0x38);
  *(character **)(pDVar6 + 0x20) = pcVar23;
  *(undefined8 **)(pDVar6 + 0x28) = (undefined8 *)0x0;
  *(undefined4 *)(pDVar6 + 0x30) = 0;
  *(undefined8 **)pDVar6 = (undefined8 *)0x0;
  *(undefined8 **)(pDVar6 + 8) = (undefined8 *)0x0;
  *(DlgSummon **)(pDVar6 + 0x10) = pDVar15;
  *(DlgSummon **)pDVar14 = pDVar6;
  if (**(long **)(this + 0x288) != 0) {
    *(long *)(this + 0x288) = **(long **)(this + 0x288);
  }
  FUN_10000b484(*(undefined8 *)(this + 0x290),pDVar6);
  *(long *)(this + 0x298) = *(long *)(this + 0x298) + 1;
LAB_1002ef8d4:
  *(undefined8 **)(pDVar6 + 0x28) = puVar24;
  pDVar15 = pDVar19;
  if ((*(char *)((long)plVar17 + 0x6d) == '\0') || (*(char *)((long)plVar17 + 0x6b) == '\0')) {
    pDVar11 = *(DlgSummon **)pDVar19;
    while (pDVar14 = pDVar15, pDVar11 != (DlgSummon *)0x0) {
      while (pDVar15 = pDVar11, *(character **)(pDVar15 + 0x20) <= pcVar23) {
        if (pcVar23 <= *(character **)(pDVar15 + 0x20)) {
          uVar20 = 2;
          goto LAB_1002efb24;
        }
        pDVar11 = *(DlgSummon **)(pDVar15 + 8);
        if (*(DlgSummon **)(pDVar15 + 8) == (DlgSummon *)0x0) {
          pDVar14 = pDVar15 + 8;
          goto LAB_1002efad4;
        }
      }
      pDVar11 = *(DlgSummon **)pDVar15;
    }
LAB_1002efad4:
    pDVar11 = operator_new(0x38);
    *(character **)(pDVar11 + 0x20) = pcVar23;
    *(undefined8 **)(pDVar11 + 0x28) = (undefined8 *)0x0;
    *(undefined4 *)(pDVar11 + 0x30) = 0;
    *(undefined8 **)pDVar11 = (undefined8 *)0x0;
    *(undefined8 **)(pDVar11 + 8) = (undefined8 *)0x0;
    *(DlgSummon **)(pDVar11 + 0x10) = pDVar15;
    *(DlgSummon **)pDVar14 = pDVar11;
    lVar25 = **(long **)(this + 0x288);
    uVar22 = 2;
    uVar20 = 2;
    pDVar15 = pDVar11;
joined_r0x0001002efb00:
    if (lVar25 != 0) {
      *(long *)(this + 0x288) = lVar25;
      uVar20 = uVar22;
    }
    FUN_10000b484(*(undefined8 *)(this + 0x290),pDVar15);
    *(long *)(this + 0x298) = *(long *)(this + 0x298) + 1;
LAB_1002efb24:
    *(undefined4 *)(pDVar15 + 0x30) = uVar20;
  }
  else {
    pDVar14 = *(DlgSummon **)pDVar19;
    pDVar11 = pDVar19;
    while (pDVar6 = pDVar11, pDVar14 != (DlgSummon *)0x0) {
      while (pDVar7 = pDVar14, pDVar11 = pDVar7, *(character **)(pDVar7 + 0x20) <= pcVar23) {
        if (pcVar23 <= *(character **)(pDVar7 + 0x20)) goto LAB_1002ef978;
        pDVar14 = *(DlgSummon **)(pDVar7 + 8);
        if (*(DlgSummon **)(pDVar7 + 8) == (DlgSummon *)0x0) {
          pDVar6 = pDVar7 + 8;
          goto LAB_1002ef92c;
        }
      }
      pDVar14 = *(DlgSummon **)pDVar7;
    }
LAB_1002ef92c:
    pDVar7 = operator_new(0x38);
    *(character **)(pDVar7 + 0x20) = pcVar23;
    *(undefined8 **)(pDVar7 + 0x28) = (undefined8 *)0x0;
    *(undefined4 *)(pDVar7 + 0x30) = 0;
    *(undefined8 **)pDVar7 = (undefined8 *)0x0;
    *(undefined8 **)(pDVar7 + 8) = (undefined8 *)0x0;
    *(DlgSummon **)(pDVar7 + 0x10) = pDVar11;
    *(DlgSummon **)pDVar6 = pDVar7;
    if (**(long **)(this + 0x288) != 0) {
      *(long *)(this + 0x288) = **(long **)(this + 0x288);
    }
    FUN_10000b484(*(undefined8 *)(this + 0x290),pDVar7);
    *(long *)(this + 0x298) = *(long *)(this + 0x298) + 1;
LAB_1002ef978:
    if (*(int *)(pDVar7 + 0x30) != 1) {
      pDVar11 = *(DlgSummon **)pDVar19;
      while (pDVar14 = pDVar15, pDVar11 != (DlgSummon *)0x0) {
        while (pDVar15 = pDVar11, *(character **)(pDVar15 + 0x20) <= pcVar23) {
          if (pcVar23 <= *(character **)(pDVar15 + 0x20)) {
            uVar20 = 0;
            goto LAB_1002efb24;
          }
          pDVar11 = *(DlgSummon **)(pDVar15 + 8);
          if (*(DlgSummon **)(pDVar15 + 8) == (DlgSummon *)0x0) {
            pDVar14 = pDVar15 + 8;
            goto LAB_1002ef9c8;
          }
        }
        pDVar11 = *(DlgSummon **)pDVar15;
      }
LAB_1002ef9c8:
      pDVar11 = operator_new(0x38);
      uVar22 = 0;
      uVar20 = 0;
      *(character **)(pDVar11 + 0x20) = pcVar23;
      *(undefined8 **)(pDVar11 + 0x28) = (undefined8 *)0x0;
      *(undefined4 *)(pDVar11 + 0x30) = 0;
      *(undefined8 **)pDVar11 = (undefined8 *)0x0;
      *(undefined8 **)(pDVar11 + 8) = (undefined8 *)0x0;
      *(DlgSummon **)(pDVar11 + 0x10) = pDVar15;
      *(DlgSummon **)pDVar14 = pDVar11;
      lVar25 = **(long **)(this + 0x288);
      pDVar15 = pDVar11;
      goto joined_r0x0001002efb00;
    }
  }
  pDVar11 = *(DlgSummon **)pDVar19;
  pDVar15 = pDVar19;
  while (pDVar14 = pDVar15, pDVar11 != (DlgSummon *)0x0) {
    while (pDVar6 = pDVar11, pDVar15 = pDVar6, *(character **)(pDVar6 + 0x20) <= pcVar23) {
      if (pcVar23 <= *(character **)(pDVar6 + 0x20)) goto LAB_1002efbb8;
      pDVar11 = *(DlgSummon **)(pDVar6 + 8);
      if (*(DlgSummon **)(pDVar6 + 8) == (DlgSummon *)0x0) {
        pDVar14 = pDVar6 + 8;
        goto LAB_1002efb6c;
      }
    }
    pDVar11 = *(DlgSummon **)pDVar6;
  }
LAB_1002efb6c:
  pDVar6 = operator_new(0x38);
  *(character **)(pDVar6 + 0x20) = pcVar23;
  *(undefined8 **)(pDVar6 + 0x28) = (undefined8 *)0x0;
  *(undefined4 *)(pDVar6 + 0x30) = 0;
  *(undefined8 **)pDVar6 = (undefined8 *)0x0;
  *(undefined8 **)(pDVar6 + 8) = (undefined8 *)0x0;
  *(DlgSummon **)(pDVar6 + 0x10) = pDVar15;
  *(DlgSummon **)pDVar14 = pDVar6;
  if (**(long **)(this + 0x288) != 0) {
    *(long *)(this + 0x288) = **(long **)(this + 0x288);
  }
  FUN_10000b484(*(undefined8 *)(this + 0x290),pDVar6);
  *(long *)(this + 0x298) = *(long *)(this + 0x298) + 1;
LAB_1002efbb8:
  ButtonUnit::EnableButton(pBVar4,*(int *)(pDVar6 + 0x30) == 0);
LAB_1002efc7c:
  plVar9 = plVar17 + 9;
  if (*(char *)((long)plVar17 + 0x5f) < '\0') {
    plVar9 = (long *)*plVar9;
  }
  uVar10 = local_c0 & 0xffffffff00000000 | (ulong)DAT_100fed460;
  local_c0 = uVar10;
  goto LAB_1002efca8;
code_r0x0001002efa60:
  pDVar14 = *(DlgSummon **)(pDVar15 + 8);
  pDVar6 = pDVar15;
  if (*(DlgSummon **)(pDVar15 + 8) == (DlgSummon *)0x0) {
    do {
      pDVar15 = *(DlgSummon **)(pDVar6 + 0x10);
      bVar2 = pDVar6 != *(DlgSummon **)pDVar15;
      pDVar6 = pDVar15;
    } while (bVar2);
  }
  else {
    do {
      pDVar15 = pDVar14;
      pDVar14 = *(DlgSummon **)pDVar15;
    } while (*(DlgSummon **)pDVar15 != (DlgSummon *)0x0);
  }
  goto joined_r0x0001002efa3c;
joined_r0x0001002ef464:
  while (pDVar14 = pDVar15, pDVar11 != (DlgSummon *)0x0) {
    while (pDVar6 = pDVar11, pDVar15 = pDVar6, *(character **)(pDVar6 + 0x20) <= pcVar23) {
      if (pcVar23 <= *(character **)(pDVar6 + 0x20)) goto LAB_1002ef4e8;
      pDVar11 = *(DlgSummon **)(pDVar6 + 8);
      if (*(DlgSummon **)(pDVar6 + 8) == (DlgSummon *)0x0) {
        pDVar14 = pDVar6 + 8;
        goto LAB_1002ef49c;
      }
    }
    pDVar11 = *(DlgSummon **)pDVar6;
  }
LAB_1002ef49c:
  pDVar6 = operator_new(0x38);
  *(character **)(pDVar6 + 0x20) = pcVar23;
  *(undefined8 **)(pDVar6 + 0x28) = (undefined8 *)0x0;
  *(undefined4 *)(pDVar6 + 0x30) = 0;
  *(undefined8 **)pDVar6 = (undefined8 *)0x0;
  *(undefined8 **)(pDVar6 + 8) = (undefined8 *)0x0;
  *(DlgSummon **)(pDVar6 + 0x10) = pDVar15;
  *(DlgSummon **)pDVar14 = pDVar6;
  if (**(long **)(this + 0x288) != 0) {
    *(long *)(this + 0x288) = **(long **)(this + 0x288);
  }
  FUN_10000b484(*(undefined8 *)(this + 0x290),pDVar6);
  *(long *)(this + 0x298) = *(long *)(this + 0x298) + 1;
LAB_1002ef4e8:
  puVar24 = *(undefined8 **)(lVar25 + lVar21);
  *(undefined4 *)(pDVar6 + 0x30) = *(undefined4 *)((undefined8 *)(lVar25 + lVar21) + 1);
  *(undefined8 **)(pDVar6 + 0x28) = puVar24;
  if ((*(char *)((long)plVar17 + 0x6d) == '\0') || (*(char *)((long)plVar17 + 0x6b) == '\0')) {
    pDVar11 = *(DlgSummon **)pDVar19;
    pDVar15 = pDVar19;
    while (pDVar14 = pDVar15, pDVar11 != (DlgSummon *)0x0) {
      while (pDVar14 = pDVar11, *(character **)(pDVar14 + 0x20) <= pcVar23) {
        if (pcVar23 <= *(character **)(pDVar14 + 0x20)) {
          uVar20 = 2;
          goto LAB_1002ef6bc;
        }
        pDVar11 = *(DlgSummon **)(pDVar14 + 8);
        if (*(DlgSummon **)(pDVar14 + 8) == (DlgSummon *)0x0) {
          pDVar15 = pDVar14 + 8;
          goto LAB_1002ef66c;
        }
      }
      pDVar15 = pDVar14;
      pDVar11 = *(DlgSummon **)pDVar14;
    }
LAB_1002ef66c:
    pDVar11 = operator_new(0x38);
    *(character **)(pDVar11 + 0x20) = pcVar23;
    *(undefined8 **)(pDVar11 + 0x28) = (undefined8 *)0x0;
    *(undefined4 *)(pDVar11 + 0x30) = 0;
    *(undefined8 **)pDVar11 = (undefined8 *)0x0;
    *(undefined8 **)(pDVar11 + 8) = (undefined8 *)0x0;
    *(DlgSummon **)(pDVar11 + 0x10) = pDVar14;
    *(DlgSummon **)pDVar15 = pDVar11;
    lVar12 = **(long **)(this + 0x288);
    uVar22 = 2;
    uVar20 = 2;
    pDVar14 = pDVar11;
joined_r0x0001002ef698:
    if (lVar12 != 0) {
      *(long *)(this + 0x288) = lVar12;
      uVar20 = uVar22;
    }
    FUN_10000b484(*(undefined8 *)(this + 0x290),pDVar14);
    *(long *)(this + 0x298) = *(long *)(this + 0x298) + 1;
LAB_1002ef6bc:
    *(undefined4 *)(pDVar14 + 0x30) = uVar20;
  }
  else {
    pDVar11 = *(DlgSummon **)pDVar19;
    pDVar15 = pDVar19;
    while (pDVar14 = pDVar15, pDVar11 != (DlgSummon *)0x0) {
      while (pDVar6 = pDVar11, pDVar15 = pDVar6, *(character **)(pDVar6 + 0x20) <= pcVar23) {
        if (pcVar23 <= *(character **)(pDVar6 + 0x20)) goto LAB_1002ef59c;
        pDVar11 = *(DlgSummon **)(pDVar6 + 8);
        if (*(DlgSummon **)(pDVar6 + 8) == (DlgSummon *)0x0) {
          pDVar14 = pDVar6 + 8;
          goto LAB_1002ef550;
        }
      }
      pDVar11 = *(DlgSummon **)pDVar6;
    }
LAB_1002ef550:
    pDVar6 = operator_new(0x38);
    *(character **)(pDVar6 + 0x20) = pcVar23;
    *(undefined8 **)(pDVar6 + 0x28) = (undefined8 *)0x0;
    *(undefined4 *)(pDVar6 + 0x30) = 0;
    *(undefined8 **)pDVar6 = (undefined8 *)0x0;
    *(undefined8 **)(pDVar6 + 8) = (undefined8 *)0x0;
    *(DlgSummon **)(pDVar6 + 0x10) = pDVar15;
    *(DlgSummon **)pDVar14 = pDVar6;
    if (**(long **)(this + 0x288) != 0) {
      *(long *)(this + 0x288) = **(long **)(this + 0x288);
    }
    FUN_10000b484(*(undefined8 *)(this + 0x290),pDVar6);
    *(long *)(this + 0x298) = *(long *)(this + 0x298) + 1;
LAB_1002ef59c:
    if (*(int *)(pDVar6 + 0x30) != 1) {
      pDVar15 = *(DlgSummon **)pDVar19;
      pDVar14 = pDVar19;
      while (pDVar11 = pDVar14, pDVar15 != (DlgSummon *)0x0) {
        while (pDVar14 = pDVar15, *(character **)(pDVar14 + 0x20) <= pcVar23) {
          if (pcVar23 <= *(character **)(pDVar14 + 0x20)) {
            uVar20 = 0;
            goto LAB_1002ef6bc;
          }
          pDVar15 = *(DlgSummon **)(pDVar14 + 8);
          if (*(DlgSummon **)(pDVar14 + 8) == (DlgSummon *)0x0) {
            pDVar11 = pDVar14 + 8;
            goto LAB_1002ef5f0;
          }
        }
        pDVar15 = *(DlgSummon **)pDVar14;
      }
LAB_1002ef5f0:
      pDVar15 = operator_new(0x38);
      uVar22 = 0;
      uVar20 = 0;
      *(character **)(pDVar15 + 0x20) = pcVar23;
      *(undefined8 **)(pDVar15 + 0x28) = (undefined8 *)0x0;
      *(undefined4 *)(pDVar15 + 0x30) = 0;
      *(undefined8 **)pDVar15 = (undefined8 *)0x0;
      *(undefined8 **)(pDVar15 + 8) = (undefined8 *)0x0;
      *(DlgSummon **)(pDVar15 + 0x10) = pDVar14;
      *(DlgSummon **)pDVar11 = pDVar15;
      lVar12 = **(long **)(this + 0x288);
      pDVar14 = pDVar15;
      goto joined_r0x0001002ef698;
    }
  }
  pDVar11 = *(DlgSummon **)pDVar19;
  pDVar15 = pDVar19;
  while (pDVar14 = pDVar15, pDVar11 != (DlgSummon *)0x0) {
    while (pDVar6 = pDVar11, pDVar15 = pDVar6, *(character **)(pDVar6 + 0x20) <= pcVar23) {
      if (pcVar23 <= *(character **)(pDVar6 + 0x20)) goto LAB_1002ef750;
      pDVar11 = *(DlgSummon **)(pDVar6 + 8);
      if (*(DlgSummon **)(pDVar6 + 8) == (DlgSummon *)0x0) {
        pDVar14 = pDVar6 + 8;
        goto LAB_1002ef704;
      }
    }
    pDVar11 = *(DlgSummon **)pDVar6;
  }
LAB_1002ef704:
  pDVar6 = operator_new(0x38);
  *(character **)(pDVar6 + 0x20) = pcVar23;
  *(undefined8 **)(pDVar6 + 0x28) = (undefined8 *)0x0;
  *(undefined4 *)(pDVar6 + 0x30) = 0;
  *(undefined8 **)pDVar6 = (undefined8 *)0x0;
  *(undefined8 **)(pDVar6 + 8) = (undefined8 *)0x0;
  *(DlgSummon **)(pDVar6 + 0x10) = pDVar15;
  *(DlgSummon **)pDVar14 = pDVar6;
  if (**(long **)(this + 0x288) != 0) {
    *(long *)(this + 0x288) = **(long **)(this + 0x288);
  }
  FUN_10000b484(*(undefined8 *)(this + 0x290),pDVar6);
  *(long *)(this + 0x298) = *(long *)(this + 0x298) + 1;
LAB_1002ef750:
  ButtonUnit::EnableButton(pBVar4,*(int *)(pDVar6 + 0x30) == 0);
  pvVar1 = (void *)(lVar25 + lVar21);
  pvVar13 = *(void **)(this + 0x2a8);
  if ((void *)((long)pvVar1 + 0x10) != pvVar13) {
    _memmove(pvVar1,(void *)((long)pvVar1 + 0x10),(long)pvVar13 + (-lVar21 - lVar25) + -0x14);
  }
  *(long *)(this + 0x2a8) = (long)pvVar1 + (long)pvVar13 + (-lVar21 - lVar25) + -0x10;
  plVar9 = plVar17 + 9;
  if (*(char *)((long)plVar17 + 0x5f) < '\0') {
    plVar9 = (long *)*plVar9;
  }
  uVar10 = local_b8 & 0xffffffff00000000 | (ulong)DAT_100fed460;
  local_b8 = uVar10;
LAB_1002efca8:
  ButtonUnit::SetText(pBVar4,plVar9,uVar10,0);
  plVar9 = (long *)plVar17[1];
  plVar18 = plVar17;
  if ((long *)plVar17[1] == (long *)0x0) {
    do {
      plVar17 = (long *)plVar18[2];
      bVar2 = plVar18 != (long *)*plVar17;
      plVar18 = plVar17;
    } while (bVar2);
  }
  else {
    do {
      plVar17 = plVar9;
      plVar9 = (long *)*plVar17;
    } while ((long *)*plVar17 != (long *)0x0);
  }
  uVar10 = uVar16 + 1;
  if (plVar17 == (long *)(lVar3 + 0x38)) goto LAB_1002efd0c;
  goto LAB_1002ef1f4;
LAB_1002ef3c4:
  pDVar6 = operator_new(0x38);
  *(character **)(pDVar6 + 0x20) = pcVar23;
  *(undefined8 **)(pDVar6 + 0x28) = (undefined8 *)0x0;
  *(undefined4 *)(pDVar6 + 0x30) = 0;
  *(undefined8 **)pDVar6 = (undefined8 *)0x0;
  *(undefined8 **)(pDVar6 + 8) = (undefined8 *)0x0;
  *(DlgSummon **)(pDVar6 + 0x10) = pDVar15;
  *(DlgSummon **)pDVar14 = pDVar6;
  if (**(long **)(this + 0x288) != 0) {
    *(long *)(this + 0x288) = **(long **)(this + 0x288);
  }
  FUN_10000b484(*(undefined8 *)(this + 0x290),pDVar6);
  *(long *)(this + 0x298) = *(long *)(this + 0x298) + 1;
LAB_1002ef410:
  *(undefined8 **)(pDVar6 + 0x28) = puVar24;
  *(undefined4 *)(pDVar6 + 0x30) = uVar20;
  ButtonUnit::EnableButton(pBVar4,true);
  plVar9 = plVar17 + 9;
  if (*(char *)((long)plVar17 + 0x5f) < '\0') {
    plVar9 = (long *)*plVar9;
  }
  uVar10 = local_a0 & 0xffffffff00000000 | (ulong)DAT_100fed460;
  local_a0 = uVar10;
  goto LAB_1002efca8;
LAB_1002efd0c:
  if (uVar16 < 2) goto LAB_1002efd1c;
LAB_1002efd4c:
  *(undefined8 *)(this + 0x2a8) = *(undefined8 *)(this + 0x2a0);
LAB_1002efd58:
  _FixPlayerMap(this);
  return lVar3 != 0;
}

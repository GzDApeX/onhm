// ==== InitCurZone @ 1001ba1f4 ====

/* DlgAreaMap::InitCurZone(unsigned int, int) */

void __thiscall DlgAreaMap::InitCurZone(DlgAreaMap *this,uint param_1,int param_2)

{
  void *pvVar1;
  size_t sVar2;
  uint uVar3;
  byte bVar4;
  int iVar5;
  uint *puVar6;
  DlgAreaMap *pDVar7;
  DlgAreaMap *pDVar8;
  DlgAreaMap *pDVar9;
  long *plVar10;
  char cVar11;
  char *pcVar12;
  DlgAreaMap *pDVar13;
  undefined8 *puVar14;
  ulong uVar15;
  DlgAreaMap *pDVar16;
  long lVar17;
  int *piVar18;
  ulong uVar19;
  ulong uVar20;
  undefined8 *puVar21;
  int *piVar22;
  ulong uVar23;
  ulong uVar24;
  int *piVar25;
  ZoneMgr *this_00;
  ZoneIndicator *this_01;
  bool bVar26;
  undefined8 *puVar27;
  int *piVar28;
  float local_6c [2];
  float local_64;
  
  this_00 = *(ZoneMgr **)PTR_s_instance_100f7dbc0;
  if ((param_2 == 2) &&
     (puVar6 = (uint *)ZoneMgr::GetCurDetailZone(this_00,5.0),
     param_1 == **(uint **)(this_00 + 0x38))) {
    uVar3 = *puVar6;
    pDVar16 = this + 0x4d8;
    pDVar13 = *(DlgAreaMap **)(this + 0x4d8);
    pDVar8 = pDVar16;
    pDVar9 = pDVar16;
    if (*(DlgAreaMap **)(this + 0x4d8) != (DlgAreaMap *)0x0) {
      do {
        while (pDVar7 = pDVar13, pDVar8 = pDVar7, uVar3 < *(uint *)(pDVar7 + 0x1c)) {
          pDVar13 = *(DlgAreaMap **)pDVar7;
          pDVar9 = pDVar7;
          if (*(DlgAreaMap **)pDVar7 == (DlgAreaMap *)0x0) goto LAB_1001ba29c;
        }
        if (uVar3 <= *(uint *)(pDVar7 + 0x1c)) goto LAB_1001ba2f8;
        pDVar13 = *(DlgAreaMap **)(pDVar7 + 8);
      } while (*(DlgAreaMap **)(pDVar7 + 8) != (DlgAreaMap *)0x0);
      pDVar9 = pDVar7 + 8;
    }
LAB_1001ba29c:
    pDVar7 = operator_new(0x38);
    *(uint *)(pDVar7 + 0x1c) = uVar3;
    *(undefined8 *)(pDVar7 + 0x20) = 0xffffffff;
    *(undefined8 *)(pDVar7 + 0x28) = 0;
    *(undefined4 *)(pDVar7 + 0x30) = 0xffffffff;
    *(undefined8 *)pDVar7 = 0;
    *(undefined8 *)(pDVar7 + 8) = 0;
    *(DlgAreaMap **)(pDVar7 + 0x10) = pDVar8;
    *(DlgAreaMap **)pDVar9 = pDVar7;
    if (**(long **)(this + 0x4d0) != 0) {
      *(long *)(this + 0x4d0) = **(long **)(this + 0x4d0);
    }
    FUN_10000b484(*(undefined8 *)(this + 0x4d8),pDVar7);
    *(long *)(this + 0x4e0) = *(long *)(this + 0x4e0) + 1;
LAB_1001ba2f8:
    if (-1 < *(int *)(pDVar7 + 0x30)) {
      pDVar13 = *(DlgAreaMap **)pDVar16;
      pDVar8 = pDVar13;
      pDVar9 = pDVar16;
      pDVar7 = pDVar16;
      if (pDVar13 != (DlgAreaMap *)0x0) {
        do {
          while (pDVar9 = pDVar8, uVar3 < *(uint *)(pDVar9 + 0x1c)) {
            pDVar8 = *(DlgAreaMap **)pDVar9;
            pDVar7 = pDVar9;
            if (*(DlgAreaMap **)pDVar9 == (DlgAreaMap *)0x0) goto LAB_1001ba348;
          }
          pDVar8 = pDVar9;
          if (uVar3 <= *(uint *)(pDVar9 + 0x1c)) goto LAB_1001ba3a8;
          pDVar8 = *(DlgAreaMap **)(pDVar9 + 8);
        } while (*(DlgAreaMap **)(pDVar9 + 8) != (DlgAreaMap *)0x0);
        pDVar7 = pDVar9 + 8;
      }
LAB_1001ba348:
      pDVar8 = operator_new(0x38);
      *(uint *)(pDVar8 + 0x1c) = uVar3;
      *(undefined8 *)(pDVar8 + 0x20) = 0xffffffff;
      *(undefined8 *)(pDVar8 + 0x28) = 0;
      *(undefined4 *)(pDVar8 + 0x30) = 0xffffffff;
      *(undefined8 *)pDVar8 = 0;
      *(undefined8 *)(pDVar8 + 8) = 0;
      *(DlgAreaMap **)(pDVar8 + 0x10) = pDVar9;
      *(DlgAreaMap **)pDVar7 = pDVar8;
      if (**(long **)(this + 0x4d0) != 0) {
        *(long *)(this + 0x4d0) = **(long **)(this + 0x4d0);
      }
      FUN_10000b484(*(undefined8 *)(this + 0x4d8),pDVar8);
      *(long *)(this + 0x4e0) = *(long *)(this + 0x4e0) + 1;
      pDVar13 = *(DlgAreaMap **)(this + 0x4d8);
LAB_1001ba3a8:
      uVar3 = *(uint *)(pDVar8 + 0x30);
      pDVar8 = pDVar16;
      if (pDVar13 != (DlgAreaMap *)0x0) {
        do {
          while (pDVar9 = pDVar13, pDVar16 = pDVar9, uVar3 < *(uint *)(pDVar9 + 0x1c)) {
            pDVar13 = *(DlgAreaMap **)pDVar9;
            pDVar8 = pDVar9;
            if (*(DlgAreaMap **)pDVar9 == (DlgAreaMap *)0x0) goto LAB_1001ba3e8;
          }
          if (uVar3 <= *(uint *)(pDVar9 + 0x1c)) goto LAB_1001ba444;
          pDVar13 = *(DlgAreaMap **)(pDVar9 + 8);
        } while (*(DlgAreaMap **)(pDVar9 + 8) != (DlgAreaMap *)0x0);
        pDVar8 = pDVar9 + 8;
      }
LAB_1001ba3e8:
      pDVar9 = operator_new(0x38);
      *(uint *)(pDVar9 + 0x1c) = uVar3;
      *(undefined8 *)(pDVar9 + 0x20) = 0xffffffff;
      *(undefined8 *)(pDVar9 + 0x28) = 0;
      *(undefined4 *)(pDVar9 + 0x30) = 0xffffffff;
      *(undefined8 *)pDVar9 = 0;
      *(undefined8 *)(pDVar9 + 8) = 0;
      *(DlgAreaMap **)(pDVar9 + 0x10) = pDVar16;
      *(DlgAreaMap **)pDVar8 = pDVar9;
      if (**(long **)(this + 0x4d0) != 0) {
        *(long *)(this + 0x4d0) = **(long **)(this + 0x4d0);
      }
      FUN_10000b484(*(undefined8 *)(this + 0x4d8),pDVar9);
      *(long *)(this + 0x4e0) = *(long *)(this + 0x4e0) + 1;
LAB_1001ba444:
      param_1 = *(uint *)(pDVar9 + 0x24);
    }
  }
  ZoneMgr::GetZoneByID(this_00,param_1,*(Zone **)(this + 0x508));
  lVar17 = *(long *)(this + 0x508);
  if (lVar17 == 0) {
    pcVar12 = "";
  }
  else {
    pcVar12 = (char *)(lVar17 + 0x128);
    if (*(char *)(lVar17 + 0x13f) < '\0') {
      pcVar12 = *(char **)pcVar12;
    }
  }
  BaseMenu::SetSWFText
            ((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),*(undefined8 *)(this + 0x2b0),
             pcVar12,0,0,0);
  ZoneMgr::GetDetailZonesByTop
            ((vector *)this_00,(Zone *)(this + 0x470),(uint)*(undefined8 *)(this + 0x508));
  *(int *)(*(long *)(this + 0x450) + 0x3c) =
       (int)((ulong)(*(long *)(this + 0x478) - *(long *)(this + 0x470)) >> 3);
  *(undefined8 *)(this + 0x460) = 0;
  plVar10 = (long *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  (**(code **)(*plVar10 + 0x78))(local_6c);
  puVar27 = *(undefined8 **)(this + 0x470);
  puVar14 = *(undefined8 **)(this + 0x478);
  if (puVar27 != puVar14) {
    piVar18 = *(int **)(this + 0x460);
    puVar21 = puVar27;
    do {
      piVar28 = (int *)*puVar21;
      if (((((piVar18 != piVar28) && ((float)piVar28[4] <= local_6c[0])) &&
           (local_6c[0] <= (float)piVar28[8])) &&
          (((float)piVar28[6] <= local_64 && (local_64 <= (float)piVar28[10])))) &&
         ((piVar18 == (int *)0x0 || ((uint)piVar18[0xc] <= (uint)piVar28[0xc]))))
      goto LAB_1001ba698;
      puVar21 = puVar21 + 1;
    } while (puVar21 != puVar14);
  }
  if (param_2 == 2) {
    puVar6 = (uint *)ZoneMgr::GetCurDetailZone(this_00,5.0);
    uVar3 = *puVar6;
    pDVar16 = *(DlgAreaMap **)(this + 0x4d8);
    if (*(DlgAreaMap **)(this + 0x4d8) == (DlgAreaMap *)0x0) {
      pDVar13 = this + 0x4d8;
      pDVar9 = this + 0x4d8;
    }
    else {
      do {
        while (pDVar8 = pDVar16, pDVar13 = pDVar8, uVar3 < *(uint *)(pDVar8 + 0x1c)) {
          pDVar16 = *(DlgAreaMap **)pDVar8;
          pDVar9 = pDVar8;
          if (*(DlgAreaMap **)pDVar8 == (DlgAreaMap *)0x0) goto LAB_1001ba5d0;
        }
        if (uVar3 <= *(uint *)(pDVar8 + 0x1c)) goto LAB_1001ba62c;
        pDVar16 = *(DlgAreaMap **)(pDVar8 + 8);
      } while (*(DlgAreaMap **)(pDVar8 + 8) != (DlgAreaMap *)0x0);
      pDVar9 = pDVar8 + 8;
    }
LAB_1001ba5d0:
    pDVar8 = operator_new(0x38);
    *(uint *)(pDVar8 + 0x1c) = uVar3;
    *(undefined8 *)(pDVar8 + 0x20) = 0xffffffff;
    *(undefined8 *)(pDVar8 + 0x28) = 0;
    *(undefined4 *)(pDVar8 + 0x30) = 0xffffffff;
    *(undefined8 *)pDVar8 = 0;
    *(undefined8 *)(pDVar8 + 8) = 0;
    *(DlgAreaMap **)(pDVar8 + 0x10) = pDVar13;
    *(DlgAreaMap **)pDVar9 = pDVar8;
    if (**(long **)(this + 0x4d0) != 0) {
      *(long *)(this + 0x4d0) = **(long **)(this + 0x4d0);
    }
    FUN_10000b484(*(undefined8 *)(this + 0x4d8),pDVar8);
    *(long *)(this + 0x4e0) = *(long *)(this + 0x4e0) + 1;
LAB_1001ba62c:
    if (*(int *)(pDVar8 + 0x30) < 0) goto LAB_1001ba714;
    puVar27 = *(undefined8 **)(this + 0x470);
    puVar14 = *(undefined8 **)(this + 0x478);
    if (puVar27 == puVar14) goto LAB_1001ba714;
    piVar22 = *(int **)(this + 0x460);
    puVar21 = puVar27;
    piVar18 = (int *)0x0;
    do {
      piVar25 = (int *)*puVar21;
      piVar28 = piVar18;
      if (((piVar22 != piVar25) && (*piVar25 == *(int *)(pDVar8 + 0x30))) &&
         ((piVar28 = piVar25, piVar22 != (int *)0x0 && ((uint)piVar25[0xc] < (uint)piVar22[0xc]))))
      {
        piVar28 = piVar18;
      }
      puVar21 = puVar21 + 1;
      piVar18 = piVar28;
    } while (puVar21 != puVar14);
    if (piVar28 == (int *)0x0) goto LAB_1001ba714;
LAB_1001ba698:
    if ((long)puVar14 - (long)puVar27 != 0) {
      bVar4 = *(byte *)((long)piVar28 + 0x13f);
      uVar23 = 0;
      uVar20 = 1;
      do {
        piVar18 = piVar28 + 0x4a;
        uVar15 = (ulong)bVar4;
        if ((char)bVar4 < '\0') {
          piVar18 = *(int **)(piVar28 + 0x4a);
          uVar15 = *(ulong *)(piVar28 + 0x4c);
        }
        lVar17 = puVar27[uVar23];
        pvVar1 = *(void **)(lVar17 + 0x128);
        uVar23 = *(ulong *)(lVar17 + 0x130);
        if (-1 < (char)*(byte *)(lVar17 + 0x13f)) {
          pvVar1 = (void *)(lVar17 + 0x128);
          uVar23 = (ulong)*(byte *)(lVar17 + 0x13f);
        }
        sVar2 = uVar23;
        if (uVar15 <= uVar23) {
          sVar2 = uVar15;
        }
        iVar5 = _memcmp(piVar18,pvVar1,sVar2);
        if (uVar15 == uVar23 && iVar5 == 0) {
          if ((int)uVar20 != 0) {
            cVar11 = (char)uVar20 + -1;
            goto LAB_1001ba918;
          }
          break;
        }
        bVar26 = uVar20 < (ulong)((long)puVar14 - (long)puVar27 >> 3);
        uVar23 = uVar20;
        uVar20 = (ulong)((int)uVar20 + 1);
      } while (bVar26);
    }
    cVar11 = false;
LAB_1001ba918:
    SelectZone((int)this,(bool)cVar11);
  }
  else {
LAB_1001ba714:
    BaseMenu::SetSWFText
              (*(BaseMenu **)(*(long *)(this + 0x450) + 0x30),
               *(undefined8 *)(*(long *)(this + 0x450) + 0x20),"",0,0,0);
  }
  lVar17 = *(long *)(this + 0x508);
  ScaleBase::SetArea(*(ScaleBase **)(this + 0x448),*(float *)(lVar17 + 0x10),
                     *(float *)(lVar17 + 0x18),*(float *)(lVar17 + 0x20) - *(float *)(lVar17 + 0x10)
                     ,*(float *)(lVar17 + 0x28) - *(float *)(lVar17 + 0x18));
  if (*(long *)(this + 0x478) == *(long *)(this + 0x470)) {
    uVar23 = 0;
  }
  else {
    uVar20 = 0;
    do {
      this_01 = *(ZoneIndicator **)(this + uVar20 * 8 + 0x2f8);
      if (this_01 != (ZoneIndicator *)0x0) {
        ZoneIndicator::Reset(this_01);
        ZoneIndicator::SetZone(this_01,*(Zone **)(*(long *)(this + 0x470) + uVar20 * 8));
        if ((*(int *)(this + 0x518) == **(int **)(this + 0x508)) &&
           (**(int **)(this_01 + 0x20) == *(int *)(this + 0x514))) {
          bVar26 = true;
        }
        else {
          bVar26 = false;
        }
        ZoneIndicator::SetTracked(this_01,bVar26);
        ZoneIndicator::Show(SUB81(this_01,0),bVar26);
      }
      uVar15 = uVar20 + 1;
      uVar23 = *(long *)(this + 0x478) - *(long *)(this + 0x470) >> 3;
      bVar26 = uVar20 < 0x1d;
      uVar20 = uVar15;
    } while (uVar15 < uVar23 && bVar26);
    if (0x1d < (uint)((ulong)(*(long *)(this + 0x478) - *(long *)(this + 0x470)) >> 3))
    goto LAB_1001ba8b0;
  }
  uVar19 = uVar23 & 0x1f;
  uVar15 = 0x1e - uVar19;
  uVar20 = uVar19;
  if ((1 < uVar15) &&
     ((uint)(0x1d - uVar19) <= -((uint)uVar23 & 0x1f) - 2 && 0x1d - uVar19 >> 0x20 == 0)) {
    uVar24 = uVar15 & 0xfffffffffffffffe;
    uVar20 = uVar19 + uVar24;
    pDVar16 = this + uVar19 * 8 + 0x300;
    uVar23 = uVar24;
    do {
      lVar17 = *(long *)pDVar16;
      *(undefined8 *)(*(long *)(pDVar16 + -8) + 0x20) = 0;
      *(undefined8 *)(lVar17 + 0x20) = 0;
      pDVar16 = pDVar16 + 0x10;
      uVar23 = uVar23 - 2;
    } while (uVar23 != 0);
    if (uVar15 == uVar24) goto LAB_1001ba8b0;
  }
  pDVar16 = this + uVar20 * 8 + 0x2f8;
  do {
    uVar20 = uVar20 + 1;
    *(undefined8 *)(*(long *)pDVar16 + 0x20) = 0;
    pDVar16 = pDVar16 + 8;
  } while ((int)uVar20 != 0x1e);
LAB_1001ba8b0:
  InitAreaDir(this,**(uint **)(this + 0x508));
  *(undefined4 *)(*(long *)(this + 0x458) + 0x504) = *(undefined4 *)(*(long *)(this + 0x508) + 0xc);
  SetMaskedZoneIndicators(this);
  DlgWorldMap::GetMapTexture(param_1,this + 600,param_2);
  return;
}

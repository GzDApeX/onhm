// ==== ShowMapTeleport @ 1001be034 ====

/* DlgAreaMap::ShowMapTeleport(std::vector<CSegmentTeleport, std::allocator<CSegmentTeleport> >&,
   std::vector<CHyperlinkImpl::tag_LinkItem, std::allocator<CHyperlinkImpl::tag_LinkItem> >&) */

void __thiscall DlgAreaMap::ShowMapTeleport(DlgAreaMap *this,vector *param_1,vector *param_2)

{
  DlgAreaMap *pDVar1;
  DlgAreaMap *pDVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  bool bVar6;
  DlgAreaMap *pDVar7;
  Zone *pZVar8;
  ulong uVar9;
  DlgAreaMap *pDVar10;
  undefined8 uVar11;
  long lVar12;
  DlgAreaMap *pDVar13;
  DlgAreaMap *pDVar14;
  long lVar15;
  ulong uVar16;
  int **ppiVar17;
  undefined8 uVar18;
  int **ppiVar19;
  int **ppiVar20;
  int local_1f4;
  DlgAreaMap *local_1f0;
  int **ppiStack_1e8;
  DlgAreaMap *local_1e0;
  int *local_b0;
  int *local_a8;
  int *local_a0;
  int **local_98;
  DlgAreaMap **local_90;
  int **local_88;
  int *local_80 [2];
  
  pDVar1 = this + 0x4a8;
  local_1f0 = pDVar1;
  FUN_1001be77c(&local_1f0,*(undefined8 *)(this + 0x4a8));
  *(DlgAreaMap **)(this + 0x4a0) = pDVar1;
  *(undefined8 *)(this + 0x4b0) = 0;
  *(undefined8 *)pDVar1 = 0;
  pDVar2 = this + 0x4c0;
  local_1f0 = pDVar2;
  FUN_1001be80c(&local_1f0,*(undefined8 *)(this + 0x4c0));
  *(DlgAreaMap **)(this + 0x4b8) = pDVar2;
  *(undefined8 *)(this + 0x4c8) = 0;
  *(undefined8 *)(this + 0x4c0) = 0;
  pZVar8 = *(Zone **)PTR_s_instance_100f7dbc0;
  if (((pZVar8 != (Zone *)0x0) && (lVar15 = *(long *)param_1, *(long *)(param_1 + 8) != lVar15)) &&
     (*(long *)(pZVar8 + 0x38) != 0)) {
    uVar16 = 0;
    local_1f4 = 0;
    local_b0 = (int *)0x0;
    local_a8 = (int *)0x0;
    local_a0 = (int *)0x0;
    do {
      FUN_1000459c4(&local_1f0);
      lVar15 = lVar15 + uVar16 * 0x50;
      ZoneMgr::GetZoneByPos
                (pZVar8,(uint)&local_1f0,*(float *)(lVar15 + 0x38),*(float *)(lVar15 + 0x3c),
                 *(float *)(lVar15 + 0x40),*(float *)(lVar15 + 0x44));
      if ((int)local_1f0 == 0) {
        local_1f4 = local_1f4 + 1;
      }
      else {
        local_98 = local_80;
        local_90 = &local_1f0;
        local_88 = &local_b0;
        local_80[0] = local_a8;
        if (local_a8 < local_a0) {
          *local_a8 = (int)local_1f0;
          local_a8 = local_a8 + 1;
        }
        else {
          FUN_10001aedc(&local_98);
          local_a8 = local_80[0];
        }
        iVar4 = *(int *)(lVar15 + 0x30);
        lVar12 = *(long *)param_2;
        uVar5 = (int)uVar16 - local_1f4;
        uVar3 = local_b0[uVar5];
        pDVar10 = *(DlgAreaMap **)pDVar1;
        pDVar7 = pDVar1;
        while (pDVar13 = pDVar7, pDVar14 = pDVar7, pDVar10 != (DlgAreaMap *)0x0) {
          while (pDVar7 = pDVar10, *(uint *)(pDVar7 + 0x20) <= uVar3) {
            if (uVar3 <= *(uint *)(pDVar7 + 0x20)) goto LAB_1001be278;
            pDVar10 = *(DlgAreaMap **)(pDVar7 + 8);
            if (*(DlgAreaMap **)(pDVar7 + 8) == (DlgAreaMap *)0x0) {
              pDVar14 = pDVar7 + 8;
              pDVar13 = pDVar7;
              goto LAB_1001be1f8;
            }
          }
          pDVar10 = *(DlgAreaMap **)pDVar7;
        }
LAB_1001be1f8:
        pDVar7 = operator_new(0xc0);
        *(uint *)(pDVar7 + 0x20) = uVar3;
        *(undefined8 *)(pDVar7 + 0x50) = 0;
        *(undefined8 *)(pDVar7 + 0x38) = 0;
        *(undefined8 *)(pDVar7 + 0x40) = 0;
        *(undefined8 *)(pDVar7 + 0x30) = 0;
        *(undefined4 *)(pDVar7 + 0x48) = 0;
        *(undefined2 *)(pDVar7 + 0x58) = 1;
        *(undefined8 *)(pDVar7 + 0x68) = 0;
        *(undefined8 *)(pDVar7 + 0x60) = 0;
        *(undefined8 *)(pDVar7 + 0x78) = 0;
        *(undefined8 *)(pDVar7 + 0x70) = 0;
        *(undefined4 *)(pDVar7 + 0x80) = 0;
        *(undefined8 *)(pDVar7 + 0x90) = 0;
        *(undefined8 *)(pDVar7 + 0x88) = 0;
        *(undefined8 *)(pDVar7 + 0xa0) = 0;
        *(undefined8 *)(pDVar7 + 0x98) = 0;
        *(undefined8 *)(pDVar7 + 0xb0) = 0;
        *(undefined8 *)(pDVar7 + 0xa8) = 0;
        *(undefined8 *)(pDVar7 + 0xb8) = 0;
        *(undefined8 *)pDVar7 = 0;
        *(undefined8 *)(pDVar7 + 8) = 0;
        *(DlgAreaMap **)(pDVar7 + 0x10) = pDVar13;
        *(DlgAreaMap **)pDVar14 = pDVar7;
        if (**(long **)(this + 0x4a0) != 0) {
          *(long *)(this + 0x4a0) = **(long **)(this + 0x4a0);
        }
        FUN_10000b484(*(undefined8 *)(this + 0x4a8),pDVar7);
        *(long *)(this + 0x4b0) = *(long *)(this + 0x4b0) + 1;
LAB_1001be278:
        lVar12 = lVar12 + (long)iVar4 * 0x98;
        *(undefined8 *)(pDVar7 + 0x28) = *(undefined8 *)(lVar12 + -0x98);
        std::string::operator=((string *)(pDVar7 + 0x30),(string *)(lVar12 + -0x90));
        uVar18 = *(undefined8 *)(lVar12 + -0x70);
        uVar11 = *(undefined8 *)(lVar12 + -0x78);
        *(undefined2 *)(pDVar7 + 0x58) = *(undefined2 *)(lVar12 + -0x68);
        *(undefined8 *)(pDVar7 + 0x50) = uVar18;
        *(undefined8 *)(pDVar7 + 0x48) = uVar11;
        std::string::operator=((string *)(pDVar7 + 0x60),(string *)(lVar12 + -0x60));
        uVar11 = *(undefined8 *)(lVar12 + -0x48);
        *(undefined4 *)(pDVar7 + 0x80) = *(undefined4 *)(lVar12 + -0x40);
        *(undefined8 *)(pDVar7 + 0x78) = uVar11;
        if (pDVar7 + 0x28 != (DlgAreaMap *)(lVar12 + -0x98)) {
          FUN_1001be664(pDVar7 + 0x88,*(long *)(lVar12 + -0x38),*(long *)(lVar12 + -0x30),
                        *(long *)(lVar12 + -0x30) - *(long *)(lVar12 + -0x38) >> 2);
        }
        *(undefined8 *)(pDVar7 + 0xa0) = *(undefined8 *)(lVar12 + -0x20);
        *(undefined8 *)(pDVar7 + 0xa8) = *(undefined8 *)(lVar12 + -0x18);
        *(undefined8 *)(pDVar7 + 0xb0) = *(undefined8 *)(lVar12 + -0x10);
        *(undefined8 *)(pDVar7 + 0xb8) = *(undefined8 *)(lVar12 + -8);
        uVar3 = local_b0[uVar5];
        pDVar10 = *(DlgAreaMap **)pDVar2;
        pDVar7 = pDVar2;
        while (pDVar14 = pDVar7, pDVar10 != (DlgAreaMap *)0x0) {
          while (pDVar7 = pDVar10, *(uint *)(pDVar7 + 0x20) <= uVar3) {
            if (uVar3 <= *(uint *)(pDVar7 + 0x20)) goto LAB_1001be3c4;
            pDVar10 = *(DlgAreaMap **)(pDVar7 + 8);
            if (*(DlgAreaMap **)(pDVar7 + 8) == (DlgAreaMap *)0x0) {
              pDVar14 = pDVar7 + 8;
              goto LAB_1001be34c;
            }
          }
          pDVar10 = *(DlgAreaMap **)pDVar7;
        }
LAB_1001be34c:
        pDVar10 = operator_new(0x78);
        *(uint *)(pDVar10 + 0x20) = uVar3;
        *(int *)(pDVar10 + 0x30) = 0;
        *(int ***)(pDVar10 + 0x40) = (int **)0x0;
        *(int ***)(pDVar10 + 0x48) = (int **)0x0;
        *(int ***)(pDVar10 + 0x38) = (int **)0x0;
        pDVar10[0x50] = (DlgAreaMap)0x0;
        *(undefined ***)(pDVar10 + 0x28) = &PTR_FUN_100e7d568;
        *(undefined8 *)(pDVar10 + 0x54) = 0xffffffff00000000;
        *(undefined8 *)(pDVar10 + 0x5c) = 0;
        *(undefined8 *)(pDVar10 + 0x6c) = 0;
        *(undefined8 *)(pDVar10 + 100) = 0;
        *(int *)(pDVar10 + 0x74) = 0;
        *(int ***)pDVar10 = (int **)0x0;
        *(int ***)(pDVar10 + 8) = (int **)0x0;
        *(DlgAreaMap **)(pDVar10 + 0x10) = pDVar7;
        *(DlgAreaMap **)pDVar14 = pDVar10;
        if (**(long **)(this + 0x4b8) != 0) {
          *(long *)(this + 0x4b8) = **(long **)(this + 0x4b8);
        }
        FUN_10000b484(*(undefined8 *)(this + 0x4c0),pDVar10);
        *(long *)(this + 0x4c8) = *(long *)(this + 0x4c8) + 1;
        pDVar7 = pDVar10;
LAB_1001be3c4:
        *(int *)(pDVar7 + 0x30) = *(int *)(lVar15 + 8);
        std::string::operator=((string *)(pDVar7 + 0x38),(string *)(lVar15 + 0x10));
        *(int ***)(pDVar7 + 0x50) = *(int ***)(lVar15 + 0x28);
        ppiVar19 = *(int ***)(lVar15 + 0x38);
        ppiVar17 = *(int ***)(lVar15 + 0x30);
        ppiVar20 = *(int ***)(lVar15 + 0x40);
        *(int ***)(pDVar7 + 0x70) = *(int ***)(lVar15 + 0x48);
        *(int ***)(pDVar7 + 0x68) = ppiVar20;
        *(int ***)(pDVar7 + 0x60) = ppiVar19;
        *(int ***)(pDVar7 + 0x58) = ppiVar17;
      }
      FUN_1000458e8(&local_1f0);
      uVar16 = (ulong)((int)uVar16 + 1);
      lVar15 = *(long *)param_1;
      uVar9 = (*(long *)(param_1 + 8) - lVar15 >> 4) * -0x3333333333333333;
    } while (uVar16 <= uVar9 && uVar9 - uVar16 != 0);
    InitCurZone(this,**(uint **)(pZVar8 + 0x38),2);
    *(undefined4 *)(this + 0x510) = 2;
    *(int ***)(this + 0x490) = *(int ***)(this + 0x488);
    if (local_a8 != local_b0) {
      ppiVar17 = *(int ***)(this + 0x488);
      uVar16 = 0;
      uVar9 = 1;
      do {
        local_80[0] = (int *)CONCAT44(local_80[0]._4_4_,local_b0[uVar16]);
        local_1f0 = (DlgAreaMap *)&local_98;
        ppiStack_1e8 = local_80;
        local_1e0 = this + 0x488;
        local_98 = ppiVar17;
        if (ppiVar17 < *(int ***)(this + 0x498)) {
          *(int *)ppiVar17 = local_b0[uVar16];
          ppiVar17 = (int **)((long)ppiVar17 + 4);
        }
        else {
          FUN_10001aedc(&local_1f0);
          ppiVar17 = local_98;
        }
        *(int ***)(this + 0x490) = ppiVar17;
        bVar6 = uVar9 < (ulong)((long)local_a8 - (long)local_b0 >> 2);
        uVar16 = uVar9;
        uVar9 = (ulong)((int)uVar9 + 1);
      } while (bVar6);
      SetMaskedZoneIndicators(this);
    }
    if (*(long *)(this + 0x2f0) != 0) {
      *(undefined1 *)(*(long *)(this + 0x2f0) + 0x103) = 0;
    }
    (**(code **)(*(long *)this + 0xd0))(this);
    (**(code **)(*(long *)this + 0x88))(this,1,1);
    if (local_b0 != (int *)0x0) {
      local_a8 = local_b0;
      operator_delete(local_b0);
    }
  }
  return;
}

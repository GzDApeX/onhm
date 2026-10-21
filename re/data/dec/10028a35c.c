// ==== Update @ 10028a35c ====

/* WARNING: Removing unreachable block (ram,0x00010028a630) */
/* DlgPVPTopList::Update(int) */

void DlgPVPTopList::Update(int param_1)

{
  size_t sVar1;
  size_t sVar2;
  string *psVar3;
  int iVar4;
  byte bVar5;
  byte bVar6;
  int *piVar7;
  long *plVar8;
  undefined *puVar9;
  int iVar10;
  long *plVar11;
  ulong uVar12;
  undefined8 uVar13;
  int *piVar14;
  long lVar15;
  long lVar16;
  long lVar17;
  long lVar18;
  long lVar19;
  long lVar20;
  string *this;
  long lVar21;
  long lVar22;
  long lVar23;
  long *plVar24;
  undefined8 *puVar25;
  long local_150;
  void *local_148;
  undefined8 uStack_140;
  long local_138;
  undefined8 local_130;
  undefined8 uStack_128;
  undefined8 local_120;
  long local_118;
  void *local_110;
  undefined8 uStack_108;
  long local_100;
  undefined8 local_f8;
  undefined8 uStack_f0;
  undefined8 local_e8;
  long local_e0;
  void *pvStack_d8;
  undefined8 uStack_d0;
  long local_c8;
  undefined1 local_c0;
  undefined1 uStack_bf;
  undefined2 uStack_be;
  int iStack_bc;
  undefined2 uStack_b8;
  undefined2 uStack_b6;
  undefined4 uStack_b4;
  undefined2 uStack_b0;
  undefined2 uStack_ae;
  undefined2 uStack_ac;
  undefined2 uStack_aa;
  undefined8 local_a0;
  undefined8 local_98;
  undefined8 uStack_90;
  undefined8 local_88;
  undefined8 local_80;
  undefined8 uStack_78;
  undefined8 local_70;
  
  puVar9 = PTR_s_instance_100f7db78;
  plVar11 = (long *)(ulong)(uint)param_1;
  if (*(long *)PTR_s_instance_100f7db78 == 0) {
    return;
  }
  uVar12 = UIWaitMgr::IsWaiting(*(UIWaitMgr **)PTR_s_instance_100f7dbe8);
  if ((uVar12 & 1) != 0) {
    return;
  }
  if (*(char *)((long)plVar11 + 0x256) == '\x01') {
    iVar10 = (**(code **)(*plVar11 + 0xa0))(plVar11);
    if (iVar10 != 0) {
      ScrollCycle::Reset((ScrollCycle *)plVar11[0x45]);
      iVar10 = (int)plVar11[0x4b];
      *(bool *)(plVar11[0x70] + 0x103) = iVar10 != 0;
      *(bool *)(plVar11[0x71] + 0x103) = iVar10 == 0;
      piVar14 = &DAT_100fd75e8;
      piVar7 = &DAT_100fd75e0;
      plVar24 = &DAT_100fd75f0;
      plVar8 = &DAT_100fd75f8;
      if (iVar10 != 0) {
        piVar14 = &DAT_100fd75ec;
        piVar7 = &DAT_100fd75e4;
        plVar24 = &DAT_100fd7608;
        plVar8 = &DAT_100fd7610;
      }
      lVar21 = *plVar24;
      lVar23 = *plVar8;
      iVar10 = *piVar14;
      ScrollCycle::SetItems((ScrollCycle *)plVar11[0x45],*piVar7);
      if (iVar10 < 1) {
        iVar10 = 0;
      }
      else {
        iVar10 = iVar10 + ((int)((ulong)(lVar23 - lVar21) >> 3) * -0x49249249) / 2;
        if (iVar10 < 4) {
          iVar10 = 3;
        }
        iVar10 = iVar10 + -3;
      }
      ScrollCycle::SetCurTopOrLeftIndex((ScrollCycle *)plVar11[0x45],iVar10);
    }
    *(undefined1 *)((long)plVar11 + 0x256) = 0;
  }
  if ((int)plVar11[0x4b] == 0) {
    piVar14 = &DAT_100fd75e8;
    plVar24 = &DAT_100fd75f0;
    iVar10 = 0x443;
  }
  else {
    if ((int)plVar11[0x4b] != 2) {
      return;
    }
    piVar14 = &DAT_100fd75ec;
    plVar24 = &DAT_100fd7608;
    iVar10 = 0x445;
  }
  iVar4 = *piVar14;
  lVar23 = *(long *)puVar9;
  lVar21 = plVar11[0x6f];
  uVar13 = CStringManager::GetString(iVar10);
  BaseMenu::SetSWFText((BaseMenu *)(lVar23 + 8),lVar21,uVar13,0,0,0);
  lVar23 = 0;
  lVar21 = 0;
  lVar15 = *plVar24;
  lVar16 = plVar24[1];
  do {
    iVar10 = ScrollCycle::GetElementItemData((ScrollCycle *)plVar11[0x45],(int)lVar21);
    if (iVar10 < 0) {
      FUN_100289a18(plVar11[0x4c] + lVar23);
    }
    else if (iVar10 < iVar4 || iVar4 + (int)((ulong)(lVar16 - lVar15) >> 3) * -0x49249249 <= iVar10)
    {
      pvStack_d8 = (void *)0x0;
      local_e0 = 0;
      local_c8 = 0;
      uStack_d0 = 0;
      std::string::assign((char *)&pvStack_d8);
      local_c0 = 0;
      uStack_bf = 0xff;
      iStack_bc = 0;
      uStack_b8 = 0;
      uStack_b4 = 0;
      uStack_b0 = 0;
      uStack_ae = 0;
      uStack_ac = 0;
      uStack_aa = 0;
      lVar22 = plVar11[0x4c];
      local_118 = local_e0;
      if (local_c8 < 0) {
        FUN_10000f614(&local_110,pvStack_d8,uStack_d0);
      }
      else {
        uStack_108 = uStack_d0;
        local_110 = pvStack_d8;
        local_100 = local_c8;
      }
      uStack_f0 = CONCAT44(uStack_b4,CONCAT22(uStack_b6,uStack_b8));
      local_f8 = CONCAT44(iStack_bc,CONCAT22(uStack_be,CONCAT11(uStack_bf,local_c0)));
      local_e8 = CONCAT26(uStack_aa,CONCAT24(uStack_ac,CONCAT22(uStack_ae,uStack_b0)));
      FUN_10028aa44(lVar22 + lVar23,iVar10 + 1,&local_118);
      if (local_100 < 0) {
        operator_delete(local_110);
      }
      if (local_c8 < 0) {
        operator_delete(pvStack_d8);
      }
    }
    else {
      puVar25 = (undefined8 *)(*plVar24 + (ulong)(uint)(iVar10 - iVar4) * 0x38);
      lVar22 = plVar11[0x4c];
      local_a0 = *puVar25;
      if (*(char *)((long)puVar25 + 0x1f) < '\0') {
        FUN_10000f614(&local_98,puVar25[1],puVar25[2]);
      }
      else {
        uStack_90 = puVar25[2];
        local_98 = puVar25[1];
        local_88 = puVar25[3];
      }
      uStack_78 = puVar25[5];
      local_80 = puVar25[4];
      local_70 = puVar25[6];
      FUN_10028aa44(lVar22 + lVar23,iVar10 + 1,&local_a0);
    }
    lVar21 = lVar21 + 1;
    lVar23 = lVar23 + 0x58;
  } while (lVar21 != 8);
  this = (string *)((ulong)&local_e0 | 8);
  pvStack_d8 = (void *)0x0;
  local_e0 = 0;
  local_c8 = 0;
  uStack_d0 = 0;
  std::string::assign((char *)this);
  local_c0 = 0;
  uStack_bf = 0xff;
  iStack_bc = 0;
  uStack_b8 = 0;
  uStack_b4 = 0;
  uStack_b0 = 0;
  uStack_ae = 0;
  uStack_ac = 0;
  uStack_aa = 0;
  if ((int)plVar11[0x4b] == 2) {
    bVar5 = *(byte *)((long)plVar11 + 0x34f);
    sVar1 = plVar11[0x68];
    if (-1 < (char)bVar5) {
      sVar1 = (ulong)bVar5;
    }
    bVar6 = *(byte *)((long)plVar11 + 0x2f7);
    sVar2 = plVar11[0x5d];
    if (-1 < (char)bVar6) {
      sVar2 = (ulong)bVar6;
    }
    if (sVar1 == sVar2) {
      psVar3 = (string *)plVar11[0x67];
      if (-1 < (char)bVar5) {
        psVar3 = (string *)(plVar11 + 0x67);
      }
      plVar24 = (long *)plVar11[0x5c];
      if (-1 < (char)bVar6) {
        plVar24 = plVar11 + 0x5c;
      }
      iVar10 = _memcmp(psVar3,plVar24,sVar1);
      if (iVar10 == 0) {
        local_e0 = plVar11[0x66];
        std::string::operator=(this,(string *)(plVar11 + 0x67));
        lVar21 = 0x366;
        lVar23 = 0x364;
        lVar15 = 0x362;
        lVar16 = 0x360;
        lVar22 = 0x35c;
        lVar17 = 0x358;
        lVar18 = 0x354;
        lVar19 = 0x351;
        lVar20 = 0x350;
LAB_10028a874:
        local_c0 = *(undefined1 *)((long)plVar11 + lVar20);
        uStack_bf = *(undefined1 *)((long)plVar11 + lVar19);
        iStack_bc = *(int *)((long)plVar11 + lVar18);
        uStack_b8 = *(undefined2 *)((long)plVar11 + lVar17);
        uStack_b4 = *(undefined4 *)((long)plVar11 + lVar22);
        uStack_b0 = *(undefined2 *)((long)plVar11 + lVar16);
        uStack_ae = *(undefined2 *)((long)plVar11 + lVar15);
        uStack_ac = *(undefined2 *)((long)plVar11 + lVar23);
        uStack_aa = *(undefined2 *)((long)plVar11 + lVar21);
        iVar10 = iStack_bc + 1;
        lVar21 = local_150;
        local_150 = local_e0;
        goto joined_r0x00010028a8c4;
      }
    }
  }
  else if ((int)plVar11[0x4b] == 0) {
    bVar5 = *(byte *)((long)plVar11 + 0x317);
    sVar1 = plVar11[0x61];
    if (-1 < (char)bVar5) {
      sVar1 = (ulong)bVar5;
    }
    bVar6 = *(byte *)((long)plVar11 + 0x2f7);
    sVar2 = plVar11[0x5d];
    if (-1 < (char)bVar6) {
      sVar2 = (ulong)bVar6;
    }
    if (sVar1 == sVar2) {
      psVar3 = (string *)plVar11[0x60];
      if (-1 < (char)bVar5) {
        psVar3 = (string *)(plVar11 + 0x60);
      }
      plVar24 = (long *)plVar11[0x5c];
      if (-1 < (char)bVar6) {
        plVar24 = plVar11 + 0x5c;
      }
      iVar10 = _memcmp(psVar3,plVar24,sVar1);
      if (iVar10 == 0) {
        local_e0 = plVar11[0x5f];
        std::string::operator=(this,(string *)(plVar11 + 0x60));
        lVar21 = 0x32e;
        lVar23 = 0x32c;
        lVar15 = 0x32a;
        lVar16 = 0x328;
        lVar22 = 0x324;
        lVar17 = 800;
        lVar18 = 0x31c;
        lVar19 = 0x319;
        lVar20 = 0x318;
        goto LAB_10028a874;
      }
    }
  }
  iVar10 = 1;
  lVar21 = local_150;
  local_150 = local_e0;
joined_r0x00010028a8c4:
  local_e0 = local_150;
  if (local_150 == 0) {
    FUN_100289a18(plVar11 + 0x4f);
    local_150 = lVar21;
  }
  else {
    if (local_c8 < 0) {
      FUN_10000f614(&local_148,pvStack_d8,uStack_d0);
    }
    else {
      uStack_140 = *(undefined8 *)(this + 8);
      local_148 = *(void **)this;
      local_138 = *(long *)(this + 0x10);
    }
    uStack_128 = CONCAT44(uStack_b4,CONCAT22(uStack_b6,uStack_b8));
    local_130 = CONCAT44(iStack_bc,CONCAT22(uStack_be,CONCAT11(uStack_bf,local_c0)));
    local_120 = CONCAT26(uStack_aa,CONCAT24(uStack_ac,CONCAT22(uStack_ae,uStack_b0)));
    FUN_10028aa44(plVar11 + 0x4f,iVar10,&local_150);
    if (local_138 < 0) {
      operator_delete(local_148);
    }
  }
  if (local_c8 < 0) {
    operator_delete(pvStack_d8);
  }
  return;
}

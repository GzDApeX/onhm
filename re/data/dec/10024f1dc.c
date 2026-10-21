// ==== Update @ 10024f1dc ====

/* WARNING: Removing unreachable block (ram,0x00010024f478) */
/* WARNING: Removing unreachable block (ram,0x00010024f490) */
/* DlgLeaderBoard::Update(int) */

void __thiscall DlgLeaderBoard::Update(DlgLeaderBoard *this,int param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  undefined *puVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  ulong uVar9;
  long *plVar10;
  uint uVar11;
  long lVar12;
  uint uVar13;
  undefined8 *puVar14;
  long lVar15;
  double dVar16;
  double dVar17;
  float fVar18;
  float fVar19;
  float fVar20;
  uint local_188;
  undefined2 local_180 [12];
  undefined8 local_168;
  int local_160;
  undefined8 *local_158;
  ulong uStack_150;
  long local_148;
  undefined1 local_140;
  void *local_138;
  undefined8 uStack_130;
  long local_128;
  undefined4 local_120;
  undefined8 local_118;
  int local_110;
  undefined8 *local_108;
  ulong uStack_100;
  long local_f8;
  undefined1 local_f0;
  void *local_e8;
  undefined8 uStack_e0;
  long local_d8;
  undefined4 local_d0;
  undefined8 local_c8;
  undefined4 local_c0;
  undefined8 local_b8;
  undefined8 uStack_b0;
  undefined8 local_a8;
  undefined1 local_a0;
  undefined8 local_98;
  undefined8 uStack_90;
  undefined8 local_88;
  undefined4 local_80;
  
  if (*(long *)PTR_s_instance_100f7db78 == 0) {
    return;
  }
  iVar5 = *(int *)(this + 0x378);
  *(int *)(this + 0x378) = iVar5 + param_1;
  puVar4 = PTR_s_instance_100f7da78;
  if (1000 < iVar5 + param_1) {
    *(undefined4 *)(this + 0x378) = 0;
    SetLeftTimeText(this);
    uVar9 = CLeaderBoard::HasData(*(CLeaderBoard **)puVar4,*(ushort *)(this + 600));
    if (((uVar9 & 1) == 0) && (((byte)this[0x37c] & 1) == 0)) {
      this[0x37c] = (DlgLeaderBoard)0x1;
      CGameSession::SendLeaderboardGetData
                (*(CGameSession **)PTR_s_instance_100f7da70,*(ushort *)(this + 600),'\0');
    }
  }
  if (this[0x256] == (DlgLeaderBoard)0x1) {
    iVar5 = (**(code **)(*(long *)this + 0xa0))(this);
    if (iVar5 != 0) {
      ShowContent(this);
    }
    this[0x256] = (DlgLeaderBoard)0x0;
  }
  plVar10 = (long *)CLeaderBoard::GetDataVec(*(CLeaderBoard **)puVar4,*(ushort *)(this + 600));
  if (plVar10 == (long *)0x0) {
    return;
  }
  iVar6 = CLeaderBoard::GetStartIndex((ushort)*(undefined8 *)puVar4);
  iVar5 = (int)((ulong)(plVar10[1] - *plVar10) >> 4) * -0x33333333;
  uVar1 = iVar6 + iVar5;
  uVar7 = CLeaderBoard::GetSelfDataIndex(*(CLeaderBoard **)puVar4,*(ushort *)(this + 600));
  lVar15 = 0;
  uVar13 = 0;
  local_188 = 0xffffffff;
  uVar11 = uVar1;
  do {
    iVar8 = ScrollCycle::GetElementItemData(*(ScrollCycle **)(this + 0x228),uVar13);
    if (iVar8 < 0) {
      FUN_10024f0bc(*(long *)(this + 0x260) + lVar15);
    }
    else {
      uVar3 = iVar8 - iVar6;
      if (iVar8 < iVar6 || (int)uVar1 <= iVar8) {
        local_108 = (undefined8 *)0x0;
        uStack_100 = 0;
        local_f8 = 0;
        uStack_e0 = 0;
        local_d8 = 0;
        local_e8 = (void *)0x0;
        local_118 = 0;
        local_110 = 0;
        std::string::assign((char *)&local_108);
        local_f0 = 0;
        std::string::assign((char *)&local_e8);
        local_d0 = 0;
        lVar12 = *(long *)(this + 0x260);
        local_168 = local_118;
        local_160 = local_110;
        if (local_f8 < 0) {
          FUN_10000f614(&local_158,local_108,uStack_100);
        }
        else {
          uStack_150 = uStack_100;
          local_158 = local_108;
          local_148 = local_f8;
        }
        local_140 = local_f0;
        if (local_d8 < 0) {
          FUN_10000f614(&local_138,local_e8,uStack_e0);
        }
        else {
          uStack_130 = uStack_e0;
          local_138 = local_e8;
          local_128 = local_d8;
        }
        local_120 = local_d0;
        FUN_10024fb84(lVar12 + lVar15,&local_168,0xffffffff);
        if (local_128 < 0) {
          operator_delete(local_138);
        }
        if (local_148 < 0) {
          operator_delete(local_158);
        }
        if (local_d8 < 0) {
          operator_delete(local_e8);
        }
        if (local_f8 < 0) {
          operator_delete(local_108);
        }
      }
      else {
        puVar14 = (undefined8 *)(*plVar10 + (ulong)uVar3 * 0x50);
        lVar12 = *(long *)(this + 0x260);
        local_c0 = *(undefined4 *)(puVar14 + 1);
        local_c8 = *puVar14;
        if (*(char *)((long)puVar14 + 0x27) < '\0') {
          FUN_10000f614(&local_b8,puVar14[2],puVar14[3]);
        }
        else {
          uStack_b0 = puVar14[3];
          local_b8 = puVar14[2];
          local_a8 = puVar14[4];
        }
        local_a0 = *(undefined1 *)(puVar14 + 5);
        if (*(char *)((long)puVar14 + 0x47) < '\0') {
          FUN_10000f614(&local_98,puVar14[6],puVar14[7]);
        }
        else {
          uStack_90 = puVar14[7];
          local_98 = puVar14[6];
          local_88 = puVar14[8];
        }
        local_80 = *(undefined4 *)(puVar14 + 9);
        FUN_10024fb84(lVar12 + lVar15,&local_c8,*(undefined2 *)(this + 600));
        uVar2 = uVar3;
        if ((int)uVar11 <= (int)uVar3) {
          uVar2 = uVar11;
        }
        lVar12 = *(long *)(this + 0x260);
        uVar11 = uVar2;
        if (uVar7 == uVar3) {
          FUN_10024f0bc();
          *(undefined1 *)(*(long *)(*(long *)(this + 0x260) + lVar15 + 8) + 0x103) = 0;
          local_188 = uVar13;
        }
        else {
          *(undefined1 *)(*(long *)(lVar12 + lVar15 + 8) + 0x103) = 1;
          lVar12 = *(long *)(lVar12 + lVar15 + 0x48);
          if (lVar12 != 0) {
            *(undefined1 *)(lVar12 + 0x103) = 1;
          }
        }
      }
    }
    uVar13 = uVar13 + 1;
    lVar15 = lVar15 + 0x70;
  } while (lVar15 != 0x460);
  if ((0 < iVar5) && (*(int *)(*(long *)(this + 0x228) + 0x5c) < 1)) {
    this[0x256] = (DlgLeaderBoard)0x1;
    return;
  }
  plVar10 = *(long **)(*(long *)(this + 0x228) + 0x48);
  local_180[0] = 0;
  if (plVar10 == (long *)0x0) {
    dVar16 = 0.0;
    goto LAB_10024f7e0;
  }
  local_118 = CONCAT62(local_118._2_6_,1);
  gameswf::tu_string::resize((tu_string *)&local_118,2);
  puVar14 = local_108;
  if (local_118._0_1_ != (tu_string)0xff) {
    puVar14 = (undefined8 *)((ulong)&local_118 | 1);
  }
  *(undefined1 *)((long)puVar14 + 2) = 0;
  *(undefined2 *)puVar14 = 0x795f;
  uStack_100 = uStack_100 & 0xfffffffffe000000 | 0xffffff;
  (**(code **)(*plVar10 + 0x40))(plVar10,&local_118,local_180);
  if (local_118._0_1_ == (tu_string)0xff) {
    gameswf::free_internal(local_108,(long)local_110);
  }
  dVar16 = (double)gameswf::as_value::to_number((as_value *)local_180);
  local_118 = CONCAT62(local_118._2_6_,1);
  gameswf::tu_string::resize((tu_string *)&local_118,7);
  puVar14 = local_108;
  if (local_118._0_1_ != (tu_string)0xff) {
    puVar14 = (undefined8 *)((ulong)&local_118 | 1);
  }
  *puVar14 = 0x7468676965685f;
  uStack_100 = uStack_100 & 0xfffffffffe000000 | 0xffffff;
  (**(code **)(*plVar10 + 0x40))(plVar10,&local_118,local_180);
  if (local_118._0_1_ == (tu_string)0xff) {
    gameswf::free_internal(local_108,(long)local_110);
  }
  dVar17 = (double)gameswf::as_value::to_number((as_value *)local_180);
  fVar19 = (float)dVar16;
  fVar20 = fVar19;
  if ((int)local_188 < 0) {
    if ((int)uVar11 <= (int)uVar7) {
      fVar18 = *(float *)(this + 0x2e8);
      goto LAB_10024f7d0;
    }
  }
  else {
    plVar10 = *(long **)(*(long *)(this + 0x260) + (ulong)local_188 * 0x70 + 8);
    local_118 = CONCAT62(local_118._2_6_,1);
    gameswf::tu_string::resize((tu_string *)&local_118,2);
    puVar14 = local_108;
    if (local_118._0_1_ != (tu_string)0xff) {
      puVar14 = (undefined8 *)((ulong)&local_118 | 1);
    }
    *(undefined1 *)((long)puVar14 + 2) = 0;
    *(undefined2 *)puVar14 = 0x795f;
    uStack_100 = uStack_100 & 0xfffffffffe000000 | 0xffffff;
    (**(code **)(*plVar10 + 0x40))(plVar10,&local_118,local_180);
    if (local_118._0_1_ == (tu_string)0xff) {
      gameswf::free_internal(local_108,(long)local_110);
    }
    dVar16 = (double)gameswf::as_value::to_number((as_value *)local_180);
    if (fVar19 <= (float)dVar16) {
      fVar20 = (float)dVar16;
    }
    fVar18 = *(float *)(this + 0x2e8);
    if (fVar19 + (float)dVar17 < fVar20 + fVar18) {
LAB_10024f7d0:
      fVar20 = ((fVar19 + (float)dVar17) - fVar18) + 6.0;
    }
  }
  dVar16 = (double)fVar20;
LAB_10024f7e0:
  gameswf::as_value::set_double((as_value *)local_180,dVar16);
  plVar10 = *(long **)(this + 0x280);
  local_118 = CONCAT62(local_118._2_6_,1);
  gameswf::tu_string::resize((tu_string *)&local_118,2);
  puVar14 = local_108;
  if (local_118._0_1_ != (tu_string)0xff) {
    puVar14 = (undefined8 *)((ulong)&local_118 | 1);
  }
  *(undefined1 *)((long)puVar14 + 2) = 0;
  *(undefined2 *)puVar14 = 0x795f;
  uStack_100 = uStack_100 & 0xfffffffffe000000 | 0xffffff;
  (**(code **)(*plVar10 + 0x38))(plVar10,&local_118,local_180);
  if (local_118._0_1_ == (tu_string)0xff) {
    gameswf::free_internal(local_108,(long)local_110);
  }
  gameswf::as_value::drop_refs((as_value *)local_180);
  return;
}

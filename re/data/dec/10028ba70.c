// ==== displayCallback @ 10028ba70 ====

/* DlgPVPTopList::displayCallback(int, int, long) */

void __thiscall
DlgPVPTopList::displayCallback(DlgPVPTopList *this,int param_1,int param_2,long param_3)

{
  size_t sVar1;
  size_t sVar2;
  string *psVar3;
  DlgPVPTopList *pDVar4;
  DlgPVPTopList DVar5;
  int iVar6;
  int iVar7;
  long lVar8;
  int *piVar9;
  long lVar10;
  long lVar11;
  long lVar12;
  long lVar13;
  long lVar14;
  long lVar15;
  long lVar16;
  long lVar17;
  int iVar18;
  int iVar19;
  long *plVar20;
  character *this_00;
  string *this_01;
  float fVar21;
  float fVar22;
  float fVar23;
  int local_178;
  int iStack_174;
  int local_170;
  int iStack_16c;
  int local_168;
  int local_164;
  int local_160;
  int local_15c;
  undefined8 local_158;
  long local_150;
  string *psStack_148;
  size_t local_140;
  ulong uStack_138;
  undefined2 local_130;
  undefined4 local_12c;
  undefined2 local_128;
  undefined4 local_124;
  undefined2 uStack_120;
  undefined2 uStack_11e;
  undefined2 local_11c;
  undefined2 uStack_11a;
  rect arStack_110 [8];
  float local_108;
  float fStack_104;
  char local_100 [136];
  long local_78;
  
  local_78 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (*(long *)PTR_s_instance_100f7db78 == 0) goto LAB_10028be80;
  this_00 = *(character **)(*(long *)(this + 0x228) + 0x48);
  if (this_00 == (character *)0x0) {
    fVar23 = 0.0;
    fVar22 = NAN;
  }
  else {
    (**(code **)(*(long *)this_00 + 0x260))(this_00,arStack_110);
    gameswf::rect::twips_to_pixels(arStack_110);
    lVar8 = gameswf::character::get_world_matrix(this_00);
    fVar23 = *(float *)(lVar8 + 0x14);
    fVar22 = (fStack_104 - local_108) + -0.7;
  }
  this_01 = (string *)((ulong)&local_150 | 8);
  psStack_148 = (string *)0x0;
  local_150 = 0;
  uStack_138 = 0;
  local_140 = 0;
  std::string::assign((char *)this_01);
  local_130 = 0xff00;
  local_12c = 0;
  local_128 = 0;
  local_124 = 0;
  uStack_120 = 0;
  uStack_11e = 0;
  local_11c = 0;
  uStack_11a = 0;
  local_158 = 0;
  FUN_10028bef4(*(undefined8 *)(this + 0x260),&local_158);
  if ((ulong)param_3 < 8) {
    if (*(int *)(this + 600) == 0) {
      plVar20 = &DAT_100fd75f0;
      piVar9 = &DAT_100fd75e8;
    }
    else {
      if (*(int *)(this + 600) != 2) goto LAB_10028be70;
      plVar20 = &DAT_100fd7608;
      piVar9 = &DAT_100fd75ec;
    }
    iVar7 = *piVar9;
    lVar8 = *plVar20;
    lVar10 = plVar20[1];
    iVar6 = ScrollCycle::GetElementItemData(*(ScrollCycle **)(this + 0x228),(int)param_3);
    if (iVar6 < 0) goto LAB_10028be70;
    if (iVar7 <= iVar6 && iVar6 < iVar7 + (int)((ulong)(lVar10 - lVar8) >> 3) * -0x49249249) {
      plVar20 = (long *)(*plVar20 + (ulong)(uint)(iVar6 - iVar7) * 0x38);
      local_150 = *plVar20;
      std::string::operator=(this_01,(string *)(plVar20 + 1));
      local_130 = (undefined2)plVar20[4];
      local_12c = *(undefined4 *)((long)plVar20 + 0x24);
      local_128 = (undefined2)plVar20[5];
      local_124 = *(undefined4 *)((long)plVar20 + 0x2c);
      lVar8 = plVar20[6];
      uStack_120 = (undefined2)lVar8;
      uStack_11e = (undefined2)((ulong)lVar8 >> 0x10);
      local_11c = (undefined2)((ulong)lVar8 >> 0x20);
      uStack_11a = (undefined2)((ulong)lVar8 >> 0x30);
    }
LAB_10028bd4c:
    if (local_150 != 0) {
      iVar19 = (int)(_scaling_X * (float)param_1);
      iVar18 = (int)(_scaling_Y * (float)param_2);
      iVar7 = (int)(_scaling_X * (float)(int)local_158) + iVar19;
      iVar6 = (int)(_scaling_Y * (float)local_158._4_4_) + iVar18;
      local_164 = iVar18;
      local_15c = iVar6;
      if (param_3 != 8) {
        fVar23 = fVar23 / 20.0 + 0.7;
        fVar21 = fVar23 * _scaling_Y;
        if ((float)iVar18 < fVar21) {
          local_164 = (int)fVar21;
        }
        fVar22 = (fVar23 + fVar22) * _scaling_Y;
        if (fVar22 < (float)iVar6) {
          local_15c = (int)fVar22;
        }
      }
      local_168 = iVar19;
      local_160 = iVar7;
      if ((byte)local_130 - 1 < 4) {
        local_100[0x68] = '\0';
        local_100[0x69] = '\0';
        local_100[0x6a] = '\0';
        local_100[0x6b] = '\0';
        local_100[0x6c] = '\0';
        local_100[0x6d] = '\0';
        local_100[0x6e] = '\0';
        local_100[0x6f] = '\0';
        local_100[0x60] = '\0';
        local_100[0x61] = '\0';
        local_100[0x62] = '\0';
        local_100[99] = '\0';
        local_100[100] = '\0';
        local_100[0x65] = '\0';
        local_100[0x66] = '\0';
        local_100[0x67] = '\0';
        local_100[0x78] = '\0';
        local_100[0x79] = '\0';
        local_100[0x7a] = '\0';
        local_100[0x7b] = '\0';
        local_100[0x7c] = '\0';
        local_100[0x7d] = '\0';
        local_100[0x7e] = '\0';
        local_100[0x7f] = '\0';
        local_100[0x70] = '\0';
        local_100[0x71] = '\0';
        local_100[0x72] = '\0';
        local_100[0x73] = '\0';
        local_100[0x74] = '\0';
        local_100[0x75] = '\0';
        local_100[0x76] = '\0';
        local_100[0x77] = '\0';
        local_100[0x48] = '\0';
        local_100[0x49] = '\0';
        local_100[0x4a] = '\0';
        local_100[0x4b] = '\0';
        local_100[0x4c] = '\0';
        local_100[0x4d] = '\0';
        local_100[0x4e] = '\0';
        local_100[0x4f] = '\0';
        local_100[0x40] = '\0';
        local_100[0x41] = '\0';
        local_100[0x42] = '\0';
        local_100[0x43] = '\0';
        local_100[0x44] = '\0';
        local_100[0x45] = '\0';
        local_100[0x46] = '\0';
        local_100[0x47] = '\0';
        local_100[0x58] = '\0';
        local_100[0x59] = '\0';
        local_100[0x5a] = '\0';
        local_100[0x5b] = '\0';
        local_100[0x5c] = '\0';
        local_100[0x5d] = '\0';
        local_100[0x5e] = '\0';
        local_100[0x5f] = '\0';
        local_100[0x50] = '\0';
        local_100[0x51] = '\0';
        local_100[0x52] = '\0';
        local_100[0x53] = '\0';
        local_100[0x54] = '\0';
        local_100[0x55] = '\0';
        local_100[0x56] = '\0';
        local_100[0x57] = '\0';
        local_100[0x28] = '\0';
        local_100[0x29] = '\0';
        local_100[0x2a] = '\0';
        local_100[0x2b] = '\0';
        local_100[0x2c] = '\0';
        local_100[0x2d] = '\0';
        local_100[0x2e] = '\0';
        local_100[0x2f] = '\0';
        local_100[0x20] = '\0';
        local_100[0x21] = '\0';
        local_100[0x22] = '\0';
        local_100[0x23] = '\0';
        local_100[0x24] = '\0';
        local_100[0x25] = '\0';
        local_100[0x26] = '\0';
        local_100[0x27] = '\0';
        local_100[0x38] = '\0';
        local_100[0x39] = '\0';
        local_100[0x3a] = '\0';
        local_100[0x3b] = '\0';
        local_100[0x3c] = '\0';
        local_100[0x3d] = '\0';
        local_100[0x3e] = '\0';
        local_100[0x3f] = '\0';
        local_100[0x30] = '\0';
        local_100[0x31] = '\0';
        local_100[0x32] = '\0';
        local_100[0x33] = '\0';
        local_100[0x34] = '\0';
        local_100[0x35] = '\0';
        local_100[0x36] = '\0';
        local_100[0x37] = '\0';
        local_100[0x18] = '\0';
        local_100[0x19] = '\0';
        local_100[0x1a] = '\0';
        local_100[0x1b] = '\0';
        local_100[0x1c] = '\0';
        local_100[0x1d] = '\0';
        local_100[0x1e] = '\0';
        local_100[0x1f] = '\0';
        local_100[0x10] = '\0';
        local_100[0x11] = '\0';
        local_100[0x12] = '\0';
        local_100[0x13] = '\0';
        local_100[0x14] = '\0';
        local_100[0x15] = '\0';
        local_100[0x16] = '\0';
        local_100[0x17] = '\0';
        local_100[8] = '\0';
        local_100[9] = '\0';
        local_100[10] = '\0';
        local_100[0xb] = '\0';
        local_100[0xc] = '\0';
        local_100[0xd] = '\0';
        local_100[0xe] = '\0';
        local_100[0xf] = '\0';
        local_100[0] = '\0';
        local_100[1] = '\0';
        local_100[2] = '\0';
        local_100[3] = '\0';
        local_100[4] = '\0';
        local_100[5] = '\0';
        local_100[6] = '\0';
        local_100[7] = '\0';
        _strcpy(local_100,(&_s_class_icon)[(uint)(byte)local_130]);
        local_178 = iVar19;
        iStack_174 = iVar18;
        local_170 = iVar7;
        iStack_16c = iVar6;
        drawIconCallBack(&local_178,&local_168,*(undefined8 *)(_s_irrDevice + 0x20),local_100,0);
      }
    }
  }
  else {
    if (param_3 != 8) goto LAB_10028bd4c;
    if (*(int *)(this + 600) == 2) {
      local_150 = *(long *)(this + 0x330);
      std::string::operator=(this_01,(string *)(this + 0x338));
      lVar8 = 0x366;
      lVar10 = 0x364;
      lVar11 = 0x362;
      lVar12 = 0x360;
      lVar13 = 0x35c;
      lVar14 = 0x358;
      lVar15 = 0x354;
      lVar16 = 0x351;
      lVar17 = 0x350;
LAB_10028bcb0:
      local_130 = CONCAT11(this[lVar16],this[lVar17]);
      local_12c = *(undefined4 *)(this + lVar15);
      local_128 = *(undefined2 *)(this + lVar14);
      local_124 = *(undefined4 *)(this + lVar13);
      uStack_120 = *(undefined2 *)(this + lVar12);
      uStack_11e = *(undefined2 *)(this + lVar11);
      local_11c = *(undefined2 *)(this + lVar10);
      uStack_11a = *(undefined2 *)(this + lVar8);
    }
    else if (*(int *)(this + 600) == 0) {
      local_150 = *(long *)(this + 0x2f8);
      std::string::operator=(this_01,(string *)(this + 0x300));
      lVar8 = 0x32e;
      lVar10 = 0x32c;
      lVar11 = 0x32a;
      lVar12 = 0x328;
      lVar13 = 0x324;
      lVar14 = 800;
      lVar15 = 0x31c;
      lVar16 = 0x319;
      lVar17 = 0x318;
      goto LAB_10028bcb0;
    }
    sVar1 = local_140;
    if (-1 < (long)uStack_138) {
      sVar1 = uStack_138 >> 0x38;
    }
    DVar5 = this[0x2f7];
    sVar2 = *(size_t *)(this + 0x2e8);
    if (-1 < (char)DVar5) {
      sVar2 = (ulong)(byte)DVar5;
    }
    if (sVar1 == sVar2) {
      psVar3 = psStack_148;
      if (-1 < (long)uStack_138) {
        psVar3 = this_01;
      }
      pDVar4 = *(DlgPVPTopList **)(this + 0x2e0);
      if (-1 < (char)DVar5) {
        pDVar4 = this + 0x2e0;
      }
      iVar7 = _memcmp(psVar3,pDVar4,sVar1);
      if (iVar7 == 0) goto LAB_10028bd4c;
    }
  }
LAB_10028be70:
  if ((long)uStack_138 < 0) {
    operator_delete(psStack_148);
  }
LAB_10028be80:
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_78) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

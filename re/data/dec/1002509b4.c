// ==== displayCallback @ 1002509b4 ====

/* DlgLeaderBoard::displayCallback(int, int, long) */

void __thiscall
DlgLeaderBoard::displayCallback(DlgLeaderBoard *this,int param_1,int param_2,long param_3)

{
  long lVar1;
  undefined *puVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  long lVar6;
  long *plVar7;
  int *piVar8;
  matrix *pmVar9;
  Item *this_00;
  int iVar10;
  character *this_01;
  float fVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  undefined8 uVar15;
  int iVar16;
  float unaff_s8;
  undefined8 local_1a0;
  undefined8 uStack_198;
  undefined8 local_190;
  float local_188;
  float fStack_184;
  undefined8 local_180;
  float local_178;
  float fStack_174;
  void *local_170;
  undefined8 uStack_168;
  long local_160;
  byte local_158;
  void *local_150;
  undefined8 uStack_148;
  long local_140;
  undefined4 local_138;
  undefined8 local_130;
  undefined8 uStack_128;
  rect arStack_120 [8];
  float local_118;
  float fStack_114;
  char local_110 [37];
  undefined3 uStack_eb;
  undefined5 uStack_e8;
  undefined3 uStack_e3;
  undefined5 uStack_e0;
  undefined3 uStack_db;
  undefined5 uStack_d8;
  undefined3 uStack_d3;
  undefined5 local_d0;
  undefined3 uStack_cb;
  undefined5 uStack_c8;
  undefined3 uStack_c3;
  undefined5 uStack_c0;
  undefined3 uStack_bb;
  undefined5 uStack_b8;
  undefined3 uStack_b3;
  undefined5 local_b0;
  undefined3 uStack_ab;
  undefined5 uStack_a8;
  undefined3 uStack_a3;
  undefined5 local_a0;
  undefined3 uStack_9b;
  undefined8 uStack_98;
  long local_88;
  
  local_88 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (*(long *)PTR_s_instance_100f7db78 == 0) goto LAB_1002510b0;
  this_01 = *(character **)(*(long *)(this + 0x228) + 0x48);
  if (this_01 == (character *)0x0) {
    fVar12 = 0.0;
  }
  else {
    (**(code **)(*(long *)this_01 + 0x260))(this_01,arStack_120);
    gameswf::rect::twips_to_pixels(arStack_120);
    lVar6 = gameswf::character::get_world_matrix(this_01);
    fVar12 = *(float *)(lVar6 + 0x14);
    unaff_s8 = fStack_114 - local_118;
  }
  puVar2 = PTR_s_instance_100f7da78;
  local_130 = 0;
  uStack_128 = 0;
  fVar12 = fVar12 / 20.0;
  iVar4 = (int)param_3;
  if ((ulong)param_3 < 10) {
    plVar7 = (long *)CLeaderBoard::GetDataVec
                               (*(CLeaderBoard **)PTR_s_instance_100f7da78,*(ushort *)(this + 600));
    lVar6 = *plVar7;
    lVar1 = plVar7[1];
    iVar3 = CLeaderBoard::GetStartIndex((ushort)*(undefined8 *)puVar2);
    iVar4 = ScrollCycle::GetElementItemData(*(ScrollCycle **)(this + 0x228),iVar4);
    if (iVar4 < 0) goto LAB_1002510b0;
    local_170 = (void *)0x0;
    uStack_168 = 0;
    local_160 = 0;
    local_150 = (void *)0x0;
    uStack_148 = 0;
    local_140 = 0;
    local_180 = 0;
    local_178 = 0.0;
    std::string::assign((char *)&local_170);
    local_158 = 0;
    std::string::assign((char *)&local_150);
    local_138 = 0;
    if ((iVar3 <= iVar4) && (iVar4 < iVar3 + (int)((ulong)(lVar1 - lVar6) >> 4) * -0x33333333)) {
      plVar7 = (long *)(*plVar7 + (ulong)(uint)(iVar4 - iVar3) * 0x50);
      local_180 = *plVar7;
      local_158 = *(byte *)(plVar7 + 5);
      local_178 = *(float *)(plVar7 + 1);
      std::string::operator=((string *)&local_170,(string *)(plVar7 + 2));
      std::string::operator=((string *)&local_150,(string *)(plVar7 + 6));
      local_138 = (undefined4)plVar7[9];
    }
    if ((local_180 != 0) &&
       (uVar5 = CLeaderBoard::GetSelfDataIndex(*(CLeaderBoard **)puVar2,*(ushort *)(this + 600)),
       uVar5 != iVar4 - iVar3)) {
      local_1a0 = 0;
      FUN_100251230(*(undefined8 *)(this + 0x260),&local_1a0);
      iVar3 = (int)(_scaling_X * (float)param_1);
      iVar10 = (int)(_scaling_Y * (float)param_2);
      fVar11 = (float)((int)(_scaling_X * (float)(int)local_1a0) + iVar3);
      fVar14 = (float)((int)(_scaling_Y * (float)local_1a0._4_4_) + iVar10);
      iVar4 = iVar10;
      if ((float)(int)(_scaling_Y * (float)param_2) < fVar12 * _scaling_Y) {
        iVar4 = (int)(fVar12 * _scaling_Y);
      }
      local_130 = CONCAT44(iVar4,iVar3);
      fVar13 = (fVar12 + unaff_s8) * _scaling_Y;
      fVar12 = fVar14;
      if (fVar13 < (float)(int)fVar14) {
        fVar12 = (float)(int)fVar13;
      }
      uStack_128 = CONCAT44(fVar12,fVar11);
      uStack_a8 = 0;
      uStack_a3 = 0;
      local_b0 = 0;
      uStack_ab = 0;
      uStack_98 = 0;
      local_a0 = 0;
      uStack_9b = 0;
      uStack_c8 = 0;
      uStack_c3 = 0;
      local_d0 = 0;
      uStack_cb = 0;
      uStack_b8 = 0;
      uStack_b3 = 0;
      uStack_c0 = 0;
      uStack_bb = 0;
      uStack_e8 = 0;
      uStack_e3 = 0;
      local_110[0x20] = '\0';
      local_110[0x21] = '\0';
      local_110[0x22] = '\0';
      local_110[0x23] = '\0';
      local_110[0x24] = '\0';
      uStack_eb = 0;
      uStack_d8 = 0;
      uStack_d3 = 0;
      uStack_e0 = 0;
      uStack_db = 0;
      local_110[8] = '\0';
      local_110[9] = '\0';
      local_110[10] = '\0';
      local_110[0xb] = '\0';
      local_110[0xc] = '\0';
      local_110[0xd] = '\0';
      local_110[0xe] = '\0';
      local_110[0xf] = '\0';
      local_110[0] = '\0';
      local_110[1] = '\0';
      local_110[2] = '\0';
      local_110[3] = '\0';
      local_110[4] = '\0';
      local_110[5] = '\0';
      local_110[6] = '\0';
      local_110[7] = '\0';
      local_110[0x18] = '\0';
      local_110[0x19] = '\0';
      local_110[0x1a] = '\0';
      local_110[0x1b] = '\0';
      local_110[0x1c] = '\0';
      local_110[0x1d] = '\0';
      local_110[0x1e] = '\0';
      local_110[0x1f] = '\0';
      local_110[0x10] = '\0';
      local_110[0x11] = '\0';
      local_110[0x12] = '\0';
      local_110[0x13] = '\0';
      local_110[0x14] = '\0';
      local_110[0x15] = '\0';
      local_110[0x16] = '\0';
      local_110[0x17] = '\0';
      if (local_158 - 1 < 4) {
        _strcpy(local_110,(&_class_icon)[(uint)local_158]);
        local_190 = CONCAT44(iVar10,iVar3);
        local_188 = fVar11;
        fStack_184 = fVar14;
        drawIconCallBack(&local_190,&local_130,*(undefined8 *)(_s_irrDevice + 0x20),local_110,0);
      }
    }
  }
  else {
    if (9 < param_3 - 100U) {
      if (param_3 == 200) {
        plVar7 = (long *)CLeaderBoard::GetSelfData
                                   (*(CLeaderBoard **)PTR_s_instance_100f7da78,
                                    *(ushort *)(this + 600));
        if ((plVar7 != (long *)0x0) && (*plVar7 != 0)) {
          local_190 = 0;
          FUN_100251230(this + 0x278,&local_190);
          iVar4 = (int)(_scaling_X * (float)param_1);
          iVar3 = (int)(_scaling_Y * (float)param_2);
          fVar12 = (float)((int)(_scaling_X * (float)(int)(float)local_190) + iVar4);
          fVar11 = (float)((int)(_scaling_Y * (float)*(int *)((ulong)&local_190 | 4)) + iVar3);
          local_130 = CONCAT44(iVar3,iVar4);
          uStack_128 = CONCAT44(fVar11,fVar12);
          uStack_a8 = 0;
          uStack_a3 = 0;
          local_b0 = 0;
          uStack_ab = 0;
          uStack_98 = 0;
          local_a0 = 0;
          uStack_9b = 0;
          uStack_c8 = 0;
          uStack_c3 = 0;
          local_d0 = 0;
          uStack_cb = 0;
          uStack_b8 = 0;
          uStack_b3 = 0;
          uStack_c0 = 0;
          uStack_bb = 0;
          uStack_e8 = 0;
          uStack_e3 = 0;
          local_110[0x20] = '\0';
          local_110[0x21] = '\0';
          local_110[0x22] = '\0';
          local_110[0x23] = '\0';
          local_110[0x24] = '\0';
          uStack_eb = 0;
          uStack_d8 = 0;
          uStack_d3 = 0;
          uStack_e0 = 0;
          uStack_db = 0;
          local_110[8] = '\0';
          local_110[9] = '\0';
          local_110[10] = '\0';
          local_110[0xb] = '\0';
          local_110[0xc] = '\0';
          local_110[0xd] = '\0';
          local_110[0xe] = '\0';
          local_110[0xf] = '\0';
          local_110[0] = '\0';
          local_110[1] = '\0';
          local_110[2] = '\0';
          local_110[3] = '\0';
          local_110[4] = '\0';
          local_110[5] = '\0';
          local_110[6] = '\0';
          local_110[7] = '\0';
          local_110[0x18] = '\0';
          local_110[0x19] = '\0';
          local_110[0x1a] = '\0';
          local_110[0x1b] = '\0';
          local_110[0x1c] = '\0';
          local_110[0x1d] = '\0';
          local_110[0x1e] = '\0';
          local_110[0x1f] = '\0';
          local_110[0x10] = '\0';
          local_110[0x11] = '\0';
          local_110[0x12] = '\0';
          local_110[0x13] = '\0';
          local_110[0x14] = '\0';
          local_110[0x15] = '\0';
          local_110[0x16] = '\0';
          local_110[0x17] = '\0';
          if (*(byte *)(plVar7 + 5) - 1 < 4) {
            _strcpy(local_110,(&_class_icon)[(uint)*(byte *)(plVar7 + 5)]);
            local_180 = CONCAT44(iVar3,iVar4);
            local_178 = fVar12;
            fStack_174 = fVar11;
            drawIconCallBack(&local_180,&local_130,*(undefined8 *)(_s_irrDevice + 0x20),local_110,0)
            ;
          }
        }
      }
      else if (param_3 - 10000U < 3) {
        plVar7 = (long *)RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),"itemIcon1",
                                        *(character **)(this + (ulong)(iVar4 - 10000U) * 8 + 0x360))
        ;
        if (plVar7 != (long *)0x0) {
          (**(code **)(*plVar7 + 0x260))(plVar7,&local_180);
          if ((character *)plVar7[0xf] != (character *)0x0) {
            piVar8 = (int *)plVar7[0xe];
            if ((*(byte *)(piVar8 + 1) & 1) == 0) {
              iVar3 = *piVar8;
              *piVar8 = iVar3 + -1;
              if (iVar3 + -1 == 0) {
                gameswf::free_internal(piVar8,0);
              }
              plVar7[0xe] = 0;
              plVar7[0xf] = 0;
            }
            else {
              pmVar9 = (matrix *)gameswf::character::get_world_matrix((character *)plVar7[0xf]);
              gameswf::matrix::transform(pmVar9,(rect *)&local_180);
            }
          }
          fVar14 = _scaling_X * (float)param_1;
          fVar13 = _scaling_Y * (float)param_2;
          fVar12 = (float)(int)(_scaling_X *
                               (float)(param_1 +
                                      (int)(((local_180._4_4_ - (float)local_180) + 0.5) / 20.0)));
          fVar11 = (float)(int)(_scaling_Y *
                               (float)(param_2 + (int)(((fStack_174 - local_178) + 0.5) / 20.0)));
          local_130 = CONCAT44((int)fVar13,(int)fVar14);
          uStack_128 = CONCAT44(fVar11,fVar12);
          uStack_a8 = 0;
          uStack_a3 = 0;
          local_b0 = 0;
          uStack_ab = 0;
          uStack_98 = 0;
          local_a0 = 0;
          uStack_9b = 0;
          uStack_c8 = 0;
          uStack_c3 = 0;
          local_d0 = 0;
          uStack_cb = 0;
          uStack_b8 = 0;
          uStack_b3 = 0;
          uStack_c0 = 0;
          uStack_bb = 0;
          uStack_e8 = 0;
          uStack_e3 = 0;
          local_110[0x20] = '\0';
          local_110[0x21] = '\0';
          local_110[0x22] = '\0';
          local_110[0x23] = '\0';
          local_110[0x24] = '\0';
          uStack_eb = 0;
          uStack_d8 = 0;
          uStack_d3 = 0;
          uStack_e0 = 0;
          uStack_db = 0;
          local_110[8] = '\0';
          local_110[9] = '\0';
          local_110[10] = '\0';
          local_110[0xb] = '\0';
          local_110[0xc] = '\0';
          local_110[0xd] = '\0';
          local_110[0xe] = '\0';
          local_110[0xf] = '\0';
          local_110[0] = '\0';
          local_110[1] = '\0';
          local_110[2] = '\0';
          local_110[3] = '\0';
          local_110[4] = '\0';
          local_110[5] = '\0';
          local_110[6] = '\0';
          local_110[7] = '\0';
          local_110[0x18] = '\0';
          local_110[0x19] = '\0';
          local_110[0x1a] = '\0';
          local_110[0x1b] = '\0';
          local_110[0x1c] = '\0';
          local_110[0x1d] = '\0';
          local_110[0x1e] = '\0';
          local_110[0x1f] = '\0';
          local_110[0x10] = '\0';
          local_110[0x11] = '\0';
          local_110[0x12] = '\0';
          local_110[0x13] = '\0';
          local_110[0x14] = '\0';
          local_110[0x15] = '\0';
          local_110[0x16] = '\0';
          local_110[0x17] = '\0';
          this_00 = (Item *)CLeaderBoard::GetShowItem
                                      (*(CLeaderBoard **)PTR_s_instance_100f7da78,iVar4 - 10000U,
                                       *(ushort *)(this + 600));
          if (this_00 != (Item *)0x0) {
            Item::GetIconName(this_00,local_110);
            local_190 = CONCAT44((int)fVar13,(int)fVar14);
            local_188 = fVar12;
            fStack_184 = fVar11;
            drawIconCallBack(&local_190,&local_130,*(undefined8 *)(_s_irrDevice + 0x20),local_110,0)
            ;
          }
        }
      }
      goto LAB_1002510b0;
    }
    plVar7 = (long *)CLeaderBoard::GetDataVec
                               (*(CLeaderBoard **)PTR_s_instance_100f7da78,*(ushort *)(this + 600));
    lVar6 = *plVar7;
    lVar1 = plVar7[1];
    iVar3 = CLeaderBoard::GetStartIndex((ushort)*(undefined8 *)puVar2);
    uVar5 = iVar4 - 100;
    iVar4 = ScrollCycle::GetElementItemData(*(ScrollCycle **)(this + 0x228),uVar5);
    if (iVar4 < 0) goto LAB_1002510b0;
    local_170 = (void *)0x0;
    uStack_168 = 0;
    local_160 = 0;
    local_150 = (void *)0x0;
    uStack_148 = 0;
    local_140 = 0;
    local_180 = 0;
    local_178 = 0.0;
    std::string::assign((char *)&local_170);
    local_158 = 0;
    std::string::assign((char *)&local_150);
    local_138 = 0;
    if ((iVar3 <= iVar4) && (iVar4 < iVar3 + (int)((ulong)(lVar1 - lVar6) >> 4) * -0x33333333)) {
      plVar7 = (long *)(*plVar7 + (ulong)(uint)(iVar4 - iVar3) * 0x50);
      local_180 = *plVar7;
      local_158 = *(byte *)(plVar7 + 5);
      local_178 = *(float *)(plVar7 + 1);
      std::string::operator=((string *)&local_170,(string *)(plVar7 + 2));
      std::string::operator=((string *)&local_150,(string *)(plVar7 + 6));
      local_138 = (undefined4)plVar7[9];
    }
    if (local_180 != 0) {
      plVar7 = *(long **)(*(long *)(this + 0x260) + (ulong)uVar5 * 0x70 + 0x50);
      (**(code **)(*plVar7 + 0x260))(plVar7,&local_190);
      lVar6 = *(long *)(*(long *)(this + 0x260) + (ulong)uVar5 * 0x70 + 0x50);
      if (*(character **)(lVar6 + 0x78) != (character *)0x0) {
        piVar8 = *(int **)(lVar6 + 0x70);
        if ((*(byte *)(piVar8 + 1) & 1) == 0) {
          iVar4 = *piVar8;
          *piVar8 = iVar4 + -1;
          if (iVar4 + -1 == 0) {
            gameswf::free_internal(piVar8,0);
          }
          *(undefined8 *)(lVar6 + 0x70) = 0;
          *(undefined8 *)(lVar6 + 0x78) = 0;
        }
        else {
          pmVar9 = (matrix *)gameswf::character::get_world_matrix(*(character **)(lVar6 + 0x78));
          gameswf::matrix::transform(pmVar9,(rect *)&local_190);
        }
      }
      uVar15 = NEON_fmov(0x41a00000,4);
      fVar11 = (float)((ulong)uVar15 >> 0x20);
      iVar4 = (int)(((float)local_190 / (float)uVar15) * _scaling_X);
      iVar3 = (int)((local_188 / fVar11) * _scaling_Y);
      local_1a0 = CONCAT44(iVar3,iVar4);
      uVar15 = NEON_scvtf(CONCAT44((int)(((fStack_184 - local_188) + 0.5) / fVar11),
                                   (int)(((local_190._4_4_ - (float)local_190) + 0.5) /
                                        (float)uVar15)),4);
      iVar10 = (int)(_scaling_X * (float)uVar15) + iVar4;
      iVar16 = (int)(_scaling_Y * (float)((ulong)uVar15 >> 0x20)) + iVar3;
      local_130 = local_1a0;
      if ((float)iVar3 < fVar12 * _scaling_Y) {
        local_130 = CONCAT44((int)(fVar12 * _scaling_Y),iVar4);
      }
      fVar12 = (fVar12 + unaff_s8) * _scaling_Y;
      iVar4 = iVar16;
      if (fVar12 < (float)iVar16) {
        iVar4 = (int)fVar12;
      }
      uStack_128 = CONCAT44(iVar4,iVar10);
      uStack_98 = 0;
      uStack_9b = 0;
      uStack_a3 = 0;
      local_a0 = 0;
      uStack_ab = 0;
      uStack_a8 = 0;
      uStack_b3 = 0;
      local_b0 = 0;
      uStack_bb = 0;
      uStack_b8 = 0;
      uStack_c3 = 0;
      uStack_c0 = 0;
      uStack_cb = 0;
      uStack_c8 = 0;
      uStack_d3 = 0;
      local_d0 = 0;
      uStack_db = 0;
      uStack_d8 = 0;
      uStack_e3 = 0;
      uStack_e0 = 0;
      uStack_eb = 0;
      uStack_e8 = 0;
      local_110[8] = s_ui_icons_topbar_ui_topbar_friend_100c9b54f[8];
      local_110[9] = s_ui_icons_topbar_ui_topbar_friend_100c9b54f[9];
      local_110[10] = s_ui_icons_topbar_ui_topbar_friend_100c9b54f[10];
      local_110[0xb] = s_ui_icons_topbar_ui_topbar_friend_100c9b54f[0xb];
      local_110[0xc] = s_ui_icons_topbar_ui_topbar_friend_100c9b54f[0xc];
      local_110[0xd] = s_ui_icons_topbar_ui_topbar_friend_100c9b54f[0xd];
      local_110[0xe] = s_ui_icons_topbar_ui_topbar_friend_100c9b54f[0xe];
      local_110[0xf] = s_ui_icons_topbar_ui_topbar_friend_100c9b54f[0xf];
      local_110[0] = s_ui_icons_topbar_ui_topbar_friend_100c9b54f[0];
      local_110[1] = s_ui_icons_topbar_ui_topbar_friend_100c9b54f[1];
      local_110[2] = s_ui_icons_topbar_ui_topbar_friend_100c9b54f[2];
      local_110[3] = s_ui_icons_topbar_ui_topbar_friend_100c9b54f[3];
      local_110[4] = s_ui_icons_topbar_ui_topbar_friend_100c9b54f[4];
      local_110[5] = s_ui_icons_topbar_ui_topbar_friend_100c9b54f[5];
      local_110[6] = s_ui_icons_topbar_ui_topbar_friend_100c9b54f[6];
      local_110[7] = s_ui_icons_topbar_ui_topbar_friend_100c9b54f[7];
      local_110[0x18] = s_ui_icons_topbar_ui_topbar_friend_100c9b54f[0x18];
      local_110[0x19] = s_ui_icons_topbar_ui_topbar_friend_100c9b54f[0x19];
      local_110[0x1a] = s_ui_icons_topbar_ui_topbar_friend_100c9b54f[0x1a];
      local_110[0x1b] = s_ui_icons_topbar_ui_topbar_friend_100c9b54f[0x1b];
      local_110[0x1c] = s_ui_icons_topbar_ui_topbar_friend_100c9b54f[0x1c];
      local_110[0x10] = s_ui_icons_topbar_ui_topbar_friend_100c9b54f[0x10];
      local_110[0x11] = s_ui_icons_topbar_ui_topbar_friend_100c9b54f[0x11];
      local_110[0x12] = s_ui_icons_topbar_ui_topbar_friend_100c9b54f[0x12];
      local_110[0x13] = s_ui_icons_topbar_ui_topbar_friend_100c9b54f[0x13];
      local_110[0x14] = s_ui_icons_topbar_ui_topbar_friend_100c9b54f[0x14];
      local_110[0x15] = s_ui_icons_topbar_ui_topbar_friend_100c9b54f[0x15];
      local_110[0x16] = s_ui_icons_topbar_ui_topbar_friend_100c9b54f[0x16];
      local_110[0x17] = s_ui_icons_topbar_ui_topbar_friend_100c9b54f[0x17];
      local_110[0x1d] = s_ui_icons_topbar_ui_topbar_friend_100c9b54f[0x1d];
      local_110[0x1e] = s_ui_icons_topbar_ui_topbar_friend_100c9b54f[0x1e];
      local_110[0x1f] = s_ui_icons_topbar_ui_topbar_friend_100c9b54f[0x1f];
      local_110[0x20] = s_ui_icons_topbar_ui_topbar_friend_100c9b54f[0x20];
      local_110[0x21] = s_ui_icons_topbar_ui_topbar_friend_100c9b54f[0x21];
      local_110[0x22] = s_ui_icons_topbar_ui_topbar_friend_100c9b54f[0x22];
      local_110[0x23] = s_ui_icons_topbar_ui_topbar_friend_100c9b54f[0x23];
      local_110[0x24] = s_ui_icons_topbar_ui_topbar_friend_100c9b54f[0x24];
      uStack_198 = CONCAT44(iVar16,iVar10);
      drawIconCallBack(&local_1a0,&local_130,*(undefined8 *)(_s_irrDevice + 0x20),local_110,0);
    }
  }
  if (local_140 < 0) {
    operator_delete(local_150);
  }
  if (local_160 < 0) {
    operator_delete(local_170);
  }
LAB_1002510b0:
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_88) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}

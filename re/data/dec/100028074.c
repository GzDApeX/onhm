// ==== HandleDuel @ 100028074 ====

/* CGameSession::HandleDuel(INetPacket&) */

void __thiscall CGameSession::HandleDuel(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  ushort uVar2;
  undefined *puVar3;
  float fVar4;
  int iVar5;
  Hero *pHVar6;
  Unit *pUVar7;
  CGameSession *this_00;
  undefined8 uVar8;
  long lVar9;
  void *pvVar10;
  char *pcVar11;
  ulonglong uVar12;
  bool bVar13;
  long lVar14;
  ulonglong uVar15;
  ulong uVar16;
  long *plVar17;
  undefined8 uVar18;
  CPhysics *this_01;
  DlgDuel *this_02;
  ulonglong uVar19;
  ulong uVar20;
  ulonglong unaff_x21;
  ulong uVar21;
  undefined4 uVar22;
  float fVar23;
  float fVar24;
  undefined8 *puVar25;
  void *local_298;
  undefined8 uStack_290;
  long local_288;
  undefined8 local_280;
  undefined8 uStack_278;
  ulong local_270;
  char local_180 [264];
  long local_78;
  
  local_78 = *(long *)PTR____stack_chk_guard_100f7c500;
  local_180[0xe8] = '\0';
  local_180[0xe9] = '\0';
  local_180[0xea] = '\0';
  local_180[0xeb] = '\0';
  local_180[0xec] = '\0';
  local_180[0xed] = '\0';
  local_180[0xee] = '\0';
  local_180[0xef] = '\0';
  local_180[0xe0] = '\0';
  local_180[0xe1] = '\0';
  local_180[0xe2] = '\0';
  local_180[0xe3] = '\0';
  local_180[0xe4] = '\0';
  local_180[0xe5] = '\0';
  local_180[0xe6] = '\0';
  local_180[0xe7] = '\0';
  local_180[0xf8] = '\0';
  local_180[0xf9] = '\0';
  local_180[0xfa] = '\0';
  local_180[0xfb] = '\0';
  local_180[0xfc] = '\0';
  local_180[0xfd] = '\0';
  local_180[0xfe] = '\0';
  local_180[0xff] = '\0';
  local_180[0xf0] = '\0';
  local_180[0xf1] = '\0';
  local_180[0xf2] = '\0';
  local_180[0xf3] = '\0';
  local_180[0xf4] = '\0';
  local_180[0xf5] = '\0';
  local_180[0xf6] = '\0';
  local_180[0xf7] = '\0';
  local_180[200] = '\0';
  local_180[0xc9] = '\0';
  local_180[0xca] = '\0';
  local_180[0xcb] = '\0';
  local_180[0xcc] = '\0';
  local_180[0xcd] = '\0';
  local_180[0xce] = '\0';
  local_180[0xcf] = '\0';
  local_180[0xc0] = '\0';
  local_180[0xc1] = '\0';
  local_180[0xc2] = '\0';
  local_180[0xc3] = '\0';
  local_180[0xc4] = '\0';
  local_180[0xc5] = '\0';
  local_180[0xc6] = '\0';
  local_180[199] = '\0';
  local_180[0xd8] = '\0';
  local_180[0xd9] = '\0';
  local_180[0xda] = '\0';
  local_180[0xdb] = '\0';
  local_180[0xdc] = '\0';
  local_180[0xdd] = '\0';
  local_180[0xde] = '\0';
  local_180[0xdf] = '\0';
  local_180[0xd0] = '\0';
  local_180[0xd1] = '\0';
  local_180[0xd2] = '\0';
  local_180[0xd3] = '\0';
  local_180[0xd4] = '\0';
  local_180[0xd5] = '\0';
  local_180[0xd6] = '\0';
  local_180[0xd7] = '\0';
  local_180[0xa8] = '\0';
  local_180[0xa9] = '\0';
  local_180[0xaa] = '\0';
  local_180[0xab] = '\0';
  local_180[0xac] = '\0';
  local_180[0xad] = '\0';
  local_180[0xae] = '\0';
  local_180[0xaf] = '\0';
  local_180[0xa0] = '\0';
  local_180[0xa1] = '\0';
  local_180[0xa2] = '\0';
  local_180[0xa3] = '\0';
  local_180[0xa4] = '\0';
  local_180[0xa5] = '\0';
  local_180[0xa6] = '\0';
  local_180[0xa7] = '\0';
  local_180[0xb8] = '\0';
  local_180[0xb9] = '\0';
  local_180[0xba] = '\0';
  local_180[0xbb] = '\0';
  local_180[0xbc] = '\0';
  local_180[0xbd] = '\0';
  local_180[0xbe] = '\0';
  local_180[0xbf] = '\0';
  local_180[0xb0] = '\0';
  local_180[0xb1] = '\0';
  local_180[0xb2] = '\0';
  local_180[0xb3] = '\0';
  local_180[0xb4] = '\0';
  local_180[0xb5] = '\0';
  local_180[0xb6] = '\0';
  local_180[0xb7] = '\0';
  local_180[0x88] = '\0';
  local_180[0x89] = '\0';
  local_180[0x8a] = '\0';
  local_180[0x8b] = '\0';
  local_180[0x8c] = '\0';
  local_180[0x8d] = '\0';
  local_180[0x8e] = '\0';
  local_180[0x8f] = '\0';
  local_180[0x80] = '\0';
  local_180[0x81] = '\0';
  local_180[0x82] = '\0';
  local_180[0x83] = '\0';
  local_180[0x84] = '\0';
  local_180[0x85] = '\0';
  local_180[0x86] = '\0';
  local_180[0x87] = '\0';
  local_180[0x98] = '\0';
  local_180[0x99] = '\0';
  local_180[0x9a] = '\0';
  local_180[0x9b] = '\0';
  local_180[0x9c] = '\0';
  local_180[0x9d] = '\0';
  local_180[0x9e] = '\0';
  local_180[0x9f] = '\0';
  local_180[0x90] = '\0';
  local_180[0x91] = '\0';
  local_180[0x92] = '\0';
  local_180[0x93] = '\0';
  local_180[0x94] = '\0';
  local_180[0x95] = '\0';
  local_180[0x96] = '\0';
  local_180[0x97] = '\0';
  local_180[0x68] = '\0';
  local_180[0x69] = '\0';
  local_180[0x6a] = '\0';
  local_180[0x6b] = '\0';
  local_180[0x6c] = '\0';
  local_180[0x6d] = '\0';
  local_180[0x6e] = '\0';
  local_180[0x6f] = '\0';
  local_180[0x60] = '\0';
  local_180[0x61] = '\0';
  local_180[0x62] = '\0';
  local_180[99] = '\0';
  local_180[100] = '\0';
  local_180[0x65] = '\0';
  local_180[0x66] = '\0';
  local_180[0x67] = '\0';
  local_180[0x78] = '\0';
  local_180[0x79] = '\0';
  local_180[0x7a] = '\0';
  local_180[0x7b] = '\0';
  local_180[0x7c] = '\0';
  local_180[0x7d] = '\0';
  local_180[0x7e] = '\0';
  local_180[0x7f] = '\0';
  local_180[0x70] = '\0';
  local_180[0x71] = '\0';
  local_180[0x72] = '\0';
  local_180[0x73] = '\0';
  local_180[0x74] = '\0';
  local_180[0x75] = '\0';
  local_180[0x76] = '\0';
  local_180[0x77] = '\0';
  local_180[0x48] = '\0';
  local_180[0x49] = '\0';
  local_180[0x4a] = '\0';
  local_180[0x4b] = '\0';
  local_180[0x4c] = '\0';
  local_180[0x4d] = '\0';
  local_180[0x4e] = '\0';
  local_180[0x4f] = '\0';
  local_180[0x40] = '\0';
  local_180[0x41] = '\0';
  local_180[0x42] = '\0';
  local_180[0x43] = '\0';
  local_180[0x44] = '\0';
  local_180[0x45] = '\0';
  local_180[0x46] = '\0';
  local_180[0x47] = '\0';
  local_180[0x58] = '\0';
  local_180[0x59] = '\0';
  local_180[0x5a] = '\0';
  local_180[0x5b] = '\0';
  local_180[0x5c] = '\0';
  local_180[0x5d] = '\0';
  local_180[0x5e] = '\0';
  local_180[0x5f] = '\0';
  local_180[0x50] = '\0';
  local_180[0x51] = '\0';
  local_180[0x52] = '\0';
  local_180[0x53] = '\0';
  local_180[0x54] = '\0';
  local_180[0x55] = '\0';
  local_180[0x56] = '\0';
  local_180[0x57] = '\0';
  local_180[0x28] = '\0';
  local_180[0x29] = '\0';
  local_180[0x2a] = '\0';
  local_180[0x2b] = '\0';
  local_180[0x2c] = '\0';
  local_180[0x2d] = '\0';
  local_180[0x2e] = '\0';
  local_180[0x2f] = '\0';
  local_180[0x20] = '\0';
  local_180[0x21] = '\0';
  local_180[0x22] = '\0';
  local_180[0x23] = '\0';
  local_180[0x24] = '\0';
  local_180[0x25] = '\0';
  local_180[0x26] = '\0';
  local_180[0x27] = '\0';
  local_180[0x38] = '\0';
  local_180[0x39] = '\0';
  local_180[0x3a] = '\0';
  local_180[0x3b] = '\0';
  local_180[0x3c] = '\0';
  local_180[0x3d] = '\0';
  local_180[0x3e] = '\0';
  local_180[0x3f] = '\0';
  local_180[0x30] = '\0';
  local_180[0x31] = '\0';
  local_180[0x32] = '\0';
  local_180[0x33] = '\0';
  local_180[0x34] = '\0';
  local_180[0x35] = '\0';
  local_180[0x36] = '\0';
  local_180[0x37] = '\0';
  local_180[8] = '\0';
  local_180[9] = '\0';
  local_180[10] = '\0';
  local_180[0xb] = '\0';
  local_180[0xc] = '\0';
  local_180[0xd] = '\0';
  local_180[0xe] = '\0';
  local_180[0xf] = '\0';
  local_180[0] = '\0';
  local_180[1] = '\0';
  local_180[2] = '\0';
  local_180[3] = '\0';
  local_180[4] = '\0';
  local_180[5] = '\0';
  local_180[6] = '\0';
  local_180[7] = '\0';
  local_180[0x18] = '\0';
  local_180[0x19] = '\0';
  local_180[0x1a] = '\0';
  local_180[0x1b] = '\0';
  local_180[0x1c] = '\0';
  local_180[0x1d] = '\0';
  local_180[0x1e] = '\0';
  local_180[0x1f] = '\0';
  local_180[0x10] = '\0';
  local_180[0x11] = '\0';
  local_180[0x12] = '\0';
  local_180[0x13] = '\0';
  local_180[0x14] = '\0';
  local_180[0x15] = '\0';
  local_180[0x16] = '\0';
  local_180[0x17] = '\0';
  lVar14 = *(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178);
  if ((lVar14 == 0) || (*(char *)(lVar14 + 0x7fc) != '\x01')) {
    this_02 = (DlgDuel *)0x0;
  }
  else {
    this_02 = *(DlgDuel **)(lVar14 + 0x450);
  }
  uVar2 = *(ushort *)(param_1 + 0x30);
  if (uVar2 < 0x19c) {
    if (uVar2 < 0x19a) {
      if (uVar2 == 0x197) {
        uVar1 = *(long *)(param_1 + 0x18) + 8;
        if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
          unaff_x21 = *(ulonglong *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
          *(ulong *)(param_1 + 0x18) = uVar1;
        }
        pUVar7 = (Unit *)ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,unaff_x21)
        ;
        if (pUVar7 == (Unit *)0x0) {
          this_00 = *(CGameSession **)PTR_s_instance_100f7da70;
          if (*(long *)PTR____stack_chk_guard_100f7c500 == local_78) {
            bVar13 = false;
LAB_100028908:
            SendAnswerDuelRequest(this_00,unaff_x21,false,bVar13);
            return;
          }
        }
        else {
          iVar5 = DlgChatControl::IsPlayerMaskOff(unaff_x21);
          if (iVar5 == 0) {
            if (*(long *)PTR____stack_chk_guard_100f7c500 == local_78) {
              DlgDuel::Request(this_02,pUVar7);
              return;
            }
          }
          else {
            this_00 = *(CGameSession **)PTR_s_instance_100f7da70;
            if (*(long *)PTR____stack_chk_guard_100f7c500 == local_78) {
              bVar13 = true;
              goto LAB_100028908;
            }
          }
        }
        goto LAB_100028970;
      }
      if (uVar2 == 0x199) {
        uVar12 = *(ulonglong *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
        *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 8;
        lVar14 = ObjectMgr::GetUnit(*(ObjectMgr **)PTR_s_instance_100f7dbe0,uVar12);
        if (lVar14 != 0) {
          pcVar11 = (char *)CStringManager::GetString(0x3e5);
          _sprintf(local_180,pcVar11);
          IGM::ReceiveMsg(*(undefined8 *)PTR_s_instance_100f7db78,9,0,"",0,"",local_180,"",
                          0xffffffff);
        }
      }
    }
    else if (uVar2 == 0x19a) {
      uVar16 = *(ulong *)(param_1 + 0x18);
      uVar1 = uVar16 + 8;
      uVar21 = *(ulong *)(param_1 + 0x28);
      if (uVar1 <= uVar21) {
        this_02 = *(DlgDuel **)(*(long *)(param_1 + 0x10) + uVar16);
        *(ulong *)(param_1 + 0x18) = uVar1;
        uVar16 = uVar1;
      }
      uVar1 = uVar16 + 4;
      if (uVar21 < uVar1) {
        fVar24 = 0.0;
      }
      else {
        fVar24 = *(float *)(*(long *)(param_1 + 0x10) + uVar16);
        *(ulong *)(param_1 + 0x18) = uVar1;
        uVar20 = uVar16 + 8;
        uVar16 = uVar1;
        uVar1 = uVar20;
      }
      fVar23 = 0.0;
      if (uVar1 <= uVar21) {
        fVar23 = *(float *)(*(long *)(param_1 + 0x10) + uVar16);
        *(ulong *)(param_1 + 0x18) = uVar1;
      }
      puVar3 = PTR_s_instance_100f7dbe0;
      this_01 = *(CPhysics **)PTR_s_instance_100f7dbc8;
      plVar17 = (long *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
      (**(code **)(*plVar17 + 0x78))(&local_280);
      fVar4 = local_280._4_4_;
      lVar14 = ObjectMgr::GetHero(*(ObjectMgr **)puVar3);
      uVar22 = CPhysics::GetHeight(this_01,fVar24,fVar23,fVar4 + 2.0,*(uint *)(lVar14 + 0x1c4),
                                   (vector3d *)0x0,(Entity *)0x0,(WATER_INFO *)0x0,
                                   (_Intersect_Info *)0x0);
      lVar14 = ObjectMgr::GetHero(*(ObjectMgr **)puVar3);
      *(float *)(lVar14 + 0x8640) = fVar24;
      *(undefined4 *)(lVar14 + 0x8644) = uVar22;
      *(float *)(lVar14 + 0x8648) = fVar23;
      pHVar6 = (Hero *)ObjectMgr::GetHero(*(ObjectMgr **)puVar3);
      Hero::ResetDuelCountDown(pHVar6);
      if (this_02 == *(DlgDuel **)(*(ObjectMgr **)puVar3 + 0x88)) {
        uVar18 = *(undefined8 *)PTR_s_instance_100f7db78;
        uVar8 = CStringManager::GetString(0x3e2);
        IGM::ReceiveMsg(uVar18,9,0,"",0,"",uVar8,"",0xffffffff);
      }
      else {
        lVar14 = ObjectMgr::GetUnit(*(ObjectMgr **)puVar3,(ulonglong)this_02);
        if (lVar14 != 0) {
          pcVar11 = (char *)CStringManager::GetString(0x3e3);
          ObjectMgr::GetUnit(*(ObjectMgr **)puVar3,(ulonglong)this_02);
          _sprintf((char *)&local_280,pcVar11);
        }
        IGM::ReceiveMsg(*(undefined8 *)PTR_s_instance_100f7db78,9,0,"",0,"",&local_280,"",0xffffffff
                       );
      }
    }
    else if (uVar2 == 0x19b) {
      uVar8 = *(undefined8 *)PTR_s_instance_100f7db78;
      ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
      Hero::GetDuelCountDown();
      puVar25 = local_280;
      if (-1 < (long)local_270) {
        puVar25 = &local_280;
      }
      IGM::ReceiveMsg(uVar8,9,0,"",0,"",puVar25,"",0xffffffff);
LAB_10002880c:
      if ((long)local_270 < 0) {
        operator_delete(local_280);
      }
    }
  }
  else if (uVar2 < 0x19e) {
    if (uVar2 == 0x19c) {
      uVar1 = *(long *)(param_1 + 0x18) + 8;
      if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
        unaff_x21 = *(ulonglong *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
        *(ulong *)(param_1 + 0x18) = uVar1;
      }
      pHVar6 = (Hero *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
      Hero::SetStartDuel(pHVar6,unaff_x21);
      if (this_02 != (DlgDuel *)0x0) {
        DlgDuel::StartDuel(this_02,unaff_x21);
      }
      uVar18 = *(undefined8 *)PTR_s_instance_100f7db78;
      uVar8 = CStringManager::GetString(0x3e4);
      IGM::ReceiveMsg(uVar18,9,0,"",0,"",uVar8,"",0xffffffff);
    }
    else if (uVar2 == 0x19d) {
      pHVar6 = (Hero *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
      Hero::SetEndDuel(pHVar6);
      if (this_02 != (DlgDuel *)0x0) {
        if (*(long *)PTR____stack_chk_guard_100f7c500 == local_78) {
          DlgDuel::EndDuel(this_02);
          return;
        }
        goto LAB_100028970;
      }
    }
  }
  else if (uVar2 == 0x19e) {
    uVar16 = *(ulong *)(param_1 + 0x18);
    uVar1 = uVar16 + 8;
    uVar21 = *(ulong *)(param_1 + 0x28);
    if (uVar21 < uVar1) {
      uVar12 = 0;
      uVar20 = uVar1;
      if (uVar1 <= uVar21) goto LAB_100028394;
LAB_1000285e0:
      uVar19 = 0;
    }
    else {
      uVar12 = *(ulonglong *)(*(long *)(param_1 + 0x10) + uVar16);
      *(ulong *)(param_1 + 0x18) = uVar1;
      uVar20 = uVar16 + 0x10;
      uVar16 = uVar1;
      if (uVar21 < uVar20) goto LAB_1000285e0;
LAB_100028394:
      uVar19 = *(ulonglong *)(*(long *)(param_1 + 0x10) + uVar16);
      *(ulong *)(param_1 + 0x18) = uVar20;
    }
    puVar3 = PTR_s_instance_100f7dbe0;
    uVar15 = *(ulonglong *)(*(ObjectMgr **)PTR_s_instance_100f7dbe0 + 0x88);
    if (uVar12 != uVar15 && uVar19 != uVar15) {
      lVar14 = ObjectMgr::GetUnit(*(ObjectMgr **)PTR_s_instance_100f7dbe0,uVar12);
      lVar9 = ObjectMgr::GetUnit(*(ObjectMgr **)puVar3,uVar19);
      if ((lVar14 != 0) && (lVar9 != 0)) {
        pcVar11 = (char *)CStringManager::GetString(1000);
        plVar17 = (long *)(lVar9 + 0x1d8);
        if (*(char *)(lVar9 + 0x1ef) < '\0') {
          plVar17 = (long *)*plVar17;
        }
        _sprintf(local_180,pcVar11);
        IGM::ReceiveMsg(*(undefined8 *)PTR_s_instance_100f7db78,9,0,"",0,"",local_180,"",0xffffffff,
                        plVar17);
      }
    }
  }
  else if (uVar2 == 0x1a0) {
    pcVar11 = (char *)CStringManager::GetString(0x3e9);
    _strcpy(local_180,pcVar11);
    IGM::ReceiveMsg(*(undefined8 *)PTR_s_instance_100f7db78,9,0,"",0,"",local_180,"",0xffffffff);
  }
  else if (uVar2 == 0x1a1) {
    local_280 = (undefined8 *)0x0;
    uStack_278 = 0;
    local_270 = 0;
    local_298 = (void *)0x0;
    uStack_290 = 0;
    local_288 = 0;
    uVar16 = *(ulong *)(param_1 + 0x18);
    uVar1 = uVar16 + 2;
    uVar21 = *(ulong *)(param_1 + 0x28);
    if (uVar1 <= uVar21) {
      uVar20 = (ulong)*(ushort *)(*(long *)(param_1 + 0x10) + uVar16);
      *(ulong *)(param_1 + 0x18) = uVar1;
      local_298 = (void *)0x0;
      local_288 = 0;
      uVar16 = uVar1;
      if ((uVar20 != 0) && (uVar20 <= uVar21 - uVar1)) {
        pvVar10 = operator_new__(uVar20);
        if (uVar1 + uVar20 <= uVar21) {
          _memcpy(pvVar10,(void *)(*(long *)(param_1 + 0x10) + uVar1),uVar20);
          *(ulong *)(param_1 + 0x18) = uVar1 + uVar20;
        }
        std::string::append((char *)&local_298,(ulong)pvVar10);
        operator_delete__(pvVar10);
        uVar16 = *(ulong *)(param_1 + 0x18);
        uVar21 = *(ulong *)(param_1 + 0x28);
      }
    }
    uVar1 = uVar16 + 2;
    if (uVar21 < uVar1) {
      local_280 = (undefined8 *)((ulong)local_280._1_7_ << 8);
      local_270 = local_270 & 0xffffffffffffff;
    }
    else {
      uVar16 = (ulong)*(ushort *)(*(long *)(param_1 + 0x10) + uVar16);
      *(ulong *)(param_1 + 0x18) = uVar1;
      local_280 = (undefined8 *)((ulong)local_280._1_7_ << 8);
      local_270 = local_270 & 0xffffffffffffff;
      if ((uVar16 != 0) && (uVar16 <= uVar21 - uVar1)) {
        pvVar10 = operator_new__(uVar16);
        if (uVar1 + uVar16 <= uVar21) {
          _memcpy(pvVar10,(void *)(*(long *)(param_1 + 0x10) + uVar1),uVar16);
          *(ulong *)(param_1 + 0x18) = uVar1 + uVar16;
        }
        std::string::append((char *)&local_280,(ulong)pvVar10);
        operator_delete__(pvVar10);
      }
    }
    pcVar11 = (char *)CStringManager::GetString(1000);
    puVar25 = local_280;
    if (-1 < (long)local_270) {
      puVar25 = &local_280;
    }
    _sprintf(local_180,pcVar11);
    IGM::ReceiveMsg(*(undefined8 *)PTR_s_instance_100f7db78,9,0,"",0,"",local_180,"",0xffffffff,
                    puVar25);
    if (local_288 < 0) {
      operator_delete(local_298);
    }
    goto LAB_10002880c;
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_78) {
    return;
  }
LAB_100028970:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

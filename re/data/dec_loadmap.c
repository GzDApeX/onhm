// ==== HandleCharacterLoadMap @ 10001f734 ====

/* WARNING: Type propagation algorithm not settling */
/* CGameSession::HandleCharacterLoadMap(INetPacket&) */

void __thiscall CGameSession::HandleCharacterLoadMap(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  uint uVar2;
  undefined *puVar3;
  bool bVar4;
  int iVar5;
  CTableCache *pCVar6;
  Hero *this_00;
  undefined8 uVar7;
  undefined8 *******pppppppuVar8;
  ulong uVar9;
  long lVar10;
  ulong uVar11;
  ulong uVar12;
  uint uVar13;
  GameState *this_01;
  size_t sVar14;
  undefined4 unaff_s8;
  undefined4 unaff_s9;
  undefined4 unaff_s10;
  MapInfo aMStack_308 [48];
  void *local_2d8;
  char local_2c1;
  undefined8 *******local_2c0;
  size_t sStack_2b8;
  char local_2a9;
  undefined **local_288;
  undefined8 local_280;
  undefined2 *local_278;
  undefined8 local_270;
  undefined8 local_268;
  undefined8 uStack_260;
  undefined2 local_258;
  undefined2 local_254 [230];
  long local_88;
  
  local_88 = *(long *)PTR____stack_chk_guard_100f7c500;
  *(undefined1 *)(*(long *)PTR_s_instance_100f7da70 + 0x3fc) = 0;
  uVar12 = *(ulong *)(param_1 + 0x18) + 8;
  uVar9 = *(ulong *)(param_1 + 0x28);
  uVar11 = *(ulong *)(param_1 + 0x18);
  if (uVar12 <= uVar9) {
    *(ulong *)(param_1 + 0x18) = uVar12;
    uVar11 = uVar12;
  }
  uVar12 = uVar11 + 2;
  if (uVar9 < uVar12) {
    uVar13 = 0;
    uVar12 = uVar11;
  }
  else {
    uVar13 = (uint)*(ushort *)(*(long *)(param_1 + 0x10) + uVar11);
    *(ulong *)(param_1 + 0x18) = uVar12;
  }
  uVar11 = uVar12 + 4;
  if (uVar11 <= uVar9) {
    unaff_s8 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar12);
    *(ulong *)(param_1 + 0x18) = uVar11;
    uVar1 = uVar12 + 8;
    uVar12 = uVar11;
    uVar11 = uVar1;
  }
  uVar1 = uVar11;
  if (uVar11 <= uVar9) {
    unaff_s9 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar12);
    *(ulong *)(param_1 + 0x18) = uVar11;
    uVar1 = uVar11 + 4;
    uVar12 = uVar11;
  }
  if (uVar1 <= uVar9) {
    unaff_s10 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar12);
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  puVar3 = PTR_s_instance_100f7db88;
  this_01 = *(GameState **)(*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x110) + 0x58);
  if ((((this_01 == (GameState *)0x0) ||
       (GS_GamePlay::CancelDelayedAuthorityRelocation((char *)this_01), *(int *)(this_01 + 8) != 5))
      || (*(long *)(this + 0x5c0) == 0)) || (*(uint *)(*(long *)(this + 0x5c0) + 0x1c4) != uVar13))
  {
    pCVar6 = DatabaseMgr::GetTable<MapInfo>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
    MapInfo::MapInfo(aMStack_308);
    iVar5 = (**(code **)(*(long *)pCVar6 + 0x18))(pCVar6,uVar13,aMStack_308);
    if (iVar5 != 0) {
      lVar10 = *(long *)puVar3;
      uVar2 = *(uint *)(lVar10 + 0x160);
      *(uint *)(lVar10 + 0x78) = uVar2;
      *(uint *)(lVar10 + 0x7c) = uVar13;
      pppppppuVar8 = local_2c0;
      sVar14 = sStack_2b8;
      if (-1 < (long)local_2a9) {
        pppppppuVar8 = &local_2c0;
        sVar14 = (long)local_2a9;
      }
      _memcpy((void *)(lVar10 + 0x80),pppppppuVar8,sVar14);
      *(undefined1 *)(lVar10 + 0x80 + sVar14) = 0;
      lVar10 = *(long *)puVar3;
      *(undefined4 *)(lVar10 + 0x100) = unaff_s8;
      *(undefined4 *)(lVar10 + 0x104) = unaff_s9;
      *(undefined4 *)(lVar10 + 0x108) = unaff_s10;
      _snprintf((char *)&local_288,0x200,
                "event=load_map_packet map_id=%d world=%s pos=%.2f,%.2f,%.2f");
      if ((this_01 == (GameState *)0x0) || (iVar5 = Game::IsInGame(), iVar5 == 0)) {
        bVar4 = false;
      }
      else {
        bVar4 = *(int *)(this_01 + 8) == 4 && uVar2 == uVar13;
      }
      lVar10 = *(long *)puVar3;
      *(bool *)(lVar10 + 0x75) = bVar4;
      *(uint *)(lVar10 + 0x160) = uVar13;
      ZoneMgr::Load(*(ZoneMgr **)PTR_s_instance_100f7dbc0);
      this_00 = (Hero *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
      if (this_00 != (Hero *)0x0) {
        Hero::CancelAirAutorun(this_00);
        (**(code **)(*(long *)this_00 + 0x348))(this_00);
        (**(code **)(*(long *)this_00 + 0x68))(this_00,*(long *)puVar3 + 0x100);
        uVar7 = (**(code **)(*(long *)pCVar6 + 0x38))(pCVar6,uVar13);
        *(undefined8 *)(this_00 + 0x89e8) = uVar7;
      }
      if (this_01 != (GameState *)0x0) {
        GameState::SetSubstate(this_01,0);
      }
    }
    if (local_2a9 < '\0') {
      operator_delete(local_2c0);
    }
    if (local_2c1 < '\0') {
      operator_delete(local_2d8);
    }
  }
  else {
    local_270 = 0;
    local_258 = 0x4e;
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
    local_288 = &PTR_FUN_100e709f8;
    local_280 = 0x100;
    local_254[0] = (undefined2)*(undefined4 *)(*(long *)puVar3 + 0x160);
    uStack_260 = 2;
    local_268 = 2;
    local_278 = local_254;
    CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_288);
    local_288 = &PTR_FUN_100e709f8;
    if ((local_278 != (undefined2 *)0x0) && (local_278 != local_254)) {
      operator_delete__(local_278);
    }
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_88) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ==== OnDisconnect @ 100036b2c ====

/* CGameSession::OnDisconnect(int) */

void __thiscall CGameSession::OnDisconnect(CGameSession *this,int param_1)

{
  ushort uVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  bool bVar5;
  int iVar6;
  long lVar7;
  void *pvVar8;
  char *pcVar9;
  DlgLogin *this_00;
  IGM *pIVar10;
  ReconnectMgr *this_01;
  long *plVar11;
  CGameSession *pCVar12;
  CGameSession *pCVar13;
  CGameSession *pCVar14;
  long lVar15;
  byte bVar16;
  Game *this_02;
  TouchStick *this_03;
  CGameSession *pCVar17;
  CGameSession *pCVar18;
  CGameSession *pCVar19;
  void *local_270;
  undefined8 uStack_268;
  long lStack_260;
  undefined8 uStack_258;
  undefined8 local_250;
  undefined8 uStack_248;
  undefined8 uStack_240;
  undefined8 uStack_238;
  undefined8 local_230;
  undefined8 uStack_228;
  undefined8 uStack_220;
  undefined8 uStack_218;
  undefined8 local_210;
  undefined8 uStack_208;
  undefined8 uStack_200;
  undefined8 uStack_1f8;
  undefined8 local_1f0;
  undefined8 uStack_1e8;
  undefined8 uStack_1e0;
  undefined8 uStack_1d8;
  undefined8 local_1d0;
  undefined8 uStack_1c8;
  undefined8 uStack_1c0;
  undefined8 uStack_1b8;
  undefined8 local_1b0;
  undefined8 uStack_1a8;
  undefined8 uStack_1a0;
  undefined8 uStack_198;
  undefined8 local_190;
  undefined8 uStack_188;
  undefined8 uStack_180;
  undefined8 uStack_178;
  undefined8 local_170;
  undefined8 uStack_168;
  undefined8 uStack_160;
  undefined8 uStack_158;
  undefined8 local_150;
  undefined8 uStack_148;
  undefined8 uStack_140;
  undefined8 uStack_138;
  undefined8 local_130;
  undefined8 uStack_128;
  undefined8 uStack_120;
  undefined8 uStack_118;
  undefined8 local_110;
  undefined8 uStack_108;
  undefined8 uStack_100;
  undefined8 uStack_f8;
  undefined8 local_f0;
  undefined8 uStack_e8;
  undefined8 uStack_e0;
  undefined8 uStack_d8;
  undefined8 local_d0;
  undefined8 uStack_c8;
  undefined8 uStack_c0;
  undefined8 uStack_b8;
  undefined8 local_b0;
  undefined8 uStack_a8;
  undefined8 uStack_a0;
  undefined8 uStack_98;
  undefined8 local_90;
  undefined8 uStack_88;
  undefined8 uStack_80;
  undefined8 uStack_78;
  long local_70;
  
  local_70 = *(long *)PTR____stack_chk_guard_100f7c500;
  RuntimeSample::ResetClientState();
  ClearArenaReadyState(this);
  ResetTalentIndicatorState(this);
  PersonalLoot::Reset();
  ClearPendingVendorBuyItems();
  puVar4 = PTR_s_instance_100f7dbe0;
  puVar3 = PTR_s_instance_100f7db88;
  puVar2 = PTR_s_instance_100f7db78;
  if (param_1 == 9999) {
    if (this[0x5e9] == (CGameSession)0x1) {
      lVar7 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
      bVar5 = lVar7 != 0;
    }
    else {
      bVar5 = false;
    }
    this[0x5c8] = (CGameSession)0x0;
    if (*(long *)(this + 0x11780) != 0) {
      LobbySession::SetXplayerReconnectCount((int)*(long *)(this + 0x11780));
    }
    if (*(IGM **)puVar2 != (IGM *)0x0) {
      IGM::DisableShowDistance(*(IGM **)puVar2);
    }
    if (*(ReconnectMgr **)(this + 0x116e8) != (ReconnectMgr *)0x0) {
      pvVar8 = (void *)ReconnectMgr::~ReconnectMgr(*(ReconnectMgr **)(this + 0x116e8));
      operator_delete(pvVar8);
    }
    *(undefined8 *)(this + 0x116e8) = 0;
    if (bVar5) {
      uStack_88 = 0;
      local_90 = 0;
      uStack_78 = 0;
      uStack_80 = 0;
      uStack_a8 = 0;
      local_b0 = 0;
      uStack_98 = 0;
      uStack_a0 = 0;
      uStack_c8 = 0;
      local_d0 = 0;
      uStack_b8 = 0;
      uStack_c0 = 0;
      uStack_e8 = 0;
      local_f0 = 0;
      uStack_d8 = 0;
      uStack_e0 = 0;
      uStack_108 = 0;
      local_110 = 0;
      uStack_f8 = 0;
      uStack_100 = 0;
      uStack_128 = 0;
      local_130 = 0;
      uStack_118 = 0;
      uStack_120 = 0;
      uStack_148 = 0;
      local_150 = 0;
      uStack_138 = 0;
      uStack_140 = 0;
      uStack_168 = 0;
      local_170 = 0;
      uStack_158 = 0;
      uStack_160 = 0;
      uStack_188 = 0;
      local_190 = 0;
      uStack_178 = 0;
      uStack_180 = 0;
      uStack_1a8 = 0;
      local_1b0 = 0;
      uStack_198 = 0;
      uStack_1a0 = 0;
      uStack_1c8 = 0;
      local_1d0 = 0;
      uStack_1b8 = 0;
      uStack_1c0 = 0;
      uStack_1e8 = 0;
      local_1f0 = 0;
      uStack_1d8 = 0;
      uStack_1e0 = 0;
      uStack_208 = 0;
      local_210 = 0;
      uStack_1f8 = 0;
      uStack_200 = 0;
      uStack_228 = 0;
      local_230 = 0;
      uStack_218 = 0;
      uStack_220 = 0;
      uStack_248 = 0;
      local_250 = 0;
      uStack_238 = 0;
      uStack_240 = 0;
      uStack_268 = 0;
      local_270 = (void *)0x0;
      uStack_258 = 0;
      lStack_260 = 0;
      pcVar9 = (char *)CStringManager::GetString(0x20a1);
      _snprintf((char *)&local_270,0x200,pcVar9);
      Game::SetWarning(*(Game **)puVar3,(char *)&local_270,true,true,0,false);
    }
  }
  if ((*(long *)PTR_s_instance_100f7db80 == 0) ||
     (this_00 = *(DlgLogin **)(*(long *)PTR_s_instance_100f7db80 + 600), this_00 == (DlgLogin *)0x0)
     ) {
    iVar6 = 0;
    pIVar10 = *(IGM **)puVar2;
  }
  else {
    iVar6 = DlgLogin::IsLoginAttemptInFlight(this_00);
    pIVar10 = *(IGM **)puVar2;
  }
  if (pIVar10 != (IGM *)0x0) {
    IGM::DisableShowDistance(pIVar10);
  }
  *(undefined4 *)(this + 0x3f8) = 0;
  this[0x3fc] = (CGameSession)0x0;
  _s_networkLostInLoading = 1;
  this[0x630] = (CGameSession)0x0;
  *(undefined2 *)(this + 0x5e8) = 0;
  ResetChatMuteState(this);
  lVar7 = ObjectMgr::GetHero(*(ObjectMgr **)puVar4);
  if (lVar7 == 0) {
    if (((byte)this[0x5ca] & 1) == 0) {
      lVar7 = *(long *)puVar3;
      if (((((*(byte *)(lVar7 + 0x198) & 1) == 0) && ((*(byte *)(lVar7 + 0x19a) & 1) == 0)) &&
          ((*(byte *)(lVar7 + 0x19c) & 1) == 0)) && ((*(byte *)(lVar7 + 0x19d) & 1) == 0)) {
        if (param_1 == 0) {
          FUN_10001e3dc(&local_270,"");
          WebLog(this,3,2,&local_270,0);
        }
        else {
          FUN_10001e3dc(&local_270,"");
          WebLog(this,3,param_1,&local_270,0);
        }
        if (lStack_260 < 0) {
          operator_delete(local_270);
        }
      }
      UIWaitMgr::TerminateAll(*(UIWaitMgr **)PTR_s_instance_100f7dbe8,true);
      uStack_88 = 0;
      local_90 = 0;
      uStack_78 = 0;
      uStack_80 = 0;
      uStack_a8 = 0;
      local_b0 = 0;
      uStack_98 = 0;
      uStack_a0 = 0;
      uStack_c8 = 0;
      local_d0 = 0;
      uStack_b8 = 0;
      uStack_c0 = 0;
      uStack_e8 = 0;
      local_f0 = 0;
      uStack_d8 = 0;
      uStack_e0 = 0;
      uStack_108 = 0;
      local_110 = 0;
      uStack_f8 = 0;
      uStack_100 = 0;
      uStack_128 = 0;
      local_130 = 0;
      uStack_118 = 0;
      uStack_120 = 0;
      uStack_148 = 0;
      local_150 = 0;
      uStack_138 = 0;
      uStack_140 = 0;
      uStack_168 = 0;
      local_170 = 0;
      uStack_158 = 0;
      uStack_160 = 0;
      uStack_188 = 0;
      local_190 = 0;
      uStack_178 = 0;
      uStack_180 = 0;
      uStack_1a8 = 0;
      local_1b0 = 0;
      uStack_198 = 0;
      uStack_1a0 = 0;
      uStack_1c8 = 0;
      local_1d0 = 0;
      uStack_1b8 = 0;
      uStack_1c0 = 0;
      uStack_1e8 = 0;
      local_1f0 = 0;
      uStack_1d8 = 0;
      uStack_1e0 = 0;
      uStack_208 = 0;
      local_210 = 0;
      uStack_1f8 = 0;
      uStack_200 = 0;
      uStack_228 = 0;
      local_230 = 0;
      uStack_218 = 0;
      uStack_220 = 0;
      uStack_248 = 0;
      local_250 = 0;
      uStack_238 = 0;
      uStack_240 = 0;
      uStack_268 = 0;
      local_270 = (void *)0x0;
      uStack_258 = 0;
      lStack_260 = 0;
      if (param_1 == 9999) {
        pcVar9 = (char *)CStringManager::GetString(0x209e);
      }
      else {
        pcVar9 = (char *)CStringManager::GetString(0x2092);
      }
      _snprintf((char *)&local_270,0x200,pcVar9);
      if ((_g_lastErrorCode != 0x4002) && (_g_lastErrorCode != 0x4010)) {
        lVar7 = (long)(char)this[0x11877];
        if (lVar7 < 0) {
          lVar7 = *(long *)(this + 0x11868);
        }
        if ((lVar7 == 0) && (*(int *)(this + 0x117a4) == 1)) {
          bVar5 = false;
        }
        else {
          bVar5 = true;
        }
        Game::SetWarning(*(Game **)puVar3,(char *)&local_270,bVar5,true,0,false);
      }
    }
  }
  else if (this[0x5c8] == (CGameSession)0x1) {
    lVar7 = *(long *)puVar3;
    lVar15 = *(long *)(*(long *)(lVar7 + 0x110) + 0x58);
    if ((((lVar15 != 0) && ((*(uint *)(lVar15 + 8) & 0xfffffffe) == 4)) &&
        ((*(byte *)(lVar7 + 0x198) & 1) == 0)) &&
       ((((*(byte *)(lVar7 + 0x19a) & 1) == 0 && ((*(byte *)(lVar7 + 0x19c) & 1) == 0)) &&
        ((*(byte *)(lVar7 + 0x19d) & 1) == 0)))) {
      if (*(long *)(this + 0x116e8) == 0) {
        this_01 = operator_new(0xc0);
        ReconnectMgr::ReconnectMgr(this_01);
        *(ReconnectMgr **)(this + 0x116e8) = this_01;
        if (((byte)this[0x5ca] & 1) == 0) {
          if (param_1 == 0) {
            FUN_10001e3dc(&local_270,"");
            WebLog(this,3,3,&local_270,0);
          }
          else {
            FUN_10001e3dc(&local_270,"");
            WebLog(this,3,param_1,&local_270,0);
          }
          if (lStack_260 < 0) {
            operator_delete(local_270);
          }
        }
      }
      else {
        pIVar10 = *(IGM **)(lVar7 + 0x178);
        if ((pIVar10 != (IGM *)0x0) && (pIVar10[0x7fc] == (IGM)0x1)) {
          IGM::SetReconnectMsg(pIVar10,0,true,true);
        }
      }
      pCVar17 = this + 0x658;
      if ((char)this[0x66f] < '\0') {
        pCVar17 = *(CGameSession **)pCVar17;
      }
      pCVar18 = this + 0x678;
      if ((char)this[0x68f] < '\0') {
        pCVar18 = *(CGameSession **)pCVar18;
      }
      pCVar19 = this + 0x690;
      if ((char)this[0x6a7] < '\0') {
        pCVar19 = *(CGameSession **)pCVar19;
      }
      pcVar9 = *(char **)(this + 0x116e8);
      uVar1 = *(ushort *)(this + 0x670);
      lVar7 = ObjectMgr::GetHero(*(ObjectMgr **)puVar4);
      pCVar12 = this + 8;
      if ((char)this[0x1f] < '\0') {
        pCVar12 = *(CGameSession **)pCVar12;
      }
      pCVar13 = this + 0x11708;
      if ((char)this[0x1171f] < '\0') {
        pCVar13 = *(CGameSession **)pCVar13;
      }
      pCVar14 = this + 0x11788;
      if ((char)this[0x1179f] < '\0') {
        pCVar14 = *(CGameSession **)pCVar14;
      }
      ReconnectMgr::InitReconnectMgr
                (pcVar9,(uint)pCVar17,(char *)(ulong)uVar1,(char *)pCVar18,(ulonglong)pCVar19,
                 *(char **)(lVar7 + 8),(char *)pCVar12,(char *)pCVar13,(uint)pCVar14);
      if (*(long *)puVar2 != 0) {
        this_03 = *(TouchStick **)(*(long *)puVar2 + 0x250);
        if (this_03 != (TouchStick *)0x0) {
          TouchStick::Reset(this_03);
          (**(code **)(*(long *)this_03 + 0x80))(this_03,0x21);
          plVar11 = (long *)ObjectMgr::GetHero(*(ObjectMgr **)puVar4);
          (**(code **)(*plVar11 + 0xd8))(plVar11,0x21);
        }
        CRandDungeon::SetState((CRandDungeon *)&IGM::s_randDungeon,0);
        if (*(long *)(*(long *)puVar2 + 0x358) != 0) {
          CRandDungeonDlg::InitRanDunBtnState
                    ((CRandDungeonDlg *)(*(long *)(*(long *)puVar2 + 0x358) + 0x458));
        }
      }
      Game::ReconnectStarted();
      if (*(long *)(this + 0x11780) != 0) {
        LobbySession::SetXplayerReconnectCount((int)*(long *)(this + 0x11780));
      }
      goto LAB_100036f74;
    }
  }
  if (this[0x5c9] == (CGameSession)0x1) {
    bVar16 = (byte)this[0x5ca] ^ 1;
    if (iVar6 == 0) goto LAB_100036f1c;
LAB_100036f40:
    ReturnToLogin((void *)0x0);
  }
  else {
    bVar16 = 0;
    if (iVar6 != 0) goto LAB_100036f40;
LAB_100036f1c:
    (**(code **)(**(long **)PTR_s_instance_100f7da70 + 0x20))();
  }
  if ((bVar16 & 1) != 0) {
    this_02 = *(Game **)puVar3;
    pcVar9 = (char *)GetErrorMessage(0x3107);
    Game::SetWarning(this_02,pcVar9,true,true,0,false);
  }
LAB_100036f74:
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_70) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}




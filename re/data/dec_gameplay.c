// ==== UpdateState @ 1000ec6e0 ====

/* GS_GamePlay::UpdateState(int) */

void __thiscall GS_GamePlay::UpdateState(GS_GamePlay *this,int param_1)

{
  char cVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  bool bVar5;
  int iVar6;
  SceneMgr *pSVar7;
  TerrainTiled *pTVar8;
  long lVar9;
  Game *this_00;
  IGM *this_01;
  LocatableObject *pLVar10;
  Hero *this_02;
  ulong uVar11;
  CallbackFuncBase *pCVar12;
  STOREM *pSVar13;
  ICameraSceneNode *pIVar14;
  undefined8 uVar15;
  int iVar16;
  int iVar17;
  char *pcVar18;
  GS_GamePlay GVar19;
  EntityCamera *this_03;
  long *plVar20;
  byte bVar21;
  TerrainTiled TVar22;
  float fVar23;
  char *local_68 [3];
  
  if (0 < *(int *)(this + 0x5c)) {
    *(int *)(this + 0x5c) = *(int *)(this + 0x5c) - param_1;
    puVar3 = PTR_s_instance_100f7db88;
    if ((*(long *)PTR_s_instance_100f7db88 != 0) &&
       (pSVar7 = *(SceneMgr **)(*(long *)PTR_s_instance_100f7db88 + 0x138),
       pSVar7 != (SceneMgr *)0x0)) {
      plVar20 = *(long **)(pSVar7 + 0x30);
      pTVar8 = (TerrainTiled *)SceneMgr::GetTerrainTiled(pSVar7);
      if (plVar20 != (long *)0x0 && pTVar8 != (TerrainTiled *)0x0) {
        (**(code **)(*plVar20 + 0x18))(plVar20,1);
        pIVar14 = *(ICameraSceneNode **)
                   (*(long *)(*(long *)(*(long *)puVar3 + 0x138) + 0x18) + 0x1e8);
        if (pIVar14 != (ICameraSceneNode *)0x0) {
          pTVar8[0xb0] = (TerrainTiled)0x1;
          TerrainTiled::UpdateLod(pTVar8,pIVar14);
        }
      }
    }
  }
  if (0 < *(int *)(this + 0x58)) {
    iVar16 = *(int *)(this + 0x54);
    *(int *)(this + 0x54) = iVar16 + param_1;
    *(int *)(this + 0x58) = *(int *)(this + 0x58) - param_1;
    if (999 < iVar16 + param_1) {
      if (((*(long *)PTR_s_instance_100f7db88 != 0) &&
          (pSVar7 = *(SceneMgr **)(*(long *)PTR_s_instance_100f7db88 + 0x138),
          pSVar7 != (SceneMgr *)0x0)) && (lVar9 = SceneMgr::GetTerrainTiled(pSVar7), lVar9 != 0)) {
        TerrainTiled::DumpTeleportVisualState((int)lVar9);
      }
      *(undefined4 *)(this + 0x54) = 0;
    }
  }
  puVar4 = PTR_s_instance_100f7dbe0;
  puVar2 = PTR_s_instance_100f7dbd0;
  puVar3 = PTR_s_instance_100f7db88;
  iVar16 = *(int *)(this + 8);
  if (iVar16 < 3) {
    if (iVar16 != 0) {
      if (iVar16 == 2) {
        UpdateLoad(this);
        return;
      }
      return;
    }
    this_00 = *(Game **)PTR_s_instance_100f7db88;
    iVar16 = 1000;
    if ((this_00 != (Game *)0x0) && (iVar16 = 200, this_00[0x75] == (Game)0x0)) {
      iVar16 = 1000;
    }
    iVar6 = *(int *)(this + 0x20);
    if (iVar16 < iVar6) {
      *(undefined1 *)(*(long *)PTR_s_instance_100f7dbb0 + 0x88d0) = 0;
      Model::s_EnableLodHide = 1;
      Model::s_lodHideDistInf = 0;
      Game::SetLGM(this_00,(LGM *)0x0);
      plVar20 = *(long **)PTR_s_instance_100f7db80;
      *(undefined8 *)PTR_s_instance_100f7db80 = 0;
      if (plVar20 != (long *)0x0) {
        (**(code **)(*plVar20 + 8))();
      }
      if ((*(byte *)(*(long *)puVar3 + 0x75) & 1) == 0) {
        (**(code **)(**(long **)(_s_irrDevice + 0x20) + 0x158))();
      }
      puVar2 = PTR_s_instance_100f7db78;
      if (*(long *)PTR_s_instance_100f7db78 == 0) {
        this_01 = operator_new(0x8b0);
        IGM::IGM(this_01);
        Game::SetIGM(*(Game **)puVar3,*(IGM **)puVar2);
      }
      *(undefined4 *)(this + 0x20) = 0;
      GameState::SetSubstate((GameState *)this,2);
      return;
    }
    if (iVar6 == 1) {
      VoxSoundManager::StopAllSounds(*(VoxSoundManager **)PTR_s_instance_100f7db28,1000);
      if (*(ZoneMgr **)PTR_s_instance_100f7dbc0 != (ZoneMgr *)0x0) {
        ZoneMgr::StopBgSounds(*(ZoneMgr **)PTR_s_instance_100f7dbc0);
      }
      if (*(long *)PTR_s_instance_100f7db90 != 0) {
        SfxUI::ClearSoundPlaylist();
        SfxUI::EnableUISound(false);
      }
      if (*(long *)PTR_s_instance_100f7dba0 == 0) {
        pSVar13 = operator_new(0x6f8);
        STOREM::STOREM(pSVar13);
        (**(code **)(*(long *)pSVar13 + 0x10))(pSVar13,0);
      }
      pSVar13 = (STOREM *)FUN_10007cca8();
      STOREM::CloseAllDlg(pSVar13);
      iVar6 = *(int *)(this + 0x20);
    }
    else if (iVar6 == 0) {
      _s_networkLostInLoading = 0;
      lVar9 = *(long *)PTR_s_instance_100f7db78;
      if (((lVar9 != 0) && (*(char *)(lVar9 + 0x7fc) == '\x01')) && ((_g_iPodSupport & 1) != 0)) {
        (**(code **)(**(long **)(lVar9 + 0x270) + 0x88))(*(long **)(lVar9 + 0x270),0,1);
        this_00 = *(Game **)puVar3;
      }
      *(undefined4 *)(this_00 + 0x160) = *(undefined4 *)(this_00 + 0x7c);
      ZoneMgr::Load(*(ZoneMgr **)PTR_s_instance_100f7dbc0);
      LoadLoadingTexture(this);
      *(undefined4 *)(this + 0x20) = 1;
      *(undefined1 *)(*(long *)PTR_s_instance_100f7dbb0 + 0x88d2) = 0;
      return;
    }
    *(int *)(this + 0x20) = iVar6 + param_1;
    return;
  }
  if (iVar16 == 3) {
    if (_s_networkLostInLoading == '\x01') {
      Game::CallbackWaitForHeroOverTime(*(void **)PTR_s_instance_100f7db88);
      return;
    }
    lVar9 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    puVar3 = PTR_s_instance_100f7dbe8;
    if (lVar9 != 0) {
      UIWaitMgr::CancelWait(*(UIWaitMgr **)PTR_s_instance_100f7dbe8,(long)this);
      puVar3 = PTR_s_instance_100f7db88;
      if (*(int *)(this + 0x20) == 0) {
        this_03 = *(EntityCamera **)(*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x138) + 0x30);
        if (this_03 != (EntityCamera *)0x0) {
          lVar9 = ObjectMgr::GetHero(*(ObjectMgr **)puVar4);
          *(undefined1 *)(lVar9 + 0x7ed0) = 1;
          *(undefined4 *)(this_03 + 0x1d4) = 0;
          fVar23 = (float)EntityCamera::GetTargetCamDist(this_03);
          if (fVar23 == 0.0) {
            CTargetParam::CTargetParam((CTargetParam *)local_68);
            EntityCamera::SetTargetCam((CTargetParam *)this_03,(int)local_68);
            CTargetParam::~CTargetParam((CTargetParam *)local_68);
          }
          pLVar10 = (LocatableObject *)ObjectMgr::GetHero(*(ObjectMgr **)puVar4);
          EntityCamera::SetTargetCamActor(this_03,pLVar10,"Bip01_Head",(vector3d *)0x0,true);
          if ((*(long *)puVar3 != 0) && (*(char *)(*(long *)puVar3 + 0x75) == '\x01')) {
            EntityCamera::SetNeedReset(this_03);
          }
          (**(code **)(*(long *)this_03 + 0x18))(this_03,1);
        }
        IGM::InitIGM(*(IGM **)PTR_s_instance_100f7db78);
        TextParserImpl::ResetReplace(*(TextParserImpl **)PTR_s_instance_100f7db10);
        this_02 = (Hero *)ObjectMgr::GetHero(*(ObjectMgr **)puVar4);
        Hero::InitWaterInfo(this_02);
      }
      puVar3 = PTR_s_instance_100f7db88;
      lVar9 = SceneMgr::GetTerrainTiled(*(SceneMgr **)(*(long *)PTR_s_instance_100f7db88 + 0x138));
      *(undefined1 *)(lVar9 + 0xb0) = 1;
      EventableObjectHolder::Update(*(EventableObjectHolder **)(this + 0x10),(long)param_1);
      SceneMgr::Update(*(SceneMgr **)(*(long *)puVar3 + 0x138),param_1);
      UpdatePlay(this,param_1);
      ObjectServer::Update(*(ObjectServer **)PTR_s_instance_100f7daa0,param_1);
      ObjectMgr::Update(*(ObjectMgr **)puVar4,param_1);
      *(int *)(this + 0x20) = *(int *)(this + 0x20) + 1;
      lVar9 = *(long *)puVar3;
      iVar16 = 0x3d;
      if ((lVar9 != 0) && (iVar16 = 0x14, *(char *)(lVar9 + 0x75) == '\0')) {
        iVar16 = 0x3d;
      }
      pTVar8 = (TerrainTiled *)SceneMgr::GetTerrainTiled(*(SceneMgr **)(lVar9 + 0x138));
      lVar9 = *(long *)puVar3;
      if (lVar9 == 0) {
        bVar21 = 0;
      }
      else {
        bVar21 = *(byte *)(lVar9 + 0x75);
      }
      if ((pTVar8 == (TerrainTiled *)0x0) || (pTVar8[0x59] == (TerrainTiled)0x1)) {
        TVar22 = (TerrainTiled)0x0;
        GVar19 = this[0x50];
      }
      else {
        TVar22 = pTVar8[0x5a];
        GVar19 = this[0x50];
        if (((bVar21 & (byte)TVar22 & 1) != 0) && (((byte)GVar19 & 1) == 0)) {
          pIVar14 = *(ICameraSceneNode **)(*(long *)(*(long *)(lVar9 + 0x138) + 0x18) + 0x1e8);
          TVar22 = (TerrainTiled)0x1;
          if (pIVar14 == (ICameraSceneNode *)0x0) {
            GVar19 = (GS_GamePlay)0x0;
          }
          else {
            pTVar8[0xb0] = (TerrainTiled)0x1;
            TerrainTiled::UpdateLod(pTVar8,pIVar14);
            GVar19 = (GS_GamePlay)0x0;
            this[0x50] = (GS_GamePlay)0x1;
          }
        }
      }
      if ((iVar16 < *(int *)(this + 0x20)) &&
         (((bVar21 & 1) != 0 || ((pTVar8 != (TerrainTiled *)0x0 && (((byte)pTVar8[0x59] & 1) == 0)))
          ))) {
        iVar16 = *(int *)(this + 0x48) + param_1;
        *(int *)(this + 0x48) = iVar16;
        lVar9 = *(long *)puVar3;
        pcVar18 = *(char **)(lVar9 + 0x158);
        iVar6 = _strcmp(pcVar18,"pvp_eristar_ruin");
        if ((iVar6 == 0) ||
           (((iVar6 = _strcmp(pcVar18,"pvp_on_street"), iVar6 == 0 ||
             (iVar6 = _strcmp(pcVar18,"pvp_west_wood"), iVar6 == 0)) ||
            (iVar6 = _strcmp(pcVar18,"pvp_ringofmerciless"), iVar6 == 0)))) {
          bVar5 = false;
        }
        else {
          iVar6 = _strcmp(pcVar18,"pvp_arenaofcourage");
          bVar5 = iVar6 != 0;
        }
        cVar1 = *(char *)(lVar9 + 0x75);
        iVar6 = 600;
        if (cVar1 == '\0') {
          iVar6 = 4000;
        }
        iVar17 = 0x9c4;
        if (cVar1 == '\0') {
          iVar17 = 20000;
        }
        if (((iVar6 < iVar16) &&
            ((bVar21 & 1) == 0 || (((byte)TVar22 & (byte)GVar19 & 1) != 0 || iVar17 < iVar16))) &&
           ((!bVar5 || (this[0x60] == (GS_GamePlay)0x1)))) {
          DoEnterGame(this);
          *(undefined1 *)(*(long *)PTR_s_instance_100f7dbb0 + 0x88d2) = 1;
          puVar3 = PTR_s_instance_100f7db78;
          if (((*(long *)PTR_s_instance_100f7db78 != 0) &&
              (*(ObjectMgr **)puVar4 != (ObjectMgr *)0x0)) &&
             (lVar9 = ObjectMgr::GetHero(*(ObjectMgr **)puVar4), lVar9 != 0)) {
            BaseMenu::UpdateMinimap((BaseMenu *)(*(long *)puVar3 + 8),true);
          }
        }
      }
      lVar9 = ObjectMgr::GetHero(*(ObjectMgr **)puVar4);
      if ((lVar9 != 0) && (*(Model **)(lVar9 + 0x80) != (Model *)0x0)) {
        Model::SetNextAnim(*(Model **)(lVar9 + 0x80),"999",false);
        Model::SetNextUpperAnim(*(Model **)(lVar9 + 0x80),"999",false,1.0,0);
        if (*(char *)(lVar9 + 0x94) == '\x01') {
          Model::SetNextAnim(*(Model **)(lVar9 + 0x80),"ride_wait",false);
        }
      }
      return;
    }
    uVar11 = UIWaitMgr::IsWaiting(*(UIWaitMgr **)PTR_s_instance_100f7dbe8);
    if ((uVar11 & 1) == 0) {
      pCVar12 = operator_new(0x20);
      uVar15 = *(undefined8 *)PTR_s_instance_100f7db88;
      *(undefined ***)pCVar12 = &PTR_FUN_100e76158;
      *(code **)(pCVar12 + 8) = Game::CallbackWaitForHeroOverTime;
      *(undefined8 *)(pCVar12 + 0x10) = 0;
      *(undefined8 *)(pCVar12 + 0x18) = uVar15;
      UIWaitMgr::StartWait
                (*(UIWaitMgr **)puVar3,(long)this,12000,"",(character *)0x0,(CallbackFuncBase *)0x0,
                 pCVar12,(CallbackFuncBase *)0x0,false);
    }
    UIWaitMgr::Update(*(UIWaitMgr **)puVar3,param_1);
    return;
  }
  if (iVar16 == 4) {
    local_68[0] = "3.3.1.updateplay";
    CProfile::profileBegin(*(CProfile **)PTR_s_instance_100f7dbd0,"Update","3.3.1.updateplay");
    UpdatePlay(this,param_1);
    CProfile::profileEnd(*(CProfile **)puVar2,"3.3.1.updateplay");
    local_68[0] = "3.3.2.event";
    CProfile::profileBegin(*(CProfile **)puVar2,"Update","3.3.2.event");
    EventableObjectHolder::Update(*(EventableObjectHolder **)(this + 0x10),(long)param_1);
    CProfile::profileEnd(*(CProfile **)puVar2,"3.3.2.event");
    local_68[0] = "3.3.3.scenemgr";
    CProfile::profileBegin(*(CProfile **)puVar2,"Update","3.3.3.scenemgr");
    SceneMgr::Update(*(SceneMgr **)(*(long *)PTR_s_instance_100f7db88 + 0x138),param_1);
    CProfile::profileEnd(*(CProfile **)puVar2,"3.3.3.scenemgr");
    local_68[0] = "3.3.4.objserver";
    CProfile::profileBegin(*(CProfile **)puVar2,"Update","3.3.4.objserver");
    ObjectServer::Update(*(ObjectServer **)PTR_s_instance_100f7daa0,param_1);
    CProfile::profileEnd(*(CProfile **)puVar2,"3.3.4.objserver");
    return;
  }
  if (iVar16 == 5) {
    ObjectServer::DeleteAllObjects(*(ObjectServer **)PTR_s_instance_100f7daa0);
    Game::UpdateUI(*(Game **)PTR_s_instance_100f7db88,param_1);
    return;
  }
  return;
}



// ==== UpdateLoad @ 1000ed470 ====

/* GS_GamePlay::UpdateLoad() */

void __thiscall GS_GamePlay::UpdateLoad(GS_GamePlay *this)

{
  int iVar1;
  undefined *puVar2;
  undefined *puVar3;
  uint uVar4;
  int iVar5;
  Game *this_00;
  ulong uVar6;
  long lVar7;
  long *plVar8;
  char acStack_548 [768];
  char local_248 [512];
  long local_48;
  
  puVar3 = PTR_s_instance_100f7db88;
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  local_248[0] = '\0';
  if (*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x158) != 0) {
    _sprintf(local_248,"world/%s.wld");
  }
  _snprintf(acStack_548,0x300,
            "event=update_load map_id=%d prev_map_id=%d world=%s current_world=%s pos=%.2f,%.2f,%.2f leave=%d"
           );
  this_00 = *(Game **)puVar3;
  iVar1 = *(int *)(this_00 + 0x7c);
  if (this_00[0x75] == (Game)0x1 && *(int *)(this_00 + 0x78) != iVar1) {
    this_00[0x75] = (Game)0x0;
    if (((byte)this_00[0x74] & 1) == 0) {
LAB_1000ed570:
      if (*(long *)(this_00 + 0x158) != 0) goto LAB_1000ed578;
      iVar5 = _strcmp((char *)(this_00 + 0x80),local_248);
      if (iVar5 == 0) goto LAB_1000ed5cc;
      uVar6 = Game::LoadWowWorld(this_00,(char *)(this_00 + 0x80));
    }
    else {
LAB_1000ed578:
      uVar6 = Game::ChangeWowWorld(this_00,(char *)(this_00 + 0x80));
    }
    this_00 = *(Game **)puVar3;
    *(undefined4 *)(this_00 + 0x160) = *(undefined4 *)(this_00 + 0x7c);
    if ((uVar6 & 1) == 0) {
      uVar4 = _puts("LoadWowWorld fail.");
      uVar6 = (ulong)uVar4;
      goto LAB_1000ed66c;
    }
  }
  else {
    if ((((this_00[0x75] == (Game)0x0) || (*(long *)(this_00 + 0x158) == 0)) ||
        (((byte)this_00[0x74] & 1) != 0)) ||
       ((*(int *)(this_00 + 0x78) != iVar1 || (this_00[0x80] == (Game)0x0)))) {
      if (((byte)this_00[0x74] & 1) == 0) goto LAB_1000ed570;
      goto LAB_1000ed578;
    }
LAB_1000ed5cc:
    *(int *)(this_00 + 0x160) = iVar1;
  }
  lVar7 = SceneMgr::GetTerrain(*(SceneMgr **)(this_00 + 0x138));
  TerrainTiled::UpdateTiles(*(TerrainTiled **)(lVar7 + 0x60),(vector3d *)(*(long *)puVar3 + 0x100));
  puVar2 = PTR_s_instance_100f7daa0;
  ObjectServer::AddClient
            (*(ObjectServer **)PTR_s_instance_100f7daa0,*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  plVar8 = *(long **)puVar3;
  if ((*(byte *)((long)plVar8 + 0x75) & 1) == 0) {
    (**(code **)(*plVar8 + 0x50))(plVar8,1);
  }
  GameState::SetSubstate((GameState *)this,3);
  *(undefined4 *)(this + 0x48) = 0;
  this[0x50] = (GS_GamePlay)0x0;
  *(undefined4 *)(this + 0x54) = 0;
  if (*(char *)(*(long *)puVar3 + 0x75) == '\x01') {
    *(undefined4 *)(this + 0x58) = 30000;
    ObjectServer::ForceTeleportVisualRefresh(*(ObjectServer **)puVar2);
  }
  uVar6 = CGameSession::SendLoadMapFinish(*(CGameSession **)PTR_s_instance_100f7da70);
  *(undefined4 *)(this + 0x20) = 0;
LAB_1000ed66c:
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail(uVar6);
}



// ==== DoEnterGame @ 1000edb18 ====

/* GS_GamePlay::DoEnterGame() */

void __thiscall GS_GamePlay::DoEnterGame(GS_GamePlay *this)

{
  undefined *puVar1;
  int iVar2;
  undefined4 uVar3;
  CStopwatchMgr *pCVar4;
  char *pcVar5;
  long *plVar6;
  long lVar7;
  long *plVar8;
  byte bVar9;
  
  puVar1 = PTR_s_instance_100f7db88;
  lVar7 = *(long *)PTR_s_instance_100f7db88;
  if (lVar7 == 0) {
    bVar9 = 0;
    pcVar5 = pcRam0000000000000158;
  }
  else {
    bVar9 = *(byte *)(lVar7 + 0x75);
    pcVar5 = *(char **)(lVar7 + 0x158);
  }
  if (pcVar5 == (char *)0x0) {
    return;
  }
  iVar2 = _strcmp(pcVar5,"pvp_eristar_ruin");
  if ((((iVar2 != 0) && (iVar2 = _strcmp(pcVar5,"pvp_on_street"), iVar2 != 0)) &&
      (iVar2 = _strcmp(pcVar5,"pvp_west_wood"), iVar2 != 0)) &&
     ((iVar2 = _strcmp(pcVar5,"pvp_ringofmerciless"), iVar2 != 0 &&
      (iVar2 = _strcmp(pcVar5,"pvp_arenaofcourage"), iVar2 != 0)))) {
    this[0x60] = (GS_GamePlay)0x1;
  }
  if (*(char *)(lVar7 + 0x76) == '\x01') {
    if (*(ZoneMgr **)PTR_s_instance_100f7dbc0 != (ZoneMgr *)0x0) {
      ZoneMgr::ForceRefreshZoneVisualAtLogin(*(ZoneMgr **)PTR_s_instance_100f7dbc0);
      lVar7 = *(long *)puVar1;
    }
    *(undefined1 *)(lVar7 + 0x76) = 0;
  }
  *(undefined1 *)(*(long *)PTR_s_instance_100f7dbb0 + 0x88d0) = 1;
  _g_showMCInfoText = 1;
  GameState::SetSubstate((GameState *)this,4);
  uVar3 = System::CurrentTimeMillis();
  *(undefined4 *)(this + 0x4c) = uVar3;
  CKeyPad::resetKeys();
  Game::ResetTouchIdleCountDown(*(Game **)puVar1);
  *(undefined4 *)(this + 0x20) = 0;
  *(undefined4 *)(this + 0x48) = 0;
  this[0x50] = (GS_GamePlay)0x0;
  if ((bVar9 & 1) != 0) {
    *(undefined4 *)(this + 0x5c) = 0x5dc;
  }
  plVar6 = *(long **)(_s_irrDevice + 0x20);
  FUN_1000889fc(plVar6[0x29],this + 0x28);
  plVar8 = *(long **)(this + 0x28);
  *(undefined8 *)(this + 0x28) = 0;
  if ((plVar8 != (long *)0x0) &&
     (iVar2 = (int)plVar8[1] + -1, *(int *)(plVar8 + 1) = iVar2, iVar2 == 0)) {
    (**(code **)(*plVar8 + 0x10))(plVar8);
    (**(code **)(*plVar8 + 8))(plVar8);
  }
  if ((bVar9 & 1) == 0) {
    (**(code **)(*plVar6 + 0x158))(plVar6);
  }
  *(undefined2 *)(*(long *)puVar1 + 0x74) = 0;
  BaseMenu::s_enableMenuEvent = 1;
  BaseMenu::ResetCaptured();
  if (*(long *)PTR_s_instance_100f7db90 != 0) {
    SfxUI::EnableUISound(true);
  }
  DisplayIndicator(false,false);
  CTouchPad::ResetForInterrupt();
  puVar1 = PTR_s_instance_100f7dad0;
  pCVar4 = *(CStopwatchMgr **)PTR_s_instance_100f7dad0;
  if (pCVar4 == (CStopwatchMgr *)0x0) {
    pCVar4 = operator_new(0x20);
    CStopwatchMgr::CStopwatchMgr(pCVar4);
    pCVar4 = *(CStopwatchMgr **)puVar1;
    if (pCVar4 != (CStopwatchMgr *)0x0) goto LAB_1000edcf8;
  }
  else {
LAB_1000edcf8:
    CStopwatchMgr::Stop(pCVar4,1);
    pCVar4 = *(CStopwatchMgr **)puVar1;
    if (pCVar4 == (CStopwatchMgr *)0x0) {
      pCVar4 = operator_new(0x20);
      CStopwatchMgr::CStopwatchMgr(pCVar4);
      pCVar4 = *(CStopwatchMgr **)puVar1;
    }
    CStopwatchMgr::GetTime(pCVar4,1);
    _printf("\nSTOPWATCH--%s:%d\n");
    pCVar4 = *(CStopwatchMgr **)puVar1;
    if (pCVar4 != (CStopwatchMgr *)0x0) goto LAB_1000edd58;
  }
  pCVar4 = operator_new(0x20);
  CStopwatchMgr::CStopwatchMgr(pCVar4);
  pCVar4 = *(CStopwatchMgr **)puVar1;
LAB_1000edd58:
  CStopwatchMgr::SendTracking(pCVar4,1,0x15,0);
  return;
}



// ==== EnableClientControl @ 1000efec8 ====

/* GS_GamePlay::EnableClientControl(char const*) */

void GS_GamePlay::EnableClientControl(char *param_1)

{
  param_1[0x60] = '\x01';
  return;
}



// ==== UpdatePlay @ 1000ed6a0 ====

/* GS_GamePlay::UpdatePlay(int) */

void __thiscall GS_GamePlay::UpdatePlay(GS_GamePlay *this,int param_1)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined4 uVar4;
  int iVar5;
  ulong uVar6;
  long *plVar7;
  long lVar8;
  undefined8 uVar9;
  Model *this_00;
  undefined4 uVar10;
  float fVar11;
  undefined4 local_68;
  float local_64;
  float local_60;
  char *local_58;
  undefined4 local_50;
  undefined4 uStack_4c;
  char local_45;
  float local_44;
  
  puVar1 = PTR_s_instance_100f7db88;
  uVar6 = Game::IsCompleteLogin();
  if ((uVar6 & 1) == 0) {
    CStateMachine::PopState(*(CStateMachine **)(*(long *)puVar1 + 0x110),true);
  }
  UpdateBackKey();
  UpdateMenuKey();
  puVar2 = PTR_s_instance_100f7dbd0;
  local_58 = "3.3.3.1.update_ui";
  CProfile::profileBegin(*(CProfile **)PTR_s_instance_100f7dbd0,"Update","3.3.3.1.update_ui");
  Game::UpdateUI(*(Game **)puVar1,param_1);
  CProfile::profileEnd(*(CProfile **)puVar2,"3.3.3.1.update_ui");
  local_58 = "3.3.3.2.update_objmgr";
  CProfile::profileBegin(*(CProfile **)puVar2,"Update","3.3.3.2.update_objmgr");
  puVar3 = PTR_s_instance_100f7dbe0;
  ObjectMgr::Update(*(ObjectMgr **)PTR_s_instance_100f7dbe0,param_1);
  CProfile::profileEnd(*(CProfile **)puVar2,"3.3.3.2.update_objmgr");
  local_58 = "3.3.3.3.update_zonemgr";
  CProfile::profileBegin(*(CProfile **)puVar2,"Update","3.3.3.3.update_zonemgr");
  ZoneMgr::Update(*(ZoneMgr **)PTR_s_instance_100f7dbc0,param_1,(vector3d *)0x0);
  CProfile::profileEnd(*(CProfile **)puVar2,"3.3.3.3.update_zonemgr");
  local_58 = "3.3.3.4.update_spelleff";
  CProfile::profileBegin(*(CProfile **)puVar2,"Update","3.3.3.4.update_spelleff");
  SpellEffectMgr::Update(*(SpellEffectMgr **)PTR_s_instance_100f7db08,param_1);
  CProfile::profileEnd(*(CProfile **)puVar2,"3.3.3.4.update_spelleff");
  local_58 = "3.3.3.5.update_smoother";
  CProfile::profileBegin(*(CProfile **)puVar2,"Update","3.3.3.5.update_smoother");
  SmootherManager::Update((uint)*(undefined8 *)PTR_s_instance_100f7db20);
  CProfile::profileEnd(*(CProfile **)puVar2,"3.3.3.5.update_smoother");
  local_58 = "3.3.3.6.update_cam";
  CProfile::profileBegin(*(CProfile **)puVar2,"Update","3.3.3.6.update_cam");
  plVar7 = *(long **)(*(long *)(*(long *)puVar1 + 0x138) + 0x30);
  if (plVar7 != (long *)0x0) {
    (**(code **)(*plVar7 + 0x18))(plVar7,param_1);
  }
  CProfile::profileEnd(*(CProfile **)puVar2,"3.3.3.6.update_cam");
  local_58 = "3.3.3.7.update_combatlog";
  CProfile::profileBegin(*(CProfile **)puVar2,"Update","3.3.3.7.update_combatlog");
  CombatLogMgr::Update((int)*(undefined8 *)PTR_s_instance_100f7da88);
  Draw2dMsgMgr::Update(*(Draw2dMsgMgr **)PTR_s_instance_100f7da90,param_1);
  CProfile::profileEnd(*(CProfile **)puVar2,"3.3.3.7.update_combatlog");
  BaseMenu::ResetReleaseCapturedInGame();
  lVar8 = ObjectMgr::GetHero(*(ObjectMgr **)puVar3);
  if (lVar8 == 0) {
    return;
  }
  this_00 = *(Model **)(lVar8 + 0x80);
  if (this_00 == (Model *)0x0) {
    return;
  }
  if (*(long *)(*(long *)(*(long *)puVar1 + 0x138) + 0x30) == 0) {
    return;
  }
  iVar5 = Model::IsVisible(this_00);
  puVar1 = PTR_s_instance_100f7db80;
  if (iVar5 == 0) {
    return;
  }
  if (*(long *)(this_00 + 0x80) == 0) {
    return;
  }
  if ((IGM::s_isChangeOWOpen & 1) == 0) {
    return;
  }
  if (*(long *)PTR_s_instance_100f7db78 == 0) {
    return;
  }
  if (*(long *)PTR_s_instance_100f7db80 == 0) {
    return;
  }
  iVar5 = Game::IsInGame();
  uVar4 = _SCREEN_HEIGHT;
  uVar10 = _SCREEN_WIDTH;
  if (iVar5 == 0) {
    return;
  }
  local_44 = 0.0;
  local_45 = '\0';
  uVar9 = BaseMenu::GetCapturedChrPointID(*(character **)(*(long *)puVar1 + 0x6f8));
  puVar1 = PTR_s_instance_100f7dab8;
  if (-1 < (int)uVar9) {
    local_58 = (char *)0x0;
    local_50 = uVar10;
    uStack_4c = uVar4;
    CEventManager::CheckMoveFinger
              (0,*(undefined8 *)PTR_s_instance_100f7dab8,&local_58,&local_44,&local_45,1,uVar9);
  }
  iVar5 = CEventManager::IsHold(*(CEventManager **)puVar1,4,1);
  if (iVar5 == 0) {
    iVar5 = CEventManager::IsHold(*(CEventManager **)puVar1,3,1);
    if (iVar5 == 0) {
      _g_heroModelRotateSpeed = 1.0;
      goto LAB_1000eda34;
    }
    local_44 = local_44 - _g_heroModelRotateSpeed;
  }
  else {
    local_44 = local_44 + (float)param_1 * _g_heroModelRotateSpeed;
  }
  _g_heroModelRotateSpeed = _g_heroModelRotateSpeed * 1.1;
  if (500.0 < _g_heroModelRotateSpeed) {
    _g_heroModelRotateSpeed = 500.0;
  }
LAB_1000eda34:
  if (DAT_100d091e0 <= (double)ABS(local_44)) {
    uVar10 = 0x42652ee0;
    fVar11 = local_44 * 0.0005 * 57.295776;
    local_68 = 0;
    local_64 = -(local_44 * 0.0005 * 57.295776);
    if (local_45 == '\0') {
      local_64 = fVar11;
    }
    local_60 = 0.0;
    FUN_1000eed50(&local_58,&local_68);
    uVar9 = Model::GetRotation(this_00);
    local_68 = FUN_1000eee4c(uVar9,&local_58);
    local_64 = (float)uVar10;
    local_60 = fVar11;
    Model::SetRotation(this_00,(quaternion *)&local_68);
  }
  return;
}




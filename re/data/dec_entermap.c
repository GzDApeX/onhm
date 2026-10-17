// ==== HandleCharacterEnterMapResp @ 10001f21c ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CGameSession::HandleCharacterEnterMapResp(INetPacket&) */

void __thiscall CGameSession::HandleCharacterEnterMapResp(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  bool bVar2;
  uint uVar3;
  bool bVar4;
  undefined *puVar5;
  undefined *puVar6;
  undefined *puVar7;
  undefined4 uVar8;
  int iVar9;
  char *pcVar10;
  ulong uVar11;
  DlgMsgBox *this_00;
  undefined1 uVar12;
  ulong uVar13;
  long *plVar14;
  ulong uVar15;
  TouchStick *this_01;
  GS_GamePlay *this_02;
  long unaff_x21;
  Game *this_03;
  int unaff_w22;
  long lVar16;
  float unaff_s8;
  float unaff_s9;
  float unaff_s10;
  float local_98;
  float fStack_94;
  undefined4 local_90;
  char local_81;
  
  RuntimeSample::ResetClientState();
  uVar15 = *(ulong *)(param_1 + 0x18);
  uVar11 = uVar15 + 8;
  uVar13 = *(ulong *)(param_1 + 0x28);
  if (uVar11 <= uVar13) {
    unaff_x21 = *(long *)(*(long *)(param_1 + 0x10) + uVar15);
    *(ulong *)(param_1 + 0x18) = uVar11;
    uVar15 = uVar11;
  }
  uVar11 = uVar15 + 4;
  if (uVar11 <= uVar13) {
    unaff_w22 = *(int *)(*(long *)(param_1 + 0x10) + uVar15);
    *(ulong *)(param_1 + 0x18) = uVar11;
    uVar1 = uVar15 + 8;
    uVar15 = uVar11;
    uVar11 = uVar1;
  }
  uVar1 = uVar11;
  if (uVar11 <= uVar13) {
    unaff_s8 = *(float *)(*(long *)(param_1 + 0x10) + uVar15);
    *(ulong *)(param_1 + 0x18) = uVar11;
    uVar1 = uVar11 + 4;
    uVar15 = uVar11;
  }
  uVar11 = uVar1;
  if (uVar1 <= uVar13) {
    unaff_s9 = *(float *)(*(long *)(param_1 + 0x10) + uVar15);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar11 = uVar1 + 4;
    uVar15 = uVar1;
  }
  if (uVar11 <= uVar13) {
    unaff_s10 = *(float *)(*(long *)(param_1 + 0x10) + uVar15);
    *(ulong *)(param_1 + 0x18) = uVar11;
  }
  puVar7 = PTR_s_instance_100f7db88;
  this_02 = *(GS_GamePlay **)(*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x110) + 0x58);
  if ((((this_02 == (GS_GamePlay *)0x0) || (iVar9 = Game::IsInGame(), iVar9 == 0)) ||
      (*(int *)(this_02 + 8) != 4)) || (*(int *)(*(long *)puVar7 + 0x160) != unaff_w22)) {
    PersonalLoot::BeginSession();
    bVar4 = false;
    this[0x5e9] = (CGameSession)0x1;
    this[0x5c8] = (CGameSession)0x1;
  }
  else {
    lVar16 = *(long *)(*(long *)PTR_s_instance_100f7dbe0 + 0x88);
    PersonalLoot::BeginSession();
    this[0x5e9] = (CGameSession)0x1;
    this[0x5c8] = (CGameSession)0x1;
    if (lVar16 == unaff_x21) {
      GS_GamePlay::BeginDelayedAuthorityRelocation(this_02,unaff_s8,unaff_s9,unaff_s10);
      bVar4 = true;
    }
    else {
      bVar4 = false;
    }
  }
  if (*(long *)(this + 0x116e8) == 0) {
    HandleAccountRemainGoldInGame();
  }
  iVar9 = Game::IsInGame();
  if ((this_02 == (GS_GamePlay *)0x0 || iVar9 == 0) ||
     (((*(byte *)(*(long *)puVar7 + 0x75) & 1) == 0 &&
      (3 < *(uint *)(this_02 + 8) || *(uint *)(this_02 + 8) == 1)))) {
    bVar2 = bVar4;
    if (this_02 == (GS_GamePlay *)0x0) {
      bVar2 = true;
    }
    if (!bVar2) {
      GS_GamePlay::DisableClientControl((char *)this_02);
    }
  }
  puVar6 = PTR_s_instance_100f7db78;
  puVar5 = PTR_s_instance_100f7da70;
  lVar16 = *(long *)(this + 0x116e8);
  if ((this_02 != (GS_GamePlay *)0x0 && lVar16 != 0) && (*(int *)(this_02 + 8) != 5)) {
    if (*(IGM **)(*(long *)puVar7 + 0x178) != (IGM *)0x0) {
      IGM::SetReconnectMsg(*(IGM **)(*(long *)puVar7 + 0x178),0,true,true);
      lVar16 = *(long *)(this + 0x116e8);
    }
    if ((int)*(uint *)(lVar16 + 0xa0) < 5000) {
      local_81 = '\0';
      local_98 = (float)((uint)local_98._1_3_ << 8);
      WebLog(this,3,0xc356,&local_98,0);
    }
    else {
      local_81 = '\0';
      local_98 = (float)((uint)local_98._1_3_ << 8);
      WebLog(this,3,*(uint *)(lVar16 + 0xa0) / 10000 + 50000,&local_98,0);
    }
    if (local_81 < '\0') {
      operator_delete((void *)CONCAT44(fStack_94,local_98));
    }
    if (*(int *)(*(long *)(this + 0x116e8) + 0xa0) < 0x2711) {
      lVar16 = *(long *)PTR_s_instance_100f7dbb0;
      pcVar10 = (char *)CStringManager::GetString(0x580);
      uVar8 = ram0x000100fda8b8;
      local_98 = (float)_SCREEN_WIDTH * 0.5;
      fStack_94 = (float)(_SCREEN_HEIGHT / 2);
      local_90 = 0;
      if (Game::m_bShowInterface == '\x01') {
        if (*(long *)(*(long *)puVar7 + 0x178) != 0) {
          plVar14 = *(long **)(*(long *)(*(long *)puVar7 + 0x178) + 0x360);
          if ((plVar14 == (long *)0x0) ||
             (uVar11 = (**(code **)(*plVar14 + 0xa0))(plVar14), (uVar11 & 1) == 0)) {
            uVar12 = 1;
          }
          else {
            uVar12 = 0;
          }
          *(undefined1 *)(lVar16 + 0x88d0) = uVar12;
        }
        utf82unicodeForDisplay(pcVar10,&_s_fontWCharBuff,0x400);
        FontMgr::autoDraw2dTextUTF16
                  (0x3f800000,lVar16,&_s_fontWCharBuff,&local_98,uVar8,0x10,1,1,3,0xff000000,1);
      }
      if ((*(long *)puVar6 != 0) &&
         (this_00 = *(DlgMsgBox **)(*(long *)puVar6 + 0x3d0), this_00 != (DlgMsgBox *)0x0)) {
        DlgMsgBox::CancelMsg(this_00,(void *)0x0);
      }
    }
    else {
      this_03 = *(Game **)puVar7;
      pcVar10 = (char *)CStringManager::GetString(0x2084);
      Game::SetWarning(this_03,pcVar10,false,true,0,false);
    }
    DropReconnectMgr(this);
    if ((*(long *)puVar6 != 0) && (iVar9 = Game::IsInGame(), iVar9 != 0)) {
      lVar16 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
      if (lVar16 != 0) {
        SendArenaGetPlayerData(*(CGameSession **)puVar5,*(ulonglong *)(lVar16 + 8));
      }
      SendRandDungeonGetPlayerData();
    }
  }
  lVar16 = *(long *)(*(long *)(*(long *)puVar7 + 0x138) + 0x30);
  uVar3 = *(uint *)(lVar16 + 0x240);
  if ((uVar3 >> 0xe & 1) != 0) {
    *(uint *)(lVar16 + 0x240) = uVar3 & 0xffffbfff;
  }
  if ((*(long *)puVar6 != 0) &&
     (this_01 = *(TouchStick **)(*(long *)puVar6 + 0x250), this_01 != (TouchStick *)0x0)) {
    if (!bVar4) {
      TouchStick::ResetTouchStick(this_01);
    }
    TouchStick::ShowTouchStick(this_01,false,false);
  }
  *(undefined1 *)(*(long *)puVar5 + 0x3fc) = 1;
  if (this_02 != (GS_GamePlay *)0x0) {
    GS_GamePlay::TraceAuthorityState((char *)this_02,0xc8ffd1);
  }
  return;
}



// ==== HandlePlayerFirstPushToWorld @ 100020f88 ====

/* CGameSession::HandlePlayerFirstPushToWorld(INetPacket&) */

void __thiscall CGameSession::HandlePlayerFirstPushToWorld(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  byte bVar2;
  undefined *puVar3;
  bool bVar4;
  int iVar5;
  char *pcVar6;
  char *pcVar7;
  
  puVar3 = PTR_s_instance_100f7db88;
  pcVar6 = *(char **)(*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x110) + 0x58);
  if (pcVar6 == (char *)0x0) {
    return;
  }
  GS_GamePlay::TraceAuthorityState(pcVar6,0xc9004d);
  GS_GamePlay::CompleteDelayedAuthorityRelocation(pcVar6);
  if ((*(long *)PTR_s_instance_100f7db78 != 0) && (*(int *)(pcVar6 + 8) == 3)) {
    pcVar7 = *(char **)(*(long *)puVar3 + 0x158);
    iVar5 = _strcmp(pcVar7,"pvp_eristar_ruin");
    if ((iVar5 == 0) ||
       (((iVar5 = _strcmp(pcVar7,"pvp_on_street"), iVar5 == 0 ||
         (iVar5 = _strcmp(pcVar7,"pvp_west_wood"), iVar5 == 0)) ||
        (iVar5 = _strcmp(pcVar7,"pvp_ringofmerciless"), iVar5 == 0)))) {
      bVar4 = false;
    }
    else {
      iVar5 = _strcmp(pcVar7,"pvp_arenaofcourage");
      bVar4 = iVar5 != 0;
    }
    uVar1 = *(long *)(param_1 + 0x18) + 1;
    if (*(ulong *)(param_1 + 0x28) < uVar1) {
      if (!bVar4) goto LAB_1000210c4;
    }
    else {
      bVar2 = *(byte *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
      *(ulong *)(param_1 + 0x18) = uVar1;
      if (!bVar4 && (bVar2 & 1) == 0) goto LAB_1000210c4;
    }
    GS_GamePlay::EnableClientControl(pcVar6);
  }
LAB_1000210c4:
  GS_GamePlay::TraceAuthorityState(pcVar6,0xc900e4);
  return;
}




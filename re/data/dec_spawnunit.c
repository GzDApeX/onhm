// ==== SpawnUnit @ 10012f848 ====

/* ObjectServer::SpawnUnit(unsigned long long, INetPacket&) */

Unit * __thiscall ObjectServer::SpawnUnit(ObjectServer *this,ulonglong param_1,INetPacket *param_2)

{
  int iVar1;
  Creature *this_00;
  ObjectServer *pOVar2;
  ObjectServer *pOVar3;
  ObjectServer *pOVar4;
  Unit *pUVar5;
  ObjectServer *pOVar6;
  
  iVar1 = (int)(param_1 >> 0x20);
  if (iVar1 == 0x20a) {
    if (param_1 == *(ulonglong *)(*(long *)PTR_s_instance_100f7dbe0 + 0x88)) {
      this_00 = *(Creature **)(*(long *)PTR_s_instance_100f7da70 + 0x5c0);
    }
    else {
      for (pOVar3 = *(ObjectServer **)(this + 0x28); pOVar3 != (ObjectServer *)0x0;
          pOVar3 = *(ObjectServer **)pOVar3) {
        while (*(ulong *)(pOVar3 + 0x20) <= param_1) {
          if (param_1 <= *(ulong *)(pOVar3 + 0x20)) {
            if ((pOVar3 != this + 0x28) &&
               (pUVar5 = *(Unit **)(pOVar3 + 0x28), pUVar5 != (Unit *)0x0)) {
              (**(code **)(*(long *)pUVar5 + 0x18))(pUVar5,param_2);
              return pUVar5;
            }
            goto LAB_10012f9a4;
          }
          pOVar3 = *(ObjectServer **)(pOVar3 + 8);
          if (pOVar3 == (ObjectServer *)0x0) goto LAB_10012f9a4;
        }
      }
LAB_10012f9a4:
      this_00 = operator_new(0x6f8);
      Player::Player((Player *)this_00,0x20a);
    }
  }
  else {
    if (iVar1 != 0x40a) {
      return (Unit *)0x0;
    }
    for (pOVar3 = *(ObjectServer **)(this + 0x28); pOVar3 != (ObjectServer *)0x0;
        pOVar3 = *(ObjectServer **)pOVar3) {
      while (*(ulong *)(pOVar3 + 0x20) <= param_1) {
        if (param_1 <= *(ulong *)(pOVar3 + 0x20)) {
          if ((pOVar3 != this + 0x28) && (pUVar5 = *(Unit **)(pOVar3 + 0x28), pUVar5 != (Unit *)0x0)
             ) {
            (**(code **)(*(long *)pUVar5 + 0x18))(pUVar5,param_2);
            iVar1 = (**(code **)(*(long *)pUVar5 + 0x240))(pUVar5);
            if (iVar1 == 0) {
              return pUVar5;
            }
            Unit::ApplyAuthoritativeDeadState(pUVar5,false);
            return pUVar5;
          }
          goto LAB_10012f968;
        }
        pOVar3 = *(ObjectServer **)(pOVar3 + 8);
        if (pOVar3 == (ObjectServer *)0x0) goto LAB_10012f968;
      }
    }
LAB_10012f968:
    this_00 = operator_new(0x8b8);
    Creature::Creature(this_00);
  }
  *(ulonglong *)(this_00 + 8) = param_1;
  (**(code **)(*(long *)this_00 + 0x18))(this_00,param_2);
  if (param_1 >> 0x20 == 0x40a) {
    if (*(Unit *)(this_00 + 0xe0) == (Unit)0x1) {
      (**(code **)(*(long *)this_00 + 8))(this_00);
      return (Unit *)0x0;
    }
    (**(code **)(*(long *)this_00 + 0xc0))(this_00);
    iVar1 = (**(code **)(*(long *)this_00 + 0x240))(this_00);
    if (iVar1 != 0) {
      Unit::ApplyAuthoritativeDeadState((Unit *)this_00,false);
    }
  }
  else {
    (**(code **)(*(long *)this_00 + 0xc0))(this_00);
  }
  if (param_1 == *(ulonglong *)(*(ObjectMgr **)PTR_s_instance_100f7dbe0 + 0x88)) {
    ObjectMgr::AddUnit(*(ObjectMgr **)PTR_s_instance_100f7dbe0,(Unit *)this_00);
    Unit::LandOnGround((Unit *)this_00);
  }
  pOVar4 = *(ObjectServer **)(this + 0x28);
  pOVar3 = this + 0x28;
  do {
    pOVar6 = pOVar3;
    if (pOVar4 == (ObjectServer *)0x0) {
LAB_10012fa78:
      pOVar2 = operator_new(0x30);
      *(ulonglong *)(pOVar2 + 0x20) = param_1;
      *(undefined8 *)(pOVar2 + 0x28) = 0;
      *(undefined8 *)pOVar2 = 0;
      *(undefined8 *)(pOVar2 + 8) = 0;
      *(ObjectServer **)(pOVar2 + 0x10) = pOVar3;
      *(ObjectServer **)pOVar6 = pOVar2;
      if (**(long **)(this + 0x20) != 0) {
        *(long *)(this + 0x20) = **(long **)(this + 0x20);
      }
      FUN_10000b484(*(undefined8 *)(this + 0x28),pOVar2);
      *(long *)(this + 0x30) = *(long *)(this + 0x30) + 1;
LAB_10012fac0:
      *(Creature **)(pOVar2 + 0x28) = this_00;
      return (Unit *)this_00;
    }
    while (pOVar2 = pOVar4, pOVar3 = pOVar2, *(ulong *)(pOVar2 + 0x20) <= param_1) {
      if (param_1 <= *(ulong *)(pOVar2 + 0x20)) goto LAB_10012fac0;
      pOVar4 = *(ObjectServer **)(pOVar2 + 8);
      if (*(ObjectServer **)(pOVar2 + 8) == (ObjectServer *)0x0) {
        pOVar6 = pOVar2 + 8;
        goto LAB_10012fa78;
      }
    }
    pOVar4 = *(ObjectServer **)pOVar2;
  } while( true );
}



// ==== OnHeroCreated @ 100020890 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CGameSession::OnHeroCreated() */

void __thiscall CGameSession::OnHeroCreated(CGameSession *this)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined4 uVar4;
  int iVar5;
  character *pcVar6;
  char *pcVar7;
  ulong uVar8;
  DlgMsgBox *this_00;
  long lVar9;
  undefined1 uVar10;
  long *plVar11;
  GameState *this_01;
  Game *this_02;
  DlgQuestLog *this_03;
  IGM *this_04;
  float local_68;
  float fStack_64;
  undefined4 local_60;
  char local_51;
  
  puVar2 = PTR_s_instance_100f7db88;
  this_01 = *(GameState **)(*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x110) + 0x58);
  if (*(long *)(this + 0x116e8) == 0 || this_01 == (GameState *)0x0) {
    return;
  }
  if (*(int *)(this_01 + 8) != 5) {
    return;
  }
  _puts("\t\t!!!RECONNECT MSG: Reconnect OK");
  this_04 = *(IGM **)(*(long *)puVar2 + 0x178);
  if (this_04 == (IGM *)0x0) {
    MailSystem::SendGetMailListRequest(*(MailSystem **)(*(long *)puVar2 + 400),true);
    Game::ResetTouchIdleCountDown(*(Game **)puVar2);
    GameState::SetSubstate(this_01,4);
    pcVar6 = (character *)0x0;
  }
  else {
    IGM::SetReconnectMsg(this_04,0,true,true);
    MailSystem::SendGetMailListRequest(*(MailSystem **)(*(long *)puVar2 + 400),true);
    Game::ResetTouchIdleCountDown(*(Game **)puVar2);
    GameState::SetSubstate(this_01,4);
    pcVar6 = (character *)RenderFX::Find(*(RenderFX **)(this_04 + 0x28),"IGM.btnblackcover");
  }
  UIWaitMgr::StartWait
            (*(UIWaitMgr **)PTR_s_instance_100f7dbe8,(long)this,5000,"",pcVar6,
             (CallbackFuncBase *)0x0,(CallbackFuncBase *)0x0,(CallbackFuncBase *)0x0,true);
  if ((int)*(uint *)(*(long *)(this + 0x116e8) + 0xa0) < 5000) {
    local_51 = '\0';
    local_68 = (float)((uint)local_68._1_3_ << 8);
    WebLog(this,3,0xc356,&local_68,0);
  }
  else {
    local_51 = '\0';
    local_68 = (float)((uint)local_68._1_3_ << 8);
    WebLog(this,3,*(uint *)(*(long *)(this + 0x116e8) + 0xa0) / 10000 + 50000,&local_68,0);
  }
  if (local_51 < '\0') {
    operator_delete((void *)CONCAT44(fStack_64,local_68));
  }
  puVar3 = PTR_s_instance_100f7dbe0;
  puVar1 = PTR_s_instance_100f7db78;
  if (*(int *)(*(long *)(this + 0x116e8) + 0xa0) < 0x2711) {
    lVar9 = *(long *)PTR_s_instance_100f7dbb0;
    pcVar7 = (char *)CStringManager::GetString(0x580);
    uVar4 = ram0x000100fda8b8;
    local_68 = (float)_SCREEN_WIDTH * 0.5;
    fStack_64 = (float)(_SCREEN_HEIGHT / 2);
    local_60 = 0;
    if (Game::m_bShowInterface == '\x01') {
      if (*(long *)(*(long *)puVar2 + 0x178) != 0) {
        plVar11 = *(long **)(*(long *)(*(long *)puVar2 + 0x178) + 0x360);
        if ((plVar11 == (long *)0x0) ||
           (uVar8 = (**(code **)(*plVar11 + 0xa0))(plVar11), (uVar8 & 1) == 0)) {
          uVar10 = 1;
        }
        else {
          uVar10 = 0;
        }
        *(undefined1 *)(lVar9 + 0x88d0) = uVar10;
      }
      utf82unicodeForDisplay(pcVar7,&_s_fontWCharBuff,0x400);
      FontMgr::autoDraw2dTextUTF16
                (0x3f800000,lVar9,&_s_fontWCharBuff,&local_68,uVar4,0x10,1,1,3,0xff000000,1);
    }
    if (*(long *)puVar1 == 0) goto LAB_100020c08;
    this_00 = *(DlgMsgBox **)(*(long *)puVar1 + 0x3d0);
    if (this_00 != (DlgMsgBox *)0x0) {
      DlgMsgBox::CancelMsg(this_00,(void *)0x0);
    }
  }
  else {
    this_02 = *(Game **)puVar2;
    pcVar7 = (char *)CStringManager::GetString(0x2084);
    Game::SetWarning(this_02,pcVar7,false,true,0,false);
  }
  if ((*(long *)puVar1 != 0) && (iVar5 = Game::IsInGame(), iVar5 != 0)) {
    lVar9 = ObjectMgr::GetHero(*(ObjectMgr **)puVar3);
    if (lVar9 != 0) {
      SendArenaGetPlayerData(*(CGameSession **)PTR_s_instance_100f7da70,*(ulonglong *)(lVar9 + 8));
    }
    SendRandDungeonGetPlayerData();
    this_03 = *(DlgQuestLog **)(*(long *)puVar1 + 0x300);
    if ((this_03 != (DlgQuestLog *)0x0) &&
       (iVar5 = (**(code **)(*(long *)this_03 + 0xa0))(this_03), iVar5 != 0)) {
      DlgQuestLog::RefreshCurQuest(this_03);
    }
  }
LAB_100020c08:
  lVar9 = ObjectMgr::GetHero(*(ObjectMgr **)puVar3);
  if (lVar9 != 0) {
    SendGetPlayerGoldCount(*(ulonglong *)PTR_s_instance_100f7da70,*(string **)(lVar9 + 8));
  }
  DropReconnectMgr(this);
  return;
}



// ==== EnterGame @ 1000e38ac ====

/* Game::EnterGame(unsigned long long) */

undefined8 __thiscall Game::EnterGame(Game *this,ulonglong param_1)

{
  undefined *puVar1;
  GS_GamePlay *this_00;
  ulong uVar2;
  
  if (*(LGM **)(this + 0x180) != (LGM *)0x0) {
    LGM::EnableEnter(*(LGM **)(this + 0x180),true);
  }
  *(ulonglong *)(*(long *)PTR_s_instance_100f7dbe0 + 0x88) = param_1;
  this_00 = operator_new(0x68);
  GS_GamePlay::GS_GamePlay(this_00);
  *(ulonglong *)(this_00 + 0x18) = param_1;
  CStateMachine::SetState(*(CStateMachine **)(this + 0x110),(GameState *)this_00);
  puVar1 = PTR_s_instance_100f7dab8;
  CEventManager::StartVisualKeyMap(*(CEventManager **)PTR_s_instance_100f7dab8);
  CEventManager::StartTargetSel(*(CEventManager **)puVar1);
  uVar2 = _IsDevice_iPad();
  if ((uVar2 & 1) == 0) {
    EnableRotateDevice(false);
  }
  return 1;
}




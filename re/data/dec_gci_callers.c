// refs to 0x10007afd8:
//   from Entry Point  (no fn)
//   from 10118c72d  (no fn)
//   from 10003300c  in SendGetPlayerGoldCount @ 100032eac
//   from 1000356e4  in InitSession @ 10003542c
//   from 100041f90  in HandleAccountRemainGoldOnWebResp @ 100041d54
//   from 10007d2ac  in SendBindTransferGoldOnCharacter @ 10007d288
//   from 10007af94  in UpdateCdkRedemption @ 10007ada4
//   from 10003d128  in HandleAuthenticatedLogin @ 10003cfc4
//   from 100033358  in LastPurchaseSubmitted @ 1000331e8
//   from 10007446c  in HandleTransferCoins @ 10007435c
//   from 100032e44  in SendGetSubscriptionTime @ 100032d94
//   from 1000335f4  in RequestGetConsumedInfo @ 100033544
//   from 10003cd20  in HandleGLLogin @ 10003cb18
//   from 100073b30  in HandleConsumedInfo @ 100073ac8

// ==== SendGetPlayerGoldCount @ 100032eac ====

/* CGameSession::SendGetPlayerGoldCount(unsigned long long, std::string const&) */

void CGameSession::SendGetPlayerGoldCount(ulonglong param_1,string *param_2)

{
  ulong uVar1;
  undefined *puVar2;
  ulong uVar3;
  char *pcVar4;
  size_t sVar5;
  undefined ***pppuVar6;
  WebSession *pWVar7;
  undefined **local_180;
  size_t local_178;
  undefined8 local_170;
  undefined8 local_168;
  undefined8 local_160;
  undefined8 uStack_158;
  undefined2 local_150;
  string *local_14c [32];
  long local_48;
  
  puVar2 = PTR_s_instance_100f7db88;
  pppuVar6 = &local_180;
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  uVar3 = Game::IsInGame();
  if ((uVar3 & 1) == 0) {
    pWVar7 = *(WebSession **)PTR_s_instance_100f7da58;
    pcVar4 = (char *)Game::GetGLLiveUid(*(Game **)puVar2);
    sVar5 = _strlen(pcVar4);
    if (0x7ffffffffffffff6 < sVar5) {
                    /* WARNING: Subroutine does not return */
      FUN_100009bf0();
    }
    if (sVar5 < 0x17) {
      local_170 = (string **)CONCAT17((char)sVar5,(undefined7)local_170);
    }
    else {
      uVar3 = (sVar5 & 0x7ffffffffffffff8) + 8;
      uVar1 = 0x19;
      if (uVar3 != 0x18) {
        uVar1 = uVar3;
      }
      pppuVar6 = operator_new(uVar1);
      local_170 = (string **)(uVar1 | 0x8000000000000000);
      local_180 = (undefined **)pppuVar6;
      local_178 = sVar5;
    }
    _memmove(pppuVar6,pcVar4,sVar5);
    *(undefined1 *)((long)pppuVar6 + sVar5) = 0;
    WebSession::InitGetConsumedInfo(pWVar7,&local_180,0);
    if ((long)local_170 < 0) {
      operator_delete(local_180);
    }
  }
  else {
    local_168 = 0;
    local_150 = 0x27;
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
    local_180 = &PTR_FUN_100e709f8;
    local_178 = 0x100;
    uStack_158 = 8;
    local_160 = 8;
    local_170 = local_14c;
    local_14c[0] = param_2;
    CClientSession::SendPacket((CClientSession *)param_1,(INetPacket *)&local_180);
    local_180 = &PTR_FUN_100e709f8;
    if ((local_170 != (string **)0x0) && (local_170 != local_14c)) {
      operator_delete__(local_170);
    }
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}



// ==== InitSession @ 10003542c ====

/* CGameSession::InitSession(char const*, unsigned int, char const*, char const*) */

undefined8 __thiscall
CGameSession::InitSession(CGameSession *this,char *param_1,uint param_2,char *param_3,char *param_4)

{
  size_t sVar1;
  undefined2 *puVar2;
  undefined *puVar3;
  int iVar4;
  char *pcVar5;
  string *psVar6;
  string *psVar7;
  void *pvVar8;
  Game *this_00;
  long lVar9;
  ulong uVar10;
  long lVar11;
  undefined2 local_68;
  undefined1 uStack_66;
  undefined5 uStack_65;
  size_t sStack_60;
  byte local_51;
  
  puVar3 = PTR_s_instance_100f7da58;
  iVar4 = WebSession::IsInitOk(*(WebSession **)PTR_s_instance_100f7da58);
  if ((((param_3 != (char *)0x0) && (iVar4 != 0)) && (param_4 != (char *)0x0)) &&
     ((*param_3 != '\0' && (*param_4 != '\0')))) {
    if ((_g_lastErrorCode != 0x4002) && (iVar4 = onhm_ios_auth::IsVersionRejected(), iVar4 == 0)) {
      this[0x11722] = (CGameSession)0x1;
      this[0x118c8] = (CGameSession)0x0;
      this[0x118f8] = (CGameSession)0x0;
      *(undefined2 *)(this + 0x5c9) = 0;
      *(undefined4 *)(this + 0x118c0) = 0;
      psVar6 = (string *)std::string::assign((char *)(this + 0x658));
      std::string::operator=((string *)(this + 0x38),psVar6);
      *(short *)(this + 0x670) = (short)param_2;
      *(uint *)(this + 0x50) = param_2 & 0xffff;
      psVar7 = (string *)std::string::assign((char *)(this + 0x678));
      psVar6 = (string *)(this + 8);
      std::string::operator=(psVar6,psVar7);
      psVar7 = (string *)std::string::assign((char *)(this + 0x690));
      std::string::operator=((string *)(this + 0x20),psVar7);
      *(undefined4 *)(this + 0x11950) = 0;
      _s_accountLevel = 0;
      _s_freeTime = 0;
      _s_hasZoneLimit = 0;
      _s_lastCharacterLocked = 2;
      this[0x11954] = (CGameSession)0x0;
      *(undefined4 *)(this + 0x11958) = 0;
      _g_lastErrorCode = 0;
      UpdateWebLogInfo(this);
      local_51 = 2;
      local_68 = 0x920;
      uStack_66 = 0;
      lVar11 = (long)(char)this[0x1f];
      psVar7 = psVar6;
      if (lVar11 < 0) {
        lVar11 = *(long *)(this + 0x10);
        psVar7 = *(string **)(this + 8);
      }
      if (lVar11 != 0) {
        lVar9 = 0;
        do {
          pvVar8 = _memchr(&local_68,(int)(char)psVar7[lVar9],2);
          if (pvVar8 == (void *)0x0) break;
          lVar9 = lVar9 + 1;
        } while (lVar11 != lVar9);
      }
      std::string::erase((ulong)psVar6,0);
      uVar10 = (ulong)(char)this[0x1f];
      psVar7 = psVar6;
      if ((long)uVar10 < 0) {
        uVar10 = *(ulong *)(this + 0x10);
        psVar7 = *(string **)(this + 8);
      }
      puVar2 = (undefined2 *)CONCAT53(uStack_65,CONCAT12(uStack_66,local_68));
      sVar1 = sStack_60;
      if (-1 < (char)local_51) {
        puVar2 = &local_68;
        sVar1 = (ulong)local_51;
      }
      while ((uVar10 != 0 &&
             (pvVar8 = _memchr(puVar2,(int)(char)psVar7[uVar10 - 1],sVar1), pvVar8 != (void *)0x0)))
      {
        uVar10 = uVar10 - 1;
      }
      std::string::erase((ulong)psVar6,uVar10);
      *(undefined4 *)(this + 0x117a4) = 0;
      std::string::operator=((string *)(this + 0x116f0),psVar6);
      Game::SetGLLiveUid(*(Game **)PTR_s_instance_100f7db88,(string *)(this + 0x116f0));
      std::string::operator=((string *)(this + 0x11708),(string *)(this + 0x20));
      WebSession::InitGetConsumedInfo(*(WebSession **)puVar3,this + 0x116f0,1);
      this[0x11721] = (CGameSession)0x1;
      if ((char)local_51 < '\0') {
        operator_delete((void *)CONCAT53(uStack_65,CONCAT12(uStack_66,local_68)));
      }
      return 1;
    }
    _g_lastErrorMsgShowed = 0;
    this_00 = *(Game **)PTR_s_instance_100f7db88;
    pcVar5 = (char *)CStringManager::GetString(0x2033);
    Game::SetWarning(this_00,pcVar5,false,true,0,false);
  }
  return 0;
}



// ==== HandleAccountRemainGoldOnWebResp @ 100041d54 ====

/* CGameSession::HandleAccountRemainGoldOnWebResp(int, int) */

void __thiscall
CGameSession::HandleAccountRemainGoldOnWebResp(CGameSession *this,int param_1,int param_2)

{
  ulong uVar1;
  undefined *puVar2;
  undefined8 uVar3;
  char *pcVar4;
  size_t sVar5;
  undefined8 *****pppppuVar6;
  long lVar7;
  undefined8 uVar8;
  WebSession *pWVar9;
  ulong uVar10;
  undefined8 in_stack_fffffffffffffd70;
  undefined8 ****local_250;
  size_t sStack_248;
  undefined8 local_240;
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
  undefined8 local_70;
  undefined8 uStack_68;
  undefined8 uStack_60;
  undefined8 uStack_58;
  long local_48;
  
  puVar2 = PTR_s_instance_100f7db80;
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  lVar7 = *(long *)PTR_s_instance_100f7db80;
  if (lVar7 != 0) {
    if (*(long *)(lVar7 + 0x278) != 0) {
      DlgCreatePlayer::EndHandelAccountRemainGold();
      lVar7 = *(long *)puVar2;
    }
    uVar8 = *(undefined8 *)(lVar7 + 0x2a8);
    if (param_1 == 0) {
      uStack_68 = 0;
      local_70 = 0;
      uStack_58 = 0;
      uStack_60 = 0;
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
      uVar10 = (ulong)(uint)(param_2 / 10000);
      sStack_248 = 0;
      local_250 = (undefined8 *****)0x0;
      uStack_238 = 0;
      local_240 = 0;
      pcVar4 = (char *)CStringManager::GetString(0x58f);
      DlgStoreMoneyAssign::GetCurPlayerInfo();
      _snprintf((char *)&local_250,0x200,pcVar4);
      DlgMsgBox::ShowMsg(uVar8,&local_250,0,10,2,1,0,0,
                         CONCAT62((uint6)(uVar10 >> 0x10) & 0xffffffffff00,1),"","",0,0x10,
                         DAT_100fdb150,DAT_100fdb150,0);
    }
    else {
      uVar3 = CStringManager::GetString(0x590);
      DlgMsgBox::ShowMsg(uVar8,uVar3,0,10,2,1,0,0,
                         CONCAT62((uint6)((ulong)in_stack_fffffffffffffd70 >> 0x10) & 0xffffffffff00
                                  ,1),"","",0,0x10,DAT_100fdb150,DAT_100fdb150,0);
    }
  }
  pWVar9 = *(WebSession **)PTR_s_instance_100f7da58;
  pcVar4 = (char *)Game::GetGLLiveUid(*(Game **)PTR_s_instance_100f7db88);
  sVar5 = _strlen(pcVar4);
  if (0x7ffffffffffffff6 < sVar5) {
                    /* WARNING: Subroutine does not return */
    FUN_100009bf0();
  }
  if (sVar5 < 0x17) {
    local_240 = CONCAT17((char)sVar5,(undefined7)local_240);
    pppppuVar6 = &local_250;
  }
  else {
    uVar10 = (sVar5 & 0x7ffffffffffffff8) + 8;
    uVar1 = 0x19;
    if (uVar10 != 0x18) {
      uVar1 = uVar10;
    }
    pppppuVar6 = operator_new(uVar1);
    local_240 = uVar1 | 0x8000000000000000;
    local_250 = pppppuVar6;
    sStack_248 = sVar5;
  }
  _memmove(pppppuVar6,pcVar4,sVar5);
  *(undefined1 *)((long)pppppuVar6 + sVar5) = 0;
  WebSession::InitGetConsumedInfo(pWVar9,&local_250,0);
  if ((long)local_240 < 0) {
    operator_delete(local_250);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}



// ==== SendBindTransferGoldOnCharacter @ 10007d288 ====

/* WebSession::SendBindTransferGoldOnCharacter(std::string const&, unsigned long long, std::string
   const&) */

void __thiscall
WebSession::SendBindTransferGoldOnCharacter
          (WebSession *this,string *param_1,ulonglong param_2,string *param_3)

{
  string *psVar1;
  ulong uVar2;
  long lVar3;
  void *local_50;
  ulong uStack_48;
  ulong local_40;
  
  InitGetConsumedInfo(this,param_1,3);
  lVar3 = *(long *)(this + 0x38);
  *(ulonglong *)(lVar3 + 0x70) = param_2;
  uVar2 = *(ulong *)(param_3 + 8);
  if (-1 < (char)param_3[0x17]) {
    uVar2 = (ulong)(byte)param_3[0x17];
  }
  psVar1 = (string *)(*(long *)PTR_s_instance_100f7da70 + 0x11860);
  if (uVar2 != 0) {
    psVar1 = param_3;
  }
  if ((char)psVar1[0x17] < '\0') {
    FUN_10000f614(&local_50,*(undefined8 *)psVar1,*(undefined8 *)(psVar1 + 8));
  }
  else {
    uStack_48 = *(ulong *)(psVar1 + 8);
    local_50 = *(void **)psVar1;
    local_40 = *(ulong *)(psVar1 + 0x10);
  }
  uVar2 = uStack_48;
  if (-1 < (long)local_40) {
    uVar2 = local_40 >> 0x38;
  }
  if (uVar2 == 0) {
    std::string::assign((char *)&local_50);
  }
  std::string::operator=((string *)(lVar3 + 0x30),(string *)&local_50);
  if ((long)local_40 < 0) {
    operator_delete(local_50);
  }
  return;
}



// ==== UpdateCdkRedemption @ 10007ada4 ====

/* WebSession::UpdateCdkRedemption() */

void __thiscall WebSession::UpdateCdkRedemption(WebSession *this)

{
  WebSession *pWVar1;
  WebSession *pWVar2;
  WebSession *pWVar3;
  ulong uVar4;
  long lVar5;
  undefined *puVar6;
  size_t sVar7;
  undefined8 ***pppuVar8;
  ulong uVar9;
  GLXHttp *this_00;
  time_t tVar10;
  int iVar11;
  char *pcVar12;
  long lVar13;
  undefined8 **local_68;
  size_t sStack_60;
  undefined8 local_58;
  
  puVar6 = PTR_s_instance_100f7da70;
  lVar13 = *(long *)PTR_s_instance_100f7da70;
  lVar5 = 0;
  if (*(int *)(this + 0x310) - 3U < 3) {
    lVar5 = (ulong)(*(int *)(this + 0x310) - 3U) + 1;
  }
  pcVar12 = (&PTR_s_https___b_auth_worldofchaos_is_100e71390)[lVar5 * 7];
  sVar7 = _strlen(pcVar12);
  if (0x7ffffffffffffff6 < sVar7) {
                    /* WARNING: Subroutine does not return */
    FUN_100009bf0();
  }
  pWVar1 = this + 0x580;
  if (sVar7 < 0x17) {
    local_58 = CONCAT17((char)sVar7,(undefined7)local_58);
    pppuVar8 = &local_68;
  }
  else {
    uVar9 = (sVar7 & 0x7ffffffffffffff8) + 8;
    uVar4 = 0x19;
    if (uVar9 != 0x18) {
      uVar4 = uVar9;
    }
    pppuVar8 = operator_new(uVar4);
    local_58 = uVar4 | 0x8000000000000000;
    local_68 = pppuVar8;
    sStack_60 = sVar7;
  }
  _memmove(pppuVar8,pcVar12,sVar7);
  *(undefined1 *)((long)pppuVar8 + sVar7) = 0;
  uVar9 = FUN_10007a49c(pWVar1,lVar13 + 0x116f0,lVar13 + 0x11708,&local_68);
  if ((long)local_58 < 0) {
    operator_delete(local_68);
  }
  pWVar2 = this + 0x628;
  this_00 = *(GLXHttp **)(this + 0x628);
  if ((uVar9 & 1) == 0) {
    if (this_00 != (GLXHttp *)0x0) {
      (**(code **)(*(long *)this_00 + 8))();
    }
    *(undefined8 *)pWVar2 = 0;
    *(undefined8 *)(this + 0x630) = 0;
    FUN_10007a63c(pWVar1);
  }
  else if (this_00 != (GLXHttp *)0x0) {
    XPlayerLib::GLXHttp::Update(this_00);
    iVar11 = *(int *)pWVar1;
    if (iVar11 == 1) {
      tVar10 = _time((time_t *)0x0);
      if (0x2c < tVar10 - *(long *)(this + 0x630)) {
        *(undefined4 *)(this + 0x580) = 0;
        pWVar3 = this + 0x588;
        if ((char)this[0x59f] < '\0') {
          operator_delete(*(void **)pWVar3);
        }
        *(undefined8 *)pWVar3 = 0;
        *(undefined8 *)(this + 0x590) = 0;
        *(undefined8 *)(this + 0x598) = 0;
        if ((char)this[0x5b7] < '\0') {
          operator_delete(*(void **)(this + 0x5a0));
        }
        *(undefined4 *)(this + 0x5c4) = 0;
        *(undefined8 *)(this + 0x5a8) = 0;
        *(undefined8 *)(this + 0x5a0) = 0;
        *(undefined8 *)(this + 0x5b8) = 0;
        *(undefined8 *)(this + 0x5b0) = 0;
        this[0x5c0] = (WebSession)0x0;
        if ((char)this[0x5df] < '\0') {
          operator_delete(*(void **)(this + 0x5c8));
        }
        *(undefined8 *)(this + 0x5c8) = 0;
        *(undefined8 *)(this + 0x5d0) = 0;
        *(undefined8 *)(this + 0x5d8) = 0;
        *(int *)pWVar1 = 3;
        std::string::assign((char *)pWVar3);
      }
      iVar11 = *(int *)pWVar1;
      if (iVar11 == 1) {
        return;
      }
    }
    if (*(long **)pWVar2 != (long *)0x0) {
      (**(code **)(**(long **)pWVar2 + 8))();
      iVar11 = *(int *)pWVar1;
    }
    *(undefined8 *)pWVar2 = 0;
    if (iVar11 == 2) {
      DlgStore::CallBackRuneStoneCount(*(int *)(this + 0x5bc));
      InitGetConsumedInfo(this,*(long *)puVar6 + 0x116f0,0);
    }
  }
  return;
}



// ==== HandleAuthenticatedLogin @ 10003cfc4 ====

/* CGameSession::HandleAuthenticatedLogin(std::string const&, std::string const&, int) */

void __thiscall
CGameSession::HandleAuthenticatedLogin
          (CGameSession *this,string *param_1,string *param_2,int param_3)

{
  undefined *puVar1;
  int iVar2;
  long *plVar3;
  string *psVar4;
  CGameSession *pCVar5;
  string *this_00;
  
  this_00 = (string *)(this + 0x116f0);
  std::string::operator=(this_00,param_1);
  std::string::operator=((string *)(this + 0x11708),param_2);
  iVar2 = System::GetAppTime();
  *(int *)(this + 0x11958) = iVar2 + ((param_3 << 3) / 10) * 1000;
  if (*(long *)(this + 0x116e8) != 0) {
    std::string::assign((char *)(*(long *)(this + 0x116e8) + 0x60));
  }
  puVar1 = PTR_s_instance_100f7db88;
  Game::SetGLLiveUid(*(Game **)PTR_s_instance_100f7db88,this_00);
  plVar3 = (long *)Game::GetStore(*(Game **)puVar1);
  if (plVar3 != (long *)0x0) {
    psVar4 = this_00;
    if ((char)this[0x11707] < '\0') {
      psVar4 = *(string **)this_00;
    }
    (**(code **)(*plVar3 + 0x18))(plVar3,psVar4);
    (**(code **)(*plVar3 + 0xa8))(plVar3);
  }
  puVar1 = PTR_s_instance_100f7da58;
  if (this[0x11954] != (CGameSession)0x1) {
    WebSession::InitSendGetLocalPNText(*(WebSession **)PTR_s_instance_100f7da58);
    WebSession::InitGetConsumedInfo(*(WebSession **)puVar1,this_00,1);
    return;
  }
  pCVar5 = this + 0x11788;
  if ((char)this[0x1179f] < '\0') {
    pCVar5 = *(CGameSession **)pCVar5;
  }
  if ((char)this[0x11707] < '\0') {
    this_00 = *(string **)this_00;
  }
  CClientSession::InitSession
            ((char *)this,(uint)pCVar5,(char *)(ulong)*(ushort *)(this + 0x117a0),(char *)this_00);
  this[0x11954] = (CGameSession)0x0;
  return;
}



// ==== LastPurchaseSubmitted @ 1000331e8 ====

/* LastPurchaseSubmitted(int, std::string const&) */

void LastPurchaseSubmitted(int param_1,string *param_2)

{
  ulong uVar1;
  ulong uVar2;
  undefined *puVar3;
  undefined *puVar4;
  int iVar5;
  char *pcVar6;
  size_t sVar7;
  void *pvVar8;
  undefined8 ****ppppuVar9;
  long lVar10;
  WebSession *pWVar11;
  undefined8 ***local_58;
  size_t sStack_50;
  undefined8 local_48;
  
  puVar3 = PTR_s_instance_100f7da70;
  *(undefined1 *)(*(long *)PTR_s_instance_100f7da70 + 0x1177c) = 1;
  puVar4 = PTR_s_instance_100f7db88;
  pcVar6 = (char *)Game::GetGLLiveUid(*(Game **)PTR_s_instance_100f7db88);
  sVar7 = _strlen(pcVar6);
  if ((long)(char)param_2[0x17] < 0) {
    if (sVar7 != *(size_t *)(param_2 + 8)) goto LAB_100033278;
    if (sVar7 == 0xffffffffffffffff) {
                    /* WARNING: Subroutine does not return */
      FUN_10000f58c();
    }
    param_2 = *(string **)param_2;
  }
  else if (sVar7 != (long)(char)param_2[0x17]) goto LAB_100033278;
  iVar5 = _memcmp(param_2,pcVar6,sVar7);
  if (iVar5 == 0) {
    pWVar11 = *(WebSession **)PTR_s_instance_100f7da58;
    pcVar6 = (char *)Game::GetGLLiveUid(*(Game **)puVar4);
    sVar7 = _strlen(pcVar6);
    if (0x7ffffffffffffff6 < sVar7) {
                    /* WARNING: Subroutine does not return */
      FUN_100009bf0();
    }
    if (sVar7 < 0x17) {
      local_48 = CONCAT17((char)sVar7,(undefined7)local_48);
      ppppuVar9 = &local_58;
    }
    else {
      uVar1 = (sVar7 & 0x7ffffffffffffff8) + 8;
      uVar2 = 0x19;
      if (uVar1 != 0x18) {
        uVar2 = uVar1;
      }
      ppppuVar9 = operator_new(uVar2);
      local_48 = uVar2 | 0x8000000000000000;
      local_58 = ppppuVar9;
      sStack_50 = sVar7;
    }
    _memmove(ppppuVar9,pcVar6,sVar7);
    *(undefined1 *)((long)ppppuVar9 + sVar7) = 0;
    WebSession::InitGetConsumedInfo(pWVar11,&local_58,2);
    if ((long)local_48 < 0) {
      operator_delete(local_58);
    }
    return;
  }
LAB_100033278:
  pvVar8 = *(void **)puVar3;
  *(int *)((long)pvVar8 + 0x11774) = *(int *)((long)pvVar8 + 0x11774) + -1;
  *(undefined1 *)((long)pvVar8 + 0x1177c) = 0;
  lVar10 = *(long *)(*(long *)puVar4 + 0x180);
  if ((lVar10 != 0) && (*(long *)(lVar10 + 0x278) != 0)) {
    DlgCreatePlayer::EndHandelLastPurchaseLockScreen();
    pvVar8 = *(void **)puVar3;
  }
  CGameSession::SendSubmitLastPurchase(pvVar8);
  return;
}



// ==== HandleTransferCoins @ 10007435c ====

/* WebSession::HandleTransferCoins(XPlayerLib::EventDispatcher&, XPlayerLib::GLXEvent&) */

void __thiscall
WebSession::HandleTransferCoins(WebSession *this,EventDispatcher *param_1,GLXEvent *param_2)

{
  int iVar1;
  int iVar2;
  long lVar3;
  
  lVar3 = *(long *)(this + 0x40);
  iVar1 = *(int *)(lVar3 + 100);
  if (*(int *)(param_2 + 8) - 2U < 3) {
    InitSendTransferCoins
              (this,lVar3 + 0x18,*(undefined8 *)(lVar3 + 0x70),*(undefined4 *)(lVar3 + 0x60),
               lVar3 + 0x30,iVar1);
    return;
  }
  iVar2 = GetErrorCode(this,param_2);
  if (iVar2 == 0) {
    if (iVar1 == 0) {
      CGameSession::HandleBindGoldOnPlayerResp
                (*(CGameSession **)PTR_s_instance_100f7da70,0,*(ulonglong *)(lVar3 + 0x70),
                 (string *)(lVar3 + 0x30));
      InitGetConsumedInfo(this,lVar3 + 0x18,0);
      CharactersTransferGold::SetAccountGold(*(CharactersTransferGold **)PTR_s_instance_100f7db70,0)
      ;
      return;
    }
    CharactersTransferGold::SetAccountGold(*(CharactersTransferGold **)PTR_s_instance_100f7db70,0);
    if (iVar1 == 1) goto LAB_100074410;
  }
  else {
    if (iVar1 == 1) {
LAB_100074410:
      CGameSession::HandleAccountRemainGoldOnWebResp
                (*(CGameSession **)PTR_s_instance_100f7da70,iVar2,*(int *)(lVar3 + 0x60));
      return;
    }
    if (iVar1 == 0) {
      CGameSession::HandleBindGoldOnPlayerResp
                (*(CGameSession **)PTR_s_instance_100f7da70,iVar2,*(ulonglong *)(lVar3 + 0x70),
                 (string *)(lVar3 + 0x30));
      return;
    }
  }
  return;
}



// ==== SendGetSubscriptionTime @ 100032d94 ====

/* CGameSession::SendGetSubscriptionTime() */

void CGameSession::SendGetSubscriptionTime(void)

{
  ulong uVar1;
  ulong uVar2;
  char *pcVar3;
  size_t sVar4;
  undefined8 ***pppuVar5;
  WebSession *pWVar6;
  undefined8 **local_58;
  size_t sStack_50;
  undefined8 local_48;
  
  pWVar6 = *(WebSession **)PTR_s_instance_100f7da58;
  pcVar3 = (char *)Game::GetGLLiveUid(*(Game **)PTR_s_instance_100f7db88);
  sVar4 = _strlen(pcVar3);
  if (sVar4 < 0x7ffffffffffffff7) {
    if (sVar4 < 0x17) {
      local_48 = CONCAT17((char)sVar4,(undefined7)local_48);
      pppuVar5 = &local_58;
    }
    else {
      uVar1 = (sVar4 & 0x7ffffffffffffff8) + 8;
      uVar2 = 0x19;
      if (uVar1 != 0x18) {
        uVar2 = uVar1;
      }
      pppuVar5 = operator_new(uVar2);
      local_48 = uVar2 | 0x8000000000000000;
      local_58 = pppuVar5;
      sStack_50 = sVar4;
    }
    _memmove(pppuVar5,pcVar3,sVar4);
    *(undefined1 *)((long)pppuVar5 + sVar4) = 0;
    WebSession::InitGetConsumedInfo(pWVar6,&local_58,0);
    if ((long)local_48 < 0) {
      operator_delete(local_58);
    }
    return;
  }
                    /* WARNING: Subroutine does not return */
  FUN_100009bf0();
}



// ==== RequestGetConsumedInfo @ 100033544 ====

/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* RequestGetConsumedInfo() */

void RequestGetConsumedInfo(void)

{
  ulong uVar1;
  ulong uVar2;
  char *pcVar3;
  size_t sVar4;
  undefined8 ***pppuVar5;
  WebSession *pWVar6;
  undefined8 **local_58;
  size_t sStack_50;
  undefined8 local_48;
  
  pWVar6 = *(WebSession **)PTR_s_instance_100f7da58;
  pcVar3 = (char *)Game::GetGLLiveUid(*(Game **)PTR_s_instance_100f7db88);
  sVar4 = _strlen(pcVar3);
  if (sVar4 < 0x7ffffffffffffff7) {
    if (sVar4 < 0x17) {
      local_48 = CONCAT17((char)sVar4,(undefined7)local_48);
      pppuVar5 = &local_58;
    }
    else {
      uVar1 = (sVar4 & 0x7ffffffffffffff8) + 8;
      uVar2 = 0x19;
      if (uVar1 != 0x18) {
        uVar2 = uVar1;
      }
      pppuVar5 = operator_new(uVar2);
      local_48 = uVar2 | 0x8000000000000000;
      local_58 = pppuVar5;
      sStack_50 = sVar4;
    }
    _memmove(pppuVar5,pcVar3,sVar4);
    *(undefined1 *)((long)pppuVar5 + sVar4) = 0;
    WebSession::InitGetConsumedInfo(pWVar6,&local_58,0);
    if ((long)local_48 < 0) {
      operator_delete(local_58);
    }
    return;
  }
                    /* WARNING: Subroutine does not return */
  FUN_100009bf0();
}



// ==== HandleGLLogin @ 10003cb18 ====

/* CGameSession::HandleGLLogin(int, int, std::string const&, std::string const&, int) */

void __thiscall
CGameSession::HandleGLLogin
          (CGameSession *this,int param_1,int param_2,string *param_3,string *param_4,int param_5)

{
  undefined *puVar1;
  int iVar2;
  undefined8 uVar3;
  long *plVar4;
  char *pcVar5;
  CGameSession *pCVar6;
  Game *this_00;
  DlgMsgBox *this_01;
  string *this_02;
  tag_MsgItem local_158;
  undefined7 uStack_157;
  undefined2 local_141;
  undefined1 local_129;
  undefined7 uStack_128;
  undefined1 local_121;
  undefined7 uStack_120;
  undefined8 uStack_119;
  undefined2 local_111;
  undefined8 *local_108;
  undefined1 *local_100;
  undefined4 local_f8;
  undefined1 local_f4;
  undefined7 local_f0;
  undefined1 uStack_e9;
  undefined1 uStack_e8;
  undefined2 uStack_e7;
  undefined1 local_e0;
  undefined2 local_c9;
  undefined2 local_b1;
  undefined4 local_ac;
  undefined1 local_a8;
  undefined8 local_a4;
  undefined4 local_9c;
  undefined4 uStack_98;
  undefined1 local_94;
  long local_58;
  
  puVar1 = PTR_s_instance_100f7dae0;
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (this[0x11721] == (CGameSession)0x1) {
    if (param_2 == 0) {
      this_02 = (string *)(this + 0x116f0);
      std::string::operator=(this_02,param_3);
      std::string::operator=((string *)(this + 0x11708),param_4);
      iVar2 = System::GetAppTime();
      *(int *)(this + 0x11958) = iVar2 + ((param_5 << 3) / 10) * 1000;
      System::GetAppTime();
      if (*(long *)(this + 0x116e8) != 0) {
        std::string::assign((char *)(*(long *)(this + 0x116e8) + 0x60));
      }
      puVar1 = PTR_s_instance_100f7db88;
      if (this[0x11954] != (CGameSession)0x1) {
        Game::SetGLLiveUid(*(Game **)PTR_s_instance_100f7db88,this_02);
        plVar4 = (long *)Game::GetStore(*(Game **)puVar1);
        if (plVar4 != (long *)0x0) {
          if ((char)this[0x11707] < '\0') {
            this_02 = *(string **)this_02;
          }
          (**(code **)(*plVar4 + 0x18))(plVar4,this_02);
          (**(code **)(*plVar4 + 0xa8))(plVar4);
        }
        puVar1 = PTR_s_instance_100f7da58;
        WebSession::InitSendGetLocalPNText(*(WebSession **)PTR_s_instance_100f7da58);
        WebSession::InitGetConsumedInfo(*(WebSession **)puVar1,param_3,1);
        if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
          GLLiveSession::InitAppleUser(*(GLLiveSession **)PTR_s_instance_100f7dae0);
          return;
        }
        goto LAB_10003cf80;
      }
      pCVar6 = this + 0x11788;
      if ((char)this[0x1179f] < '\0') {
        pCVar6 = *(CGameSession **)pCVar6;
      }
      if ((char)this[0x11707] < '\0') {
        this_02 = *(string **)this_02;
      }
      CClientSession::InitSession
                ((char *)this,(uint)pCVar6,(char *)(ulong)*(ushort *)(this + 0x117a0),
                 (char *)this_02);
      this[0x11954] = (CGameSession)0x0;
    }
    else {
      GLLiveSession::GetGLLiveDomain();
      uVar3 = GLLiveSession::GetGLLivePort(*(GLLiveSession **)puVar1);
      WebLog(this,0,param_2,&local_158,uVar3);
      if ((char)local_141 < '\0') {
        operator_delete((void *)CONCAT71(uStack_157,local_158));
      }
      if (param_2 == 0x2775) {
        _g_lastErrorCode = 0x4002;
        _g_lastErrorMsgShowed = 0;
        this_00 = *(Game **)PTR_s_instance_100f7db88;
        pcVar5 = (char *)CStringManager::GetString(0x2033);
        Game::SetWarning(this_00,pcVar5,false,true,0,false);
      }
      else if (param_2 == 0x27e7) {
        WebSession::InitSendGetMaintainceMsg(*(WebSession **)PTR_s_instance_100f7da58);
      }
      else if (param_2 == 0x27de) {
        if (*(long *)PTR_s_instance_100f7db78 == 0) {
          if (*(long *)PTR_s_instance_100f7db80 == 0) goto LAB_10003cf4c;
          this_01 = *(DlgMsgBox **)(*(long *)PTR_s_instance_100f7db80 + 0x2b8);
        }
        else {
          this_01 = *(DlgMsgBox **)(*(long *)PTR_s_instance_100f7db78 + 0x3d8);
        }
        if (this_01 != (DlgMsgBox *)0x0) {
          local_141 = 0;
          local_158 = (tag_MsgItem)0x0;
          local_108 = (undefined8 *)0x0;
          local_129 = 0;
          uStack_128 = 0;
          local_111 = 0;
          uStack_119 = 0;
          local_121 = 0;
          uStack_120 = 0;
          local_100 = &DAT_200000002;
          local_f8 = 0;
          local_f4 = 0;
          local_c9 = 0;
          local_e0 = 0;
          local_b1 = 0;
          local_ac = 0;
          local_a8 = 0;
          local_f0 = 0;
          uStack_e9 = 0;
          uStack_e8 = 0;
          uStack_e7 = 0;
          local_a4 = DAT_100d095b0;
          local_9c = DAT_100fdb150;
          uStack_98 = DAT_100fdb150;
          local_94 = 0;
          local_108 = operator_new(0x20);
          *local_108 = &PTR_FUN_100e70e80;
          local_108[1] = CallbackDisableAccount;
          local_108[2] = 0;
          local_108[3] = this;
          CStringManager::GetString(0x5a4);
          std::string::assign((char *)&local_158);
          uVar3 = CStringManager::GetString(0x5ca);
          uStack_128 = (undefined7)uVar3;
          local_121 = (undefined1)((ulong)uVar3 >> 0x38);
          local_111 = CONCAT11(1,(undefined1)local_111);
          local_100 = &DAT_200000002;
          local_f8 = 1;
          local_f4 = 0;
          uStack_e8 = 1;
          DlgMsgBox::ShowMsg(this_01,&local_158,false);
          DlgMsgBox::tag_MsgItem::~tag_MsgItem(&local_158);
        }
      }
      else {
        pcVar5 = (char *)GetGLLiveErrorMessage(param_1,param_2,(char *)&local_158,0x100);
        if (*(long *)(this + 0x116e8) == 0) {
          Game::SetWarning(*(Game **)PTR_s_instance_100f7db88,pcVar5,true,true,0,false);
        }
        else if (10000 < *(int *)(*(long *)(this + 0x116e8) + 0xa0)) {
          Game::SetWarning(*(Game **)PTR_s_instance_100f7db88,pcVar5,param_2 == 0x270e,true,0,false)
          ;
        }
      }
    }
  }
LAB_10003cf4c:
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
    return;
  }
LAB_10003cf80:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}



// ==== HandleConsumedInfo @ 100073ac8 ====

/* WebSession::HandleConsumedInfo(XPlayerLib::EventDispatcher&, XPlayerLib::GLXEvent&) */

void __thiscall
WebSession::HandleConsumedInfo(WebSession *this,EventDispatcher *param_1,GLXEvent *param_2)

{
  int *piVar1;
  uint uVar2;
  void *pvVar3;
  void *pvVar4;
  uint uVar5;
  undefined *puVar6;
  undefined *puVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  WebSession *pWVar18;
  GLXEvent *pGVar19;
  DlgCreatePlayer *this_00;
  undefined8 uVar20;
  int iVar21;
  int iVar22;
  int iVar23;
  int iVar24;
  long lVar25;
  DlgLogin *this_01;
  undefined8 uVar26;
  long lVar27;
  ulong uVar28;
  long lVar29;
  int in_stack_ffffffffffffff08;
  int iVar30;
  int in_stack_ffffffffffffff10;
  int in_stack_ffffffffffffff18;
  int local_e0;
  void *local_d8;
  void *local_d0;
  undefined8 uStack_c8;
  long local_c0;
  void *local_b0;
  undefined8 uStack_a8;
  long local_a0;
  int local_98;
  undefined8 local_94;
  undefined8 local_8c;
  int local_84;
  undefined8 local_80;
  undefined8 local_78;
  undefined8 local_70;
  
  puVar7 = PTR_s_instance_100f7db70;
  lVar29 = *(long *)(this + 0x40);
  iVar14 = *(int *)(lVar29 + 0x60);
  if ((*(uint *)(param_2 + 8) & 0xfffffffe) == 2) {
    if (iVar14 != 1) {
LAB_100073b0c:
      InitGetConsumedInfo(this,lVar29 + 0x18,iVar14);
      return;
    }
  }
  else if (*(uint *)(param_2 + 8) == 4 && iVar14 != 1) goto LAB_100073b0c;
  local_80 = 0;
  local_78 = 0;
  local_70 = 0;
  local_98 = 0;
  local_94 = 0;
  local_8c = 0;
  local_84 = 0;
  pWVar18 = (WebSession *)
            CharactersTransferGold::SetAccountGold
                      (*(CharactersTransferGold **)PTR_s_instance_100f7db70,0);
  iVar13 = GetErrorCode(pWVar18,param_2);
  puVar6 = PTR_s_instance_100f7da70;
  if (iVar13 != 0) {
    CGameSession::HandleConsumedInfo
              ((int)*(undefined8 *)PTR_s_instance_100f7da70,iVar13,(uint)(iVar14 == 1),0,0,0,0,0,0,0
               ,0,0,0,in_stack_ffffffffffffff08,in_stack_ffffffffffffff10,in_stack_ffffffffffffff18)
    ;
    if (iVar14 == 1) {
      if (((*(long *)PTR_s_instance_100f7db80 != 0) &&
          (this_01 = *(DlgLogin **)(*(long *)PTR_s_instance_100f7db80 + 600),
          this_01 != (DlgLogin *)0x0)) &&
         (iVar14 = DlgLogin::IsLoginAttemptInFlight(this_01), iVar14 != 0)) {
        DlgLogin::InvalidateRuntimeGameSession((char *)this_01);
      }
      ReturnToLogin((void *)0x0);
      return;
    }
    if (iVar14 != 3) {
      return;
    }
    CGameSession::HandleBindGoldOnPlayerResp
              (*(CGameSession **)puVar6,iVar13,*(ulonglong *)(lVar29 + 0x70),
               (string *)(lVar29 + 0x30));
    return;
  }
  lVar25 = *(long *)(param_2 + 0x70);
  if (*(long *)(param_2 + 0x78) != lVar25) {
    lVar27 = 0;
    uVar28 = 0;
    do {
      piVar1 = (int *)(lVar25 + lVar27);
      CharactersTransferGold::SetCharacterGold
                (*(CharactersTransferGold **)puVar7,(long)*piVar1,(string *)(piVar1 + 0x14),
                 piVar1[0x21]);
      uVar28 = uVar28 + 1;
      lVar25 = *(long *)(param_2 + 0x70);
      lVar27 = lVar27 + 0x90;
    } while (uVar28 < (ulong)((*(long *)(param_2 + 0x78) - lVar25 >> 4) * -0x71c71c71c71c71c7));
  }
  pvVar3 = *(void **)(param_2 + 0x88);
  pvVar4 = *(void **)(param_2 + 0x90);
  uVar28 = (long)pvVar4 - (long)pvVar3;
  if (uVar28 == 0) {
    local_d8 = (void *)0x0;
  }
  else {
    if ((long)uVar28 < 0) {
                    /* WARNING: Subroutine does not return */
      FUN_10000b98c();
    }
    local_d8 = operator_new(uVar28);
    _memcpy(local_d8,pvVar3,uVar28);
  }
  uVar5 = *(uint *)(param_2 + 0xa0);
  uVar2 = uVar5;
  if ((int)uVar5 < 4) {
    uVar2 = 3;
  }
  iVar13 = 0;
  if (uVar2 < 6) {
    iVar13 = 5 - uVar2;
  }
  if ((_g_bIsCNBuild & 1) != 0) {
    _s_RuneRate = (int)*(double *)(param_2 + 0x110);
  }
  if ((char)param_2[0xef] < '\0') {
    FUN_10000f614(&local_b0,*(undefined8 *)(param_2 + 0xd8),*(undefined8 *)(param_2 + 0xe0));
  }
  else {
    uStack_a8 = *(undefined8 *)(param_2 + 0xe0);
    local_b0 = *(void **)(param_2 + 0xd8);
    local_a0 = *(long *)(param_2 + 0xe8);
  }
  if ((char)param_2[0x107] < '\0') {
    FUN_10000f614(&local_d0,*(undefined8 *)(param_2 + 0xf0),*(undefined8 *)(param_2 + 0xf8));
  }
  else {
    uStack_c8 = *(undefined8 *)(param_2 + 0xf8);
    local_d0 = *(void **)(param_2 + 0xf0);
    local_c0 = *(long *)(param_2 + 0x100);
  }
  pGVar19 = param_2 + 0xa8;
  if ((char)param_2[0xbf] < '\0') {
    pGVar19 = *(GLXEvent **)pGVar19;
  }
  iVar15 = _atoi((char *)pGVar19);
  pGVar19 = param_2 + 0xc0;
  if ((char)param_2[0xd7] < '\0') {
    pGVar19 = *(GLXEvent **)pGVar19;
  }
  iVar16 = _atoi((char *)pGVar19);
  pWVar18 = (WebSession *)
            CharactersTransferGold::SetAccountGold(*(CharactersTransferGold **)puVar7,iVar16);
  if (pvVar4 != pvVar3) {
    DlgStore::s_unlockCharacterCost = 0;
    if (((int)uVar5 < 5) && ((int)(uVar2 - 3) < (int)(uVar28 >> 4))) {
      DlgStore::s_unlockCharacterCost =
           *(undefined4 *)((long)local_d8 + (ulong)(uVar2 - 3) * 0x10 + 8);
    }
    DlgBase::g_arrIsDataGot = 1;
    _s_enableADBanner = iVar15 < 1 && *(int *)((long)local_d8 + 4) == 3;
    DlgStore::s_heroStone = iVar15;
    if (*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x180) != 0) {
      this_00 = *(DlgCreatePlayer **)(*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x180) + 0x278);
      pWVar18 = (WebSession *)0x0;
      if (this_00 != (DlgCreatePlayer *)0x0) {
        pWVar18 = (WebSession *)DlgCreatePlayer::SetLastCharacterLocked(this_00,iVar13);
      }
    }
  }
  pWVar18 = (WebSession *)
            ConvertTime(pWVar18,(string *)&local_b0,(int *)((long)&local_70 + 4),(int *)&local_70,
                        (int *)((long)&local_78 + 4),(int *)&local_78,(int *)((long)&local_80 + 4),
                        (int *)&local_80);
  ConvertTime(pWVar18,(string *)&local_d0,&local_84,(int *)((long)&local_8c + 4),(int *)&local_8c,
              (int *)((long)&local_94 + 4),(int *)&local_94,&local_98);
  iVar11 = local_84;
  iVar15 = local_98;
  iVar21 = (int)local_70;
  iVar13 = local_70._4_4_;
  iVar23 = (int)local_78;
  iVar12 = local_78._4_4_;
  iVar24 = (int)local_80;
  iVar17 = local_80._4_4_;
  iVar10 = local_8c._4_4_;
  iVar9 = local_94._4_4_;
  iVar22 = (int)local_8c;
  iVar8 = (int)local_94;
  local_e0 = local_80._4_4_;
  iVar30 = local_98;
  CGameSession::HandleConsumedInfo
            ((int)*(undefined8 *)PTR_s_instance_100f7da70,0,iVar14,local_70._4_4_,(int)local_70,
             local_78._4_4_,(int)local_78,local_80._4_4_,(int)local_80,local_8c._4_4_,local_94._4_4_
             ,local_98,iVar16,local_98,(int)lVar29,(int)this);
  puVar7 = PTR_s_instance_100f7db70;
  if (*(int *)(param_2 + 0x10c) < 0xb) {
    if (iVar13 == 0) {
      iVar17 = 1;
      iVar22 = iVar12;
      goto LAB_10007404c;
    }
    if ((iVar13 <= iVar11) &&
       ((iVar11 != iVar13 ||
        ((iVar21 <= iVar10 &&
         ((iVar10 != iVar21 ||
          ((iVar12 <= iVar22 &&
           ((iVar12 != iVar22 ||
            ((iVar23 <= iVar9 &&
             ((iVar23 != iVar9 || ((iVar17 <= iVar8 && ((iVar17 != iVar8 || (iVar24 <= iVar30)))))))
             ))))))))))))) {
      iVar17 = 1;
      iVar22 = iVar12;
      goto LAB_10007404c;
    }
  }
  else if ((iVar13 == 0) ||
          ((iVar13 <= iVar11 &&
           ((iVar11 != iVar13 ||
            ((iVar21 <= iVar10 &&
             ((iVar10 != iVar21 ||
              ((iVar12 <= iVar22 &&
               ((iVar12 != iVar22 ||
                ((iVar23 <= iVar9 &&
                 ((iVar23 != iVar9 ||
                  ((iVar17 <= iVar8 && ((iVar17 != iVar8 || (iVar24 <= iVar30))))))))))))))))))))))
  {
    iVar13 = iVar11 + 1;
    iVar17 = 2;
    local_e0 = iVar8;
    iVar21 = iVar10;
    iVar23 = iVar9;
    iVar24 = iVar30;
    goto LAB_10007404c;
  }
  iVar17 = 2;
  iVar22 = iVar12;
LAB_10007404c:
  DlgStore::CallBackExpiredTime
            (iVar17,iVar13,iVar21,iVar22,iVar23,local_e0,iVar24,iVar11,iVar10,iVar9,iVar30,iVar15,
             iVar16);
  if (iVar14 == 3) {
    uVar26 = *(undefined8 *)(lVar29 + 0x70);
    uVar20 = CharactersTransferGold::GetAccountGold(*(CharactersTransferGold **)puVar7);
    InitSendTransferCoins(this,lVar29 + 0x18,uVar26,uVar20,lVar29 + 0x30,0);
  }
  if (local_c0 < 0) {
    operator_delete(local_d0);
  }
  if (local_a0 < 0) {
    operator_delete(local_b0);
  }
  if (local_d8 != (void *)0x0) {
    operator_delete(local_d8);
  }
  return;
}




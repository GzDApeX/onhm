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

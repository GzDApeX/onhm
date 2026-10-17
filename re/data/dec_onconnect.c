// ==== OnConnect @ 100036948 ====

/* CGameSession::OnConnect(int) */

void __thiscall CGameSession::OnConnect(CGameSession *this,int param_1)

{
  int iVar1;
  DlgLogin *this_00;
  char *pcVar2;
  char local_138;
  undefined7 uStack_137;
  char local_121;
  long local_38;
  
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  _time((time_t *)0x0);
  _printf("CGameSession::OnConnect: connection done on %llu error: %d\n");
  if (*(ReconnectMgr **)(this + 0x116e8) == (ReconnectMgr *)0x0) {
    if (param_1 == 0) {
      SendLogon(this,(string *)(this + 8),(string *)(this + 0x11708));
      local_121 = '\0';
      local_138 = '\0';
      WebLog(this,3,0,&local_138,0);
      if (local_121 < '\0') {
        operator_delete((void *)CONCAT71(uStack_137,local_138));
      }
      LGM::_SaveLocalConfig();
    }
    else {
      if ((*(long *)PTR_s_instance_100f7db80 == 0) ||
         (this_00 = *(DlgLogin **)(*(long *)PTR_s_instance_100f7db80 + 600),
         this_00 == (DlgLogin *)0x0)) {
        iVar1 = 0;
      }
      else {
        iVar1 = DlgLogin::IsLoginAttemptInFlight(this_00);
      }
      local_121 = '\0';
      local_138 = '\0';
      WebLog(this,3,param_1,&local_138,0);
      if (local_121 < '\0') {
        operator_delete((void *)CONCAT71(uStack_137,local_138));
      }
      pcVar2 = (char *)CStringManager::GetString(0x2085);
      _sprintf(&local_138,pcVar2);
      Game::SetWarning(*(Game **)PTR_s_instance_100f7db88,&local_138,true,true,0,false);
      if (iVar1 == 0) {
        (**(code **)(*(long *)this + 0x20))(this);
      }
      else {
        ReturnToLogin((void *)0x0);
      }
    }
    if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
      return;
    }
  }
  else if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
    ReconnectMgr::OnReConenectResp(*(ReconnectMgr **)(this + 0x116e8),param_1);
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}



// ==== OnConnect @ 10002d264 ====

/* CClientSession::OnConnect(int) */

int CClientSession::OnConnect(int param_1)

{
  return param_1;
}



// ==== InitClientSession @ 10002cf54 ====

/* CClientSession::InitClientSession() */

void __thiscall CClientSession::InitClientSession(CClientSession *this)

{
  int iVar1;
  char *pcVar2;
  CClientSession *pCVar3;
  char acStack_68 [64];
  long local_28;
  
  local_28 = *(long *)PTR____stack_chk_guard_100f7c500;
  CClientSocket::InitSocket((CClientSocket *)(this + 0xd8),-1,this);
  pCVar3 = this + 0x38;
  if ((char)this[0x4f] < '\0') {
    pCVar3 = *(CClientSession **)pCVar3;
  }
  _strcpy(acStack_68,(char *)pCVar3);
  pcVar2 = _strchr(acStack_68,0x3a);
  if (pcVar2 != (char *)0x0) {
    *pcVar2 = '\0';
    iVar1 = _atoi(pcVar2 + 1);
    *(int *)(this + 0x50) = iVar1;
  }
  _time((time_t *)0x0);
  _printf("CClientSession::InitClientSession: connect %s:%d on %llu\n");
  CClientSocket::Connect((CClientSocket *)(this + 0xd8),acStack_68,*(uint *)(this + 0x50));
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_28) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}




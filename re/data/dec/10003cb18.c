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

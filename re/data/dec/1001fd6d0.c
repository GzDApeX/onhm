// ==== SendMsg @ 1001fd6d0 ====

/* DlgChatText::SendMsg(ChatSystem::MessageType, unsigned long long, char const*, char const*, char
   const*) */

void __thiscall
DlgChatText::SendMsg
          (DlgChatText *this,undefined8 param_2,undefined8 param_3,undefined8 param_4,char *param_5,
          long param_6)

{
  ulong uVar1;
  DlgChatText *pDVar2;
  
  if (((param_5 != (char *)0x0) &&
      (uVar1 = ObjectMgr::HandlePlayerRenderCommand(*(char **)PTR_s_instance_100f7dbe0),
      (uVar1 & 1) == 0)) &&
     ((*(IGM **)PTR_s_instance_100f7db78 == (IGM *)0x0 ||
      (uVar1 = IGM::HandleShowDistanceCommand(*(IGM **)PTR_s_instance_100f7db78,param_5),
      (uVar1 & 1) == 0)))) {
    pDVar2 = this + 0x3a8;
    if (param_6 == 0) {
      if ((char)this[0x3bf] < '\0') {
        **(undefined1 **)(this + 0x3a8) = 0;
        *(undefined8 *)(this + 0x3b0) = 0;
      }
      else {
        this[0x3a8] = (DlgChatText)0x0;
        this[0x3bf] = (DlgChatText)0x0;
      }
    }
    else {
      std::string::assign((char *)pDVar2);
    }
    if ((char)this[0x3bf] < '\0') {
      pDVar2 = *(DlgChatText **)pDVar2;
    }
    CGameSession::SendChatMessage
              (*(CGameSession **)PTR_s_instance_100f7da70,param_2,param_3,param_5,pDVar2);
    return;
  }
  return;
}

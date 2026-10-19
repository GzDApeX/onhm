// ==== BeginInput @ 1001fe174 ====

/* DlgChatText::BeginInput(ChatSystem::MessageType, unsigned long long, char const*, char const*) */

void __thiscall
DlgChatText::BeginInput
          (DlgChatText *this,undefined8 param_2,ulonglong param_3,char *param_4,long param_5)

{
  undefined *puVar1;
  DlgChatControl *pDVar2;
  long lVar3;
  DlgChatText *pDVar4;
  
  if (*(long *)(this + 0x2b8) == 0) {
    return;
  }
  if (*(long *)(this + 0x268) != 0) {
    *(int *)(this + 900) = (int)param_2;
    *(ulonglong *)(this + 0x388) = param_3;
    pDVar4 = this + 0x390;
    if (param_4 == (char *)0x0) {
      if ((char)this[0x3a7] < '\0') {
        **(undefined1 **)(this + 0x390) = 0;
        *(undefined8 *)(this + 0x398) = 0;
      }
      else {
        this[0x390] = (DlgChatText)0x0;
        this[0x3a7] = (DlgChatText)0x0;
      }
    }
    else {
      std::string::assign((char *)pDVar4);
    }
    if (param_5 == 0) {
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
      std::string::assign((char *)(this + 0x3a8));
    }
    puVar1 = PTR_s_instance_100f7db78;
    if (*(int *)(this + 900) == 2) {
      DlgChatExpand::SetLastWhisper
                (*(DlgChatExpand **)(*(long *)PTR_s_instance_100f7db78 + 0x538),param_3,param_4);
    }
    if ((char)this[0x3a7] < '\0') {
      pDVar4 = *(DlgChatText **)pDVar4;
    }
    _UpdateName(this,param_2,pDVar4);
    this[0x407] = *(DlgChatText *)(*(long *)(this + 0x268) + 0x103);
    pDVar2 = *(DlgChatControl **)(*(long *)puVar1 + 0x288);
    if (pDVar2 != (DlgChatControl *)0x0) {
      DlgChatControl::SetTextInTextPad(pDVar2);
    }
    (**(code **)(*(long *)this + 0x88))(this,1,1);
    _SetMode(this,true);
    pDVar2 = *(DlgChatControl **)(*(long *)puVar1 + 0x288);
    if (pDVar2 != (DlgChatControl *)0x0) {
      DlgChatControl::SetBtnsVisble(pDVar2,false);
    }
    if (*(character **)(this + 0x270) != (character *)0x0) {
      lVar3 = gameswf::character::get_world_matrix(*(character **)(this + 0x270));
      *(float *)(this + 0x344) = *(float *)(lVar3 + 0x14) / 20.0;
    }
    return;
  }
  return;
}

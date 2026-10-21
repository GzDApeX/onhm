// ==== Update @ 10020d7a8 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* DlgDuel::Update(int) */

void __thiscall DlgDuel::Update(DlgDuel *this,int param_1)

{
  int iVar1;
  int iVar2;
  Hero *this_00;
  CallbackFuncBase *pCVar3;
  DlgMsgBox *this_01;
  DlgMsgTimer *this_02;
  void *local_70;
  undefined8 uStack_68;
  long local_60;
  undefined4 local_58;
  undefined1 local_54;
  void *local_50;
  undefined8 uStack_48;
  undefined7 local_40;
  undefined4 uStack_39;
  undefined2 local_35;
  
  if ((this[600] == (DlgDuel)0x1) &&
     (iVar2 = *(int *)(this + 0x25c), iVar1 = iVar2 - param_1, *(int *)(this + 0x25c) = iVar1,
     iVar1 == 0 || iVar2 < param_1)) {
    this[600] = (DlgDuel)0x0;
    this_01 = *(DlgMsgBox **)(*(long *)PTR_s_instance_100f7db78 + 0x3d0);
    if ((this_01 != (DlgMsgBox *)0x0) &&
       ((*(long *)(this_01 + 8) != 0 && (*(char *)(*(long *)(this_01 + 8) + 0x103) == '\x01')))) {
      DlgMsgBox::CancelMsg(this_01,this);
      CGameSession::SendAnswerDuelRequest
                (*(CGameSession **)PTR_s_instance_100f7da70,*(ulonglong *)(this + 0x268),false,true)
      ;
    }
  }
  if ((this[0x256] == (DlgDuel)0x1) &&
     (this_00 = (Hero *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0),
     this_00 != (Hero *)0x0)) {
    iVar2 = Hero::IsOutOfDuelArea(this_00);
    if (iVar2 == 0) {
      if (this[0x259] != (DlgDuel)0x0) {
        this[0x259] = (DlgDuel)0x0;
        if (*(DlgMsgTimer **)(*(long *)PTR_s_instance_100f7db78 + 0x458) != (DlgMsgTimer *)0x0) {
          DlgMsgTimer::CancelMsg(*(DlgMsgTimer **)(*(long *)PTR_s_instance_100f7db78 + 0x458),this);
          return;
        }
      }
    }
    else if (((byte)this[0x259] & 1) == 0) {
      this[0x259] = (DlgDuel)0x1;
      this_02 = *(DlgMsgTimer **)(*(long *)PTR_s_instance_100f7db78 + 0x458);
      if (this_02 != (DlgMsgTimer *)0x0) {
        pCVar3 = operator_new(0x20);
        *(undefined ***)pCVar3 = &PTR_FUN_100e80bc0;
        *(code **)(pCVar3 + 8) = MsgTimerCallback;
        *(undefined8 *)(pCVar3 + 0x10) = 0;
        *(DlgDuel **)(pCVar3 + 0x18) = this;
        local_50 = (void *)0x0;
        uStack_48 = 0;
        local_40 = 0;
        uStack_39 = 0;
        local_35 = 0x1ff;
        CStringManager::GetString(0x3e6);
        std::string::assign((char *)&local_50);
        local_70 = (void *)0x0;
        uStack_68 = 0;
        local_60 = 0;
        local_58 = ram0x000100fe6ae0;
        local_54 = 0;
        CStringManager::GetString(999);
        std::string::assign((char *)&local_70);
        DlgMsgTimer::ShowMsg
                  (this_02,(tag_MsgText *)&local_50,(tag_MsgText *)&local_70,pCVar3,10000,4,2,0);
        if (local_60 < 0) {
          operator_delete(local_70);
        }
        if ((char)uStack_39 < '\0') {
          operator_delete(local_50);
        }
      }
    }
  }
  return;
}

// ==== ChangeServerChangeNameResult @ 10019d4b4 ====

/* DlgCreatePlayer::ChangeServerChangeNameResult(int) */

void __thiscall DlgCreatePlayer::ChangeServerChangeNameResult(DlgCreatePlayer *this,int param_1)

{
  undefined *puVar1;
  undefined8 *puVar2;
  undefined8 uVar3;
  character *pcVar4;
  long lVar5;
  UIWaitMgr *this_00;
  
  puVar1 = PTR_s_instance_100f7dbe8;
  UIWaitMgr::CancelWait(*(UIWaitMgr **)PTR_s_instance_100f7dbe8,0x186a5);
  if (param_1 != 0) {
    lVar5 = *(long *)(*(long *)PTR_s_instance_100f7db80 + 0x2a8);
    if (lVar5 != 0) {
      puVar2 = operator_new(0x20);
      *puVar2 = &PTR_FUN_100e70a98;
      puVar2[1] = ChangeServerChangeNameCallback;
      puVar2[2] = 0;
      puVar2[3] = this;
      uVar3 = CStringManager::GetString(0x5ba);
      DlgMsgBox::ShowMsg(lVar5,uVar3,puVar2,10,2,1,0,0,1,"","",0,0x10,DAT_100fe4230,DAT_100fe4230,0)
      ;
    }
    return;
  }
  *(undefined8 *)(this + 0x578) = 0;
  *(undefined1 *)(*(long *)(this + 8) + 0x103) = 1;
  if (*(int *)(this + 0x504) == -1) {
    this[0x588] = (DlgCreatePlayer)0x0;
    CGameSession::SendReqListCharacter(*(CGameSession **)PTR_s_instance_100f7da70);
    this_00 = *(UIWaitMgr **)puVar1;
    pcVar4 = (character *)
             RenderFX::Find(*(RenderFX **)(*(long *)PTR_s_instance_100f7db80 + 0x28),
                            "LGM.btnblackcover");
    UIWaitMgr::StartWait
              (this_00,0x186a3,30000,"",pcVar4,(CallbackFuncBase *)0x0,(CallbackFuncBase *)0x0,
               (CallbackFuncBase *)0x0,true);
  }
  this[0x256] = (DlgCreatePlayer)0x0;
  ClearChangeServerBackupModel(this);
  return;
}

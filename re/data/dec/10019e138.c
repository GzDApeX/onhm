// ==== ChangeCharacterNameResult @ 10019e138 ====

/* DlgCreatePlayer::ChangeCharacterNameResult(int) */

void __thiscall DlgCreatePlayer::ChangeCharacterNameResult(DlgCreatePlayer *this,int param_1)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined8 *puVar3;
  undefined8 uVar4;
  long *plVar5;
  character *pcVar6;
  long lVar7;
  UIWaitMgr *this_00;
  
  puVar2 = PTR_s_instance_100f7dbe8;
  UIWaitMgr::CancelWait(*(UIWaitMgr **)PTR_s_instance_100f7dbe8,0x186a5);
  if (param_1 != 0) {
    SfxUI::Play2DSfx(0x2d,0,0);
    lVar7 = *(long *)(*(long *)PTR_s_instance_100f7db80 + 0x2a8);
    if (lVar7 != 0) {
      puVar3 = operator_new(0x20);
      *puVar3 = &PTR_FUN_100e70a98;
      puVar3[1] = ChangeCharacterNameCallback;
      puVar3[2] = 0;
      puVar3[3] = this;
      uVar4 = CStringManager::GetString(0x6d3);
      DlgMsgBox::ShowMsg(lVar7,uVar4,puVar3,10,2,1,0,0,1,"","",0,0x10,DAT_100fe4230,DAT_100fe4230,0)
      ;
    }
    return;
  }
  SfxUI::Play2DSfx(0x2c,0,0);
  puVar1 = PTR_s_instance_100f7db80;
  plVar5 = *(long **)(*(long *)PTR_s_instance_100f7db80 + 0x2c8);
  if (((plVar5 != (long *)0x0) && (plVar5[1] != 0)) && (*(char *)(plVar5[1] + 0x103) == '\x01')) {
    (**(code **)(*plVar5 + 0x88))(plVar5,0,1);
  }
  *(undefined8 *)(this + 0x580) = 0;
  *(undefined1 *)(*(long *)(this + 8) + 0x103) = 1;
  if (*(int *)(this + 0x504) == -1) {
    this[0x588] = (DlgCreatePlayer)0x0;
    CGameSession::SendReqListCharacter(*(CGameSession **)PTR_s_instance_100f7da70);
    this_00 = *(UIWaitMgr **)puVar2;
    pcVar6 = (character *)RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"LGM.btnblackcover")
    ;
    UIWaitMgr::StartWait
              (this_00,0x186a3,30000,"",pcVar6,(CallbackFuncBase *)0x0,(CallbackFuncBase *)0x0,
               (CallbackFuncBase *)0x0,true);
  }
  this[0x256] = (DlgCreatePlayer)0x0;
  ClearChangeServerBackupModel(this);
  return;
}

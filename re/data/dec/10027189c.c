// ==== onClicked @ 10027189c ====

/* DlgMailRead::onClicked(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void DlgMailRead::onClicked(char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  ulong uVar1;
  ulong uVar2;
  undefined *puVar3;
  undefined *puVar4;
  char *pcVar5;
  size_t sVar6;
  undefined8 *puVar7;
  undefined8 uVar8;
  undefined8 ***pppuVar9;
  character *pcVar10;
  MailSystem *pMVar11;
  MailSystem *this;
  long lVar12;
  DlgMailWrite *pDVar13;
  undefined8 in_stack_fffffffffffffe50;
  undefined8 **local_170;
  size_t sStack_168;
  undefined8 local_160;
  char acStack_158 [256];
  long local_58;
  
  puVar4 = PTR_s_instance_100f7db88;
  puVar3 = PTR_s_instance_100f7db78;
  pcVar10 = (character *)(ulong)(uint)param_3;
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (pcVar10 == *(character **)(param_1 + 600)) {
    if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
                    /* WARNING: Could not recover jumptable at 0x0001002719ac. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (**(code **)(*(long *)param_1 + 0x88))(param_1,0,1);
      return;
    }
    goto LAB_100271cc4;
  }
  this = *(MailSystem **)(*(long *)PTR_s_instance_100f7db88 + 400);
  if (pcVar10 == *(character **)(param_1 + 0x290)) {
    pDVar13 = *(DlgMailWrite **)(*(long *)PTR_s_instance_100f7db78 + 0x4c8);
    lVar12 = ButtonUnitGroup::GetButton
                       ((ButtonUnitGroup *)(param_1 + 0x340),*(character **)(param_1 + 0x290));
    if ((*(long *)(lVar12 + 0x88) != 0) && ((*(byte *)(*(long *)(lVar12 + 0x88) + 0x103) & 1) != 0))
    goto LAB_100271900;
    pcVar5 = (char *)CStringManager::GetString(0x589);
    pMVar11 = this + 0x530;
    if ((char)this[0x547] < '\0') {
      pMVar11 = *(MailSystem **)pMVar11;
    }
    _sprintf(acStack_158,pcVar5);
    sVar6 = _strlen(acStack_158);
    if (0x7ffffffffffffff6 < sVar6) {
                    /* WARNING: Subroutine does not return */
      FUN_100009bf0();
    }
    if (sVar6 < 0x17) {
      local_160 = CONCAT17((char)sVar6,(undefined7)local_160);
      pppuVar9 = &local_170;
    }
    else {
      uVar1 = (sVar6 & 0x7ffffffffffffff8) + 8;
      uVar2 = 0x19;
      if (uVar1 != 0x18) {
        uVar2 = uVar1;
      }
      pppuVar9 = operator_new(uVar2);
      local_160 = uVar2 | 0x8000000000000000;
      local_170 = pppuVar9;
      sStack_168 = sVar6;
    }
    _memcpy(pppuVar9,acStack_158,sVar6);
    *(undefined1 *)((long)pppuVar9 + sVar6) = 0;
    DlgMailWrite::CreateNewLetter
              (pDVar13,param_1 + 0x358,&local_170,DAT_100fe9d30,0,0,0,0,
               (ulong)pMVar11 & 0xffffffffffffff00);
    (**(code **)(*(long *)pDVar13 + 0x88))(pDVar13,1,1);
    _g_bIsReplying = 1;
    if ((long)local_160 < 0) {
      operator_delete(local_170);
    }
  }
  else {
LAB_100271900:
    if (pcVar10 == *(character **)(param_1 + 0x298)) {
      lVar12 = ButtonUnitGroup::GetButton
                         ((ButtonUnitGroup *)(param_1 + 0x340),*(character **)(param_1 + 0x298));
      if ((*(long *)(lVar12 + 0x88) == 0) ||
         ((*(byte *)(*(long *)(lVar12 + 0x88) + 0x103) & 1) == 0)) {
        MailSystem::SendReturnMailRequest(this,*(int *)(this + 0x508));
        (**(code **)(*(long *)param_1 + 0x88))(param_1,0,1);
        if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
          MailSystem::SendGetMailListRequest(*(MailSystem **)(*(long *)puVar4 + 400),false);
          return;
        }
        goto LAB_100271cc4;
      }
    }
    if (pcVar10 == *(character **)(param_1 + 0x2a0)) {
      lVar12 = ButtonUnitGroup::GetButton
                         ((ButtonUnitGroup *)(param_1 + 0x340),*(character **)(param_1 + 0x2a0));
      if (((*(long *)(lVar12 + 0x88) == 0) ||
          ((*(byte *)(*(long *)(lVar12 + 0x88) + 0x103) & 1) == 0)) && (0 < *(int *)(this + 0x560)))
      {
        lVar12 = 0;
        pMVar11 = this + 0x604;
        do {
          MailSystem::SendReceiveMailAttachRequest
                    (this,*(int *)(this + 0x508),*(uint *)(pMVar11 + -0x1c),*(uint *)pMVar11,
                     *(uint *)(*(long *)(pMVar11 + -0xc) + 0xc));
          lVar12 = lVar12 + 1;
          pMVar11 = pMVar11 + 0x100;
        } while (lVar12 < *(int *)(this + 0x560));
      }
    }
    else if (pcVar10 == *(character **)(param_1 + 0x2a8)) {
      if ((*(int *)(this + 0x560) < 1) && (*(int *)(this + 0x56c) < 1)) {
        if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
          MailSystem::SendDeleteMailRequest(this,*(int *)(this + 0x508));
          return;
        }
        goto LAB_100271cc4;
      }
      lVar12 = *(long *)(*(long *)puVar3 + 0x3d0);
      if (lVar12 != 0) {
        puVar7 = operator_new(0x20);
        *puVar7 = &PTR_FUN_100e86538;
        puVar7[1] = DeleteQuestionCallback;
        puVar7[2] = 0;
        puVar7[3] = param_1;
        uVar8 = CStringManager::GetString(0x576);
        DlgMsgBox::ShowMsg(lVar12,uVar8,puVar7,6,2,0,0,0,
                           CONCAT62((uint6)((ulong)in_stack_fffffffffffffe50 >> 0x10) &
                                    0xffffffffff00,1),"","",0,0x10,DAT_100fe9d30,DAT_100fe9d30,0);
      }
    }
    else if (pcVar10 == *(character **)(param_1 + 0x2b8)) {
      if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
        MailSystem::SendReceiveMoneyRequest(this);
        return;
      }
      goto LAB_100271cc4;
    }
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
    return;
  }
LAB_100271cc4:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

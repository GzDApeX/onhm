// ==== HandleFirstTopUpGiftBag @ 10020b738 ====

/* DlgCreatePlayer::HandleFirstTopUpGiftBag(bool) */

void __thiscall DlgCreatePlayer::HandleFirstTopUpGiftBag(DlgCreatePlayer *this,bool param_1)

{
  undefined8 *puVar1;
  undefined8 uVar2;
  long *plVar3;
  STOREM *pSVar4;
  long lVar5;
  
  if (param_1) {
    puVar1 = operator_new(0x20);
    *puVar1 = &PTR_FUN_100e70a98;
    puVar1[1] = cbHandleReceiveGiftBag;
    puVar1[2] = 0;
    puVar1[3] = this;
    pSVar4 = *(STOREM **)PTR_s_instance_100f7dba0;
    if (pSVar4 == (STOREM *)0x0) {
      pSVar4 = operator_new(0x6f8);
      STOREM::STOREM(pSVar4);
      (**(code **)(*(long *)pSVar4 + 0x10))(pSVar4,0);
    }
    lVar5 = *(long *)(pSVar4 + 0x268);
    if (lVar5 != 0) {
      uVar2 = CStringManager::GetString(0x8c9);
      DlgMsgBox::ShowMsg(lVar5,uVar2,puVar1,6,2,0,0,0,1,"","",0,0x10,DAT_100fe6870,DAT_100fe6870,0);
    }
  }
  else {
    if (*(long *)PTR_s_instance_100f7dba0 == 0) {
      pSVar4 = operator_new(0x6f8);
      STOREM::STOREM(pSVar4);
      (**(code **)(*(long *)pSVar4 + 0x10))(pSVar4,0);
      plVar3 = *(long **)(pSVar4 + 0x2a0);
    }
    else {
      plVar3 = *(long **)(*(long *)PTR_s_instance_100f7dba0 + 0x2a0);
    }
    if (plVar3 != (long *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x00010020b84c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (**(code **)(*plVar3 + 0x88))(plVar3,1,1);
      return;
    }
  }
  return;
}

// ==== SendSubmitLastPurchase @ 1000333d8 ====

/* CGameSession::SendSubmitLastPurchase(void*) */

void CGameSession::SendSubmitLastPurchase(void *param_1)

{
  undefined *puVar1;
  int iVar2;
  long *plVar3;
  DlgCreatePlayer *this;
  
  puVar1 = PTR_s_instance_100f7db88;
  if (*(int *)((long)param_1 + 0x11774) < 1) {
    if ((((*(int *)((long)param_1 + 0x11774) == 0) &&
         (iVar2 = CharactersTransferGold::GetAccountGold
                            (*(CharactersTransferGold **)PTR_s_instance_100f7db70), 0 < iVar2)) &&
        (*(long *)PTR_s_instance_100f7db80 != 0)) &&
       (this = *(DlgCreatePlayer **)(*(long *)PTR_s_instance_100f7db80 + 0x278),
       this != (DlgCreatePlayer *)0x0)) {
      DlgCreatePlayer::BeginHandelAccountRemainGold(this);
      return;
    }
  }
  else {
    plVar3 = (long *)Game::GetStore(*(Game **)PTR_s_instance_100f7db88);
    if (plVar3 != (long *)0x0) {
      (**(code **)(*plVar3 + 0x90))();
      if ((*(long *)(*(long *)puVar1 + 0x180) != 0) &&
         (*(long *)(*(long *)(*(long *)puVar1 + 0x180) + 0x278) != 0)) {
        DlgCreatePlayer::BeginHandelLastPurchaseLockScreen();
        return;
      }
    }
  }
  return;
}

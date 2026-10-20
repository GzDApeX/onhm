// ==== CallbackSummonQuestion @ 1002f09d0 ====

/* DlgSummon::CallbackSummonQuestion(void*) */

void __thiscall DlgSummon::CallbackSummonQuestion(DlgSummon *this,void *param_1)

{
  bool bVar1;
  
  if (*(int *)param_1 == 0x44) {
    bVar1 = false;
  }
  else {
    if (*(int *)param_1 != 0x22) {
      return;
    }
    IGM::CloseUIWhenTeleport(*(IGM **)PTR_s_instance_100f7db78);
    bVar1 = true;
  }
  CGameSession::SendSummonRequestAccept(*(CGameSession **)PTR_s_instance_100f7da70,bVar1);
  return;
}

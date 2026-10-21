// ==== MsgBoxCallback @ 10020db3c ====

/* DlgDuel::MsgBoxCallback(void*) */

void __thiscall DlgDuel::MsgBoxCallback(DlgDuel *this,void *param_1)

{
  int iVar1;
  
  if (this[600] == (DlgDuel)0x1) {
    iVar1 = *(int *)param_1;
    this[600] = (DlgDuel)0x0;
    CGameSession::SendAnswerDuelRequest
              (*(CGameSession **)PTR_s_instance_100f7da70,*(ulonglong *)(this + 0x268),iVar1 == 2,
               true);
    return;
  }
  return;
}

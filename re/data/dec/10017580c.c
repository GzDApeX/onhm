// ==== MsgBoxCallback @ 10017580c ====

/* CArena::MsgBoxCallback(void*) */

void __thiscall CArena::MsgBoxCallback(CArena *this,void *param_1)

{
  int iVar1;
  
  *(undefined4 *)(this + 0x418) = 0xffffffff;
  iVar1 = *(int *)this;
  if (iVar1 != 1) {
    if (iVar1 == 5) {
      if (*(int *)param_1 != 2) {
        return;
      }
      CGameSession::SendArenaAbort(*(CGameSession **)PTR_s_instance_100f7da70);
      return;
    }
    if (iVar1 != 3) {
      return;
    }
  }
  if (*(int *)param_1 != 2) {
    return;
  }
  CGameSession::SendArenaQuitQueue
            (*(CGameSession **)PTR_s_instance_100f7da70,*(undefined4 *)(this + 0x10));
  return;
}

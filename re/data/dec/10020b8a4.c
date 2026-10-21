// ==== cbHandleReceiveGiftBag @ 10020b8a4 ====

/* DlgCreatePlayer::cbHandleReceiveGiftBag(void*) */

void __thiscall DlgCreatePlayer::cbHandleReceiveGiftBag(DlgCreatePlayer *this,void *param_1)

{
  if (((*(int *)param_1 == 2) && (*(int *)(this + 0x4fc) != -1)) &&
     (*(long *)(this + (long)*(int *)(this + 0x4fc) * 8 + 0x3b8) != 0)) {
    CGameSession::SendRequestReceiveGiftBag
              (*(CGameSession **)PTR_s_instance_100f7da70,
               *(ulonglong *)(*(long *)(this + (long)*(int *)(this + 0x4fc) * 8 + 0x3b8) + 8));
    return;
  }
  return;
}

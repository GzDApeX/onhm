// ==== MessageBoxCallback @ 1001c41d8 ====

/* DlgAuction::MessageBoxCallback(void*, int) */

void __thiscall DlgAuction::MessageBoxCallback(DlgAuction *this,void *param_1,int param_2)

{
  if ((*(byte *)param_1 >> 1 & 1) == 0) {
    if (param_2 == 0) {
      *(undefined8 *)(this + 0x2d8) = 0;
      return;
    }
  }
  else if (param_2 == 0) {
    CGameSession::SendBidAuction
              (*(CGameSession **)PTR_s_instance_100f7da70,*(uint *)(this + 0x2d8),
               *(uint *)(this + 0x2dc));
    return;
  }
  return;
}

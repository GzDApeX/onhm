// ==== CallbackBuyNow @ 1001c3ebc ====

/* DlgAuction::CallbackBuyNow(void*, unsigned int) */

void __thiscall DlgAuction::CallbackBuyNow(DlgAuction *this,void *param_1,uint param_2)

{
  if ((*(byte *)param_1 >> 1 & 1) == 0) {
    return;
  }
  SfxUI::Play2DSfx(0x2c,*(undefined8 *)(this + 0x290),0);
  CGameSession::SendBNAuction(*(CGameSession **)PTR_s_instance_100f7da70,param_2);
  return;
}

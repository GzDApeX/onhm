// ==== SendBuyChatSticker @ 1000433a0 ====

/* CGameSession::SendBuyChatSticker(int) */

void __thiscall CGameSession::SendBuyChatSticker(CGameSession *this,int param_1)

{
  RequestAccountShop(this,1,2,param_1);
  return;
}

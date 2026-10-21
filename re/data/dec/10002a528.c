// ==== HandleGetChatSticker @ 10002a528 ====

/* CGameSession::HandleGetChatSticker(INetPacket&) */

void __thiscall CGameSession::HandleGetChatSticker(CGameSession *this,INetPacket *param_1)

{
  undefined *puVar1;
  AnimateStickerMgr *pAVar2;
  
  puVar1 = PTR_s_instance_100f7db38;
  pAVar2 = *(AnimateStickerMgr **)PTR_s_instance_100f7db38;
  if (pAVar2 == (AnimateStickerMgr *)0x0) {
    pAVar2 = operator_new(0x50);
    AnimateStickerMgr::AnimateStickerMgr(pAVar2);
    pAVar2 = *(AnimateStickerMgr **)puVar1;
  }
  AnimateStickerMgr::OnStickerPackageUnlockUpdate(pAVar2,param_1);
  return;
}

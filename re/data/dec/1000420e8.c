// ==== HandleGetAccountGoldCountResp @ 1000420e8 ====

/* CGameSession::HandleGetAccountGoldCountResp(INetPacket&) */

void __thiscall CGameSession::HandleGetAccountGoldCountResp(CGameSession *this,INetPacket *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
  *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 4;
  CharactersTransferGold::SetAccountGold(*(CharactersTransferGold **)PTR_s_instance_100f7db70,iVar1)
  ;
  return;
}

// ==== HandleTalentQueryResp @ 10006dbc0 ====

/* CGameSession::HandleTalentQueryResp(INetPacket&) */

void __thiscall CGameSession::HandleTalentQueryResp(CGameSession *this,INetPacket *param_1)

{
  if (*(long *)(param_1 + 0x18) + 8U <= *(ulong *)(param_1 + 0x28)) {
    *(ulong *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 8U;
  }
  _LoadTalent(this,param_1);
  return;
}

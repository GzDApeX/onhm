// ==== HandleChangeOutward @ 100029a38 ====

/* CGameSession::HandleChangeOutward(INetPacket&) */

void __thiscall CGameSession::HandleChangeOutward(CGameSession *this,INetPacket *param_1)

{
  ChangeOutward::HandleOWChangeFromNetpack((ChangeOutward *)&LGM::s_changeOW,param_1);
  return;
}

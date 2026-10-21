// ==== SetLBTypeAndShow @ 10024feb8 ====

/* DlgLeaderBoard::SetLBTypeAndShow(CLeaderBoard::LEADER_BOARD_TYPE) */

void __thiscall DlgLeaderBoard::SetLBTypeAndShow(DlgLeaderBoard *this,ushort param_2)

{
  ulong uVar1;
  
  uVar1 = CLeaderBoard::HasData(*(CLeaderBoard **)PTR_s_instance_100f7da78,param_2);
  if ((uVar1 & 1) == 0) {
    this[0x37c] = (DlgLeaderBoard)0x1;
    CGameSession::SendLeaderboardGetData(*(CGameSession **)PTR_s_instance_100f7da70,param_2,'\0');
  }
  *(ushort *)(this + 600) = param_2;
  DlgBase::Show((DlgBase *)this,true,true);
  Reset(this);
  ShowContent(this);
  this[0x37c] = (DlgLeaderBoard)0x0;
  return;
}

// ==== ShowTab @ 10024ff38 ====

/* DlgLeaderBoard::ShowTab(int) */

void __thiscall DlgLeaderBoard::ShowTab(DlgLeaderBoard *this,int param_1)

{
  ulong uVar1;
  ushort uVar2;
  
  uVar2 = (ushort)param_1;
  uVar1 = CLeaderBoard::HasData(*(CLeaderBoard **)PTR_s_instance_100f7da78,uVar2);
  if ((uVar1 & 1) == 0) {
    this[0x37c] = (DlgLeaderBoard)0x1;
    CGameSession::SendLeaderboardGetData(*(CGameSession **)PTR_s_instance_100f7da70,uVar2,'\0');
  }
  *(ushort *)(this + 600) = uVar2;
  return;
}

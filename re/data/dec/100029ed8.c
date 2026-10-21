// ==== HandleLeaderboardGetData @ 100029ed8 ====

/* CGameSession::HandleLeaderboardGetData(INetPacket&) */

void __thiscall CGameSession::HandleLeaderboardGetData(CGameSession *this,INetPacket *param_1)

{
  uint uVar1;
  int iVar2;
  undefined8 uVar3;
  long lVar4;
  DlgLeaderBoard *this_00;
  DlgTabLeaderBoard *this_01;
  
  uVar3 = CLeaderBoard::LoadInfoFromPacket(*(CLeaderBoard **)PTR_s_instance_100f7da78,param_1);
  uVar1 = (uint)uVar3;
  if (-1 < (int)uVar1) {
    lVar4 = *(long *)PTR_s_instance_100f7db78;
    if (uVar1 < 0x3e9) {
      if ((lVar4 != 0) &&
         (this_00 = *(DlgLeaderBoard **)(lVar4 + 0x588), this_00 != (DlgLeaderBoard *)0x0)) {
        iVar2 = (**(code **)(*(long *)this_00 + 0xa0))(this_00);
        if (iVar2 != 0) {
          DlgLeaderBoard::SetNeedRefresh(this_00,true);
          return;
        }
        DlgLeaderBoard::SetLBTypeAndShow(this_00,uVar3);
        return;
      }
    }
    else if (((lVar4 != 0) &&
             (this_01 = *(DlgTabLeaderBoard **)(lVar4 + 0x5c0), this_01 != (DlgTabLeaderBoard *)0x0)
             ) && (iVar2 = (**(code **)(*(long *)this_01 + 0xa0))(this_01), iVar2 != 0)) {
      DlgTabLeaderBoard::OnLeaderBoardUpdate(this_01,uVar1);
      return;
    }
  }
  return;
}

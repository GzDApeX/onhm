// ==== HandleRandDungeonGetPlayerDataResp @ 100029e5c ====

/* CGameSession::HandleRandDungeonGetPlayerDataResp(INetPacket&) */

void CGameSession::HandleRandDungeonGetPlayerDataResp(INetPacket *param_1)

{
  long lVar1;
  
  if ((*(long *)PTR_s_instance_100f7db78 != 0) &&
     (lVar1 = *(long *)(*(long *)PTR_s_instance_100f7db78 + 0x358), lVar1 != 0)) {
    CRandDungeonDlg::InitRanDunBtnState((CRandDungeonDlg *)(lVar1 + 0x458));
    return;
  }
  return;
}

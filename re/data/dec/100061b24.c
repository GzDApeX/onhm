// ==== HandleDiableWatchTarget @ 100061b24 ====

/* CGameSession::HandleDiableWatchTarget(INetPacket&) */

void CGameSession::HandleDiableWatchTarget(INetPacket *param_1)

{
  UISpecialTrackMgr::RemoveTrack(*(UISpecialTrackMgr **)PTR_s_instance_100f7db48,0,0);
  return;
}

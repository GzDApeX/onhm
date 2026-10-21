// ==== HandleGuildInviteRecvReceiver @ 100027164 ====

/* CGameSession::HandleGuildInviteRecvReceiver(INetPacket&) */

void __thiscall CGameSession::HandleGuildInviteRecvReceiver(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  int iVar2;
  long lVar3;
  
  lVar3 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (lVar3 != 0) {
    uVar1 = *(long *)(param_1 + 0x18) + 4;
    if ((*(ulong *)(param_1 + 0x28) < uVar1) ||
       (iVar2 = *(int *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),
       *(ulong *)(param_1 + 0x18) = uVar1, iVar2 != 0)) {
      SendGetGuildMemberInfo(this);
      return;
    }
  }
  return;
}

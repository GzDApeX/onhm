// ==== HandleCharacterLeaveMapResp @ 10001fb78 ====

/* CGameSession::HandleCharacterLeaveMapResp(INetPacket&) */

void __thiscall CGameSession::HandleCharacterLeaveMapResp(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  ulong uVar3;
  ulong uVar4;
  
  RuntimeSample::ResetClientState();
  ResetTalentIndicatorState(this);
  uVar1 = *(ulong *)(param_1 + 0x18) + 8;
  uVar4 = *(ulong *)(param_1 + 0x28);
  uVar3 = uVar1;
  if (uVar4 < uVar1) {
    uVar3 = *(ulong *)(param_1 + 0x18);
  }
  uVar2 = uVar3 + 4;
  if (uVar1 <= uVar4 || uVar2 <= uVar4) {
    if (uVar4 < uVar2) {
      uVar2 = uVar3;
    }
    *(ulong *)(param_1 + 0x18) = uVar2;
  }
  *(undefined1 *)(*(long *)PTR_s_instance_100f7db88 + 0x74) = 1;
  ObjectServer::DeleteAllObjects(*(ObjectServer **)PTR_s_instance_100f7daa0);
  PersonalLoot::Reset();
  this[0x5e9] = (CGameSession)0x0;
  if (*(IGM **)PTR_s_instance_100f7db78 != (IGM *)0x0) {
    IGM::CloseUIWhenTeleport(*(IGM **)PTR_s_instance_100f7db78);
    return;
  }
  return;
}

// ==== HandleDisableNPC @ 10002549c ====

/* CGameSession::HandleDisableNPC(INetPacket&) */

CGameSession * __thiscall CGameSession::HandleDisableNPC(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  LocatableObject *this_00;
  CGameSession *pCVar2;
  INetPacket *pIVar3;
  ulong uVar4;
  uint unaff_w19;
  
  uVar4 = *(ulong *)(param_1 + 0x18);
  uVar1 = uVar4 + 8;
  pIVar3 = param_1;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    pIVar3 = *(INetPacket **)(*(long *)(param_1 + 0x10) + uVar4);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar4 = uVar1;
  }
  if (uVar4 + 4 <= *(ulong *)(param_1 + 0x28)) {
    unaff_w19 = *(uint *)(*(long *)(param_1 + 0x10) + uVar4);
    *(ulong *)(param_1 + 0x18) = uVar4 + 4;
  }
  if ((((ulong)pIVar3 ^ 0xffffffffffffffff) & 0xa00000000) == 0) {
    this_00 = (LocatableObject *)
              ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,(ulonglong)pIVar3);
    if (this_00 == (LocatableObject *)0x0) {
      return (CGameSession *)0x0;
    }
  }
  else {
    if ((ulong)pIVar3 >> 0x20 != 0x12) {
      return this;
    }
    this_00 = (LocatableObject *)
              ObjectServer::GetStaticObject
                        (*(ObjectServer **)PTR_s_instance_100f7daa0,(ulonglong)pIVar3);
    if (this_00 == (LocatableObject *)0x0) {
      return (CGameSession *)0x0;
    }
  }
  pCVar2 = (CGameSession *)LocatableObject::DisableMe(this_00,unaff_w19);
  if ((unaff_w19 & 1) != 0) {
    return pCVar2;
  }
  pCVar2 = (CGameSession *)
           SendRequestObjectQuestStatus(*(CGameSession **)PTR_s_instance_100f7da70,this_00);
  return pCVar2;
}

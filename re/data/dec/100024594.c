// ==== HandleSOUpdateState @ 100024594 ====

/* CGameSession::HandleSOUpdateState(INetPacket&) */

CGameSession * __thiscall CGameSession::HandleSOUpdateState(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  char *pcVar3;
  char *pcVar4;
  CGameSession *pCVar5;
  INetPacket *pIVar6;
  ulong uVar7;
  ulong uVar8;
  int unaff_w19;
  byte unaff_w21;
  byte unaff_w22;
  
  uVar8 = *(ulong *)(param_1 + 0x18);
  uVar1 = uVar8 + 8;
  uVar7 = *(ulong *)(param_1 + 0x28);
  pIVar6 = param_1;
  if (uVar1 <= uVar7) {
    pIVar6 = *(INetPacket **)(*(long *)(param_1 + 0x10) + uVar8);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar8 = uVar1;
  }
  uVar1 = uVar8 + 4;
  if (uVar1 <= uVar7) {
    unaff_w19 = *(int *)(*(long *)(param_1 + 0x10) + uVar8);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar8 = uVar1;
  }
  uVar1 = uVar8 + 1;
  if (uVar1 <= uVar7) {
    unaff_w21 = *(byte *)(*(long *)(param_1 + 0x10) + uVar8);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar2 = uVar8 + 2;
    uVar8 = uVar1;
    uVar1 = uVar2;
  }
  if (uVar1 <= uVar7) {
    unaff_w22 = *(byte *)(*(long *)(param_1 + 0x10) + uVar8);
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  if (((((ulong)pIVar6 ^ 0xffffffffffffffff) & 0x1200000000) == 0) &&
     (this = (CGameSession *)
             ObjectServer::GetStaticObject
                       (*(ObjectServer **)PTR_s_instance_100f7daa0,(ulonglong)pIVar6),
     this != (CGameSession *)0x0)) {
    if ((unaff_w19 < 2) && (unaff_w19 != *(int *)(this + 0x644))) {
      *(int *)(this + 0x644) = unaff_w19;
      pcVar3 = "opening";
      if (unaff_w19 != 1) {
        pcVar3 = "closing";
      }
      pcVar4 = "opened";
      if (unaff_w19 != 1) {
        pcVar4 = "closed";
      }
      Unit::SetPrimAnm((Unit *)this,pcVar3);
      (**(code **)(*(long *)this + 0x168))(this,pcVar4);
      (**(code **)(*(long *)this + 0x150))(this,10);
    }
    if ((unaff_w21 & 1) != 0) {
      if ((unaff_w22 & 1) == 0) {
        pCVar5 = (CGameSession *)LocatableObject::UnRegisterPhyiscs((LocatableObject *)this);
        return pCVar5;
      }
      pCVar5 = (CGameSession *)LocatableObject::RegisterPhyiscs((LocatableObject *)this);
      return pCVar5;
    }
  }
  return this;
}

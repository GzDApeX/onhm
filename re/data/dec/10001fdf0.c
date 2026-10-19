// ==== HandleTeleport @ 10001fdf0 ====

/* CGameSession::HandleTeleport(INetPacket&) */

void CGameSession::HandleTeleport(INetPacket *param_1)

{
  ulong uVar1;
  undefined *puVar2;
  LocatableObject *this;
  LocatableObject *pLVar3;
  long lVar4;
  ulong uVar5;
  long in_x1;
  ulonglong in_x8;
  ulong uVar6;
  ulong uVar7;
  GameState *this_00;
  int unaff_w21;
  float unaff_s8;
  undefined4 unaff_s9;
  undefined4 unaff_s10;
  undefined4 unaff_s11;
  undefined4 local_5c;
  undefined4 uStack_58;
  undefined4 local_54;
  
  uVar7 = *(ulong *)(in_x1 + 0x18);
  uVar5 = uVar7 + 8;
  uVar6 = *(ulong *)(in_x1 + 0x28);
  if (uVar5 <= uVar6) {
    in_x8 = *(ulonglong *)(*(long *)(in_x1 + 0x10) + uVar7);
    *(ulong *)(in_x1 + 0x18) = uVar5;
    uVar7 = uVar5;
  }
  uVar5 = uVar7 + 4;
  if (uVar5 <= uVar6) {
    unaff_w21 = *(int *)(*(long *)(in_x1 + 0x10) + uVar7);
    *(ulong *)(in_x1 + 0x18) = uVar5;
    uVar1 = uVar7 + 8;
    uVar7 = uVar5;
    uVar5 = uVar1;
  }
  uVar1 = uVar5;
  if (uVar5 <= uVar6) {
    unaff_s9 = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar7);
    *(ulong *)(in_x1 + 0x18) = uVar5;
    uVar1 = uVar5 + 4;
    uVar7 = uVar5;
  }
  if (uVar1 <= uVar6) {
    unaff_s10 = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar7);
    *(ulong *)(in_x1 + 0x18) = uVar1;
    uVar7 = uVar1;
    uVar1 = uVar1 + 4;
  }
  uVar5 = uVar1;
  if (uVar1 <= uVar6) {
    unaff_s11 = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar7);
    *(ulong *)(in_x1 + 0x18) = uVar1;
    uVar5 = uVar1 + 4;
    uVar7 = uVar1;
  }
  if (uVar5 <= uVar6) {
    unaff_s8 = *(float *)(*(long *)(in_x1 + 0x10) + uVar7);
    *(ulong *)(in_x1 + 0x18) = uVar5;
  }
  this = (LocatableObject *)ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,in_x8);
  if ((this != (LocatableObject *)0x0) && (((**(uint **)(this + 0x18) ^ 0xffffffff) & 0x20a) == 0))
  {
    (**(code **)(*(long *)this + 0x348))(this);
    LocatableObject::SetRotateY(this,unaff_s8);
    local_5c = unaff_s9;
    uStack_58 = unaff_s10;
    local_54 = unaff_s11;
    (**(code **)(*(long *)this + 0x68))(this,&local_5c);
    pLVar3 = (LocatableObject *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    if (this == pLVar3) {
      Hero::CancelAirAutorun((Hero *)this);
      puVar2 = PTR_s_instance_100f7db88;
      lVar4 = *(long *)PTR_s_instance_100f7db88;
      *(undefined4 *)(lVar4 + 0x100) = unaff_s9;
      *(undefined4 *)(lVar4 + 0x104) = unaff_s10;
      *(undefined4 *)(lVar4 + 0x108) = unaff_s11;
      this_00 = *(GameState **)(*(long *)(lVar4 + 0x110) + 0x58);
      if (this_00 != (GameState *)0x0) {
        uVar5 = Game::IsInGame();
        if ((uVar5 & 1) == 0) {
          lVar4 = *(long *)puVar2;
        }
        else {
          lVar4 = *(long *)puVar2;
          if (*(int *)(this_00 + 8) == 4) {
            *(int *)(lVar4 + 0x78) = *(int *)(lVar4 + 0x160);
            *(bool *)(lVar4 + 0x75) = *(int *)(lVar4 + 0x160) == unaff_w21;
          }
        }
        if ((*(long *)(lVar4 + 0x178) != 0) &&
           (*(char *)(*(long *)(lVar4 + 0x178) + 0x7fc) == '\x01')) {
          IGM::CloseUIWhenTeleport(*(IGM **)PTR_s_instance_100f7db78);
        }
        GameState::SetSubstate(this_00,0);
        DisplayIndicator(true,false);
      }
    }
    Unit::SetUnitTeleported((Unit *)this);
  }
  return;
}

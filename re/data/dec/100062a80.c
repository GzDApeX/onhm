// ==== HandlePlayerMovement @ 100062a80 ====

/* CGameSession::HandlePlayerMovement(INetPacket&) */

void __thiscall CGameSession::HandlePlayerMovement(CGameSession *this,INetPacket *param_1)

{
  uint uVar1;
  Player *this_00;
  ulong uVar2;
  long lVar3;
  int iVar4;
  ushort uVar5;
  undefined8 local_70;
  undefined4 local_68;
  ulonglong local_60;
  undefined4 uStack_58;
  undefined4 uStack_54;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined8 uStack_48;
  undefined8 uStack_40;
  ulong local_38;
  undefined8 local_30;
  
  local_30 = 0;
  uStack_48 = 0;
  uStack_50 = 0;
  uStack_4c = 0;
  local_38 = 0;
  uStack_40 = 0;
  uStack_58 = 0;
  uStack_54 = 0;
  local_60 = 0;
  MoveInfo::init((MoveInfo *)&local_60,param_1);
  uVar5 = *(ushort *)(param_1 + 0x30);
  this_00 = (Player *)ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,local_60);
  if (this_00 == (Player *)0x0) {
    return;
  }
  uVar2 = (**(code **)(*(long *)this_00 + 0x240))();
  if ((uVar2 & 1) != 0) {
    return;
  }
  lVar3 = ObjectMgr::GetUnit(*(ObjectMgr **)PTR_s_instance_100f7dbe0,local_60);
  if (lVar3 == 0) {
    local_70 = CONCAT44(uStack_50,uStack_54);
    local_68 = uStack_4c;
    (**(code **)(*(long *)this_00 + 0x68))(this_00,&local_70);
    return;
  }
  uVar1 = uVar5 - 0x223;
  if (uVar1 < 10) {
    if ((1 << (ulong)(uVar1 & 0x1f) & 0x243U) == 0) {
      if (uVar1 == 7) {
        iVar4 = 1;
        uVar5 = 0x22a;
        goto LAB_100062b24;
      }
      if (uVar1 == 8) {
        iVar4 = 2;
        uVar5 = 0x22b;
        goto LAB_100062b24;
      }
      goto LAB_100062b84;
    }
  }
  else {
LAB_100062b84:
    local_38 = local_38 & 0xffffffff00000000;
  }
  iVar4 = 0;
LAB_100062b24:
  Player::PredictMove(this_00,(MoveInfo *)&local_60,iVar4,uVar5);
  return;
}

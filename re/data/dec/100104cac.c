// ==== LoadFromMovePacket @ 100104cac ====

/* Creature::LoadFromMovePacket(INetPacket&) */

void Creature::LoadFromMovePacket(INetPacket *param_1)

{
  int iVar1;
  undefined8 uStack_30;
  undefined4 uStack_28;
  
  MoveBase::LoadMoveInfoFromPack(*(INetPacket **)(param_1 + 0x600));
  iVar1 = (**(code **)(*(long *)param_1 + 0x240))(param_1);
  if (iVar1 != 0) {
    MoveBase::Reset(*(MoveBase **)(param_1 + 0x600));
    (**(code **)(*(long *)param_1 + 0x58))(0,param_1);
    uStack_30 = 0;
    uStack_28 = 0;
    (**(code **)(*(long *)param_1 + 0x50))(param_1,&uStack_30);
    StateManager::SetState(*(StateManager **)(param_1 + 0x498),5,0);
  }
  return;
}

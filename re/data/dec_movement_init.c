// ==== InitMoveInfo @ 100150e30 ====

/* Unit::InitMoveInfo(MoveInfo&) const */

void __thiscall Unit::InitMoveInfo(Unit *this,MoveInfo *param_1)

{
  long *plVar1;
  undefined4 uVar2;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  
  *(undefined8 *)param_1 = *(undefined8 *)(this + 8);
  ProtectedVEC3::get();
  *(undefined4 *)(param_1 + 0xc) = local_2c;
  ProtectedVEC3::get();
  *(undefined4 *)(param_1 + 0x10) = local_28;
  ProtectedVEC3::get();
  *(undefined4 *)(param_1 + 0x14) = local_24;
  uVar2 = LocatableObject::GetRotationY((LocatableObject *)this);
  *(undefined4 *)(param_1 + 0x18) = uVar2;
  uVar2 = LocatableObject::GetRotationPitch((LocatableObject *)this);
  *(undefined4 *)(param_1 + 0x1c) = uVar2;
  *(undefined4 *)(param_1 + 0x24) = 0;
  plVar1 = (long *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (plVar1 == (long *)0x0) {
    *(undefined4 *)(param_1 + 0x20) = 0xc47a0000;
    *(undefined4 *)(param_1 + 0x30) = 0;
    *(undefined8 *)(param_1 + 0x28) = 0;
    local_24 = 0;
  }
  else {
    *(undefined4 *)(param_1 + 0x20) = *(undefined4 *)((long)plVar1 + 0x7f64);
    uVar2 = (**(code **)(*plVar1 + 0x60))();
    *(undefined4 *)(param_1 + 0x28) = uVar2;
    LocatableObject::GetSpeedDirection();
    *(undefined4 *)(param_1 + 0x2c) = local_2c;
    LocatableObject::GetSpeedDirection();
    *(undefined4 *)(param_1 + 0x30) = local_28;
    LocatableObject::GetSpeedDirection();
  }
  *(undefined4 *)(param_1 + 0x34) = local_24;
  return;
}




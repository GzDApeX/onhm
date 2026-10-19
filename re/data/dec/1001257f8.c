// ==== SetOwnerMoveToPos @ 1001257f8 ====

/* MoveBase::SetOwnerMoveToPos(glitch::core::vector3d<float>&, int) */

void __thiscall MoveBase::SetOwnerMoveToPos(MoveBase *this,vector3d *param_1,int param_2)

{
  Entity *pEVar1;
  undefined8 uVar2;
  long *plVar3;
  long lVar4;
  float fVar5;
  undefined4 uVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  int local_88;
  float fStack_84;
  int local_80;
  undefined8 local_78;
  float local_70;
  float local_6c;
  float local_68;
  float local_64;
  ulong local_60;
  float local_58;
  
  if (param_2 < 2) {
    param_2 = 1;
  }
  lVar4 = (*(long **)this)[3];
  fVar5 = *(float *)(lVar4 + 0x4c);
  fVar7 = *(float *)(lVar4 + 0x50);
  (**(code **)(**(long **)this + 0x78))(&local_6c);
  fVar9 = *(float *)param_1 - local_6c;
  local_58 = *(float *)(param_1 + 8) - local_64;
  local_60 = (ulong)(uint)fVar9;
  fVar8 = fVar9 * fVar9 + 0.0 + local_58 * local_58;
  fVar10 = SQRT(fVar8);
  if (fVar8 != 0.0) {
    fVar8 = 1.0 / fVar10;
    local_60 = CONCAT44(fVar8 * 0.0,fVar9 * fVar8);
    local_58 = local_58 * fVar8;
  }
  (**(code **)(**(long **)this + 0x58))(fVar5 * (fVar7 + 1.0));
  (**(code **)(**(long **)this + 0x50))(*(long **)this,&local_60);
  DPhysicsInfo::preUpdate((DPhysicsInfo *)(*(long *)this + 0x120),(float)(uint)param_2);
  StateManager::SetState(*(StateManager **)(*(long *)this + 0x498),1,0);
  ProtectedVEC3::get();
  fVar5 = (float)local_78 - local_6c;
  fVar7 = local_78._4_4_ - local_68;
  fVar8 = local_70 - local_64;
  if (((fVar5 == 0.0) && (fVar7 == 0.0)) && (fVar8 == 0.0)) {
    fVar5 = *(float *)(param_1 + 8);
    uVar2 = *(undefined8 *)param_1;
    if (0.02 <= SQRT((*(float *)(param_1 + 4) - local_68) * (*(float *)(param_1 + 4) - local_68) +
                     (*(float *)param_1 - local_6c) * (*(float *)param_1 - local_6c) +
                     (fVar5 - local_64) * (fVar5 - local_64))) goto LAB_1001259f0;
  }
  else {
    plVar3 = *(long **)this;
    if (*(char *)((long)plVar3 + 0x1b4) == '\x01') {
      (**(code **)(*plVar3 + 0x48))(plVar3,&local_60,0);
    }
    if (SQRT(fVar7 * fVar7 + fVar5 * fVar5 + fVar8 * fVar8) < fVar10) goto LAB_1001259f0;
    fVar5 = *(float *)(param_1 + 8);
    uVar2 = *(undefined8 *)param_1;
  }
  local_78 = uVar2;
  local_70 = fVar5;
  (**(code **)(**(long **)this + 0x58))(0);
  _local_88 = 0;
  local_80 = 0;
  (**(code **)(**(long **)this + 0x50))(*(long **)this,&local_88);
LAB_1001259f0:
  _local_88 = 0;
  local_80 = 0;
  fVar5 = local_78._4_4_;
  fVar7 = local_78._4_4_;
  if (local_78._4_4_ <= local_68) {
    fVar7 = local_68;
  }
  lVar4 = *(long *)this;
  pEVar1 = (Entity *)0x0;
  if (lVar4 != 0) {
    pEVar1 = (Entity *)(lVar4 + 0x20);
  }
  uVar6 = CPhysics::GetHeight(*(CPhysics **)PTR_s_instance_100f7dbc8,(float)local_78,local_70,
                              fVar7 + 0.5,*(uint *)(lVar4 + 0x1c4),(vector3d *)0x0,pEVar1,
                              (WATER_INFO *)&local_88,(_Intersect_Info *)0x0);
  local_78 = CONCAT44(uVar6,(float)local_78);
  if (1 < local_88) {
    if (fVar5 < fStack_84 + -1.3 + 0.4333333) {
      local_78 = CONCAT44(fVar5,(float)local_78);
    }
    if (local_80 == 3) {
      local_78 = CONCAT44(fStack_84,(float)local_78);
    }
  }
  (**(code **)(**(long **)this + 0x68))(*(long **)this,&local_78);
  DPhysicsInfo::postUpdate((DPhysicsInfo *)(*(long *)this + 0x120),(float)(uint)param_2);
  return;
}

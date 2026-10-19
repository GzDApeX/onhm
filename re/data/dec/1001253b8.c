// ==== Update @ 1001253b8 ====

/* MoveBase::Update(int) */

void __thiscall MoveBase::Update(MoveBase *this,int param_1)

{
  MoveBase *pMVar1;
  int iVar2;
  Entity *pEVar3;
  int iVar4;
  Unit *this_00;
  Hero *this_01;
  long lVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  undefined8 local_78;
  undefined4 local_70;
  float local_68;
  float local_64;
  float local_60;
  float local_5c;
  float local_58;
  float local_54;
  
  if (*(int *)(this + 0x1ac) < 0) goto LAB_1001255fc;
  if (this[0x19c] == (MoveBase)0x1) {
    (**(code **)(**(long **)this + 0x78))(&local_5c);
    lVar5 = *(long *)this;
    pEVar3 = (Entity *)0x0;
    if (lVar5 != 0) {
      pEVar3 = (Entity *)(lVar5 + 0x20);
    }
    fVar6 = (float)CPhysics::GetHeight(*(CPhysics **)PTR_s_instance_100f7dbc8,local_5c,local_54,
                                       local_58 + 0.5,*(uint *)(lVar5 + 0x1c4),(vector3d *)0x0,
                                       pEVar3,(WATER_INFO *)0x0,(_Intersect_Info *)0x0);
    if ((*(int *)(this + 0x1ac) == 0) && (0.02 < ABS(local_58 - fVar6))) {
      DPhysicsInfo::preUpdate((DPhysicsInfo *)(*(long *)this + 0x120),(float)param_1);
      (**(code **)(**(long **)this + 0x118))();
      DPhysicsInfo::postUpdate((DPhysicsInfo *)(*(long *)this + 0x120),(float)param_1);
    }
    goto LAB_1001255fc;
  }
  if ((((*(float *)(this + 0x1a0) != 0.0) || (*(float *)(this + 0x1a4) != 0.0)) ||
      (*(float *)(this + 0x1a8) != 0.0)) &&
     ((**(code **)(**(long **)this + 0x78))(&local_5c),
     0.02 <= SQRT((*(float *)(this + 0x1a0) - local_5c) * (*(float *)(this + 0x1a0) - local_5c) +
                  0.0 + (*(float *)(this + 0x1a8) - local_54) *
                        (*(float *)(this + 0x1a8) - local_54)))) {
    iVar4 = *(int *)(this + 8);
    if (iVar4 == 0) {
      SetOwnerMoveToPos(this,(vector3d *)(this + 0x1a0),param_1);
      return;
    }
    if (iVar4 < 2) {
      return;
    }
    if (iVar4 <= *(int *)(this + 0xc)) {
      return;
    }
    pMVar1 = this + (long)(*(int *)(this + 0xc) * 3) * 4 + 0x10;
    fVar8 = *(float *)pMVar1;
    fVar7 = *(float *)(pMVar1 + 4);
    fVar9 = *(float *)(pMVar1 + 8);
    local_5c = fVar8;
    local_58 = fVar7;
    local_54 = fVar9;
    (**(code **)(**(long **)this + 0x78))(&local_68);
    fVar8 = local_68 - fVar8;
    fVar9 = local_60 - fVar9;
    fVar6 = SQRT(fVar8 * fVar8 + 0.0 + fVar9 * fVar9);
    if (fVar6 < 0.02) {
      iVar4 = *(int *)(this + 8);
      if (iVar4 != 0) {
        if (iVar4 + -1 <= *(int *)(this + 0xc)) {
          Object::SetF32Value(*(Object **)this,0x13,0.0);
          Object::SetF32Value(*(Object **)this,0x14,0.0);
          (**(code **)(**(long **)this + 0x58))(0);
          local_78 = 0;
          local_70 = 0;
          (**(code **)(**(long **)this + 0x50))(*(long **)this,&local_78);
          SetOwnerMoveToPos(this,(vector3d *)(this + 0x1a0),param_1);
          goto LAB_1001257ac;
        }
        iVar2 = *(int *)(this + 0xc) + 1;
        *(int *)(this + 0xc) = iVar2;
        if (1 < iVar4) {
          pMVar1 = this + (long)(iVar2 * 3) * 4 + 0x10;
          local_5c = *(float *)pMVar1;
          fVar7 = *(float *)(pMVar1 + 4);
          local_54 = *(float *)(pMVar1 + 8);
          fVar8 = local_68 - local_5c;
          fVar9 = local_60 - local_54;
          local_58 = fVar7;
        }
      }
      fVar6 = SQRT((local_64 - fVar7) * (local_64 - fVar7) + fVar8 * fVar8 + fVar9 * fVar9);
    }
LAB_1001257ac:
    Unit::CalcYSpeed(*(Unit **)this,fVar6,fVar7 - local_64);
    SetOwnerMoveToPos(this,(vector3d *)&local_5c,param_1);
    this_01 = *(Hero **)this;
    if (**(int **)(this_01 + 0x18) != 0x120a) {
      return;
    }
    if (this_01[0x8080] != (Hero)0x1) {
      return;
    }
    Hero::UpdateQuestGuidIcon(this_01);
    return;
  }
  StateManager::SetState(*(StateManager **)(*(long *)this + 0x498),5,0);
  (**(code **)(**(long **)this + 0x58))(0);
  this_00 = *(Unit **)this;
  if (((DAT_100d091e0 <= (double)ABS(*(float *)(this_00 + 0xbc))) ||
      (((byte)this_00[0x570] & 1) != 0)) ||
     ((*(byte *)(*(long *)PTR_s_instance_100f7dbe0 + 8) & 1) != 0)) {
LAB_100125578:
    fVar6 = (float)param_1;
    DPhysicsInfo::preUpdate((DPhysicsInfo *)(this_00 + 0x120),fVar6);
    lVar5 = *(long *)this;
    ProtectedVEC3::get();
    ProtectedVEC3::setY((ProtectedVEC3 *)(lVar5 + 0x120),
                        local_58 + fVar6 * *(float *)(*(long *)this + 0xbc));
    (**(code **)(**(long **)this + 0x118))();
    DPhysicsInfo::postUpdate((DPhysicsInfo *)(*(long *)this + 0x120),fVar6);
    Unit::CalcYSpeed(*(Unit **)this,0.0,0.0);
    *(undefined1 *)(*(long *)this + 0x570) = 0;
  }
  else if ((((**(uint **)(this_00 + 0x18) ^ 0xffffffff) & 0x20a) == 0) &&
          (iVar4 = Unit::IsControledByAuraState(this_00), iVar4 != 0)) {
    this_00 = *(Unit **)this;
    goto LAB_100125578;
  }
  if (*(int *)(this + 0x1ac) == 5) {
    *(undefined1 *)(*(long *)this + 0x31c) = 0;
  }
LAB_1001255fc:
  if (this[0x1b0] == (MoveBase)0x1) {
    this[0x1b0] = (MoveBase)0x0;
  }
  return;
}

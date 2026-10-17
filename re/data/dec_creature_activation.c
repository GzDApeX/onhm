// ==== SubInit @ 100102700 ====

/* Creature::SubInit() */

void __thiscall Creature::SubInit(Creature *this)

{
  undefined1 auStack_2c [12];
  
  this[0x1b4] = (Creature)0x1;
  LocatableObject::GetDirection();
  (**(code **)(*(long *)this + 0xf8))(this,auStack_2c);
  return;
}



// ==== SubUpdate @ 100102748 ====

/* Creature::SubUpdate(int) */

void __thiscall Creature::SubUpdate(Creature *this,int param_1)

{
  uint uVar1;
  bool bVar2;
  int iVar3;
  uint uVar4;
  ulong uVar5;
  int iVar6;
  VoxSoundManager *this_00;
  int *piVar7;
  float fVar8;
  float fVar9;
  float local_58;
  float fStack_54;
  float local_50;
  float fStack_4c;
  float local_44;
  
  if (*(long *)(this + 0x6f0) == 0) {
    fVar8 = *(float *)(*(long *)(this + 0x18) + 0xcc);
    *(float *)(this + 0x638) = fVar8;
    if (*(long *)(this + 0x80) == 0) goto LAB_1001028c4;
  }
  else {
    if (*(long *)(this + 0x80) == 0) {
      *(undefined4 *)(this + 0x638) = *(undefined4 *)(*(long *)(this + 0x18) + 0xcc);
      goto LAB_1001028c4;
    }
    if ((0 < param_1) && (((byte)this[0x6dd] & 1) != 0)) {
      uVar4 = *(int *)(this + 0x700) + param_1;
      *(uint *)(this + 0x700) = uVar4;
      if (0x20 < (int)uVar4) {
        iVar3 = *(int *)(this + 0x6f8);
        iVar6 = *(int *)(this + 0x6fc);
        do {
          if (iVar3 - 10U < 0xffffffed) {
            iVar6 = -iVar6;
            *(int *)(this + 0x6fc) = iVar6;
          }
          uVar1 = uVar4 - 0x21;
          iVar3 = iVar6 + iVar3;
          bVar2 = 0x41 < uVar4;
          uVar4 = uVar1;
        } while (bVar2);
        *(uint *)(this + 0x700) = uVar1;
        *(int *)(this + 0x6f8) = iVar3;
      }
    }
    fVar8 = *(float *)(*(long *)(this + 0x18) + 0xcc);
    *(float *)(this + 0x638) = fVar8;
  }
  fVar9 = *(float *)(this + 0x634);
  bVar2 = true;
  if ((0.0 <= fVar8) && (bVar2 = false, !NAN(fVar8) && !NAN(fVar9))) {
    bVar2 = fVar8 == fVar9;
  }
  if (!bVar2) {
    iVar3 = *(int *)(this + 0x63c) + param_1;
    *(int *)(this + 0x63c) = iVar3;
    if (iVar3 < 1000) {
      fVar8 = fVar9 + ((fVar8 - fVar9) * (float)iVar3) / 1000.0;
    }
    else {
      *(undefined4 *)(this + 0x63c) = 0;
    }
    *(float *)(this + 0x634) = fVar8;
    local_58 = fVar8;
    fStack_54 = fVar8;
    local_50 = fVar8;
    (**(code **)(*(long *)(this + 0x20) + 0x38))(this + 0x20,&local_58);
    Unit::RefreshNamePlateOffset((Unit *)this);
    Model::RecalcBoundingBox();
    (**(code **)(*(long *)(this + 0x20) + 0x60))(&local_58,this + 0x20);
    *(float *)(this + 0x118) =
         SQRT((fStack_4c - local_58) * (fStack_4c - local_58) + 0.0 +
              (local_44 - local_50) * (local_44 - local_50));
  }
LAB_1001028c4:
  (**(code **)(*(long *)this + 0x1f0))(this,param_1);
  piVar7 = *(int **)(this + 0x748);
  if (piVar7 != *(int **)(this + 0x750)) {
    this_00 = *(VoxSoundManager **)PTR_s_instance_100f7db28;
    do {
      iVar3 = *piVar7;
      if (*(long *)(this + 0x80) == 0) {
        VoxSoundManager::Stop(this_00,iVar3,500);
        *piVar7 = 0;
      }
      else {
        uVar4 = EffectImpl::GetSoundID
                          (*(EffectImpl **)(*(long *)(this + 0x80) + (long)piVar7[1] * 8 + 0x10));
        EffectImpl::GetAbsolutePosition();
        if ((iVar3 == 0) || (uVar5 = VoxSoundManager::IsValidKey(this_00,iVar3), (uVar5 & 1) == 0))
        {
          iVar3 = CSoundUtility::PlaySoundItem(uVar4,(vector3d *)&local_58,1000,false,1.0);
          *piVar7 = iVar3;
        }
        else {
          VoxSoundManager::SetSoundPosition(this_00,iVar3,(vector3d *)&local_58);
        }
      }
      piVar7 = piVar7 + 2;
    } while (piVar7 != *(int **)(this + 0x750));
  }
  return;
}



// ==== LoadFromMovePacket @ 10014fbe0 ====

/* Unit::LoadFromMovePacket(INetPacket&) */

void Unit::LoadFromMovePacket(INetPacket *param_1)

{
  int iVar1;
  undefined8 local_30;
  undefined4 local_28;
  
  MoveBase::LoadMoveInfoFromPack(*(INetPacket **)(param_1 + 0x600));
  iVar1 = (**(code **)(*(long *)param_1 + 0x240))(param_1);
  if (iVar1 != 0) {
    MoveBase::Reset(*(MoveBase **)(param_1 + 0x600));
    (**(code **)(*(long *)param_1 + 0x58))(0,param_1);
    local_30 = 0;
    local_28 = 0;
    (**(code **)(*(long *)param_1 + 0x50))(param_1,&local_30);
    StateManager::SetState(*(StateManager **)(param_1 + 0x498),5,0);
  }
  return;
}



// ==== SetU32Value @ 1001268cc ====

/* Object::SetU32Value(unsigned int, unsigned int) */

void __thiscall Object::SetU32Value(Object *this,uint param_1,uint param_2)

{
  undefined *puVar1;
  long lVar2;
  long *plVar3;
  
  if (*(uint *)(*(long *)(this + 0x18) + (ulong)param_1 * 4) != param_2) {
    *(uint *)(*(long *)(this + 0x18) + (ulong)param_1 * 4) = param_2;
    puVar1 = PTR_s_instance_100f7dbe0;
    if ((((*(ObjectMgr **)PTR_s_instance_100f7dbe0 != (ObjectMgr *)0x0) &&
         (lVar2 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0), lVar2 != 0)) &&
        (lVar2 = ObjectMgr::GetHero(*(ObjectMgr **)puVar1), param_1 == 3)) &&
       (((*(long *)(lVar2 + 8) == *(long *)(this + 8) &&
         (lVar2 = ObjectMgr::GetHero(*(ObjectMgr **)puVar1),
         4 < *(uint *)(*(long *)(lVar2 + 0x18) + 0xc))) &&
        (plVar3 = *(long **)(*(long *)PTR_s_instance_100f7db78 + 0x5d0), plVar3 != (long *)0x0)))) {
                    /* WARNING: Could not recover jumptable at 0x000100126978. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (**(code **)(*plVar3 + 0x88))(plVar3,1,1);
      return;
    }
  }
  return;
}



// ==== SendStartAttack @ 10003760c ====

/* CGameSession::SendStartAttack() */

void __thiscall CGameSession::SendStartAttack(CGameSession *this)

{
  undefined **local_170;
  undefined8 local_168;
  undefined4 *local_160;
  undefined8 local_158;
  undefined8 local_150;
  undefined8 uStack_148;
  undefined2 local_140;
  undefined4 local_13c [65];
  long local_38;
  
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  local_158 = 0;
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
  local_140 = 0x137;
  local_170 = &PTR_FUN_100e709f8;
  local_168 = 0x100;
  local_13c[0] = 0;
  uStack_148 = 4;
  local_150 = 4;
  local_160 = local_13c;
  CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_170);
  local_170 = &PTR_FUN_100e709f8;
  if ((local_160 != (undefined4 *)0x0) && (local_160 != local_13c)) {
    operator_delete__(local_160);
  }
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}




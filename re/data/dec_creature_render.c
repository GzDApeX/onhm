// ==== LoadModelsAndAnimations @ 100102be4 ====

/* Creature::LoadModelsAndAnimations(bool) */

void __thiscall Creature::LoadModelsAndAnimations(Creature *this,bool param_1)

{
  undefined *puVar1;
  int iVar2;
  uint uVar3;
  CTableCache *pCVar4;
  ulong uVar5;
  CAvatarModel *this_00;
  Creature *pCVar6;
  long lVar7;
  undefined4 uVar8;
  float fVar9;
  undefined4 uVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  undefined8 in_stack_fffffffffffffb70;
  CreatureModelData aCStack_480 [4];
  uint local_47c;
  char ****local_478 [2];
  char local_461;
  undefined4 local_320;
  undefined4 local_31c;
  undefined4 local_314;
  void *local_308;
  long local_300;
  char local_2f1;
  void *local_2f0;
  char local_2d9;
  int local_2d8;
  undefined8 local_2d0;
  undefined8 uStack_2c8;
  ulong local_2c0;
  undefined4 local_c8;
  undefined1 local_c4;
  long local_48;
  
  puVar1 = PTR_s_instance_100f7da60;
  uVar10 = (undefined4)((ulong)in_stack_fffffffffffffb70 >> 0x20);
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  if ((*(int *)(this + 0x6a0) == 0) || (*(int *)(this + 0x6d8) == 0)) goto LAB_1001031fc;
  pCVar4 = DatabaseMgr::GetTable<CreatureDisplayInfo>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
  CreatureDisplayInfo::CreatureDisplayInfo((CreatureDisplayInfo *)&local_320);
  uVar5 = (**(code **)(*(long *)pCVar4 + 0x18))(pCVar4,*(undefined4 *)(this + 0x6d8),&local_320);
  if ((uVar5 & 1) != 0) {
    pCVar4 = DatabaseMgr::GetTable<CreatureModelData>(*(DatabaseMgr **)puVar1);
    CreatureModelData::CreatureModelData(aCStack_480);
    uVar5 = (**(code **)(*(long *)pCVar4 + 0x18))(pCVar4,local_31c,aCStack_480);
    if ((uVar5 & 1) != 0) {
      this[0x1bc] = (Creature)0x1;
      *(undefined4 *)(this + 0x330) = 3;
      if (local_2d8 != 0) {
        lVar7 = *(long *)(this + 0x18);
        if (*(int *)(lVar7 + 100) == 2) {
          uVar3 = *(uint *)(lVar7 + 0x68);
          if (uVar3 < 7) {
            uVar8 = 0;
          }
          else {
            if ((uVar3 == 7) || (0xd < uVar3)) goto LAB_100102cdc;
            uVar8 = 1;
          }
          *(undefined4 *)(this + 0x330) = uVar8;
        }
LAB_100102cdc:
        if ((*(int *)(lVar7 + 0x6c) == 2) && (*(uint *)(lVar7 + 0x70) < 7)) {
          *(undefined4 *)(this + 0x330) = 2;
        }
      }
      if (this[0x4f0] == (Creature)0x1) {
        pCVar6 = this + 0x4d8;
        if ((char)this[0x4ef] < '\0') {
          pCVar6 = *(Creature **)pCVar6;
        }
        _sprintf((char *)&local_c8,(char *)pCVar6);
        if ((local_47c & 1) == 0) goto LAB_100102da4;
LAB_100102d28:
        this[0x11c] = (Creature)0x0;
        if ((local_47c & 9) == 9) {
          this_00 = operator_new(0x368);
          CAvatarModel::CAvatarModel(this_00);
          if (-1 < local_461) {
            local_478[0] = (char ****)local_478;
          }
          iVar2 = Model::LoadModel((Model *)this_00,(char *)local_478[0],param_1,(IReadFile *)0x0);
          if (iVar2 != 0) {
            if (local_2f1 < '\0') {
              if (local_300 != 0) goto LAB_100102e60;
            }
            else if (local_2f1 != '\0') {
LAB_100102e60:
              _sprintf((char *)&local_2d0,"./texture/%s");
              if (((((byte)this[0x827] & 1) == 0) && (((byte)this_00[0x15e] & 1) == 0)) &&
                 ((*(long **)(this_00 + 0x80) == (long *)0x0 ||
                  (uVar3 = (**(code **)(**(long **)(this_00 + 0x80) + 0x110))(), uVar3 < 2)))) {
                Model::ChangeTexture((Model *)this_00,"item",(char *)&local_2d0,0);
              }
              else {
                Model::ChangeAllTextures((Model *)this_00,(char *)&local_2d0,0);
              }
            }
            Model::LoadModelAnimator
                      ((Model *)this_00,&local_c8,1,
                       (*(uint *)(*(long *)(this + 0x18) + 0xc0) & 5) != 0);
            pCVar4 = DatabaseMgr::GetTable<CreatureDisplayInfoExtra>(*(DatabaseMgr **)puVar1);
            CreatureDisplayInfoExtra::CreatureDisplayInfoExtra
                      ((CreatureDisplayInfoExtra *)&local_2d0);
            iVar2 = (**(code **)(*(long *)pCVar4 + 0x18))(pCVar4,local_2d8,&local_2d0);
            if (iVar2 != 0) {
              if ((int)local_2c0 != 0) {
                CAvatarModel::ChangeEqOnCreature(this_00,local_2c0 & 0xffffffff,local_31c,1,0,0);
              }
            }
            *(uint *)(*(long *)(this_00 + 0x80) + 0x164) =
                 *(uint *)(*(long *)(this_00 + 0x80) + 0x164) | 0x200;
            Model::DropBodyEffect((Model *)this_00);
            Model::AttachEffectToBody((Model *)this_00,aCStack_480);
          }
        }
        else {
          this_00 = operator_new(0x210);
          Model::Model((Model *)this_00);
          if (-1 < local_461) {
            local_478[0] = (char ****)local_478;
          }
          iVar2 = Model::LoadModel((Model *)this_00,(char *)local_478[0],param_1,(IReadFile *)0x0);
          if (iVar2 != 0) {
            if (local_2f1 < '\0') {
              if (local_300 != 0) goto LAB_100102f58;
            }
            else if (local_2f1 != '\0') {
LAB_100102f58:
              _sprintf((char *)&local_2d0,"./texture/%s");
              if (((((byte)this[0x827] & 1) == 0) && (((byte)*(Model *)(this_00 + 0x15e) & 1) == 0))
                 && ((*(long **)(this_00 + 0x80) == (long *)0x0 ||
                     (uVar3 = (**(code **)(**(long **)(this_00 + 0x80) + 0x110))(), uVar3 < 2)))) {
                Model::ChangeTexture((Model *)this_00,"item",(char *)&local_2d0,0);
              }
              else {
                Model::ChangeAllTextures((Model *)this_00,(char *)&local_2d0,0);
              }
            }
            Model::LoadModelAnimator
                      ((Model *)this_00,&local_c8,1,
                       (*(uint *)(*(long *)(this + 0x18) + 0xc0) & 5) != 0);
            (**(code **)(*(long *)this + 0x168))(this,&local_c8);
            *(uint *)(*(long *)(this_00 + 0x80) + 0x164) =
                 *(uint *)(*(long *)(this_00 + 0x80) + 0x164) | 0x200;
            Model::DropBodyEffect((Model *)this_00);
            Model::AttachEffectToBody((Model *)this_00,aCStack_480);
          }
        }
      }
      else {
        local_c4 = 0;
        local_c8 = 0x656c6469;
        if ((local_47c & 1) != 0) goto LAB_100102d28;
LAB_100102da4:
        this[0x11c] = (Creature)0x1;
        this_00 = operator_new(0x368);
        CAvatarModel::CAvatarModel(this_00);
        lVar7 = *(long *)(this + 0x18);
        CAvatarModel::GenerateApperance
                  (this_00,local_320,*(undefined4 *)(lVar7 + 0x6c),*(undefined4 *)(lVar7 + 0x70),
                   *(undefined4 *)(this + 0x330),0xffffffff,1,&local_c8,
                   CONCAT44(uVar10,(uint)((*(uint *)(lVar7 + 0xc0) & 5) != 0)));
        Unit::GetWeaponNodeWhenFold((Unit *)this);
      }
      fVar9 = (float)NEON_ucvtf(local_314);
      Object::SetF32Value((Object *)this,0x33,fVar9 * 0.01);
      fVar9 = *(float *)(*(long *)(this + 0x18) + 0xcc);
      if (fVar9 <= 0.0) {
        fVar9 = 1.0;
      }
      Model::SetScale((Model *)this_00,fVar9);
      uVar10 = *(undefined4 *)(*(long *)(this + 0x18) + 0xcc);
      *(undefined4 *)(this + 0x634) = uVar10;
      *(undefined4 *)(this + 0x638) = uVar10;
      *(CAvatarModel **)(this + 0x80) = this_00;
      if ((this[0x94] == (Creature)0x1) && (*(long *)(this + 0x88) == 0)) {
        (**(code **)(*(long *)this + 0xb0))(this,0);
      }
      AnimationManager::Init(*(AnimationManager **)(this + 0x4a0));
      StateManager::SetStateAnimNeedUpdate(*(StateManager **)(this + 0x498),0);
      StateManager::SetStateAnimNeedUpdate(*(StateManager **)(this + 0x498),2);
      StateManager::SetStateAnimNeedUpdate(*(StateManager **)(this + 0x498),1);
      if (((local_47c & 1) == 0) && (this[0x6e8] == (Creature)0x1)) {
        AnimationManager::SwitchWeaponState(*(AnimationManager **)(this + 0x4a0),3);
      }
      (**(code **)(*(long *)(this + 0x20) + 0x60))(&local_2d0,this + 0x20);
      fVar9 = (float)NEON_ucvtf(local_314);
      fVar9 = fVar9 * 0.01;
      fVar14 = fVar9 * (float)(local_2c0 >> 0x20);
      local_2c0 = CONCAT44(fVar14,fVar9 * (float)local_2c0);
      fVar11 = (float)local_2d0 * fVar9;
      fVar12 = (float)uStack_2c8 * fVar9;
      fVar13 = (float)((ulong)uStack_2c8 >> 0x20) * fVar9;
      uStack_2c8 = CONCAT44(fVar13,fVar12);
      local_2d0 = CONCAT44((float)((ulong)local_2d0 >> 0x20) * fVar9,fVar11);
      fVar13 = fVar13 - fVar11;
      fVar14 = fVar14 - fVar12;
      *(float *)(this + 0x118) = SQRT(fVar13 * fVar13 + 0.0 + fVar14 * fVar14);
      *(float *)(this + 500) = SQRT(fVar14 * fVar13);
      *(float *)(this + 0x1f0) = SQRT(fVar14 * fVar13);
      if ((*(int *)(this + 0x6e4) == 1) ||
         (iVar2 = PersonalLoot::Highlight(*(ulonglong *)(this + 8)), iVar2 != 0)) {
        SpellEffectMgr::AddAurasEffect
                  (*(SpellEffectMgr **)PTR_s_instance_100f7db08,*(ulonglong *)(this + 8),
                   *(ulonglong *)(this + 8),0x16,-1);
      }
      else {
        SpellEffectMgr::RemoveAurasEffect
                  (*(SpellEffectMgr **)PTR_s_instance_100f7db08,*(ulonglong *)(this + 8),0x16);
      }
      (**(code **)(*(long *)this + 0xa8))(this);
      Unit::RefreshNamePlateOffset((Unit *)this);
      StateManager::SetStateAnimNeedUpdate(*(StateManager **)(this + 0x498),1);
      if (*(int *)(this + 0x6b0) == 1) {
        *(undefined4 *)(*(long *)(this + 0x80) + 0x78) = 0x3f333333;
      }
      Unit::LoadAuraEffectAfterModelLoaded((Unit *)this);
    }
    FUN_100092214(aCStack_480);
  }
  if (local_2d9 < '\0') {
    operator_delete(local_2f0);
  }
  if (local_2f1 < '\0') {
    operator_delete(local_308);
  }
LAB_1001031fc:
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_48) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ==== UpdateClientElements @ 1001029b0 ====

/* Creature::UpdateClientElements(int) */

void __thiscall Creature::UpdateClientElements(Creature *this,int param_1)

{
  int iVar1;
  undefined8 local_30;
  undefined4 local_28;
  
  iVar1 = MoveBase::IsMoveFinished(*(MoveBase **)(this + 0x600));
  if ((iVar1 == 0) || (iVar1 = (**(code **)(*(long *)this + 0x1a0))(this), iVar1 != 0)) {
    this[0x670] = (Creature)0x0;
    *(undefined4 *)(this + 0x674) = 0;
  }
  else if (this[0x670] == (Creature)0x1) {
    local_30 = *(undefined8 *)(this + 0x664);
    local_28 = *(undefined4 *)(this + 0x66c);
    (**(code **)(*(long *)this + 0x48))(this,&local_30,*(undefined4 *)(this + 0x67c));
    this[0x670] = (Creature)0x0;
  }
  (**(code **)(*(long *)this + 0x2c8))(this,param_1);
  return;
}




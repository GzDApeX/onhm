// ==== LoadModelsAndAnimations @ 100146130 ====

/* StaticObject::LoadModelsAndAnimations(bool) */

void StaticObject::LoadModelsAndAnimations(bool param_1)

{
  char cVar1;
  int iVar2;
  int iVar3;
  LocatableObject *this;
  CTableCache *pCVar4;
  char *pcVar5;
  long lVar6;
  EffectImpl *pEVar7;
  quaternion *pqVar8;
  undefined8 *****pppppuVar9;
  long lVar10;
  Model *this_00;
  long lVar11;
  undefined1 local_300 [8];
  float local_2f8;
  undefined8 local_2f0;
  float local_2e8;
  StaticObjectDisplayinfo aSStack_2e0 [8];
  string *local_2d8;
  ulong local_2d0;
  byte local_2c1;
  char acStack_2a8 [8];
  long lStack_2a0;
  char local_291 [121];
  char acStack_218 [8];
  long lStack_210;
  char acStack_201 [121];
  undefined8 ****local_188;
  long local_180;
  undefined8 local_178;
  char local_170 [8];
  float local_168;
  long local_70;
  
  this = (LocatableObject *)(ulong)param_1;
  local_70 = *(long *)PTR____stack_chk_guard_100f7c500;
  local_188 = (undefined8 *****)0x0;
  local_180 = 0;
  local_178 = 0;
  StaticObjectDisplayinfo::StaticObjectDisplayinfo(aSStack_2e0);
  pCVar4 = DatabaseMgr::GetTable<StaticObjectDisplayinfo>(*(DatabaseMgr **)PTR_s_instance_100f7da60)
  ;
  iVar2 = (**(code **)(*(long *)pCVar4 + 0x18))(pCVar4,*(undefined4 *)(this + 0x640),aSStack_2e0);
  if (iVar2 != 0) {
    if (-1 < (char)local_2c1) {
      local_2d0 = (ulong)local_2c1;
    }
    if (local_2d0 != 0) {
      lVar10 = *(long *)(this + 0x18);
      if (*(int *)(lVar10 + 4) - 2U < 8) {
        if (-1 < (char)local_2c1) {
          local_2d8 = (string *)&local_2d8;
        }
        _strcpy(local_170,(char *)local_2d8);
        pcVar5 = _strrchr(local_170,0x2e);
        if (pcVar5 != (char *)0x0) {
          pcVar5[-1] = *(char *)(lVar10 + 4) + '0';
        }
        std::string::assign((char *)&local_188);
      }
      else {
        std::string::operator=((string *)&local_188,(string *)&local_2d8);
      }
    }
  }
  if (local_178 < 0) {
    pppppuVar9 = (undefined8 *****)local_188;
    if (local_180 == 0) goto LAB_100146430;
  }
  else {
    if (local_178._7_1_ == '\0') goto LAB_100146430;
    pppppuVar9 = &local_188;
  }
  (**(code **)(*(long *)(this + 0x20) + 0xd8))(this + 0x20,pppppuVar9,0);
  (**(code **)(*(long *)this + 0x28))(this,0);
  this_00 = *(Model **)(this + 0x80);
  if (this_00 != (Model *)0x0) {
    glitch::scene::ISceneNode::setAutomaticCulling(*(ISceneNode **)(this_00 + 0x80),0);
    lVar11 = 0;
    lVar10 = 2;
    do {
      cVar1 = local_291[lVar11];
      if (cVar1 < '\0') {
        if (*(long *)((long)&lStack_2a0 + lVar11) != 0) goto LAB_1001462c4;
      }
      else if (cVar1 != '\0') {
LAB_1001462c4:
        if (acStack_201[lVar11] < '\0') {
          if (*(long *)((long)&lStack_210 + lVar11) != 0) goto LAB_1001462e0;
        }
        else if (acStack_201[lVar11] != '\0') {
LAB_1001462e0:
          pcVar5 = acStack_2a8 + lVar11;
          if (cVar1 < '\0') {
            pcVar5 = *(char **)pcVar5;
          }
          lVar6 = glitch::scene::ISceneNode::getSceneNodeFromUID
                            (*(ISceneNode **)(this_00 + 0x80),pcVar5);
          if (lVar6 != 0) {
            pEVar7 = operator_new(0x218);
            EffectImpl::EffectImpl(pEVar7);
            iVar2 = (int)lVar10 + -2;
            Model::SetEffectAttached(this_00,iVar2,pEVar7);
            pcVar5 = acStack_218 + lVar11;
            if (acStack_201[lVar11] < '\0') {
              pcVar5 = *(char **)pcVar5;
            }
            iVar3 = EffectImpl::LoadEffect(*(EffectImpl **)(this_00 + lVar10 * 8),pcVar5);
            if (iVar3 == 0) {
              Model::SetEffectAttached(this_00,iVar2,(EffectImpl *)0x0);
            }
            else {
              EffectImpl::SetVisible(*(EffectImpl **)(this_00 + lVar10 * 8),true);
              Model::GetChildSceneNodeUIDOffset((char *)this_00);
              (**(code **)(*(long *)this + 0x78))(local_300,this);
              local_2e8 = local_2f8 + local_168;
              local_2f0 = CONCAT44(local_300._4_4_ + local_170._4_4_,
                                   local_300._0_4_ + local_170._0_4_);
              EffectImpl::SetPosition(*(EffectImpl **)(this_00 + lVar10 * 8),(vector3d *)&local_2f0)
              ;
              pEVar7 = *(EffectImpl **)(this_00 + lVar10 * 8);
              pqVar8 = (quaternion *)Model::GetRotation(this_00);
              EffectImpl::SetRotate(pEVar7,pqVar8);
            }
          }
        }
      }
      lVar10 = lVar10 + 1;
      lVar11 = lVar11 + 0x18;
    } while (lVar11 != 0x90);
  }
  std::string::operator=((string *)(this + 200),(string *)&local_188);
  (**(code **)(*(long *)this + 0xa8))(this);
  if (this[0x649] == (LocatableObject)0x1) {
    LocatableObject::RegisterPhyiscs(this);
  }
  pcVar5 = "opened";
  if (*(int *)(this + 0x644) != 1) {
    pcVar5 = "closed";
  }
  (**(code **)(*(long *)this + 0x168))(this,pcVar5);
  (**(code **)(*(long *)this + 0x150))(this,10);
LAB_100146430:
  LocatableObject::ReCalcBodySize(this);
  FUN_10012be1c(aSStack_2e0);
  if (local_178 < 0) {
    operator_delete(local_188);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_70) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

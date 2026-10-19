// ==== Update @ 100145748 ====

/* StaticObject::Update(int) */

void __thiscall StaticObject::Update(StaticObject *this,int param_1)

{
  bool bVar1;
  uint uVar2;
  int iVar3;
  CTableCache *pCVar4;
  uint uVar5;
  int iVar6;
  char *pcVar7;
  Model *this_00;
  long lVar8;
  long lVar9;
  undefined1 local_1e8 [8];
  float local_1e0;
  undefined8 local_1d8;
  float local_1d0;
  vector3d local_1c8 [8];
  float local_1c0;
  int local_1b8;
  float fStack_1b4;
  int local_1b0;
  long lStack_178;
  char local_169 [129];
  long lStack_e8;
  char acStack_d9 [125];
  float local_5c;
  float local_58;
  float fStack_54;
  
  if ((0 < param_1) && (*(long *)(this + 0x660) != 0)) {
    uVar5 = *(int *)(this + 0x678) + param_1;
    *(uint *)(this + 0x678) = uVar5;
    if (0x20 < (int)uVar5) {
      iVar6 = *(int *)(this + 0x670);
      iVar3 = *(int *)(this + 0x674);
      do {
        if (iVar6 - 10U < 0xffffffed) {
          iVar3 = -iVar3;
          *(int *)(this + 0x674) = iVar3;
        }
        uVar2 = uVar5 - 0x21;
        iVar6 = iVar3 + iVar6;
        bVar1 = 0x41 < uVar5;
        uVar5 = uVar2;
      } while (bVar1);
      *(uint *)(this + 0x678) = uVar2;
      *(int *)(this + 0x670) = iVar6;
    }
  }
  if (this[0x300] == (StaticObject)0x1) {
    (**(code **)(*(long *)this + 0x28))(this,param_1);
    (**(code **)(*(long *)this + 0x150))(this,param_1);
  }
  RefreshViewFlashing(this);
  if (this[0x638] == (StaticObject)0x1) {
    this[0x638] = (StaticObject)0x0;
    (**(code **)(*(long *)this + 0x78))(&local_5c,this);
    if (*(int *)(this + 0x64c) != 4) {
      _local_1b8 = 0;
      local_1b0 = 0;
      local_58 = (float)CPhysics::GetHeight(*(CPhysics **)PTR_s_instance_100f7dbc8,local_5c,
                                            fStack_54,local_58 + 0.5,*(uint *)(this + 0x1c4),
                                            (vector3d *)0x0,(Entity *)(this + 0x20),
                                            (WATER_INFO *)&local_1b8,(_Intersect_Info *)0x0);
      if (((1 < local_1b8) && (local_1b0 == 3)) && (local_58 < fStack_1b4)) {
        local_58 = fStack_1b4;
      }
    }
    (**(code **)(*(long *)this + 0x68))(this,&local_5c);
    pcVar7 = *(char **)(this + 0x80);
    StaticObjectDisplayinfo::StaticObjectDisplayinfo((StaticObjectDisplayinfo *)&local_1b8);
    pCVar4 = DatabaseMgr::GetTable<StaticObjectDisplayinfo>
                       (*(DatabaseMgr **)PTR_s_instance_100f7da60);
    iVar3 = (**(code **)(*(long *)pCVar4 + 0x18))(pCVar4,*(undefined4 *)(this + 0x640),&local_1b8);
    iVar6 = 0;
    if (pcVar7 != (char *)0x0) {
      iVar6 = iVar3;
    }
    if (iVar6 == 1) {
      lVar8 = 0;
      lVar9 = 0x10;
      do {
        if (local_169[lVar8] < '\0') {
          if (*(long *)((long)&lStack_178 + lVar8) != 0) goto LAB_1001458d0;
        }
        else if (local_169[lVar8] != '\0') {
LAB_1001458d0:
          if (acStack_d9[lVar8] < '\0') {
            if (*(long *)((long)&lStack_e8 + lVar8) != 0) goto LAB_1001458ec;
          }
          else if (acStack_d9[lVar8] != '\0') {
LAB_1001458ec:
            if (*(long *)(pcVar7 + lVar9) != 0) {
              Model::GetChildSceneNodeUIDOffset(pcVar7);
              (**(code **)(*(long *)this + 0x78))(local_1e8,this);
              local_1d0 = local_1e0 + local_1c0;
              local_1d8 = CONCAT44(local_1e8._4_4_ + local_1c8._4_4_,
                                   local_1e8._0_4_ + local_1c8._0_4_);
              EffectImpl::SetPosition(*(EffectImpl **)(pcVar7 + lVar9),(vector3d *)&local_1d8);
            }
          }
        }
        lVar8 = lVar8 + 0x18;
        lVar9 = lVar9 + 8;
      } while (lVar8 != 0x90);
    }
    (**(code **)(*(long *)this + 0x28))(this,0);
    if (*(long *)(this + 0x98) != 0) {
      (**(code **)(*(long *)(this + 0x20) + 0x118))(this + 0x20,0);
    }
    this_00 = *(Model **)(this + 0x80);
    if (this_00 != (Model *)0x0) {
      ProtectedVEC3::get();
      Model::SetPosition(this_00,local_1c8);
    }
    if (*(int *)(this + 0x64c) == 8) {
      (**(code **)(*(long *)this + 0xa8))(this);
    }
    FUN_10012be1c(&local_1b8);
  }
  (**(code **)(*(long *)this + 0x328))(this,param_1);
  return;
}

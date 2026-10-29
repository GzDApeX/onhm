// ==== RangeAttackLaunch @ 10014c774 ====

/* Unit::RangeAttackLaunch(unsigned long long, unsigned int, float) */

void __thiscall Unit::RangeAttackLaunch(Unit *this,ulonglong param_1,uint param_2,float param_3)

{
  undefined *puVar1;
  int iVar2;
  ulong uVar3;
  long lVar4;
  MissileEffect *this_00;
  CTableCache *pCVar5;
  undefined4 in_register_00005004;
  undefined8 uVar6;
  float fVar7;
  SpellVisualState aSStack_108 [32];
  undefined4 local_e8;
  void *local_d8;
  char local_c1;
  undefined8 local_c0;
  float local_b8;
  undefined4 local_b4;
  void *local_90;
  char local_79;
  void *local_78;
  char local_61;
  undefined8 local_60;
  float local_58;
  
  uVar3 = (**(code **)(*(long *)this + 0x240))();
  if (((uVar3 & 1) == 0) &&
     (lVar4 = ObjectMgr::GetUnit(*(ObjectMgr **)PTR_s_instance_100f7dbe0,param_1), lVar4 != 0)) {
    if ((**(int **)(this + 0x18) == 0x120a) &&
       (uVar3 = (**(code **)(*(long *)this + 0x1b8))(this), (uVar3 & 1) == 0)) {
      CGameSession::SendChangeTarget(*(CGameSession **)PTR_s_instance_100f7da70,(Unit *)0x0);
    }
    (**(code **)(*(long *)this + 0x78))(&local_60,this);
    if ((*(char **)(this + 0x80) == (char *)0x0) || (*(int *)(this + 0x32c) < 0)) {
      uVar6 = NEON_fmov(0x3f800000,4);
      local_c0 = CONCAT44((float)((ulong)local_60 >> 0x20) + (float)((ulong)uVar6 >> 0x20),
                          (float)local_60 + (float)uVar6);
      fVar7 = 1.0;
      local_b8 = local_58;
    }
    else {
      Model::GetChildSceneNodeUIDOffset(*(char **)(this + 0x80));
      local_c0 = CONCAT44((float)((ulong)local_c0 >> 0x20) + (float)((ulong)local_60 >> 0x20),
                          (float)local_c0 + (float)local_60);
      fVar7 = local_58;
    }
    puVar1 = PTR_s_instance_100f7db08;
    local_b8 = local_b8 + fVar7;
    local_60 = local_c0;
    local_58 = local_b8;
    iVar2 = SpellEffectMgr::AddMissileEffect
                      ((SpellEffectMgr *)CONCAT44(in_register_00005004,param_3),
                       *(undefined8 *)PTR_s_instance_100f7db08,*(undefined8 *)(this + 8),param_1,
                       param_2,&local_c0);
    if (iVar2 != 0) {
      this_00 = (MissileEffect *)SpellEffectMgr::GetMissileEffect(*(SpellEffectMgr **)puVar1,iVar2);
      MissileEffect::Launch(this_00);
    }
    if (param_2 == 0x51) {
      StateManager::SetState(*(StateManager **)(this + 0x498),0x2800,0x21a);
    }
    else {
      SpellVisual::SpellVisual((SpellVisual *)&local_c0);
      puVar1 = PTR_s_instance_100f7da60;
      pCVar5 = DatabaseMgr::GetTable<SpellVisual>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
      uVar3 = (**(code **)(*(long *)pCVar5 + 0x18))(pCVar5,param_2,&local_c0);
      if ((uVar3 & 1) != 0) {
        SpellVisualState::SpellVisualState(aSStack_108);
        pCVar5 = DatabaseMgr::GetTable<SpellVisualState>(*(DatabaseMgr **)puVar1);
        (**(code **)(*(long *)pCVar5 + 0x18))(pCVar5,local_b4,aSStack_108);
        StateManager::SetState(*(StateManager **)(this + 0x498),0x2800,local_e8);
        if (local_c1 < '\0') {
          operator_delete(local_d8);
        }
      }
      if (local_61 < '\0') {
        operator_delete(local_78);
      }
      if (local_79 < '\0') {
        operator_delete(local_90);
      }
    }
  }
  return;
}

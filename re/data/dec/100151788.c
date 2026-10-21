// ==== ReloadUnitMount @ 100151788 ====

/* Unit::ReloadUnitMount() */

void __thiscall Unit::ReloadUnitMount(Unit *this)

{
  undefined *puVar1;
  int iVar2;
  long lVar3;
  undefined8 uVar4;
  CTableCache *pCVar5;
  undefined8 *puVar6;
  Model *this_00;
  long *plVar7;
  Unit *pUVar8;
  StateManager *pSVar9;
  float fVar10;
  undefined8 local_428;
  float local_420;
  undefined8 local_2c4;
  float local_2bc;
  CreatureDisplayInfo aCStack_2b8 [4];
  undefined4 local_2b4;
  undefined4 local_2ac;
  void *local_2a0;
  char local_289;
  void *local_288;
  char local_271;
  CreatureAppearance aCStack_264 [20];
  undefined4 local_250;
  char acStack_248 [512];
  long local_48;
  
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  lVar3 = StateManager::GetCurStateAnimInstance(*(StateManager **)(this + 0x498),2);
  CSoundUtility::StopSoundByKey(*(uint *)(lVar3 + 0x1c),1000);
  pSVar9 = *(StateManager **)(this + 0x498);
  uVar4 = StateManager::GetState(pSVar9,1);
  StateManager::SetState(pSVar9,uVar4,0);
  LoadMountSoundSolution(this);
  if ((*(long *)(this + 0x88) != 0) && (lVar3 = *(long *)(this + 0xa8), lVar3 != 0)) {
    if (*(char *)(lVar3 + 0x37) < '\0') {
      if (*(long *)(lVar3 + 0x28) == 0) goto LAB_100151a0c;
    }
    else if (*(char *)(lVar3 + 0x37) == '\0') goto LAB_100151a0c;
    _sprintf(acStack_248,"./texture/%s");
    Model::ChangeAllTextures(*(Model **)(this + 0x88),acStack_248,0);
    puVar1 = PTR_s_instance_100f7da60;
    pCVar5 = DatabaseMgr::GetTable<CreatureAppearance>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
    CreatureAppearance::CreatureAppearance(aCStack_264);
    iVar2 = (**(code **)(*(long *)pCVar5 + 0x18))(pCVar5,**(undefined4 **)(this + 0xa8),aCStack_264)
    ;
    if (iVar2 != 0) {
      pCVar5 = DatabaseMgr::GetTable<CreatureDisplayInfo>(*(DatabaseMgr **)puVar1);
      CreatureDisplayInfo::CreatureDisplayInfo(aCStack_2b8);
      iVar2 = (**(code **)(*(long *)pCVar5 + 0x18))(pCVar5,local_250,aCStack_2b8);
      if (iVar2 != 0) {
        fVar10 = (float)NEON_ucvtf(local_2ac);
        fVar10 = fVar10 / 100.0;
        local_2c4 = CONCAT44(fVar10,fVar10);
        local_2bc = fVar10;
        Model::SetScale(*(Model **)(this + 0x88),(vector3d *)&local_2c4);
        *(float *)(this + 0x90) = fVar10;
        puVar6 = (undefined8 *)Model::GetScale(*(Model **)(this + 0x80));
        local_2bc = *(float *)(puVar6 + 1);
        local_2c4 = *puVar6;
        local_420 = 1.0 / *(float *)(this + 0x90);
        local_428 = CONCAT44((float)((ulong)local_2c4 >> 0x20) * local_420,
                             (float)local_2c4 * local_420);
        local_420 = local_2bc * local_420;
        Model::SetScale(*(Model **)(this + 0x80),(vector3d *)&local_428);
        pCVar5 = DatabaseMgr::GetTable<CreatureModelData>(*(DatabaseMgr **)puVar1);
        CreatureModelData::CreatureModelData((CreatureModelData *)&local_428);
        iVar2 = (**(code **)(*(long *)pCVar5 + 0x18))(pCVar5,local_2b4,&local_428);
        if (iVar2 != 0) {
          this_00 = *(Model **)(this + 0x88);
          lVar3 = *(long *)(this_00 + 0x80);
          *(uint *)(lVar3 + 0x164) = *(uint *)(lVar3 + 0x164) | 0x200;
          Model::DropBodyEffect(this_00);
          Model::AttachEffectToBody(*(Model **)(this + 0x88),(CreatureModelData *)&local_428);
        }
        FUN_100092214(&local_428);
      }
      if (local_271 < '\0') {
        operator_delete(local_288);
      }
      if (local_289 < '\0') {
        operator_delete(local_2a0);
      }
    }
    if (((*(long *)(this + 0xa8) != 0) && ((*(byte *)(*(long *)(this + 0xa8) + 0x44) & 1) != 0)) &&
       (*(Model **)(this + 0x80) != (Model *)0x0)) {
      Model::DropBodyEffect(*(Model **)(this + 0x80));
      pUVar8 = this + 0x80;
      Model::SetVisible(*(Model **)pUVar8,false);
      lVar3 = *(long *)pUVar8;
      *(undefined1 *)(lVar3 + 8) = 1;
      plVar7 = *(long **)(lVar3 + 0x80);
      (**(code **)(*plVar7 + 0x90))(plVar7,0);
      Model::SetNextUpperAnim(*(Model **)pUVar8,"",false,1.0,0);
    }
  }
LAB_100151a0c:
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_48) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}

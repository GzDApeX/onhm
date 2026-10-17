// ==== ReloadPlayerModel @ 10010a19c ====

/* Hero::ReloadPlayerModel(Model*, int, bool, bool) */

void __thiscall
Hero::ReloadPlayerModel(Hero *this,Model *param_1,int param_2,bool param_3,bool param_4)

{
  long *plVar1;
  
  Player::ReloadPlayerModel((Player *)this,param_1,param_2,param_3,param_4);
  if ((*(long *)(this + 0x80) != 0) && ((_g_bIsIphone5S & 1) != 0)) {
    plVar1 = *(long **)(*(long *)(this + 0x80) + 0x80);
                    /* WARNING: Could not recover jumptable at 0x00010010a1e0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(*plVar1 + 0x1c8))(plVar1,1);
    return;
  }
  return;
}



// ==== ReloadPlayerModel @ 1001313e0 ====

/* WARNING: Type propagation algorithm not settling */
/* Player::ReloadPlayerModel(Model*, int, bool, bool) */

void __thiscall
Player::ReloadPlayerModel(Player *this,Model *param_1,int param_2,bool param_3,bool param_4)

{
  uint uVar1;
  float fVar2;
  undefined8 uVar3;
  unkbyte9 Var4;
  undefined8 *puVar5;
  undefined *puVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  CTableCache *pCVar10;
  CTableCache *pCVar11;
  long *plVar12;
  undefined4 uVar13;
  ulong uVar14;
  long lVar15;
  undefined4 uVar16;
  undefined1 auVar17 [16];
  undefined1 auVar18 [16];
  ulong in_stack_fffffffffffffae0;
  float local_50c;
  float fStack_508;
  float local_504;
  undefined8 local_500;
  undefined8 uStack_4f8;
  undefined4 local_4f0;
  undefined8 local_4ec;
  undefined8 uStack_4e4;
  undefined8 local_4dc;
  undefined8 uStack_4d4;
  undefined8 local_4cc;
  undefined8 uStack_4c4;
  undefined8 local_4bc;
  undefined8 uStack_4b4;
  undefined8 local_4ac;
  CreatureModelData aCStack_498 [4];
  uint local_494;
  char *******local_490 [2];
  char local_479;
  undefined4 local_338;
  undefined4 local_334;
  undefined4 local_32c;
  void *local_320;
  long local_318;
  char local_309;
  void *local_308;
  char local_2f1;
  undefined4 local_2f0;
  undefined8 local_2e8;
  undefined8 local_2e0;
  ulong local_2d8;
  undefined4 local_2d0;
  void *local_2c8;
  undefined8 uStack_2c0;
  long local_2b8;
  void *pvStack_2b0;
  undefined8 uStack_2a8;
  long lStack_2a0;
  void *local_160;
  char local_149;
  void *local_138;
  char local_121;
  void *local_f8;
  char local_e1;
  void *local_d0;
  char local_b9;
  void *local_b8;
  void *local_b0;
  long local_78;
  
  puVar6 = PTR_s_instance_100f7da60;
  local_78 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (param_1 == (Model *)0x0) goto LAB_100131aa8;
  uVar16 = *(undefined4 *)(*(long *)(this + 0x18) + 0x18);
  pCVar10 = DatabaseMgr::GetTable<CreatureDisplayInfo>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
  CreatureDisplayInfo::CreatureDisplayInfo((CreatureDisplayInfo *)&local_338);
  iVar7 = (**(code **)(*(long *)pCVar10 + 0x18))(pCVar10,uVar16,&local_338);
  uVar16 = local_334;
  if (iVar7 == 0) {
    pCVar11 = DatabaseMgr::GetTable<CharacterRace>(*(DatabaseMgr **)puVar6);
    pvStack_2b0 = (void *)0x0;
    local_2b8 = 0;
    lStack_2a0 = 0;
    uStack_2a8 = 0;
    uStack_2c0 = 0;
    local_2c8 = (void *)0x0;
    local_2e0 = 0;
    local_2d8 = 0;
    local_2e8 = 0;
    local_2d0 = 0;
    (**(code **)(*(long *)pCVar11 + 0x18))(pCVar11,0,&local_2e8);
    (**(code **)(*(long *)pCVar10 + 0x18))
              (pCVar10,*(undefined4 *)
                        ((long)&local_2e0 + (ulong)*(uint *)(*(long *)(this + 0x18) + 0x10) * 4 + 4)
               ,&local_338);
    if (lStack_2a0 < 0) {
      operator_delete(pvStack_2b0);
    }
    uVar16 = local_334;
    if (local_2b8 < 0) {
      operator_delete(local_2c8);
    }
  }
  Unit::LoadSoundSolution((Unit *)this);
  this[0x1bc] = (Player)0x1;
  pCVar10 = DatabaseMgr::GetTable<CreatureModelData>(*(DatabaseMgr **)puVar6);
  CreatureModelData::CreatureModelData(aCStack_498);
  iVar8 = (**(code **)(*(long *)pCVar10 + 0x18))(pCVar10,uVar16,aCStack_498);
  uStack_4f8 = 0x100000001;
  local_500 = 0x100000001;
  local_4f0 = 1;
  uStack_4e4 = 0;
  local_4ec = 0;
  uStack_4d4 = 0;
  local_4dc = 0;
  uStack_4c4 = 0;
  local_4cc = 0;
  uStack_4b4 = 0;
  local_4bc = 0;
  local_4ac = 0;
  pCVar10 = DatabaseMgr::GetTable<ItemPrototype>(*(DatabaseMgr **)puVar6);
  iVar7 = 0;
  if (0 < (int)local_494) {
    iVar7 = iVar8;
  }
  if (iVar7 == 1) {
    if (0 < *(int *)(this + 0x324)) {
      CAvatarModel::ChangeWeapon(0,param_1,0);
    }
    if (0 < *(int *)(this + 0x328)) {
      CAvatarModel::ChangeWeapon(0,param_1,0);
    }
    if ((local_494 >> 2 & 1) == 0) {
      if ((local_494 >> 1 & 1) == 0) {
        if ((local_494 & 1) != 0) {
          this[0x11c] = (Player)0x0;
          (**(code **)(*(long *)param_1 + 0x10))(param_1);
          CAvatarModel::DestroyExModels((CAvatarModel *)param_1);
          uVar14 = *(ulong *)(param_1 + 0x130);
          *(ulong *)(param_1 + 0x130) = uVar14 & 0xffffffffffdfffff;
          if (_g_enableMCNormal == '\x01') {
            *(ulong *)(param_1 + 0x130) = uVar14 & 0xffffffffff9fffff;
            Model::SwitchTechnique(param_1,0);
          }
          Model::DestoryModel(param_1);
          *(undefined4 *)(param_1 + 0x2f8) = 0;
          if (-1 < local_479) {
            local_490[0] = (char *******)local_490;
          }
          iVar7 = Model::LoadModel(param_1,(char *)local_490[0],param_3,(IReadFile *)0x0);
          if (iVar7 != 0) {
            if (local_309 < '\0') {
              if (local_318 != 0) goto LAB_100131894;
            }
            else if (local_309 != '\0') {
LAB_100131894:
              _sprintf((char *)&local_2e8,"./texture/%s");
              Model::ChangeTexture(param_1,"item",(char *)&local_2e8,0);
            }
            local_50c = (float)NEON_ucvtf(local_32c);
            local_50c = local_50c / 100.0;
            fStack_508 = local_50c;
            local_504 = local_50c;
            Model::SetScale(param_1,(vector3d *)&local_50c);
            Model::LoadModelAnimator(param_1,"idle",1,1);
            if (((byte)local_494 & 1) != 0) {
              pCVar10 = DatabaseMgr::GetTable<CreatureDisplayInfoExtra>(*(DatabaseMgr **)puVar6);
              CreatureDisplayInfoExtra::CreatureDisplayInfoExtra
                        ((CreatureDisplayInfoExtra *)&local_2e8);
              iVar7 = (**(code **)(*(long *)pCVar10 + 0x18))(pCVar10,local_2f0,&local_2e8);
              if (iVar7 != 0) {
                if ((int)local_2d8 != 0) {
                  CAvatarModel::ChangeEqOnCreature(param_1,local_2d8 & 0xffffffff,uVar16,1,0,0);
                }
              }
            }
            *(uint *)(*(long *)(param_1 + 0x80) + 0x164) =
                 *(uint *)(*(long *)(param_1 + 0x80) + 0x164) | 0x200;
          }
        }
      }
      else {
        this[0x11c] = (Player)0x1;
        uVar14 = *(ulong *)(param_1 + 0x130);
        *(ulong *)(param_1 + 0x130) = uVar14 & 0xffffffffffdfffff;
        if (_g_enableMCNormal == '\x01') {
          *(ulong *)(param_1 + 0x130) = uVar14 & 0xffffffffff9fffff;
          Model::SwitchTechnique(param_1,0);
        }
        fVar2 = (float)NEON_ucvtf(local_32c);
        fVar2 = fVar2 / 100.0;
        local_2e8 = CONCAT44(fVar2,fVar2);
        local_2e0 = CONCAT44(local_2e0._4_4_,fVar2);
        CAvatarModel::GenerateApperance
                  ((CAvatarModel *)param_1,local_338,*(undefined4 *)(*(long *)(this + 0x18) + 0x6c),
                   *(undefined4 *)(*(long *)(this + 0x18) + 0x70),0,0xffffffff,param_3,"idle",
                   in_stack_fffffffffffffae0 & 0xffffffff00000000);
        Model::SetScale(param_1,(vector3d *)&local_2e8);
      }
    }
    else {
      lVar15 = *(long *)(this + 0x18);
      uStack_4e4 = *(undefined8 *)(lVar15 + 0xa0);
      local_4ec = *(undefined8 *)(lVar15 + 0x98);
      uStack_4d4 = *(undefined8 *)(lVar15 + 0xb0);
      local_4dc = *(undefined8 *)(lVar15 + 0xa8);
      local_4ac = *(undefined8 *)(lVar15 + 0xd4);
      uStack_4b4 = *(undefined8 *)(lVar15 + 0xcc);
      ItemPrototype::ItemPrototype((ItemPrototype *)&local_2e8);
      uVar9 = (**(code **)(*(long *)pCVar10 + 0x18))
                        (pCVar10,*(undefined4 *)(*(long *)(this + 0x18) + 0xb8),&local_2e8);
      uVar1 = 0;
      if (7 < (uint)local_2e0) {
        uVar1 = uVar9;
      }
      lVar15 = *(long *)(this + 0x18);
      uVar13 = *(undefined4 *)(lVar15 + 0xb8);
      if ((uVar1 & 1) == 0) {
        puVar5 = &local_4cc;
        local_4cc = CONCAT44(local_4cc._4_4_,uVar13);
        uVar13 = *(undefined4 *)(lVar15 + 0xc0);
      }
      else {
        puVar5 = &uStack_4c4;
      }
      *(undefined4 *)((long)puVar5 + 4) = uVar13;
      local_4f0 = *(undefined4 *)(lVar15 + 0x13c);
      uStack_4c4 = CONCAT44(uStack_4c4._4_4_,*(undefined4 *)(lVar15 + 200));
      uVar3 = *(undefined8 *)(lVar15 + 0x90);
      Var4 = *(unkbyte9 *)(lVar15 + 0x88);
      uVar13 = (undefined4)uVar3;
      auVar17._4_4_ = uVar13;
      auVar17._0_4_ = uVar13;
      auVar17._8_4_ = uVar13;
      auVar17._12_4_ = uVar13;
      auVar18[9] = (char)((ulong)uVar3 >> 8);
      auVar18._0_9_ = *(unkbyte9 *)(lVar15 + 0x88);
      auVar18[10] = (char)((ulong)uVar3 >> 0x10);
      auVar18[0xb] = (char)((ulong)uVar3 >> 0x18);
      auVar18[0xc] = (char)((ulong)uVar3 >> 0x20);
      auVar18[0xd] = (char)((ulong)uVar3 >> 0x28);
      auVar18[0xe] = (char)((ulong)uVar3 >> 0x30);
      auVar18[0xf] = (char)((ulong)uVar3 >> 0x38);
      auVar18 = NEON_ext(auVar18,auVar17,0xc,1);
      uStack_4f8 = CONCAT17(auVar18[7],
                            CONCAT16(auVar18[6],
                                     CONCAT15(auVar18[5],
                                              CONCAT14(auVar18[4],(int)((unkuint9)Var4 >> 0x20)))));
      local_500 = CONCAT17(auVar18[3],
                           CONCAT16(auVar18[2],CONCAT15(auVar18[1],CONCAT14(auVar18[0],(int)Var4))))
      ;
      local_4bc = *(undefined8 *)(lVar15 + 0x6c);
      this[0x11c] = (Player)0x1;
      uVar13 = 3;
      if (*(long *)(this + 8) != *(long *)(*(long *)PTR_s_instance_100f7dbe0 + 0x88)) {
        uVar13 = 0;
      }
      CAvatarModel::GenerateApperance(param_1,&local_500,uVar16,param_2,uVar13,param_3,"idle");
      local_50c = (float)NEON_ucvtf(local_32c);
      local_50c = local_50c / 100.0;
      fStack_508 = local_50c;
      local_504 = local_50c;
      Model::SetScale(param_1,(vector3d *)&local_50c);
      if (local_b8 != (void *)0x0) {
        local_b0 = local_b8;
        operator_delete(local_b8);
      }
      if (local_b9 < '\0') {
        operator_delete(local_d0);
      }
      if (local_e1 < '\0') {
        operator_delete(local_f8);
      }
      if (local_121 < '\0') {
        operator_delete(local_138);
      }
      if (local_149 < '\0') {
        operator_delete(local_160);
      }
    }
    ZoneMgr::SetHeroEnvColor(*(ZoneMgr **)PTR_s_instance_100f7dbc0);
  }
  this[0xa0] = (Player)0x0;
  *(undefined4 *)(this + 0xa4) = 0;
  Unit::GetWeaponNodeWhenFold((Unit *)this);
  if (param_1 == *(Model **)(this + 0x80)) {
    AnimationManager::ReloadWeaponState(*(AnimationManager **)(this + 0x4a0));
    if (*(Model **)(this + 0x80) != (Model *)0x0) {
      Model::MarkAnimUpperEnd(*(Model **)(this + 0x80),true);
    }
    iVar7 = StateManager::GetState(*(StateManager **)(this + 0x498),1);
    if ((iVar7 != 8) &&
       (iVar7 = StateManager::GetState(*(StateManager **)(this + 0x498),1), iVar7 != 0x10)) {
      StateManager::SetStateAnimNeedUpdate(*(StateManager **)(this + 0x498),1);
    }
  }
  plVar12 = *(long **)(this + 0x678);
  if (plVar12 != (long *)0x0) {
    (**(code **)(*plVar12 + 0x10))(plVar12,0);
    if (*(long **)(this + 0x678) != (long *)0x0) {
      (**(code **)(**(long **)(this + 0x678) + 8))();
      *(undefined8 *)(this + 0x678) = 0;
    }
  }
  if ((param_4) && (uVar14 = (**(code **)(*(long *)this + 0x240))(this), (uVar14 & 1) == 0)) {
    Unit::RefreshNamePlateOffset((Unit *)this);
  }
  if (this[0x94] == (Player)0x1) {
    if (*(long *)(this + 0x88) == 0) {
      (**(code **)(*(long *)this + 0xb0))(this,0);
    }
    else if (*(Model **)(this + 0x80) == param_1) {
      Unit::ReloadUnitMount((Unit *)this);
    }
  }
  iVar7 = Unit::IsPlayerHide((Unit *)this);
  if ((iVar7 != 0) && (uVar14 = Model::IsVisible(param_1), (uVar14 & 1) == 0)) {
    CAvatarModel::DestroyExModels((CAvatarModel *)param_1);
  }
  FUN_100092214(aCStack_498);
  if (local_2f1 < '\0') {
    operator_delete(local_308);
  }
  if (local_309 < '\0') {
    operator_delete(local_320);
  }
LAB_100131aa8:
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_78) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}




// ==== LoadSpellProto @ 100114d84 ====

/* Hero::LoadSpellProto(unsigned int) */

void __thiscall Hero::LoadSpellProto(Hero *this,uint param_1)

{
  uint uVar1;
  SpellPrototype SVar2;
  undefined *puVar3;
  int iVar4;
  CTableCache *pCVar5;
  CTableCache *pCVar6;
  SpellCreation *this_00;
  SpellPrototype *this_01;
  SpellCreation *pSVar7;
  long *plVar8;
  long *plVar9;
  long *plVar10;
  long *plVar11;
  long *plVar12;
  uint *puVar13;
  
  puVar3 = PTR_s_instance_100f7da60;
  pCVar5 = DatabaseMgr::GetTable<SpellPrototype>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
  pCVar6 = DatabaseMgr::GetTable<SpellCreation>(*(DatabaseMgr **)puVar3);
  this_00 = operator_new(0x150);
  if (param_1 == 0) {
    SpellPrototype::SpellPrototype((SpellPrototype *)this_00);
    pSVar7 = operator_new(0x144);
    SpellCreation::SpellCreation(pSVar7);
    this_01 = (SpellPrototype *)this_00;
    this_00 = pSVar7;
    for (puVar13 = *(uint **)(this + 0x87a0); puVar13 != *(uint **)(this + 0x87a8);
        puVar13 = puVar13 + 1) {
      iVar4 = (**(code **)(*(long *)pCVar5 + 0x18))(pCVar5,*puVar13,this_01);
      if (iVar4 != 0) {
        uVar1 = *puVar13;
        for (plVar10 = *(long **)(*(long *)(this + 0x87b8) + 8); plVar10 != (long *)0x0;
            plVar10 = (long *)*plVar10) {
          while (*(uint *)(plVar10 + 4) <= uVar1) {
            if (uVar1 <= *(uint *)(plVar10 + 4)) {
              if (plVar10 == (long *)(*(long *)(this + 0x87b8) + 8)) goto LAB_100114ef8;
              goto LAB_100114e88;
            }
            plVar10 = (long *)plVar10[1];
            if (plVar10 == (long *)0x0) goto LAB_100114ef8;
          }
        }
LAB_100114ef8:
        if ((*(int *)(this_01 + 0x68) != 0) &&
           (iVar4 = (**(code **)(*(long *)pCVar6 + 0x18))(pCVar6,*(undefined4 *)this_01,this_00),
           iVar4 != 0)) {
          *(SpellCreation **)(this_01 + 0x110) = this_00;
          this_00 = operator_new(0x144);
          SpellCreation::SpellCreation(this_00);
        }
        plVar11 = *(long **)(this + 0x87b8);
        plVar9 = (long *)plVar11[1];
        plVar10 = plVar11 + 1;
        while (plVar12 = plVar10, plVar9 != (long *)0x0) {
          while (plVar8 = plVar9, *(uint *)(plVar8 + 4) <= uVar1) {
            if (uVar1 <= *(uint *)(plVar8 + 4)) goto LAB_100114e74;
            plVar9 = (long *)plVar8[1];
            if ((long *)plVar8[1] == (long *)0x0) {
              plVar10 = plVar8 + 1;
              plVar12 = plVar8;
              goto LAB_100114f78;
            }
          }
          plVar10 = plVar8;
          plVar9 = (long *)*plVar8;
        }
LAB_100114f78:
        plVar8 = operator_new(0x30);
        *(uint *)(plVar8 + 4) = uVar1;
        plVar8[5] = 0;
        *plVar8 = 0;
        plVar8[1] = 0;
        plVar8[2] = (long)plVar12;
        *plVar10 = (long)plVar8;
        if (*(long *)*plVar11 != 0) {
          *plVar11 = *(long *)*plVar11;
        }
        FUN_10000b484(plVar11[1],plVar8);
        plVar11[2] = plVar11[2] + 1;
LAB_100114e74:
        plVar8[5] = (long)this_01;
        this_01 = operator_new(0x150);
        SpellPrototype::SpellPrototype(this_01);
      }
LAB_100114e88:
    }
    if ((char)this_01[0x57] < '\0') {
      operator_delete(*(void **)(this_01 + 0x40));
      SVar2 = this_01[0x27];
    }
    else {
      SVar2 = this_01[0x27];
    }
    if ((char)SVar2 < '\0') {
      operator_delete(*(void **)(this_01 + 0x10));
    }
    operator_delete(this_01);
  }
  else {
    SpellPrototype::SpellPrototype((SpellPrototype *)this_00);
    iVar4 = (**(code **)(*(long *)pCVar5 + 0x18))(pCVar5,param_1,this_00);
    if (iVar4 != 0) {
      for (plVar10 = *(long **)(*(long *)(this + 0x87b8) + 8); plVar10 != (long *)0x0;
          plVar10 = (long *)*plVar10) {
        while (*(uint *)(plVar10 + 4) <= param_1) {
          if (param_1 <= *(uint *)(plVar10 + 4)) {
            if (plVar10 == (long *)(*(long *)(this + 0x87b8) + 8)) goto LAB_100115024;
            goto LAB_100114ff0;
          }
          plVar10 = (long *)plVar10[1];
          if (plVar10 == (long *)0x0) goto LAB_100115024;
        }
      }
LAB_100115024:
      if (*(int *)(this_00 + 0x68) != 0) {
        pSVar7 = operator_new(0x144);
        SpellCreation::SpellCreation(pSVar7);
        iVar4 = (**(code **)(*(long *)pCVar6 + 0x18))(pCVar6,*(undefined4 *)this_00,pSVar7);
        if (iVar4 == 0) {
          operator_delete(pSVar7);
        }
        else {
          *(SpellCreation **)(this_00 + 0x110) = pSVar7;
        }
      }
      plVar11 = *(long **)(this + 0x87b8);
      plVar9 = (long *)plVar11[1];
      plVar10 = plVar11 + 1;
      do {
        plVar12 = plVar10;
        if (plVar9 == (long *)0x0) {
LAB_1001150cc:
          plVar8 = operator_new(0x30);
          *(uint *)(plVar8 + 4) = param_1;
          plVar8[5] = 0;
          *plVar8 = 0;
          plVar8[1] = 0;
          plVar8[2] = (long)plVar10;
          *plVar12 = (long)plVar8;
          if (*(long *)*plVar11 != 0) {
            *plVar11 = *(long *)*plVar11;
          }
          FUN_10000b484(plVar11[1],plVar8);
          plVar11[2] = plVar11[2] + 1;
LAB_100115118:
          plVar8[5] = (long)this_00;
          return;
        }
        while (plVar8 = plVar9, plVar10 = plVar8, *(uint *)(plVar8 + 4) <= param_1) {
          if (param_1 <= *(uint *)(plVar8 + 4)) goto LAB_100115118;
          plVar9 = (long *)plVar8[1];
          if ((long *)plVar8[1] == (long *)0x0) {
            plVar12 = plVar8 + 1;
            goto LAB_1001150cc;
          }
        }
        plVar9 = (long *)*plVar8;
      } while( true );
    }
LAB_100114ff0:
    if ((char)*(SpellPrototype *)(this_00 + 0x57) < '\0') {
      operator_delete(*(void **)(this_00 + 0x40));
      SVar2 = *(SpellPrototype *)(this_00 + 0x27);
    }
    else {
      SVar2 = *(SpellPrototype *)(this_00 + 0x27);
    }
    if ((char)SVar2 < '\0') {
      operator_delete(*(void **)(this_00 + 0x10));
    }
  }
  operator_delete(this_00);
  return;
}



// ==== onClicked @ 1002ba3a4 ====

/* DlgShortcutBar::onClicked(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void __thiscall
DlgShortcutBar::onClicked
          (DlgShortcutBar *this,char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  uint uVar1;
  undefined *puVar2;
  int iVar3;
  ulong uVar4;
  RenderFX *this_00;
  character *pcVar5;
  undefined8 uVar6;
  undefined8 *puVar7;
  long lVar8;
  ulong uVar9;
  float fVar10;
  
  puVar2 = PTR_s_instance_100f7db78;
  if (param_2 == (character *)0x0) {
LAB_1002ba414:
    if (param_2 == (character *)0x0) goto LAB_1002ba45c;
  }
  else {
    lVar8 = *(long *)(*(long *)PTR_s_instance_100f7db78 + 0x240);
    if (lVar8 == 0) goto LAB_1002ba414;
    if (param_2 == *(character **)(lVar8 + 0x408)) {
      return;
    }
    if (param_2 == *(character **)(lVar8 + 0x410)) {
      return;
    }
    lVar8 = *(long *)(*(long *)PTR_s_instance_100f7db78 + 0x2a0);
    if (lVar8 != 0) {
      if (param_2 == *(character **)(lVar8 + 0x508)) {
        return;
      }
      if (param_2 == *(character **)(lVar8 + 0x510)) {
        return;
      }
    }
  }
  uVar9 = 0;
  uVar1 = (int)((ulong)(*(long *)(this + 0x660) - (long)*(undefined8 **)(this + 0x658)) >> 3) *
          -0x45d1745d;
  puVar7 = *(undefined8 **)(this + 0x658);
  do {
    if ((uVar1 & ((int)uVar1 >> 0x1f ^ 0xffffffffU)) == uVar9) break;
    if ((character *)*puVar7 == param_2) goto LAB_1002ba4a8;
    uVar9 = uVar9 + 1;
    puVar7 = puVar7 + 0xb;
  } while (uVar9 != 0x24);
LAB_1002ba45c:
  if (this[0x5f0] == (DlgShortcutBar)0x1) {
    iVar3 = _IsShortcutPageGestureTarget(this,param_2,param_4);
    if (iVar3 == 0) {
      uVar9 = 0xffffffff;
    }
    else {
      uVar9 = _FindShortcutSlotByCursor(this,param_4);
    }
  }
  else {
    uVar9 = 0xffffffff;
  }
LAB_1002ba4a8:
  if (this[0x646] == (DlgShortcutBar)0x1) {
    if ((((-1 < (int)uVar9) || (param_2 == *(character **)(this + 0x4f8))) ||
        (param_2 == *(character **)(this + 0x500))) || (param_2 == *(character **)(this + 0x4f0))) {
      this[0x646] = (DlgShortcutBar)0x0;
      return;
    }
    uVar4 = _IsCursorInShortcutPanel(this,param_4);
    this[0x646] = (DlgShortcutBar)0x0;
    if ((uVar4 & 1) != 0) {
      return;
    }
  }
  this_00 = *(RenderFX **)(*(long *)puVar2 + 0x28);
  if (this[0x5f0] == (DlgShortcutBar)0x1) {
    pcVar5 = (character *)RenderFX::Find(this_00,"btnClose",*(character **)(this + 8));
    *(character **)(this + 0x270) = pcVar5;
  }
  else {
    uVar6 = RenderFX::Find(this_00,"btnOpen",*(character **)(this + 8));
    *(undefined8 *)(this + 0x278) = uVar6;
    pcVar5 = *(character **)(this + 0x270);
  }
  if (pcVar5 == param_2) {
    CloseShortcutBar(this);
    iVar3 = TeachMgr::IsNeedCheckTutorial();
  }
  else {
    if ((*(character **)(this + 0x278) != param_2) || (((byte)this[0x5db] & 1) != 0)) {
      lVar8 = 0;
      uVar4 = 0;
      while (((uVar4 == 0x24 || ((uVar9 & 0xffffffff) != uVar4)) &&
             (*(character **)(*(long *)(this + 0x658) + lVar8) != param_2))) {
        uVar4 = uVar4 + 1;
        lVar8 = lVar8 + 0x58;
        if (uVar4 == 0x25) {
          return;
        }
      }
      _ActivateShortcutSlot(this,(int)uVar4);
      return;
    }
    UpdateItem(this);
    BaseMenu::CloseDialog((BaseMenu *)(*(long *)puVar2 + 8),7);
    lVar8 = *(long *)(this + 0x4f0);
    *(undefined1 *)(lVar8 + 0x103) = 1;
    iVar3 = *(int *)(this + 0x638);
    *(uint *)(this + 0x638) = (uint)(0 < iVar3);
    fVar10 = 1.0;
    if (iVar3 < 1) {
      fVar10 = 0.0;
    }
    FUN_1002b87a4(*(float *)(this + 0x63c) - fVar10 * *(float *)(this + 0x640),lVar8,"_y");
    if (*(long *)(this + 0x298) != 0) {
      *(undefined1 *)(*(long *)(this + 0x298) + 0x103) = 0;
      *(undefined8 *)(this + 0x298) = 0;
    }
    fVar10 = *(float *)(this + 0x5e8);
    *(float *)(this + 0x5ec) = fVar10 + fVar10;
    *(float *)(this + 0x5e4) = fVar10;
    *(undefined4 *)(this + 0x5e0) = 0;
    *(undefined2 *)(this + 0x5db) = 0x101;
    this[0x5f0] = (DlgShortcutBar)0x1;
    *(undefined1 *)(*(long *)(this + 0x278) + 0x103) = 0;
    if (*(long *)(this + 0x4f8) != 0) {
      *(undefined1 *)(*(long *)(this + 0x4f8) + 0x103) = 1;
    }
    if (*(long *)(this + 0x500) != 0) {
      *(undefined1 *)(*(long *)(this + 0x500) + 0x103) = 1;
    }
    _ChangeViewStatus(this,true);
    iVar3 = TeachMgr::IsNeedCheckTutorial();
  }
  if (iVar3 == 0) {
    return;
  }
  TeachMgr::IsTipOver(*(TeachMgr **)PTR_s_instance_100f7dbd8,0xe,0);
  return;
}



// ==== CanAttack @ 10014ebec ====

/* Unit::CanAttack(Unit*) */

undefined8 __thiscall Unit::CanAttack(Unit *this,Unit *param_1)

{
  undefined8 uVar1;
  ulong uVar2;
  
  if (((param_1 == (Unit *)0x0) || (((**(uint **)(param_1 + 0x18) ^ 0xffffffff) & 0x12) == 0)) ||
     ((uVar2 = (**(code **)(*(long *)this + 0x140))(), (uVar2 & 1) == 0 &&
      (*(int *)(param_1 + 0x3b8) == *(int *)(this + 0x3b8))))) {
    uVar1 = 0;
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}



// ==== IsHostile @ 10014eb4c ====

/* Unit::IsHostile(Unit*) */

undefined8 __thiscall Unit::IsHostile(Unit *this,Unit *param_1)

{
  int iVar1;
  
  if (((param_1 != (Unit *)0x0) && (((**(uint **)(param_1 + 0x18) ^ 0xffffffff) & 0x12) != 0)) &&
     ((*(int *)(this + 0x3b8) != 2 ||
      (iVar1 = (**(code **)(*(long *)this + 0x270))(this), iVar1 != 0)))) {
    iVar1 = *(int *)(param_1 + 0x3b8);
    if (iVar1 == 2) {
      iVar1 = (**(code **)(*(long *)param_1 + 0x270))(param_1,this);
      if (iVar1 == 0) {
        return 0;
      }
      iVar1 = *(int *)(param_1 + 0x3b8);
    }
    if (iVar1 != *(int *)(this + 0x3b8)) {
      return 1;
    }
  }
  return 0;
}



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



// ==== HandleObjectRemove @ 100024400 ====

/* CGameSession::HandleObjectRemove(INetPacket&) */

void __thiscall CGameSession::HandleObjectRemove(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  undefined *puVar2;
  ulonglong uVar3;
  uint uVar4;
  
  uVar1 = *(long *)(param_1 + 0x18) + 8;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    uVar3 = *(ulonglong *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
    puVar2 = PTR_s_instance_100f7daa0;
    uVar4 = (uint)(uVar3 >> 0x20);
    if (((uVar4 ^ 0xffffffff) & 10) == 0) {
      ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,uVar3);
      ObjectServer::DeleteCreature(*(ObjectServer **)puVar2,uVar3);
      return;
    }
    if (((uVar4 ^ 0xffffffff) & 0x12) == 0) {
      ObjectServer::DeleteStaticObject(*(ObjectServer **)PTR_s_instance_100f7daa0,uVar3);
      return;
    }
    if (uVar4 == 0x802) {
      ObjectServer::DeleteEtherealObject(*(ObjectServer **)PTR_s_instance_100f7daa0,uVar3);
      return;
    }
    if (uVar4 == 4) {
      ItemStorage::RemoveItemByGuid(*(ItemStorage **)(*(long *)(this + 0x5c0) + 0x8900),uVar3);
      DlgItem::s_lockedDestoryingItem = 0xffffffffffffffff;
                    /* WARNING: Could not recover jumptable at 0x0001000244e4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (**(code **)(**(long **)(this + 0x5c0) + 0x3b8))();
      return;
    }
  }
  return;
}



// ==== HandleSpellLearn @ 10006d5e8 ====

/* CGameSession::HandleSpellLearn(INetPacket&) */

void __thiscall CGameSession::HandleSpellLearn(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  long lVar2;
  uint uVar3;
  
  uVar1 = *(long *)(param_1 + 0x18) + 4;
  if (*(ulong *)(param_1 + 0x28) < uVar1) {
    uVar3 = 0;
  }
  else {
    uVar3 = *(uint *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  Hero::LoadSpellProto(*(Hero **)(this + 0x5c0),uVar3);
  Hero::AddSpell(*(Hero **)(this + 0x5c0),uVar3);
  Hero::ReplaceLowLevelSpell(*(Hero **)(this + 0x5c0),uVar3);
  lVar2 = Hero::GetSpellProto(*(Hero **)(this + 0x5c0),uVar3);
  if ((lVar2 != 0) && (*(int *)(lVar2 + 4) == 0x66)) {
    TeachMgr::CheckHint(*(TeachMgr **)PTR_s_instance_100f7dbd8,0x2a,(LocatableObject *)0x0);
    return;
  }
  return;
}



// ==== SetTarget @ 1000f9ba0 ====

/* SpellCastTarget::SetTarget(unsigned long long) */

void __thiscall SpellCastTarget::SetTarget(SpellCastTarget *this,ulonglong param_1)

{
  *(ulonglong *)this = param_1;
  *(uint *)(this + 8) = *(uint *)(this + 8) | 1;
  return;
}




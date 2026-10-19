// ==== onClicked @ 1001dfb74 ====

/* WARNING: Type propagation algorithm not settling */
/* ProductsGroup::onClicked(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void __thiscall
ProductsGroup::onClicked
          (ProductsGroup *this,char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  uint uVar1;
  char cVar2;
  undefined *puVar3;
  bool bVar4;
  bool bVar5;
  bool bVar6;
  bool bVar7;
  int iVar8;
  int iVar9;
  undefined4 uVar10;
  long lVar11;
  char *pcVar12;
  ulong uVar13;
  void *pvVar14;
  Hero *this_00;
  undefined4 *puVar15;
  CTableCache *pCVar16;
  void *pvVar17;
  long lVar18;
  long lVar19;
  long lVar20;
  int iVar21;
  int iVar22;
  long *plVar23;
  uint uVar24;
  uint *puVar25;
  character *pcVar26;
  DlgBase *this_01;
  float fVar27;
  float fVar28;
  float fVar29;
  float fVar30;
  float fVar31;
  float local_3e8 [64];
  float local_2e8 [98];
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
  float local_78;
  float local_74;
  
  if (3.0 < ABS(*(float *)(this + 0x1e4) - *(float *)(this + 0x1e8))) {
    return;
  }
  if (((*(character **)(this + 0x98) != (character *)0x0) &&
      (iVar8 = IsCharacterOrDescendant(param_2,*(character **)(this + 0x98)),
      puVar3 = PTR_s_instance_100f7dbe0, iVar8 != 0)) && (*(long *)(this + 0xf8) != 0)) {
    lVar11 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    lVar11 = *(long *)(lVar11 + 0x8900);
    if ((lVar11 != 0) && (*(uint *)(lVar11 + 0xef8) != 0)) {
      lVar18 = 0;
      do {
        if ((lVar18 == 0xde0) || (*(long *)(lVar11 + 0x118 + lVar18) == 0)) {
          lVar11 = *(long *)(this + 0xf0);
          iVar8 = *(int *)(lVar11 + 0x10);
          if (iVar8 < 0) {
            return;
          }
          cVar2 = *(char *)(lVar11 + 8);
          lVar18 = 0x30;
          if (cVar2 == '\0') {
            lVar18 = 0x60;
          }
          uVar24 = *(uint *)(lVar11 + 0xc);
          if (uVar24 == 0) {
            lVar18 = 0x18;
            if (cVar2 == '\0') {
              lVar18 = 0x48;
            }
            lVar19 = *(long *)(lVar11 + lVar18);
            iVar9 = (int)((ulong)(((long *)(lVar11 + lVar18))[1] - lVar19) >> 3);
            if (iVar9 <= iVar8) {
              return;
            }
            iVar21 = 0;
          }
          else {
            if ((int)uVar24 < 1) {
              return;
            }
            lVar19 = *(long *)(lVar11 + lVar18);
            if ((int)((ulong)(((long *)(lVar11 + lVar18))[1] - lVar19) >> 3) < (int)uVar24) {
              return;
            }
            lVar19 = lVar19 + (ulong)uVar24 * 8;
            if (*(int *)(lVar19 + -4) <= iVar8) {
              return;
            }
            iVar21 = *(int *)(lVar19 + -8);
            if (iVar21 < 0) {
              return;
            }
            lVar18 = 0x18;
            if (cVar2 == '\0') {
              lVar18 = 0x48;
            }
            lVar19 = *(long *)(lVar11 + lVar18);
            iVar9 = (int)((ulong)(((long *)(lVar11 + lVar18))[1] - lVar19) >> 3);
          }
          if (iVar9 <= iVar21 + iVar8) {
            return;
          }
          puVar25 = *(uint **)(lVar19 + (ulong)(uint)(iVar21 + iVar8) * 8);
          if (puVar25 == (uint *)0x0) {
            return;
          }
          if (puVar25[3] == 0) {
            return;
          }
          this_00 = (Hero *)ObjectMgr::GetHero(*(ObjectMgr **)puVar3);
          if (this_00 == (Hero *)0x0) {
            return;
          }
          if (*(uint *)(this + 0x1ec) != 0) {
            CSoundUtility::StopSoundByKey(*(uint *)(this + 0x1ec),0);
            *(undefined4 *)(this + 0x1ec) = 0;
          }
          uVar10 = CSoundUtility::PlaySoundItem(0x351,(vector3d *)0x0,0,true,1.0);
          *(undefined4 *)(this + 0x1ec) = uVar10;
          if ((_bAutoRun != 1) ||
             ((*(int *)(this_00 + 0x7f1c) == -1 &&
              (Hero::StopAutoAction(this_00), (_bAutoRun & 1) == 0)))) {
            Hero::CastSpell(this_00,*puVar25,0);
            Hero::GetSpellProto(this_00,*puVar25);
            plVar23 = *(long **)(this + 0xf8);
            puVar15 = (undefined4 *)Hero::GetSpellProto(this_00,*puVar25);
            uVar24 = puVar25[2];
            *(undefined4 *)(plVar23 + 0x50) = 0;
            *(undefined4 *)((long)plVar23 + 0x27c) = puVar15[0x1b];
            *(undefined4 *)(plVar23 + 0x4f) = *puVar15;
            *(uint *)((long)plVar23 + 0x284) = uVar24;
            (**(code **)(*plVar23 + 0x88))(plVar23,1,1);
          }
          _b_isDoingBusinessSkill = 1;
          return;
        }
        lVar18 = lVar18 + 8;
      } while ((ulong)*(uint *)(lVar11 + 0xef8) * 8 - lVar18 != 0);
    }
    ObjectMgr::GetHero(*(ObjectMgr **)puVar3);
    pcVar12 = (char *)CStringManager::GetString(0x205f);
    Hero::ReportError(pcVar12,0);
    return;
  }
  if (param_2 == *(character **)(this + 0x28)) {
    lVar11 = *(long *)(this + 0xf0);
    iVar8 = *(int *)(lVar11 + 0x10);
    if (iVar8 < 0) {
      return;
    }
    cVar2 = *(char *)(lVar11 + 8);
    lVar18 = 0x30;
    if (cVar2 == '\0') {
      lVar18 = 0x60;
    }
    uVar24 = *(uint *)(lVar11 + 0xc);
    if (uVar24 == 0) {
      lVar18 = 0x18;
      if (cVar2 == '\0') {
        lVar18 = 0x48;
      }
      lVar19 = *(long *)(lVar11 + lVar18);
      iVar9 = (int)((ulong)(((long *)(lVar11 + lVar18))[1] - lVar19) >> 3);
      if (iVar9 <= iVar8) {
        return;
      }
      iVar21 = 0;
    }
    else {
      if ((int)uVar24 < 1) {
        return;
      }
      lVar19 = *(long *)(lVar11 + lVar18);
      if ((int)((ulong)(((long *)(lVar11 + lVar18))[1] - lVar19) >> 3) < (int)uVar24) {
        return;
      }
      lVar19 = lVar19 + (ulong)uVar24 * 8;
      if (*(int *)(lVar19 + -4) <= iVar8) {
        return;
      }
      iVar21 = *(int *)(lVar19 + -8);
      if (iVar21 < 0) {
        return;
      }
      lVar18 = 0x18;
      if (cVar2 == '\0') {
        lVar18 = 0x48;
      }
      lVar19 = *(long *)(lVar11 + lVar18);
      iVar9 = (int)((ulong)(((long *)(lVar11 + lVar18))[1] - lVar19) >> 3);
    }
    if (iVar9 <= iVar21 + iVar8) {
      return;
    }
    lVar11 = *(long *)(lVar19 + (ulong)(uint)(iVar21 + iVar8) * 8);
    if (lVar11 == 0) {
      return;
    }
    ItemPrototype::ItemPrototype((ItemPrototype *)local_2e8);
    pCVar16 = DatabaseMgr::GetTable<ItemPrototype>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
    iVar8 = (**(code **)(*(long *)pCVar16 + 0x18))(pCVar16,*(undefined4 *)(lVar11 + 8),local_2e8);
    if (iVar8 != 0) {
      Item::Item((Item *)local_3e8);
      Item::LoadFromItemProto((Item *)local_3e8,(ItemPrototype *)local_2e8);
      DlgItemInfo::SetItemInfoAndShow
                (*(DlgItemInfo **)(*(long *)PTR_s_instance_100f7db78 + 800),(Item *)local_3e8,
                 (int)*(float *)param_4,(int)*(float *)(param_4 + 4),false,ShowDest,
                 *(void **)(this + 0x30),HideDest,*(void **)(this + 0x30));
LAB_1001e00f0:
      Item::~Item((Item *)local_3e8);
    }
LAB_1001e00f8:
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
    if (-1 < local_149) {
      return;
    }
    operator_delete(local_160);
    return;
  }
  if (((((*(char *)(*(long *)(this + 8) + 0x103) == '\x01') &&
        (*(character **)(this + 0x80) != (character *)0x0)) &&
       (iVar8 = DisplayLayout::GetCharacterStageBounds
                          (*(character **)(this + 0x80),local_2e8,local_3e8,&local_74,&local_78),
       iVar8 != 0)) &&
      ((local_2e8[0] <= *(float *)param_4 && (*(float *)param_4 <= local_2e8[0] + local_74)))) &&
     ((local_3e8[0] <= *(float *)(param_4 + 4) &&
      ((*(float *)(param_4 + 4) <= local_3e8[0] + local_78 &&
       (lVar11 = *(long *)(this + 0x118), 0 < (int)((ulong)(*(long *)(this + 0x120) - lVar11) >> 3))
       ))))) {
    lVar18 = 0;
    iVar8 = -1;
    do {
      pcVar26 = *(character **)(lVar11 + lVar18 * 8);
      if (((pcVar26 != (character *)0x0) && (pcVar26[0x103] == (character)0x1)) &&
         ((uVar13 = IsCharacterOrDescendant(param_2,pcVar26), (uVar13 & 1) != 0 ||
          ((((iVar9 = DisplayLayout::GetCharacterStageBounds
                                (pcVar26,local_2e8,local_3e8,&local_74,&local_78), iVar9 != 0 &&
             (local_2e8[0] <= *(float *)param_4)) && (*(float *)param_4 <= local_2e8[0] + local_74))
           && ((local_3e8[0] <= *(float *)(param_4 + 4) &&
               (*(float *)(param_4 + 4) <= local_3e8[0] + local_78)))))))) {
        lVar11 = *(long *)(this + 0xf0);
        iVar9 = *(int *)(lVar11 + 0x10);
        if (iVar9 < 0) {
          return;
        }
        cVar2 = *(char *)(lVar11 + 8);
        lVar19 = 0x30;
        if (cVar2 == '\0') {
          lVar19 = 0x60;
        }
        uVar24 = *(uint *)(lVar11 + 0xc);
        if (uVar24 == 0) {
          lVar19 = 0x18;
          if (cVar2 == '\0') {
            lVar19 = 0x48;
          }
          lVar20 = *(long *)(lVar11 + lVar19);
          iVar21 = (int)((ulong)(((long *)(lVar11 + lVar19))[1] - lVar20) >> 3);
          if (iVar21 <= iVar9) {
            return;
          }
          iVar22 = 0;
        }
        else {
          if ((int)uVar24 < 1) {
            return;
          }
          lVar20 = *(long *)(lVar11 + lVar19);
          if ((int)((ulong)(((long *)(lVar11 + lVar19))[1] - lVar20) >> 3) < (int)uVar24) {
            return;
          }
          lVar20 = lVar20 + (ulong)uVar24 * 8;
          if (*(int *)(lVar20 + -4) <= iVar9) {
            return;
          }
          iVar22 = *(int *)(lVar20 + -8);
          if (iVar22 < 0) {
            return;
          }
          lVar19 = 0x18;
          if (cVar2 == '\0') {
            lVar19 = 0x48;
          }
          lVar20 = *(long *)(lVar11 + lVar19);
          iVar21 = (int)((ulong)(((long *)(lVar11 + lVar19))[1] - lVar20) >> 3);
        }
        if (iVar21 <= iVar22 + iVar9) {
          return;
        }
        lVar11 = *(long *)(lVar20 + (ulong)(uint)(iVar22 + iVar9) * 8);
        if (lVar11 == 0) {
          return;
        }
        uVar24 = *(int *)(this + 0x188) + iVar8;
        if ((int)uVar24 < 0) {
          return;
        }
        if ((int)((ulong)(*(long *)(lVar11 + 0x18) - *(long *)(lVar11 + 0x10)) >> 2) * -0x55555555
            <= (int)uVar24) {
          return;
        }
        uVar10 = *(undefined4 *)(*(long *)(lVar11 + 0x10) + (ulong)uVar24 * 0xc);
        ItemPrototype::ItemPrototype((ItemPrototype *)local_2e8);
        pCVar16 = DatabaseMgr::GetTable<ItemPrototype>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
        iVar8 = (**(code **)(*(long *)pCVar16 + 0x18))(pCVar16,uVar10,local_2e8);
        if (iVar8 == 0) goto LAB_1001e00f8;
        Item::Item((Item *)local_3e8);
        Item::LoadFromItemProto((Item *)local_3e8,(ItemPrototype *)local_2e8);
        puVar3 = PTR_s_instance_100f7db78;
        pvVar17 = (void *)RenderFX::Find(*(RenderFX **)(*(long *)PTR_s_instance_100f7db78 + 0x28),
                                         "hot",*(character **)(*(long *)(this + 0x118) + lVar18 * 8)
                                        );
        DlgItemInfo::SetItemInfoAndShow
                  (*(DlgItemInfo **)(*(long *)puVar3 + 800),(Item *)local_3e8,(int)*(float *)param_4
                   ,(int)*(float *)(param_4 + 4),false,ShowDest,pvVar17,HideDest,pvVar17);
        goto LAB_1001e00f0;
      }
      lVar18 = lVar18 + 1;
      lVar11 = *(long *)(this + 0x118);
      iVar8 = iVar8 + 1;
    } while (lVar18 < (int)((ulong)(*(long *)(this + 0x120) - lVar11) >> 3));
  }
  pcVar26 = *(character **)(this + 0x78);
  lVar11 = gameswf::character::get_world_matrix(pcVar26);
  fVar30 = *(float *)(lVar11 + 8) / 20.0;
  fVar27 = (float)(**(code **)(*(long *)pcVar26 + 600))(pcVar26);
  lVar11 = gameswf::character::get_world_matrix(pcVar26);
  fVar31 = *(float *)(lVar11 + 0x14);
  fVar28 = (float)(**(code **)(*(long *)pcVar26 + 0x250))(pcVar26);
  if (*(float *)param_4 < fVar30) {
    return;
  }
  fVar31 = fVar31 / 20.0;
  fVar28 = fVar31 + fVar28 / 20.0;
  fVar29 = *(float *)(param_4 + 4);
  bVar4 = true;
  if ((*(float *)param_4 <= fVar30 + fVar27 / 20.0) && (bVar4 = false, !NAN(fVar29) && !NAN(fVar31))
     ) {
    bVar4 = fVar29 < fVar31;
  }
  bVar5 = false;
  bVar6 = false;
  bVar7 = false;
  if (!bVar4) {
    bVar5 = false;
    bVar6 = false;
    bVar7 = true;
    if (!NAN(fVar29) && !NAN(fVar28)) {
      bVar5 = fVar29 < fVar28;
      bVar6 = fVar29 == fVar28;
      bVar7 = false;
    }
  }
  if (!bVar6 && bVar5 == bVar7) {
    return;
  }
  pvVar17 = *(void **)(this + 0x100);
  uVar13 = *(long *)(this + 0x108) - (long)pvVar17;
  if (uVar13 == 0) {
    return;
  }
  if ((long)uVar13 < 0) {
                    /* WARNING: Subroutine does not return */
    FUN_10000b98c();
  }
  pvVar14 = operator_new(uVar13);
  _memcpy(pvVar14,pvVar17,uVar13);
  lVar11 = 0;
  while (*(character **)((long)pvVar14 + lVar11 * 8) != param_2) {
    lVar11 = lVar11 + 1;
    uVar13 = uVar13 - 8;
    if (uVar13 == 0) {
      operator_delete(pvVar14);
      return;
    }
  }
  operator_delete(pvVar14);
  uVar24 = (uint)lVar11;
  if (6 < uVar24) {
    return;
  }
  SfxUI::Play2DSfx(0x32,0,0);
  *(uint *)(*(long *)(this + 0xf0) + 0x10) = *(int *)(this + 0x150) + uVar24 + -1;
  _updateNeedsScroNum(this);
  uVar1 = *(uint *)(this + 0x1c8);
  this_01 = *(DlgBase **)(*(long *)PTR_s_instance_100f7db78 + 0x3a8);
  DlgBase::ClearControllerItems(this_01);
  if (uVar1 == uVar24) {
    (**(code **)(*(long *)this_01 + 0x140))(this_01);
    lVar11 = *(long *)(this_01 + 0x1c0) - *(long *)(this_01 + 0x1b8);
    if (lVar11 != 0) {
      lVar18 = 0;
      do {
        if (param_2 == *(character **)(*(long *)(this_01 + 0x1b8) + lVar18 * 8)) {
          *(int *)(this_01 + 0x120) = (int)lVar18;
          break;
        }
        lVar18 = lVar18 + 1;
      } while (lVar11 >> 3 != lVar18);
    }
    goto LAB_1001e0408;
  }
  *(undefined4 *)(this_01 + 0x120) = 0;
  DlgBase::PushControllerItem(this_01,*(character **)(*(long *)(this + 0x100) + lVar11 * 8),false,1)
  ;
  DlgBase::PushControllerItem(this_01,*(character **)(this + 0x28),false,1);
  DlgBase::PushControllerItem(this_01,*(character **)(this + 0x20),false,1);
  iVar8 = BusinessSkillData::getDataNum(*(BusinessSkillData **)(this + 0xf0),false);
  if (iVar8 < 3) {
    if (iVar8 != 1) {
      if (iVar8 != 2) goto LAB_1001e0408;
      goto LAB_1001e0388;
    }
    pcVar26 = *(character **)(*(long *)(this + 0x118) + 8);
  }
  else {
    if (iVar8 != 3) {
      if (iVar8 != 4) goto LAB_1001e0408;
      DlgBase::PushControllerItem(this_01,*(character **)(*(long *)(this + 0x118) + 8),false,1);
    }
    DlgBase::PushControllerItem(this_01,*(character **)(*(long *)(this + 0x118) + 8),false,1);
LAB_1001e0388:
    DlgBase::PushControllerItem(this_01,*(character **)(*(long *)(this + 0x118) + 8),false,1);
    pcVar26 = *(character **)(*(long *)(this + 0x118) + 0x10);
  }
  DlgBase::PushControllerItem(this_01,pcVar26,false,1);
LAB_1001e0408:
  _startAnim(this,uVar24);
  *(undefined4 *)(this + 0x188) = 0;
  *(undefined4 *)(this + 0x16c) = 0;
  this[0x179] = (ProductsGroup)0x1;
  return;
}

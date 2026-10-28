// ==== onClicked @ 100262c14 ====

/* DlgPersonalLoot::onClicked(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void __thiscall
DlgPersonalLoot::onClicked
          (DlgPersonalLoot *this,char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  DlgPersonalLoot *pDVar1;
  int iVar2;
  character *pcVar3;
  long *plVar4;
  matrix *pmVar5;
  ulong uVar6;
  undefined8 *puVar7;
  character *this_00;
  int *piVar8;
  DlgBase *pDVar9;
  DlgItemInfo *pDVar10;
  long lVar11;
  long lVar12;
  long lVar13;
  undefined8 in_stack_fffffffffffffe70;
  char *pcVar14;
  void *local_148 [2];
  char local_131;
  void *local_130;
  undefined8 uStack_128;
  long local_120;
  void *local_110;
  undefined8 uStack_108;
  long local_100;
  undefined8 local_f0;
  long lStack_e8;
  long local_e0;
  undefined8 local_d0;
  long lStack_c8;
  long local_c0;
  long local_68;
  
  local_68 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (((byte)this[0xc21] & 1) != 0) goto LAB_100262c4c;
  if (*(character **)(this + 8) == (character *)0x0) {
    pcVar3 = (character *)0x0;
  }
  else {
    pcVar3 = (character *)
             RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),"btnClose",
                            *(character **)(this + 8));
  }
  iVar2 = IsCharacterOrDescendant(param_2,pcVar3);
  if (iVar2 != 0) {
    if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
                    /* WARNING: Could not recover jumptable at 0x000100262d04. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (**(code **)(*(long *)this + 200))(this);
      return;
    }
    goto LAB_100263550;
  }
  if (*(character **)(this + 8) == (character *)0x0) {
    pcVar3 = (character *)0x0;
  }
  else {
    pcVar3 = (character *)
             RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),"btnlist",
                            *(character **)(this + 8));
  }
  iVar2 = IsCharacterOrDescendant(param_2,pcVar3);
  if (iVar2 == 0) {
    if (*(character **)(this + 8) == (character *)0x0) {
      pcVar3 = (character *)0x0;
    }
    else {
      pcVar3 = (character *)
               RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),"groupwinlist.btnreroll"
                              ,*(character **)(this + 8));
    }
    iVar2 = IsCharacterOrDescendant(param_2,pcVar3);
    if (iVar2 == 0) {
      if (this[0x368] == (DlgPersonalLoot)0x1) {
        if (*(character **)(this + 8) == (character *)0x0) {
          pcVar3 = (character *)0x0;
        }
        else {
          pcVar3 = (character *)
                   RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),
                                  "groupwinlist.mvpbar",*(character **)(this + 8));
        }
        iVar2 = IsCharacterOrDescendant(param_2,pcVar3);
        if (iVar2 != 0) {
          CloseItemDetails(this);
          if (this[0x369] == (DlgPersonalLoot)0x1) {
            if ((*(character **)(this + 8) != (character *)0x0) &&
               (plVar4 = (long *)RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),
                                                "groupwinlist.mvpbar.btnNeedIcon",
                                                *(character **)(this + 8)), plVar4 != (long *)0x0))
            {
              (**(code **)(*plVar4 + 0x260))(plVar4,&local_d0);
              pcVar3 = (character *)FUN_1001fb4e4(plVar4);
              pmVar5 = (matrix *)gameswf::character::get_world_matrix(pcVar3);
              gameswf::matrix::transform(pmVar5,(rect *)&local_d0);
              pDVar10 = *(DlgItemInfo **)(*(long *)PTR_s_instance_100f7db78 + 800);
              if (pDVar10 != (DlgItemInfo *)0x0) {
                DlgBase::RegisterDependence((DlgBase *)this,(DlgBase *)pDVar10);
                this[0x256] = (DlgPersonalLoot)0x1;
                DlgItemInfo::SetItemInfoAndShow
                          (pDVar10,(Item *)(this + 0x268),
                           (int)((((float)local_d0 + local_d0._4_4_) * 0.5) / 20.0),
                           (int)((float)lStack_c8 / 20.0),false,(_func_void_void_ptr *)0x0,
                           (void *)0x0,(_func_void_void_ptr *)0x0,(void *)0x0);
              }
            }
          }
          else {
            FUN_10005e524(&local_130,this + 0x398,"\n");
            pDVar1 = *(DlgPersonalLoot **)(this + 0x3b0);
            if (-1 < (char)this[0x3c7]) {
              pDVar1 = this + 0x3b0;
            }
            puVar7 = (undefined8 *)std::string::append((char *)&local_130,(ulong)pDVar1);
            uStack_108 = puVar7[1];
            local_110 = (void *)*puVar7;
            local_100 = puVar7[2];
            puVar7[1] = 0;
            puVar7[2] = 0;
            *puVar7 = 0;
            puVar7 = (undefined8 *)std::string::append((char *)&local_110);
            lStack_e8 = puVar7[1];
            local_f0 = (undefined8 *)*puVar7;
            local_e0 = puVar7[2];
            puVar7[1] = 0;
            puVar7[2] = 0;
            *puVar7 = 0;
            pDVar1 = *(DlgPersonalLoot **)(this + 0x3c8);
            if (-1 < (char)this[0x3df]) {
              pDVar1 = this + 0x3c8;
            }
            plVar4 = (long *)std::string::append((char *)&local_f0,(ulong)pDVar1);
            lStack_c8 = plVar4[1];
            local_d0 = (undefined8 *)*plVar4;
            local_c0 = plVar4[2];
            plVar4[1] = 0;
            plVar4[2] = 0;
            *plVar4 = 0;
            if (local_e0 < 0) {
              operator_delete(local_f0);
            }
            if (local_100 < 0) {
              operator_delete(local_110);
            }
            if (local_120 < 0) {
              operator_delete(local_130);
            }
            if (*(long *)(*(long *)PTR_s_instance_100f7db78 + 0x3d0) != 0) {
              puVar7 = local_d0;
              if (-1 < local_c0) {
                puVar7 = &local_d0;
              }
              DlgMsgBox::ShowMsg(*(long *)(*(long *)PTR_s_instance_100f7db78 + 0x3d0),puVar7,0,10,0,
                                 0xc,0,0,CONCAT62((uint6)((ulong)in_stack_fffffffffffffe70 >> 0x10)
                                                  & 0xffffffffff00,1),"","",0,0x10,DAT_100fe92f0,
                                 DAT_100fe92f0,0);
            }
            if (local_c0 < 0) {
              operator_delete(local_d0);
            }
          }
          goto LAB_100262c4c;
        }
      }
      if (*(character **)(this + 8) == (character *)0x0) {
        pcVar3 = (character *)0x0;
      }
      else {
        pcVar3 = (character *)
                 RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),
                                "groupwinlist.btnclaim",*(character **)(this + 8));
      }
      uVar6 = IsCharacterOrDescendant(param_2,pcVar3);
      if ((uVar6 & 1) == 0) {
        if (0 < *(int *)(this + 0xc30)) {
          lVar12 = 0;
          lVar13 = 0x8f8;
          lVar11 = 0x3f8;
          do {
            pcVar14 = "groupwinlist";
            _sprintf((char *)&local_d0,"%s.bar%02d");
            if (*(character **)(this + 8) == (character *)0x0) {
              pcVar3 = (character *)0x0;
            }
            else {
              pcVar3 = (character *)
                       RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),
                                      (char *)&local_d0,*(character **)(this + 8));
            }
            iVar2 = IsCharacterOrDescendant(param_2,pcVar3);
            if (iVar2 != 0) {
              iVar2 = InListViewport(this,*(float *)param_4,*(float *)(param_4 + 4));
              if (iVar2 != 0) {
                if (this[lVar13 + 5] == (DlgPersonalLoot)0x1) {
                  if ((((byte)this[0xc20] & 1) == 0) && (((byte)this[0xc34] & 1) == 0)) {
                    CloseItemDetails(this);
                    PersonalLoot::Claim();
                  }
                }
                else if (this[lVar13] == (DlgPersonalLoot)0x1) {
                  (**(code **)(*(long *)pcVar3 + 0x260))(pcVar3,&local_f0);
                  this_00 = *(character **)(pcVar3 + 0x78);
                  if ((this_00 != (character *)0x0) &&
                     (piVar8 = *(int **)(pcVar3 + 0x70), (*(byte *)(piVar8 + 1) & 1) == 0)) {
                    iVar2 = *piVar8;
                    *piVar8 = iVar2 + -1;
                    if (iVar2 + -1 == 0) {
                      gameswf::free_internal(piVar8,0);
                    }
                    this_00 = (character *)0x0;
                    *(undefined8 *)(pcVar3 + 0x70) = 0;
                    *(undefined8 *)(pcVar3 + 0x78) = 0;
                  }
                  pmVar5 = (matrix *)gameswf::character::get_world_matrix(this_00);
                  gameswf::matrix::transform(pmVar5,(rect *)&local_f0);
                  pDVar10 = *(DlgItemInfo **)(*(long *)PTR_s_instance_100f7db78 + 800);
                  if (pDVar10 != (DlgItemInfo *)0x0) {
                    DlgBase::RegisterDependence((DlgBase *)this,(DlgBase *)pDVar10);
                    this[0x256] = (DlgPersonalLoot)0x1;
                    DlgItemInfo::SetItemInfoAndShow
                              (pDVar10,(Item *)(this + lVar11),
                               (int)((((float)local_f0 + local_f0._4_4_) * 0.5) / 20.0),
                               (int)((float)lStack_e8 / 20.0),false,(_func_void_void_ptr *)0x0,
                               (void *)0x0,(_func_void_void_ptr *)0x0,(void *)0x0);
                  }
                }
                else {
                  if (this[0xc20] == (DlgPersonalLoot)0x1) {
                    FUN_10005e524(local_148,this + lVar12 + 0x990,"\n");
                    pDVar1 = *(DlgPersonalLoot **)(this + lVar12 + 0x9a8);
                    if (-1 < (char)this[lVar12 + 0x9bf]) {
                      pDVar1 = this + lVar12 + 0x9a8;
                    }
                    puVar7 = (undefined8 *)std::string::append((char *)local_148,(ulong)pDVar1);
                    uStack_128 = puVar7[1];
                    local_130 = (void *)*puVar7;
                    local_120 = puVar7[2];
                    puVar7[1] = 0;
                    puVar7[2] = 0;
                    *puVar7 = 0;
                    puVar7 = (undefined8 *)std::string::append((char *)&local_130);
                    uStack_108 = puVar7[1];
                    local_110 = (void *)*puVar7;
                    local_100 = puVar7[2];
                    puVar7[1] = 0;
                    puVar7[2] = 0;
                    *puVar7 = 0;
                    pDVar1 = *(DlgPersonalLoot **)(this + lVar12 + 0x9c0);
                    if (-1 < (char)this[lVar12 + 0x9d7]) {
                      pDVar1 = this + lVar12 + 0x9c0;
                    }
                    plVar4 = (long *)std::string::append((char *)&local_110,(ulong)pDVar1);
                    lStack_e8 = plVar4[1];
                    local_f0 = (undefined8 *)*plVar4;
                    local_e0 = plVar4[2];
                    plVar4[1] = 0;
                    plVar4[2] = 0;
                    *plVar4 = 0;
                    if (local_100 < 0) {
                      operator_delete(local_110);
                    }
                    if (local_120 < 0) {
                      operator_delete(local_130);
                    }
                    if (local_131 < '\0') {
                      operator_delete(local_148[0]);
                    }
                  }
                  else {
                    FUN_10001e3dc(&local_f0,"Item data is not available in this client.");
                  }
                  if (*(long *)(*(long *)PTR_s_instance_100f7db78 + 0x3d0) != 0) {
                    puVar7 = local_f0;
                    if (-1 < local_e0) {
                      puVar7 = &local_f0;
                    }
                    DlgMsgBox::ShowMsg(*(long *)(*(long *)PTR_s_instance_100f7db78 + 0x3d0),puVar7,0
                                       ,10,0,0xc,0,0,
                                       CONCAT62((uint6)((ulong)pcVar14 >> 0x10) & 0xffffffffff00,1),
                                       "","",0,0x10,DAT_100fe92f0,DAT_100fe92f0,0);
                  }
                  if (local_e0 < 0) {
                    operator_delete(local_f0);
                  }
                }
              }
              break;
            }
            lVar13 = lVar13 + 1;
            lVar11 = lVar11 + 0x100;
            lVar12 = lVar12 + 0x70;
          } while ((int)lVar13 + -0x8f8 < *(int *)(this + 0xc30));
        }
      }
      else {
        if (this[0xc20] == (DlgPersonalLoot)0x1) {
          CloseItemDetails(this);
          this[0xc20] = (DlgPersonalLoot)0x0;
          *(undefined4 *)(this + 0xbb4) = 0;
          *(undefined4 *)(this + 0xc24) = 0;
          goto LAB_100262fe0;
        }
        if (((byte)this[0xc34] & 1) == 0) {
          CloseItemDetails(this);
          if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
            PersonalLoot::Claim();
            return;
          }
          goto LAB_100263550;
        }
      }
    }
    else if ((((byte)this[0xc20] & 1) == 0) && (((byte)this[0xc34] & 1) == 0)) {
      CloseItemDetails(this);
      iVar2 = PersonalLoot::Reroll();
      if ((iVar2 == 0) && (*(long *)(*(long *)PTR_s_instance_100f7db78 + 0x3d0) != 0)) {
        pcVar14 = s__100c9c2c2;
        if (CStringManager::m_nLanguage != 8) {
          pcVar14 = "Reroll is not available on this server yet.";
        }
        DlgMsgBox::ShowMsg(*(long *)(*(long *)PTR_s_instance_100f7db78 + 0x3d0),pcVar14,0,10,0,0xc,0
                           ,0,CONCAT62((uint6)((ulong)in_stack_fffffffffffffe70 >> 0x10) &
                                       0xffffffffff00,1),"","",0,0x10,DAT_100fe92f0,DAT_100fe92f0,0)
        ;
      }
    }
  }
  else if ((((byte)this[0xc34] & 1) == 0) && (((byte)this[0xc20] & 1) == 0)) {
    if (this[0x256] == (DlgPersonalLoot)0x1) {
      this[0x256] = (DlgPersonalLoot)0x0;
      pDVar9 = *(DlgBase **)(*(long *)(this + 0x60) + 0x318);
      if (pDVar9 != (DlgBase *)0x0) {
        DlgBase::RemoveDependence((DlgBase *)this,pDVar9);
        DlgItemInfo::HideInfo(SUB81(pDVar9,0),true);
      }
    }
    this[0xc20] = (DlgPersonalLoot)0x1;
    *(undefined4 *)(this + 0xbb4) = 0;
    *(undefined4 *)(this + 0xc24) = 0;
    PersonalLoot::RequestCatalog();
LAB_100262fe0:
    if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
      Refresh(this,false);
      return;
    }
    goto LAB_100263550;
  }
LAB_100262c4c:
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
    return;
  }
LAB_100263550:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

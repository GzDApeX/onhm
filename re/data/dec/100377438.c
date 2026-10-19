// ==== onClicked @ 100377438 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CPageAuction::onClicked(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void __thiscall
CPageAuction::onClicked
          (CPageAuction *this,char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  undefined *puVar6;
  int iVar7;
  undefined8 uVar8;
  undefined8 *puVar9;
  undefined4 uVar10;
  character *pcVar11;
  long lVar12;
  DlgMsgInput *pDVar13;
  long lVar14;
  float fVar15;
  float fVar16;
  int local_70;
  int local_6c;
  bag_ItemData abStack_68 [24];
  
  if (param_2 == (character *)0x0) {
    return;
  }
  uVar8 = BagTab::OnClick(*(BagTab **)(this + 0x8a8),param_2);
  if (-1 < (int)uVar8) {
    SetTagType(this,uVar8);
  }
  iVar7 = ScrollCycle::IsIdelState(*(ScrollCycle **)(this + 0x228));
  if (iVar7 == 0) {
    return;
  }
  FUN_1003779cc(this + 0x5b0,param_1,param_2,(Cursor *)(ulong)(uint)param_3,param_4);
  pcVar11 = *(character **)(this + 0x2c8);
  if (pcVar11 != param_2) {
    *(undefined1 *)(*(long *)(this + 0x818) + 0x103) = 0;
  }
  if (*(character **)(this + 0x2a8) == param_2) {
    pDVar13 = *(DlgMsgInput **)(*(long *)PTR_s_instance_100f7db78 + 0x430);
    if (pDVar13 == (DlgMsgInput *)0x0) goto LAB_100377658;
    puVar9 = operator_new(0x28);
    *puVar9 = &PTR_FUN_100e908c8;
    puVar9[1] = MessageInputCallback;
    puVar9[2] = 0;
    puVar9[3] = this;
    uVar10 = 1;
LAB_10037759c:
    *(undefined4 *)(puVar9 + 4) = uVar10;
    iVar7 = 0x35e;
  }
  else {
    if (*(character **)(this + 0x2b0) == param_2) {
      pDVar13 = *(DlgMsgInput **)(*(long *)PTR_s_instance_100f7db78 + 0x430);
      if (pDVar13 == (DlgMsgInput *)0x0) goto LAB_100377658;
      puVar9 = operator_new(0x28);
      *puVar9 = &PTR_FUN_100e908c8;
      puVar9[1] = MessageInputCallback;
      puVar9[2] = 0;
      puVar9[3] = this;
      uVar10 = 2;
      goto LAB_10037759c;
    }
    if (*(character **)(this + 0x2b8) == param_2) {
      pDVar13 = *(DlgMsgInput **)(*(long *)PTR_s_instance_100f7db78 + 0x430);
      if (pDVar13 == (DlgMsgInput *)0x0) goto LAB_100377658;
      puVar9 = operator_new(0x28);
      *puVar9 = &PTR_FUN_100e908c8;
      puVar9[1] = MessageInputCallback;
      puVar9[2] = 0;
      puVar9[3] = this;
      uVar10 = 3;
    }
    else {
      if (*(character **)(this + 0x2c0) != param_2) {
        if (pcVar11 != param_2) {
          if ((*(character **)(this + 0x2e8) == (character *)0x0) ||
             (iVar7 = IsCharacterOrDescendant(param_2,*(character **)(this + 0x2e8)), iVar7 == 0)) {
            if ((*(character **)(this + 0x350) == (character *)0x0) ||
               (iVar7 = IsCharacterOrDescendant(param_2,*(character **)(this + 0x350)), iVar7 == 0))
            {
              BaseBag::onBagClicked
                        (*(char **)(this + 0x3c0),(character *)param_1,(int)param_2,
                         (Cursor *)(ulong)(uint)param_3);
              if (local_70 == 2) {
                lVar14 = *(long *)(*(long *)(*(long *)(this + 0x3c0) + 0x2f0) +
                                   (long)local_6c * 0x78 + 0x28);
                lVar12 = *(long *)(this + 0x3a8);
                if (lVar14 == lVar12) {
                  *(undefined1 *)(lVar12 + 0x103) = 0;
                  *(undefined8 *)(this + 0x3a8) = 0;
                  DlgGoodsDesc::_Close
                            (SUB81(*(undefined8 *)(*(long *)PTR_s_instance_100f7db78 + 0x398),0));
                  return;
                }
                if (lVar12 != 0) {
                  *(undefined1 *)(lVar12 + 0x103) = 0;
                }
                *(undefined1 *)(lVar14 + 0x103) = 1;
                *(long *)(this + 0x3a8) = lVar14;
                ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
                lVar14 = bag_ItemData::GetItem(abStack_68);
                if (lVar14 == 0) {
                  return;
                }
                lVar12 = gameswf::character::get_world_matrix
                                   (*(character **)
                                     (*(long *)(*(long *)(this + 0x3c0) + 0x2f0) +
                                      (long)local_6c * 0x78 + 0x18));
                fVar15 = *(float *)(lVar12 + 8);
                lVar12 = gameswf::character::get_world_matrix
                                   (*(character **)
                                     (*(long *)(*(long *)(this + 0x3c0) + 0x2f0) +
                                      (long)local_6c * 0x78 + 0x18));
                puVar6 = PTR_s_instance_100f7db78;
                fVar16 = *(float *)(lVar12 + 0x14);
                FUN_1001eb960(*(long *)(*(long *)PTR_s_instance_100f7db78 + 0x398) + 600,this + 600)
                ;
                FUN_1001eb9c0(*(long *)(*(long *)puVar6 + 0x398) + 600,this + 600);
                DlgGoodsDesc::SetItem
                          (*(DlgGoodsDesc **)(*(long *)puVar6 + 0x398),lVar14,
                           (int)(fVar15 / 20.0 + 25.0),(int)(fVar16 / 20.0 + 25.0),7,0);
              }
              else if (local_70 == 1) {
                if (*(long *)(this + 0x3a8) == 0) {
                  return;
                }
                *(undefined1 *)(*(long *)(this + 0x3a8) + 0x103) = 0;
                *(undefined8 *)(this + 0x3a8) = 0;
                return;
              }
            }
            else if (*(int *)(this + 0x588) != 0) {
              uVar3 = *(uint *)(this + 0x58c);
              uVar4 = *(int *)(this + 0x590) * 10000 + *(int *)(this + 0x594) * 100;
              if (uVar3 < 2) {
                uVar3 = 1;
              }
              if (uVar4 == 0) {
                lVar14 = *(long *)(*(long *)PTR_s_instance_100f7db78 + 0x3d0);
                if (lVar14 == 0) {
                  return;
                }
                puVar9 = operator_new(0x28);
                *puVar9 = &PTR_FUN_100e908c8;
                puVar9[1] = MessageBoxCallback;
                puVar9[2] = 0;
                puVar9[3] = this;
                *(undefined4 *)(puVar9 + 4) = 0;
                uVar8 = CStringManager::GetString(0x51f);
              }
              else {
                uVar5 = *(int *)(this + 0x598) * 10000 + *(int *)(this + 0x59c) * 100;
                if (uVar4 <= uVar5 - 1) {
                  uVar1 = 0x15180;
                  if (*(int *)(this + 0x5a0) != 1) {
                    uVar1 = 0x2a300;
                  }
                  uVar2 = 0xa8c0;
                  if (*(int *)(this + 0x5a0) != 0) {
                    uVar2 = uVar1;
                  }
                  CGameSession::SendAddNewAuction
                            (*(CGameSession **)PTR_s_instance_100f7da70,*(ulonglong *)(this + 0x490)
                             ,uVar3,uVar4,uVar5,uVar2,*(uint *)(this + 0x5a4),
                             *(uint *)(this + 0x5a8));
                  goto LAB_100377658;
                }
                lVar14 = *(long *)(*(long *)PTR_s_instance_100f7db78 + 0x3d0);
                if (lVar14 == 0) {
                  return;
                }
                puVar9 = operator_new(0x28);
                *puVar9 = &PTR_FUN_100e908c8;
                puVar9[1] = MessageBoxCallback;
                puVar9[2] = 0;
                puVar9[3] = this;
                *(undefined4 *)(puVar9 + 4) = 1;
                uVar8 = CStringManager::GetString(0x520);
              }
              DlgMsgBox::ShowMsg(lVar14,uVar8,puVar9,10,2,1,0,0,1,"","",0,0x10,DAT_100ff0680,
                                 DAT_100ff0680,0);
              return;
            }
          }
          else {
            ResetAuction(this);
          }
        }
        goto LAB_100377658;
      }
      pDVar13 = *(DlgMsgInput **)(*(long *)PTR_s_instance_100f7db78 + 0x430);
      if (pDVar13 == (DlgMsgInput *)0x0) goto LAB_100377658;
      puVar9 = operator_new(0x28);
      *puVar9 = &PTR_FUN_100e908c8;
      puVar9[1] = MessageInputCallback;
      puVar9[2] = 0;
      puVar9[3] = this;
      uVar10 = 4;
    }
    *(undefined4 *)(puVar9 + 4) = uVar10;
    iVar7 = 0x35f;
  }
  uVar8 = CStringManager::GetString(iVar7);
  DlgMsgInput::StartInput(pDVar13,uVar8,ram0x000100ff0688,puVar9,100,1);
LAB_100377658:
  if (*(int *)(this + 0x884) == 2) {
    *(undefined4 *)(this + 0x884) = 3;
  }
  return;
}

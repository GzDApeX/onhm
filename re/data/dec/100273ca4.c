// ==== onClicked @ 100273ca4 ====

/* WARNING: Removing unreachable block (ram,0x000100274184) */
/* WARNING: Type propagation algorithm not settling */
/* DlgMailWrite::onClicked(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void DlgMailWrite::onClicked(char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  ulong uVar1;
  uint uVar2;
  undefined *puVar3;
  ulong uVar4;
  long *plVar5;
  char *pcVar6;
  size_t sVar7;
  undefined8 uVar8;
  undefined8 *******pppppppuVar9;
  character *pcVar10;
  int iVar11;
  uint uVar12;
  int iVar13;
  uint uVar14;
  long lVar15;
  int iVar16;
  uint uVar17;
  int iVar18;
  string *psVar19;
  DlgMailAttach *this;
  undefined4 in_stack_ffffffffffffff10;
  byte bVar20;
  uint in_stack_ffffffffffffff30;
  int in_stack_ffffffffffffff38;
  int in_stack_ffffffffffffff40;
  undefined8 *******local_a8;
  size_t sStack_a0;
  undefined8 local_98;
  undefined8 *******local_90;
  size_t sStack_88;
  undefined8 local_80;
  undefined8 *******local_78;
  size_t sStack_70;
  undefined8 local_68;
  
  puVar3 = PTR_s_instance_100f7db78;
  bVar20 = (byte)((uint)in_stack_ffffffffffffff10 >> 0x18);
  pcVar10 = (character *)(ulong)(uint)param_3;
  psVar19 = *(string **)(*(long *)PTR_s_instance_100f7db88 + 400);
  this = *(DlgMailAttach **)(*(long *)PTR_s_instance_100f7db78 + 0x4d8);
  uVar4 = Guild_UI::gud_TextEditButtonGroup::OnClick
                    ((gud_TextEditButtonGroup *)(param_1 + 0x398),pcVar10);
  if (*(character **)(param_1 + 0x3d8) == pcVar10) {
    if ((param_1[0x458] & 1U) == 0) {
      uVar4 = Guild_UI::gud_TextEditButtonGroup::OnClick
                        ((gud_TextEditButtonGroup *)(param_1 + 0x398),
                         *(character **)(param_1 + 0x360));
    }
    else {
      param_1[0x458] = '\0';
    }
  }
  if ((uVar4 & 1) == 0) {
    Guild_UI::gud_TextEditButtonGroup::InactiveAllButton
              ((gud_TextEditButtonGroup *)(param_1 + 0x398));
  }
  if (pcVar10 == *(character **)(param_1 + 600)) {
                    /* WARNING: Could not recover jumptable at 0x000100273dec. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(*(long *)param_1 + 0x88))(param_1,0,1);
    return;
  }
  if (pcVar10 == *(character **)(param_1 + 0x3e0)) {
    lVar15 = ButtonUnitGroup::GetButton
                       ((ButtonUnitGroup *)(param_1 + 0x440),*(character **)(param_1 + 0x3e0));
    if ((*(long *)(lVar15 + 0x88) == 0) || ((*(byte *)(*(long *)(lVar15 + 0x88) + 0x103) & 1) == 0))
    {
      (**(code **)(**(long **)(*(long *)puVar3 + 0x4e0) + 0x88))
                (*(long **)(*(long *)puVar3 + 0x4e0),1,1);
      DlgBase::RegisterDependence((DlgBase *)param_1,*(DlgBase **)(*(long *)puVar3 + 0x4e0));
      goto LAB_100273ea4;
    }
  }
  if (pcVar10 == *(character **)(param_1 + 1000)) {
    lVar15 = ButtonUnitGroup::GetButton
                       ((ButtonUnitGroup *)(param_1 + 0x440),*(character **)(param_1 + 1000));
    if ((*(long *)(lVar15 + 0x88) == 0) || ((*(byte *)(*(long *)(lVar15 + 0x88) + 0x103) & 1) == 0))
    {
      (**(code **)(*(long *)this + 0x88))(this,1,1);
      DlgMailAttach::SetOwner(this,(DlgBase *)param_1);
      (**(code **)(**(long **)(*(long *)puVar3 + 0x4d0) + 0x88))
                (*(long **)(*(long *)puVar3 + 0x4d0),1,1);
LAB_100273ea4:
      ButtonUnitGroup::onPressed((ButtonUnitGroup *)(param_1 + 0x440),pcVar10);
      return;
    }
  }
  if (pcVar10 != *(character **)(param_1 + 0x3f0)) {
    return;
  }
  uVar2 = *(uint *)(*(long *)(*(long *)puVar3 + 0x4e0) + 0x368);
  DlgMailAttach::GetAttachCount(this);
  plVar5 = (long *)DlgMailAttach::GetAttachMents(this);
  pcVar6 = (char *)Guild_UI::gud_TextEditButton::GetText((gud_TextEditButton *)(param_1 + 0x260));
  if (*pcVar6 == '\0') {
    lVar15 = *(long *)(*(long *)(param_1 + 0x60) + 0x3c8);
    if (lVar15 == 0) {
      return;
    }
    uVar8 = CStringManager::GetString(0x208c);
    DlgMsgBox::ShowMsg(lVar15,uVar8,0,10,2,1,0,0,CONCAT22((short)(((uint)bVar20 << 0x18) >> 0x10),1)
                       ,"","",0,0x10,DAT_100fe9e50,DAT_100fe9e50,0);
    return;
  }
  pcVar6 = (char *)Guild_UI::gud_TextEditButton::GetText((gud_TextEditButton *)(param_1 + 0x260));
  sVar7 = _strlen(pcVar6);
  if (0x7ffffffffffffff6 < sVar7) {
                    /* WARNING: Subroutine does not return */
    FUN_100009bf0();
  }
  if (sVar7 < 0x17) {
    local_68 = CONCAT17((char)sVar7,(undefined7)local_68);
    pppppppuVar9 = &local_78;
  }
  else {
    uVar4 = (sVar7 & 0x7ffffffffffffff8) + 8;
    uVar1 = 0x19;
    if (uVar4 != 0x18) {
      uVar1 = uVar4;
    }
    pppppppuVar9 = operator_new(uVar1);
    local_68 = uVar1 | 0x8000000000000000;
    local_78 = pppppppuVar9;
    sStack_70 = sVar7;
  }
  _memmove(pppppppuVar9,pcVar6,sVar7);
  *(undefined1 *)((long)pppppppuVar9 + sVar7) = 0;
  pcVar6 = (char *)Guild_UI::gud_TextEditButton::GetText((gud_TextEditButton *)(param_1 + 0x2c8));
  sVar7 = _strlen(pcVar6);
  if (sVar7 < 0x7ffffffffffffff7) {
    if (sVar7 < 0x17) {
      local_80 = CONCAT17((char)sVar7,(undefined7)local_80);
      pppppppuVar9 = &local_90;
    }
    else {
      uVar4 = (sVar7 & 0x7ffffffffffffff8) + 8;
      uVar1 = 0x19;
      if (uVar4 != 0x18) {
        uVar1 = uVar4;
      }
      pppppppuVar9 = operator_new(uVar1);
      local_80 = uVar1 | 0x8000000000000000;
      local_90 = pppppppuVar9;
      sStack_88 = sVar7;
    }
    _memmove(pppppppuVar9,pcVar6,sVar7);
    *(undefined1 *)((long)pppppppuVar9 + sVar7) = 0;
    pcVar6 = (char *)Guild_UI::gud_TextEditButton::GetText((gud_TextEditButton *)(param_1 + 0x330));
    sVar7 = _strlen(pcVar6);
    if (sVar7 < 0x7ffffffffffffff7) {
      if (sVar7 < 0x17) {
        local_98 = CONCAT17((char)sVar7,(undefined7)local_98);
        pppppppuVar9 = &local_a8;
      }
      else {
        uVar4 = (sVar7 & 0x7ffffffffffffff8) + 8;
        uVar1 = 0x19;
        if (uVar4 != 0x18) {
          uVar1 = uVar4;
        }
        pppppppuVar9 = operator_new(uVar1);
        local_98 = uVar1 | 0x8000000000000000;
        local_a8 = pppppppuVar9;
        sStack_a0 = sVar7;
      }
      _memmove(pppppppuVar9,pcVar6,sVar7);
      *(undefined1 *)((long)pppppppuVar9 + sVar7) = 0;
      if (*plVar5 == 0) {
        iVar11 = 0;
        uVar12 = 0xffffffff;
        lVar15 = plVar5[2];
      }
      else {
        iVar11 = *(int *)(*plVar5 + 8);
        uVar12 = *(uint *)(plVar5 + 1);
        lVar15 = plVar5[2];
      }
      if (lVar15 == 0) {
        iVar13 = 0;
        uVar14 = 0xffffffff;
        lVar15 = plVar5[4];
      }
      else {
        iVar13 = *(int *)(lVar15 + 8);
        uVar14 = *(uint *)(plVar5 + 3);
        lVar15 = plVar5[4];
      }
      if (lVar15 == 0) {
        iVar16 = -1;
        lVar15 = plVar5[6];
      }
      else {
        iVar16 = (int)plVar5[5];
        lVar15 = plVar5[6];
      }
      if (lVar15 == 0) {
        uVar17 = 0xffffffff;
        lVar15 = plVar5[8];
      }
      else {
        uVar17 = *(uint *)(plVar5 + 7);
        lVar15 = plVar5[8];
      }
      if (lVar15 == 0) {
        iVar18 = -1;
      }
      else {
        iVar18 = (int)plVar5[9];
      }
      MailSystem::SendWriteMailRequest
                (psVar19,(string *)&local_78,(string *)&local_90,(int)&local_a8,uVar2,iVar11,uVar12,
                 iVar13,uVar14,iVar16,uVar17,iVar18,in_stack_ffffffffffffff30,
                 in_stack_ffffffffffffff38,in_stack_ffffffffffffff40);
      if ((long)local_98 < 0) {
        operator_delete(local_a8);
      }
      if ((long)local_80 < 0) {
        operator_delete(local_90);
      }
      (**(code **)(*(long *)param_1 + 0x88))(param_1,0,1);
      return;
    }
                    /* WARNING: Subroutine does not return */
    FUN_100009bf0();
  }
                    /* WARNING: Subroutine does not return */
  FUN_100009bf0();
}

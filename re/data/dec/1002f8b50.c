// ==== InitPresetPage @ 1002f8b50 ====

/* DlgTalent::InitPresetPage() */

void __thiscall DlgTalent::InitPresetPage(DlgTalent *this)

{
  undefined *puVar1;
  bool bVar2;
  DlgTalent DVar3;
  int iVar4;
  long lVar5;
  long lVar6;
  character *pcVar7;
  undefined8 uVar8;
  long lVar9;
  character *pcVar10;
  bool bVar11;
  long lVar12;
  undefined8 *puVar13;
  DlgTalent *pDVar14;
  DlgTalent *pDVar15;
  long *plVar16;
  DlgTalent *pDVar17;
  undefined8 *local_c0;
  undefined1 local_b8;
  undefined8 **local_a8;
  DlgTalent *local_a0;
  DlgTalent *local_98;
  uint local_90;
  char acStack_88 [32];
  long local_68;
  
  puVar1 = PTR_s_instance_100f7db78;
  local_68 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (*(character **)(this + 8) == (character *)0x0) {
    lVar5 = 0;
    lVar6 = 0;
    *(undefined8 *)(this + 0x2f0) = 0;
  }
  else {
    lVar5 = RenderFX::Find(*(RenderFX **)(*(long *)PTR_s_instance_100f7db78 + 0x28),"btnTab03",
                           *(character **)(this + 8));
    *(long *)(this + 0x2f0) = lVar5;
    if (*(character **)(this + 8) == (character *)0x0) {
      lVar6 = 0;
    }
    else {
      lVar6 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"groupTalentSelect",
                             *(character **)(this + 8));
      lVar5 = *(long *)(this + 0x2f0);
    }
  }
  pDVar14 = this + 0x2f0;
  *(long *)(this + 0x2f8) = lVar6;
  this[0x3d9] = (DlgTalent)(lVar5 != 0 && lVar6 != 0);
  if (lVar6 != 0) {
    *(undefined1 *)(lVar6 + 0x103) = 0;
  }
  if (lVar5 != 0) {
    *(undefined1 *)(lVar5 + 0x103) = 0;
  }
  lVar6 = 0;
  lVar5 = -8;
  pDVar17 = this + 0x310;
  do {
    _sprintf(acStack_88,"slot%02d");
    if (*(character **)(this + 0x2f8) == (character *)0x0) {
      uVar8 = 0;
      *(undefined8 *)pDVar17 = 0;
      pDVar15 = this + 0x310 + lVar6 * 8;
    }
    else {
      pcVar7 = (character *)
               RenderFX::Find(*(RenderFX **)(*(long *)PTR_s_instance_100f7db78 + 0x28),acStack_88,
                              *(character **)(this + 0x2f8));
      *(character **)pDVar17 = pcVar7;
      pDVar15 = pDVar17;
      if (pcVar7 == (character *)0x0) {
        uVar8 = 0;
      }
      else {
        uVar8 = RenderFX::Find(*(RenderFX **)(*(long *)PTR_s_instance_100f7db78 + 0x28),"textName",
                               pcVar7);
      }
    }
    *(undefined8 *)(pDVar17 + 0x40) = uVar8;
    if (*(character **)pDVar15 == (character *)0x0) {
      lVar9 = 0;
    }
    else {
      lVar9 = RenderFX::Find(*(RenderFX **)(*(long *)PTR_s_instance_100f7db78 + 0x28),"selected",
                             *(character **)pDVar15);
    }
    *(long *)(pDVar17 + 0x80) = lVar9;
    lVar12 = *(long *)pDVar15;
    if (this[0x3d9] == (DlgTalent)0x1) {
      if (lVar12 != 0) {
        this[0x3d9] = (DlgTalent)(*(long *)(pDVar17 + 0x40) != 0 && lVar9 != 0);
LAB_1002f8d38:
        *(undefined1 *)(lVar12 + 0x104) = 1;
        goto LAB_1002f8d3c;
      }
      this[0x3d9] = (DlgTalent)0x0;
      plVar16 = *(long **)(pDVar17 + 0x40);
    }
    else {
      this[0x3d9] = (DlgTalent)0x0;
      if (lVar12 != 0) goto LAB_1002f8d38;
LAB_1002f8d3c:
      plVar16 = *(long **)(pDVar17 + 0x40);
    }
    if (plVar16 != (long *)0x0) {
      local_a8 = (undefined8 **)CONCAT62(local_a8._2_6_,1);
      gameswf::tu_string::resize((tu_string *)&local_a8,10);
      pDVar15 = local_98;
      if (local_a8._0_1_ != (tu_string)0xff) {
        pDVar15 = (DlgTalent *)((ulong)&local_a8 | 1);
      }
      *(undefined8 *)pDVar15 = s_selectable_100c9e8dd._0_8_;
      *(undefined4 *)(pDVar15 + 7) = 0x656c62;
      local_90 = local_90 & 0xfe000000 | 0xffffff;
      local_c0 = (undefined8 *)CONCAT62(local_c0._2_6_,0x100);
      local_b8 = 0;
      (**(code **)(*plVar16 + 0x38))(plVar16,&local_a8,&local_c0);
      gameswf::as_value::drop_refs((as_value *)&local_c0);
      if (local_a8._0_1_ == (tu_string)0xff) {
        gameswf::free_internal(local_98,(long)(int)local_a0);
      }
      lVar9 = *(long *)(pDVar17 + 0x80);
    }
    if (lVar9 != 0) {
      *(undefined1 *)(lVar9 + 0x103) = 0;
    }
    pDVar17 = pDVar17 + 8;
    lVar6 = lVar6 + 1;
    bVar2 = lVar5 != -1;
    lVar5 = lVar5 + 1;
  } while (bVar2);
  if ((this[0x3d9] == (DlgTalent)0x1) && (*(character **)(this + 0x2f8) != (character *)0x0)) {
    lVar6 = RenderFX::Find(*(RenderFX **)(*(long *)PTR_s_instance_100f7db78 + 0x28),"textTalentName"
                           ,*(character **)(this + 0x2f8));
    this[0x3d9] = (DlgTalent)(lVar6 != 0);
    if ((lVar6 == 0) || (*(character **)(this + 0x2f8) == (character *)0x0)) goto LAB_1002f8ed8;
    lVar6 = RenderFX::Find(*(RenderFX **)(*(long *)PTR_s_instance_100f7db78 + 0x28),
                           "textTalentEquipName",*(character **)(this + 0x2f8));
    this[0x3d9] = (DlgTalent)(lVar6 != 0);
    plVar16 = (long *)PTR_s_instance_100f7db78;
    if ((lVar6 == 0) || (*(character **)(this + 0x2f8) == (character *)0x0)) goto LAB_1002f8edc;
    lVar6 = RenderFX::Find(*(RenderFX **)(*(long *)PTR_s_instance_100f7db78 + 0x28),
                           "inputTalentName",*(character **)(this + 0x2f8));
    this[0x3d9] = (DlgTalent)(lVar6 != 0);
    plVar16 = (long *)PTR_s_instance_100f7db78;
    if (lVar6 == 0) {
      DVar3 = (DlgTalent)0x0;
    }
    else if (*(character **)(this + 0x2f8) == (character *)0x0) {
      DVar3 = (DlgTalent)0x0;
    }
    else {
      lVar6 = RenderFX::Find(*(RenderFX **)(*(long *)PTR_s_instance_100f7db78 + 0x28),
                             "inputTalentEquipName",*(character **)(this + 0x2f8));
      DVar3 = (DlgTalent)(lVar6 != 0);
      plVar16 = (long *)PTR_s_instance_100f7db78;
    }
  }
  else {
    this[0x3d9] = (DlgTalent)0x0;
LAB_1002f8ed8:
    plVar16 = (long *)PTR_s_instance_100f7db78;
    this[0x3d9] = (DlgTalent)0x0;
LAB_1002f8edc:
    DVar3 = (DlgTalent)0x0;
    this[0x3d9] = (DlgTalent)0x0;
  }
  this[0x3d9] = DVar3;
  if (*(character **)(this + 0x2f8) == (character *)0x0) {
    bVar2 = false;
    pcVar7 = (character *)0x0;
    DVar3 = (DlgTalent)0x0;
  }
  else {
    pcVar7 = (character *)
             RenderFX::Find(*(RenderFX **)(*plVar16 + 0x28),"btnSaveTalent",
                            *(character **)(this + 0x2f8));
    DVar3 = (DlgTalent)0x0;
    bVar2 = pcVar7 != (character *)0x0;
    if ((this[0x3d9] == (DlgTalent)0x1) && (pcVar7 != (character *)0x0)) {
      lVar6 = RenderFX::Find(*(RenderFX **)(*(long *)PTR_s_instance_100f7db78 + 0x28),"text",pcVar7)
      ;
      DVar3 = (DlgTalent)(lVar6 != 0);
      bVar2 = true;
    }
  }
  this[0x3d9] = DVar3;
  *(character **)(this + 0x290) = pcVar7;
  if (*(character **)(this + 0x2f8) == (character *)0x0) {
    *(undefined8 *)(this + 0x2a0) = 0;
    this[0x3d9] = (DlgTalent)0x0;
  }
  else {
    pcVar10 = (character *)
              RenderFX::Find(*(RenderFX **)(*(long *)PTR_s_instance_100f7db78 + 0x28),
                             "btnApplyTalent",*(character **)(this + 0x2f8));
    DVar3 = (DlgTalent)0x0;
    *(character **)(this + 0x2a0) = pcVar10;
    if ((this[0x3d9] == (DlgTalent)0x1) && (pcVar10 != (character *)0x0)) {
      lVar6 = RenderFX::Find(*(RenderFX **)(*(long *)PTR_s_instance_100f7db78 + 0x28),"text",pcVar10
                            );
      DVar3 = (DlgTalent)(lVar6 != 0);
    }
    this[0x3d9] = DVar3;
  }
  if (bVar2) {
    *(undefined2 *)(pcVar7 + 0x103) = 0x101;
  }
  if (*(long *)(this + 0x2a0) != 0) {
    *(undefined1 *)(*(long *)(this + 0x2a0) + 0x104) = 1;
  }
  SetPresetButtonFrame(this,*(character **)(this + 0x290),false);
  SetPresetButtonFrame(this,*(character **)(this + 0x2a0),false);
  if (*(character **)(this + 0x2f8) == (character *)0x0) {
    bVar2 = false;
    pcVar7 = (character *)0x0;
    DVar3 = (DlgTalent)0x0;
  }
  else {
    pcVar7 = (character *)
             RenderFX::Find(*(RenderFX **)(*(long *)PTR_s_instance_100f7db78 + 0x28),
                            "btnSaveTalentEquip",*(character **)(this + 0x2f8));
    DVar3 = (DlgTalent)0x0;
    bVar2 = pcVar7 != (character *)0x0;
    if ((this[0x3d9] == (DlgTalent)0x1) && (pcVar7 != (character *)0x0)) {
      lVar6 = RenderFX::Find(*(RenderFX **)(*(long *)PTR_s_instance_100f7db78 + 0x28),"text",pcVar7)
      ;
      DVar3 = (DlgTalent)(lVar6 != 0);
      bVar2 = true;
    }
  }
  this[0x3d9] = DVar3;
  *(character **)(this + 0x298) = pcVar7;
  if (*(character **)(this + 0x2f8) == (character *)0x0) {
    *(undefined8 *)(this + 0x2a8) = 0;
    this[0x3d9] = (DlgTalent)0x0;
  }
  else {
    pcVar10 = (character *)
              RenderFX::Find(*(RenderFX **)(*(long *)PTR_s_instance_100f7db78 + 0x28),
                             "btnApplyTalentEquip",*(character **)(this + 0x2f8));
    DVar3 = (DlgTalent)0x0;
    *(character **)(this + 0x2a8) = pcVar10;
    if ((this[0x3d9] == (DlgTalent)0x1) && (pcVar10 != (character *)0x0)) {
      lVar6 = RenderFX::Find(*(RenderFX **)(*(long *)PTR_s_instance_100f7db78 + 0x28),"text",pcVar10
                            );
      DVar3 = (DlgTalent)(lVar6 != 0);
    }
    this[0x3d9] = DVar3;
  }
  if (bVar2) {
    *(undefined2 *)(pcVar7 + 0x103) = 0x101;
  }
  if (*(long *)(this + 0x2a8) != 0) {
    *(undefined1 *)(*(long *)(this + 0x2a8) + 0x104) = 1;
  }
  SetPresetButtonFrame(this,*(character **)(this + 0x298),false);
  SetPresetButtonFrame(this,*(character **)(this + 0x2a8),false);
  lVar6 = 0;
  bVar2 = true;
  do {
    bVar11 = bVar2;
    if (*(character **)(this + 0x2f8) == (character *)0x0) {
      *(undefined8 *)(this + lVar6 * 8 + 0x280) = 0;
    }
    else {
      plVar16 = (long *)RenderFX::Find(*(RenderFX **)(*(long *)PTR_s_instance_100f7db78 + 0x28),
                                       (&PTR_s_inputTalentName_100e8c9f0)[lVar6],
                                       *(character **)(this + 0x2f8));
      *(long **)(this + lVar6 * 8 + 0x280) = plVar16;
      if (plVar16 != (long *)0x0) {
        *(undefined2 *)((long)plVar16 + 0x103) = 0x101;
        local_a8 = (undefined8 **)CONCAT62(local_a8._2_6_,1);
        gameswf::tu_string::resize((tu_string *)&local_a8,4);
        pDVar17 = local_98;
        if (local_a8._0_1_ != (tu_string)0xff) {
          pDVar17 = (DlgTalent *)((ulong)&local_a8 | 1);
        }
        pDVar17[4] = (DlgTalent)0x0;
        *(undefined4 *)pDVar17 = 0x65707974;
        local_90 = local_90 & 0xfe000000 | 0xffffff;
        local_c0 = (undefined8 *)((ulong)local_c0 & 0xffffffffffff0000);
        gameswf::as_value::set_string((as_value *)&local_c0,"input");
        (**(code **)(*plVar16 + 0x38))(plVar16,&local_a8,&local_c0);
        gameswf::as_value::drop_refs((as_value *)&local_c0);
        if (local_a8._0_1_ == (tu_string)0xff) {
          gameswf::free_internal(local_98,(long)(int)local_a0);
        }
        local_a8 = (undefined8 **)CONCAT62(local_a8._2_6_,1);
        gameswf::tu_string::resize((tu_string *)&local_a8,10);
        pDVar17 = local_98;
        if (local_a8._0_1_ != (tu_string)0xff) {
          pDVar17 = (DlgTalent *)((ulong)&local_a8 | 1);
        }
        *(undefined8 *)pDVar17 = s_selectable_100c9e8dd._0_8_;
        *(undefined4 *)(pDVar17 + 7) = 0x656c62;
        local_90 = local_90 & 0xfe000000 | 0xffffff;
        local_c0 = (undefined8 *)CONCAT62(local_c0._2_6_,0x100);
        local_b8 = 0;
        (**(code **)(*plVar16 + 0x38))(plVar16,&local_a8,&local_c0);
        gameswf::as_value::drop_refs((as_value *)&local_c0);
        if (local_a8._0_1_ == (tu_string)0xff) {
          gameswf::free_internal(local_98,(long)(int)local_a0);
        }
      }
    }
    lVar6 = 1;
    bVar2 = false;
  } while (bVar11);
  pcVar7 = *(character **)(this + 0x2f0);
  if (((byte)this[0x3d9] & 1) == 0) {
LAB_1002f9384:
    DVar3 = (DlgTalent)0x0;
  }
  else {
    if (pcVar7 == (character *)0x0) {
LAB_1002f93d0:
      this[0x3d9] = (DlgTalent)0x0;
      goto LAB_1002f93d4;
    }
    lVar6 = RenderFX::Find(*(RenderFX **)(*(long *)PTR_s_instance_100f7db78 + 0x28),"text",pcVar7);
    pcVar7 = *(character **)pDVar14;
    if (lVar6 == 0) goto LAB_1002f9384;
    if (pcVar7 == (character *)0x0) goto LAB_1002f93d0;
    lVar6 = RenderFX::Find(*(RenderFX **)(*(long *)PTR_s_instance_100f7db78 + 0x28),"hot",pcVar7);
    pcVar7 = *(character **)pDVar14;
    if (lVar6 == 0) goto LAB_1002f9384;
    if (pcVar7 == (character *)0x0) goto LAB_1002f93d0;
    lVar6 = RenderFX::Find(*(RenderFX **)(*(long *)PTR_s_instance_100f7db78 + 0x28),
                           "displayCallback",pcVar7);
    DVar3 = (DlgTalent)(lVar6 != 0);
    pcVar7 = *(character **)pDVar14;
  }
  puVar1 = PTR_s_instance_100f7db78;
  this[0x3d9] = DVar3;
  if ((pcVar7 != (character *)0x0) &&
     (lVar6 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"hot",pcVar7), lVar6 != 0)) {
    *(undefined1 *)(lVar6 + 0x103) = 0;
  }
LAB_1002f93d4:
  iVar4 = RefreshPresetText(this);
  if (iVar4 != 0) {
    local_98 = this + 0x208;
    local_c0 = *(undefined8 **)(this + 0x210);
    local_a8 = &local_c0;
    local_a0 = pDVar14;
    if (local_c0 < *(undefined8 **)(this + 0x218)) {
      *local_c0 = *(undefined8 *)pDVar14;
      puVar13 = local_c0 + 1;
    }
    else {
      FUN_100015a00(&local_a8);
      puVar13 = local_c0;
    }
    *(undefined8 **)(this + 0x210) = puVar13;
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

// ==== UpdatePresetPage @ 1002f9ed4 ====

/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* DlgTalent::UpdatePresetPage() */

void __thiscall DlgTalent::UpdatePresetPage(DlgTalent *this)

{
  undefined8 *puVar1;
  int iVar2;
  undefined *puVar3;
  bool bVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  DlgTalent *pDVar8;
  CCustomControl *this_00;
  DlgTalent *pDVar9;
  char *pcVar10;
  DlgTalent *pDVar11;
  byte bVar12;
  bool bVar13;
  byte bVar14;
  long lVar15;
  long lVar16;
  character *pcVar17;
  long *plVar18;
  long lVar19;
  undefined8 *puVar20;
  char *local_e0;
  undefined2 local_d0 [4];
  ulong local_c8;
  undefined2 local_b8 [4];
  int local_b0;
  undefined8 *local_a8;
  uint local_a0;
  character *local_98;
  ulong local_90;
  character *local_88;
  long local_80;
  
  puVar3 = PTR_s_instance_100f7da70;
  local_80 = *(long *)PTR____stack_chk_guard_100f7c500;
  CGameSession::TickTalentPreset(*(CGameSession **)PTR_s_instance_100f7da70);
  RequestPresetListIfNeeded(this);
  lVar15 = *(long *)puVar3;
  if (*(int *)(this + 0x2e4) != *(int *)(lVar15 + 0x41c)) {
    EndPresetInput(this);
    *(undefined4 *)(this + 0x2e4) = *(undefined4 *)(lVar15 + 0x41c);
    *(int *)(this + 0x2e8) = *(int *)(this + 0x2e8) + 1;
    *(undefined8 *)(this + 0x3d0) = 0xffffffffffffffff;
    if ((char)this[0x2c7] < '\0') {
      **(undefined1 **)(this + 0x2b0) = 0;
      *(undefined8 *)(this + 0x2b8) = 0;
      if ((char)this[0x2df] < '\0') goto LAB_1002f9f94;
LAB_1002f9f74:
      this[0x2c8] = (DlgTalent)0x0;
      this[0x2df] = (DlgTalent)0x0;
    }
    else {
      this[0x2b0] = (DlgTalent)0x0;
      this[0x2c7] = (DlgTalent)0x0;
      if (-1 < (char)this[0x2df]) goto LAB_1002f9f74;
LAB_1002f9f94:
      **(undefined1 **)(this + 0x2c8) = 0;
      *(undefined8 *)(this + 0x2d0) = 0;
    }
    RefreshPresetSelection(this);
  }
  if (*(char *)(lVar15 + 0x428) == '\x01') {
    EndPresetInput(this);
  }
  if (((*(CCustomControl **)(this + 0x270) != (CCustomControl *)0x0) &&
      (iVar5 = CCustomControl::IsActive(*(CCustomControl **)(this + 0x270)), iVar5 != 0)) &&
     (*(char *)(*(long *)(this + 0x270) + 0x3a) == '\x01')) {
    EndPresetInput(this);
  }
  pDVar8 = (DlgTalent *)0x0;
  if (((*(CCustomControl **)(this + 0x278) != (CCustomControl *)0x0) &&
      (pDVar8 = (DlgTalent *)CCustomControl::IsActive(*(CCustomControl **)(this + 0x278)),
      (int)pDVar8 != 0)) && (*(char *)(*(long *)(this + 0x278) + 0x3a) == '\x01')) {
    pDVar8 = (DlgTalent *)EndPresetInput(this);
  }
  iVar5 = *(int *)(lVar15 + 0x418);
  iVar2 = *(int *)(this + 0x2e0);
  if ((iVar5 == iVar2) && (this[0x2ec] != (DlgTalent)0x1)) goto LAB_1002fa7c8;
  lVar16 = 0;
  this[0x2ec] = (DlgTalent)0x0;
  local_e0 = (char *)(lVar15 + 0x488);
  puVar20 = (undefined8 *)((ulong)local_b8 | 1);
  bVar4 = true;
  do {
    bVar13 = bVar4;
    uVar7 = *(uint *)(this + lVar16 * 4 + 0x3d0);
    if ((*(char *)(lVar15 + 0x42b) == '\x01') && (*(char *)(lVar15 + 0x42c) == '\x01')) {
      bVar12 = uVar7 < 0x80000000 & (*(byte *)(lVar15 + 0x428) ^ 0xff);
    }
    else {
      bVar12 = 0;
    }
    lVar19 = 0;
    local_98 = *(character **)(this + lVar16 * 8 + 0x280);
    local_90 = *(ulong *)(this + lVar16 * 8 + 0x290);
    local_88 = *(character **)(this + lVar16 * 8 + 0x2a0);
    do {
      if (lVar19 == 0) {
        bVar14 = *(byte *)(lVar15 + 0x428) ^ 1;
        pcVar17 = local_98;
      }
      else if (bVar12 == 0) {
        bVar14 = 0;
        pcVar17 = *(character **)((long)&local_98 + lVar19);
      }
      else if (lVar19 == 0x10) {
        bVar14 = local_e0[(long)(int)uVar7 * 0x28];
        pcVar17 = local_88;
      }
      else {
        bVar14 = 1;
        pcVar17 = *(character **)((long)&local_98 + lVar19);
      }
      if (pcVar17 != (character *)0x0) {
        local_b8[0] = 1;
        gameswf::tu_string::resize((tu_string *)local_b8,7);
        puVar1 = local_a8;
        if (local_b8[0]._0_1_ != (tu_string)0xff) {
          puVar1 = puVar20;
        }
        *puVar1 = 0x64656c62616e65;
        local_a0 = local_a0 & 0xfe000000 | 0xffffff;
        local_d0[0] = 0x100;
        local_c8 = CONCAT71(local_c8._1_7_,bVar14) & 0xffffffffffffff01;
        (**(code **)(*(long *)pcVar17 + 0x38))(pcVar17,local_b8,local_d0);
        gameswf::as_value::drop_refs((as_value *)local_d0);
        if (local_b8[0]._0_1_ == (tu_string)0xff) {
          gameswf::free_internal(local_a8,(long)local_b0);
        }
        local_b8[0] = 1;
        gameswf::tu_string::resize((tu_string *)local_b8,6);
        puVar1 = local_a8;
        if (local_b8[0]._0_1_ != (tu_string)0xff) {
          puVar1 = puVar20;
        }
        *(undefined4 *)((long)puVar1 + 3) = 0x616870;
        *(undefined4 *)puVar1 = 0x706c615f;
        local_a0 = local_a0 & 0xfe000000 | 0xffffff;
        local_d0[0] = 0x200;
        local_c8 = 0x4059000000000000;
        if ((bVar14 & 1) == 0) {
          local_c8 = 0x4046800000000000;
        }
        (**(code **)(*(long *)pcVar17 + 0x38))(pcVar17,local_b8,local_d0);
        pDVar8 = (DlgTalent *)gameswf::as_value::drop_refs((as_value *)local_d0);
        if (local_b8[0]._0_1_ == (tu_string)0xff) {
          pDVar8 = (DlgTalent *)gameswf::free_internal(local_a8,(long)local_b0);
        }
        if (((bVar14 & 1) == 0) && (pcVar17 == *(character **)(this + 0x260))) {
          pDVar8 = (DlgTalent *)SetPresetButtonFrame(this,*(character **)(this + 0x260),false);
          *(undefined8 *)(this + 0x260) = 0;
          *(undefined4 *)(this + 0x268) = 0xffffffff;
        }
      }
      lVar19 = lVar19 + 8;
    } while (lVar19 != 0x18);
    plVar18 = *(long **)(this + lVar16 * 8 + 0x280);
    if (plVar18 != (long *)0x0) {
      local_b8[0] = 1;
      gameswf::tu_string::resize((tu_string *)local_b8,4);
      puVar1 = local_a8;
      if (local_b8[0]._0_1_ != (tu_string)0xff) {
        puVar1 = puVar20;
      }
      *(undefined1 *)((long)puVar1 + 4) = 0;
      *(undefined4 *)puVar1 = 0x6c6d7468;
      local_a0 = local_a0 & 0xfe000000 | 0xffffff;
      local_d0[0] = 0x100;
      local_c8 = local_c8 & 0xffffffffffffff00;
      (**(code **)(*plVar18 + 0x38))(plVar18,local_b8,local_d0);
      gameswf::as_value::drop_refs((as_value *)local_d0);
      if (local_b8[0]._0_1_ == (tu_string)0xff) {
        gameswf::free_internal(local_a8,(long)local_b0);
      }
      pDVar8 = (DlgTalent *)CStringManager::GetString("UI_TALENT_PRESET_INPUT_NAME");
      if ((((pDVar8 == (DlgTalent *)0x0) || (*pDVar8 == (DlgTalent)0x0)) ||
          (iVar6 = _strcmp((char *)pDVar8,"ID ERR!!"), iVar6 == 0)) ||
         (iVar6 = _strcmp((char *)pDVar8,"DB ERR!!"), iVar6 == 0)) {
        pDVar11 = (DlgTalent *)0x0;
      }
      else {
        iVar6 = _strcmp((char *)pDVar8,"ERR!!");
        pDVar11 = (DlgTalent *)0x0;
        if (iVar6 != 0) {
          pDVar11 = pDVar8;
        }
      }
      plVar18 = *(long **)(this + lVar16 * 8 + 0x280);
      local_b8[0] = 1;
      gameswf::tu_string::resize((tu_string *)local_b8,4);
      puVar1 = local_a8;
      if (local_b8[0]._0_1_ != (tu_string)0xff) {
        puVar1 = puVar20;
      }
      *(undefined1 *)((long)puVar1 + 4) = 0;
      *(undefined4 *)puVar1 = 0x74786574;
      local_a0 = local_a0 & 0xfe000000 | 0xffffff;
      pDVar8 = this + lVar16 * 0x18 + 0x2b0;
      if ((char)pDVar8[0x17] < '\0') {
        if ((*(long *)(pDVar8 + 8) != 0) || (pDVar11 == (DlgTalent *)0x0)) {
          pDVar11 = *(DlgTalent **)pDVar8;
        }
      }
      else if (pDVar11 == (DlgTalent *)0x0 || pDVar8[0x17] != (DlgTalent)0x0) {
        pDVar11 = pDVar8;
      }
      local_d0[0] = 0;
      gameswf::as_value::set_string((as_value *)local_d0,(char *)pDVar11);
      (**(code **)(*plVar18 + 0x38))(plVar18,local_b8,local_d0);
      gameswf::as_value::drop_refs((as_value *)local_d0);
      if (local_b8[0]._0_1_ == (tu_string)0xff) {
        gameswf::free_internal(local_a8,(long)local_b0);
      }
      lVar19 = *(long *)(this + lVar16 * 8 + 0x280);
      this_00 = *(CCustomControl **)(this + 0x270 + lVar16 * 8);
      if (this_00 == (CCustomControl *)0x0) {
        bVar12 = 1;
        pDVar8 = (DlgTalent *)0x0;
      }
      else {
        pDVar8 = (DlgTalent *)CCustomControl::IsActive(this_00);
        bVar12 = (byte)pDVar8 ^ 1;
      }
      *(byte *)(lVar19 + 0x103) = bVar12;
    }
    lVar16 = 1;
    bVar4 = false;
  } while (bVar13);
  if (iVar5 == iVar2) goto LAB_1002fa7c8;
  lVar16 = 0;
  *(undefined4 *)(this + 0x2e0) = *(undefined4 *)(lVar15 + 0x418);
  puVar3 = PTR_s_instance_100f7db78;
  do {
    if (*(char *)(lVar15 + 0x42c) == '\x01') {
      if (*local_e0 == '\x01') {
        pDVar11 = (DlgTalent *)(local_e0 + 8);
        if (local_e0[0x1f] < '\0') {
          pDVar11 = *(DlgTalent **)(local_e0 + 8);
        }
        goto LAB_1002fa578;
      }
      pDVar9 = (DlgTalent *)CStringManager::GetString("UI_TALENT_PRESET_EMPTY");
      pDVar8 = pDVar9;
      if ((pDVar9 != (DlgTalent *)0x0) && (*pDVar9 != (DlgTalent)0x0)) {
        uVar7 = _strcmp((char *)pDVar9,"ID ERR!!");
        pDVar8 = (DlgTalent *)(ulong)uVar7;
        if (uVar7 != 0) {
          uVar7 = _strcmp((char *)pDVar9,"DB ERR!!");
          pDVar8 = (DlgTalent *)(ulong)uVar7;
          if (uVar7 != 0) {
            uVar7 = _strcmp((char *)pDVar9,"ERR!!");
            pDVar8 = (DlgTalent *)(ulong)uVar7;
            pDVar11 = (DlgTalent *)0x0;
            if (uVar7 != 0) {
              pDVar11 = pDVar9;
            }
            goto LAB_1002fa578;
          }
        }
      }
    }
    else {
      pDVar11 = (DlgTalent *)"-";
      if (*(char *)(lVar15 + 0x429) == '\0') {
        pDVar11 = (DlgTalent *)"...";
      }
      if (*(char *)(lVar15 + 0x428) == '\0') {
        pDVar11 = (DlgTalent *)"-";
      }
LAB_1002fa578:
      plVar18 = *(long **)(this + lVar16 + 0x350);
      if (plVar18 != (long *)0x0 && pDVar11 != (DlgTalent *)0x0) {
        if ((*(char *)(lVar15 + 0x42c) == '\x01') && (*local_e0 == '\x01')) {
          local_b8[0] = 1;
          gameswf::tu_string::resize((tu_string *)local_b8,4);
          puVar20 = local_a8;
          if (local_b8[0]._0_1_ != (tu_string)0xff) {
            puVar20 = (undefined8 *)((ulong)local_b8 | 1);
          }
          *(undefined1 *)((long)puVar20 + 4) = 0;
          *(undefined4 *)puVar20 = 0x6c6d7468;
          local_a0 = local_a0 & 0xfe000000 | 0xffffff;
          local_98 = (character *)CONCAT62(local_98._2_6_,0x100);
          local_90 = local_90 & 0xffffffffffffff00;
          (**(code **)(*plVar18 + 0x38))(plVar18,local_b8,&local_98);
          gameswf::as_value::drop_refs((as_value *)&local_98);
          if (local_b8[0]._0_1_ == (tu_string)0xff) {
            gameswf::free_internal(local_a8,(long)local_b0);
          }
          plVar18 = *(long **)(this + lVar16 + 0x350);
          local_b8[0] = 1;
          gameswf::tu_string::resize((tu_string *)local_b8,4);
          puVar20 = local_a8;
          if (local_b8[0]._0_1_ != (tu_string)0xff) {
            puVar20 = (undefined8 *)((ulong)local_b8 | 1);
          }
          *(undefined1 *)((long)puVar20 + 4) = 0;
          *(undefined4 *)puVar20 = 0x74786574;
          local_a0 = local_a0 & 0xfe000000 | 0xffffff;
          local_98 = (character *)((ulong)local_98 & 0xffffffffffff0000);
          gameswf::as_value::set_string((as_value *)&local_98,(char *)pDVar11);
          (**(code **)(*plVar18 + 0x38))(plVar18,local_b8,&local_98);
          pDVar8 = (DlgTalent *)gameswf::as_value::drop_refs((as_value *)&local_98);
          if (local_b8[0]._0_1_ == (tu_string)0xff) {
            pDVar8 = (DlgTalent *)gameswf::free_internal(local_a8,(long)local_b0);
          }
        }
        else {
          pDVar8 = (DlgTalent *)
                   BaseMenu::SetSWFTextLengthProtect
                             ((BaseMenu *)(*(long *)puVar3 + 8),plVar18,pDVar11,DAT_100feda00,1);
        }
      }
    }
    lVar16 = lVar16 + 8;
    local_e0 = local_e0 + 0x28;
  } while (lVar16 != 0x40);
  if ((*(byte *)(lVar15 + 0x429) & 1) == 0) {
    if (*(int *)(lVar15 + 0x438) != 2) goto LAB_1002fa7c8;
    uVar7 = *(uint *)(lVar15 + 0x454);
    if (uVar7 == 2) {
      pcVar10 = "UI_TALENT_PRESET_SAVED";
    }
    else if (uVar7 == 0) {
      pcVar10 = "UI_TALENT_PRESET_MISSING_EQUIPMENT";
      if (*(int *)(lVar15 + 0x458) != 0x7d1) {
        pcVar10 = "UI_TALENT_PRESET_APPLIED";
      }
    }
    else {
      if (uVar7 < 1000) goto LAB_1002fa7c8;
      if ((*(int *)(lVar15 + 0x43c) == 2) || (*(int *)(lVar15 + 0x440) == 3)) {
        pcVar10 = "UI_TALENT_PRESET_UNKNOWN";
      }
      else {
        pcVar10 = "UI_TALENT_PRESET_FAILED";
        if ((int)uVar7 < 0x4b1) {
          if ((int)uVar7 < 0x3ee) {
            if (uVar7 - 0x3e9 < 2) {
              pcVar10 = "UI_TALENT_PRESET_COMBAT";
            }
            else if (uVar7 - 0x3eb < 2) {
              pcVar10 = "UI_TALENT_PRESET_COOLDOWN";
            }
            else if (uVar7 == 0x3ed) {
              pcVar10 = "UI_TALENT_PRESET_GOLD";
            }
          }
          else if ((int)uVar7 < 0x44e) {
            if ((uVar7 == 0x3ee) || (uVar7 == 0x3f0)) {
              pcVar10 = "UI_TALENT_PRESET_BUSY";
            }
            else if (uVar7 == 0x44d) {
              pcVar10 = "UI_TALENT_PRESET_BAG_FULL";
            }
          }
          else if (uVar7 - 0x44e < 3) {
            pcVar10 = "UI_TALENT_PRESET_EQUIPMENT_ERROR";
          }
        }
        else if ((int)uVar7 < 0x4b7) {
          if (uVar7 - 0x4b1 < 5) {
LAB_1002fa85c:
            pcVar10 = "UI_TALENT_PRESET_INVALID_ARCHIVE";
          }
        }
        else if ((int)uVar7 < 0x4ba) {
          if (uVar7 == 0x4b7) goto LAB_1002fa85c;
          if (uVar7 == 0x4b8) {
LAB_1002fa8d8:
            pcVar10 = "UI_TALENT_PRESET_REOPEN";
          }
        }
        else if (uVar7 == 0x4ba) {
          pcVar10 = "UI_TALENT_PRESET_INVALID_NAME";
        }
        else if (uVar7 == 0x4bd) {
          pcVar10 = "UI_TALENT_PRESET_EMPTY";
        }
        else if (uVar7 == 0x4c0) goto LAB_1002fa8d8;
      }
    }
  }
  else {
    pcVar10 = "UI_TALENT_PRESET_UNAVAILABLE";
    if (1 < *(uint *)(lVar15 + 0x420)) {
      pcVar10 = "UI_TALENT_PRESET_UNKNOWN";
    }
  }
  PresetNotice(pDVar8,pcVar10);
LAB_1002fa7c8:
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_80) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

// ==== SetText @ 10021b7a8 ====

/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* DlgFriendList::tag_Item::SetText(DlgFriendList::tag_ItemData&) */

void __thiscall DlgFriendList::tag_Item::SetText(tag_Item *this,tag_ItemData *param_1)

{
  ulong uVar1;
  ulong uVar2;
  tag_ItemData *ptVar3;
  ulong uVar4;
  ulong uVar5;
  size_t sVar6;
  size_t sVar7;
  ulong uVar8;
  undefined8 *******pppppppuVar9;
  undefined8 *******pppppppuVar10;
  undefined8 uVar11;
  undefined *puVar12;
  char *pcVar13;
  undefined8 *******pppppppuVar14;
  undefined4 uVar15;
  long *plVar16;
  undefined8 *******local_220;
  ulong uStack_218;
  undefined8 local_210;
  uint local_208;
  undefined8 *******local_1f8;
  size_t local_1f0;
  ulong local_1e8;
  undefined8 *******local_1e0;
  size_t local_1d8;
  ulong local_1d0;
  void *local_1c8;
  undefined8 uStack_1c0;
  long local_1b8;
  undefined8 *******local_1b0;
  ulong uStack_1a8;
  char *local_1a0;
  undefined2 local_198 [12];
  undefined8 local_180;
  undefined8 uStack_178;
  char *local_170;
  ulong local_168;
  undefined8 local_160;
  undefined8 uStack_158;
  undefined8 uStack_150;
  undefined8 uStack_148;
  undefined8 local_140;
  undefined8 uStack_138;
  undefined8 uStack_130;
  undefined8 uStack_128;
  undefined8 local_120;
  undefined8 uStack_118;
  undefined8 uStack_110;
  undefined8 uStack_108;
  undefined8 local_100;
  undefined8 uStack_f8;
  undefined8 uStack_f0;
  undefined8 uStack_e8;
  undefined8 local_e0;
  undefined8 uStack_d8;
  undefined8 uStack_d0;
  undefined8 uStack_c8;
  undefined8 local_c0;
  undefined8 uStack_b8;
  undefined8 uStack_b0;
  undefined8 uStack_a8;
  undefined8 local_a0;
  undefined8 uStack_98;
  undefined8 uStack_90;
  undefined8 uStack_88;
  long local_80;
  
  puVar12 = PTR_s_instance_100f7db78;
  local_80 = *(long *)PTR____stack_chk_guard_100f7c500;
  BaseMenu::SetSWFText
            ((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),*(undefined8 *)(this + 8),"",0,0,0)
  ;
  BaseMenu::SetSWFText((BaseMenu *)(*(long *)puVar12 + 8),*(undefined8 *)(this + 0x10),"",0,0,0);
  if (*(long *)(*(long *)puVar12 + 0x410) == 0) goto LAB_10021bd60;
  local_198[0] = 0;
  BaseMenu::SetSWFText((BaseMenu *)(*(long *)puVar12 + 8),*(undefined8 *)(this + 8),"gL",0,0,0);
  plVar16 = *(long **)(this + 8);
  local_180 = CONCAT62(local_180._2_6_,1);
  gameswf::tu_string::resize((tu_string *)&local_180,10);
  uVar11 = s_textHeight_100c97b75._0_8_;
  pcVar13 = local_170;
  if (local_180._0_1_ != (tu_string)0xff) {
    pcVar13 = (char *)((ulong)&local_180 | 1);
  }
  *(undefined8 *)pcVar13 = s_textHeight_100c97b75._0_8_;
  pcVar13[7] = 'g';
  pcVar13[8] = 'h';
  pcVar13[9] = 't';
  pcVar13[10] = '\0';
  local_168 = local_168 & 0xfffffffffe000000 | 0xffffff;
  (**(code **)(*plVar16 + 0x40))(plVar16,&local_180,local_198);
  if (local_180._0_1_ == (tu_string)0xff) {
    gameswf::free_internal(local_170,(long)(int)uStack_178);
  }
  gameswf::as_value::to_number((as_value *)local_198);
  local_1b0 = (undefined8 *******)0x0;
  uStack_1a8 = 0;
  local_1a0 = (char *)0x0;
  local_1c8 = (void *)0x0;
  uStack_1c0 = 0;
  local_1b8 = 0;
  local_1e0 = (undefined8 *******)0x0;
  local_1d8 = 0;
  local_1d0 = 0;
  local_1f8 = (undefined8 *******)0x0;
  local_1f0 = 0;
  local_1e8 = 0;
  uStack_98 = 0;
  local_a0 = 0;
  uStack_88 = 0;
  uStack_90 = 0;
  uStack_b8 = 0;
  local_c0 = 0;
  uStack_a8 = 0;
  uStack_b0 = 0;
  uStack_d8 = 0;
  local_e0 = 0;
  uStack_c8 = 0;
  uStack_d0 = 0;
  uStack_f8 = 0;
  local_100 = 0;
  uStack_e8 = 0;
  uStack_f0 = 0;
  uStack_118 = 0;
  local_120 = 0;
  uStack_108 = 0;
  uStack_110 = 0;
  uStack_138 = 0;
  local_140 = 0;
  uStack_128 = 0;
  uStack_130 = 0;
  uStack_158 = 0;
  local_160 = 0;
  uStack_148 = 0;
  uStack_150 = 0;
  uStack_178 = 0;
  local_180 = 0;
  local_168 = 0;
  local_170 = (char *)0x0;
  if (param_1[0x20] == (tag_ItemData)0x1) {
    if (param_1[0x40] == (tag_ItemData)0x1) {
      pcVar13 = (char *)CStringManager::GetString(0x58a);
    }
    else {
LAB_10021ba48:
      pcVar13 = "%s - %s";
    }
    _sprintf((char *)&local_180,pcVar13);
  }
  else {
    if (param_1[0x41] != (tag_ItemData)0x1) {
      CStringManager::GetString(0x2db);
      goto LAB_10021ba48;
    }
    ptVar3 = *(tag_ItemData **)(param_1 + 8);
    if (-1 < (char)param_1[0x1f]) {
      ptVar3 = param_1 + 8;
    }
    _strcpy((char *)&local_180,(char *)ptVar3);
  }
  BaseMenu::SetSWFText
            ((BaseMenu *)(*(long *)puVar12 + 8),*(undefined8 *)(this + 8),&local_180,0,0,0);
  plVar16 = *(long **)(this + 8);
  local_220 = (undefined8 *******)CONCAT62(local_220._2_6_,1);
  gameswf::tu_string::resize((tu_string *)&local_220,10);
  pcVar13 = local_210;
  if (local_220._0_1_ != (tu_string)0xff) {
    pcVar13 = (char *)((ulong)&local_220 | 1);
  }
  *(undefined8 *)pcVar13 = uVar11;
  pcVar13[7] = 'g';
  pcVar13[8] = 'h';
  pcVar13[9] = 't';
  pcVar13[10] = '\0';
  local_208 = local_208 & 0xfe000000 | 0xffffff;
  (**(code **)(*plVar16 + 0x40))(plVar16,&local_220,local_198);
  if (local_220._0_1_ == (tu_string)0xff) {
    gameswf::free_internal(local_210,(long)(int)uStack_218);
  }
  gameswf::as_value::to_number((as_value *)local_198);
  std::string::assign((char *)&local_1f8);
  std::string::assign((char *)&local_1c8);
  uVar4 = 0x33;
  if (param_1[0x20] == (tag_ItemData)0x0) {
    uVar4 = 0x69;
  }
  uVar5 = 0;
  if (param_1[0x20] == (tag_ItemData)0x0) {
    uVar5 = 0x6900;
  }
  GetHtmlString(&local_1c8,&local_1e0,0,uVar5 | uVar4 << 0x10 | uVar4 | 0xff000000);
  uVar5 = local_1d0;
  pppppppuVar9 = local_1e0;
  uVar4 = local_1e8;
  pppppppuVar10 = local_1f8;
  sVar6 = local_1d8;
  if (-1 < (long)local_1d0) {
    sVar6 = local_1d0 >> 0x38;
  }
  sVar7 = local_1f0;
  if (-1 < (long)local_1e8) {
    sVar7 = local_1e8 >> 0x38;
  }
  uVar2 = sVar7 + sVar6;
  if (0x7ffffffffffffff6 < uVar2) {
                    /* WARNING: Subroutine does not return */
    FUN_100009bf0();
  }
  if (uVar2 < 0x17) {
    local_210 = (char *)CONCAT17((char)uVar2,(undefined7)local_210);
    pppppppuVar14 = &local_220;
  }
  else {
    uVar1 = (uVar2 & 0x7ffffffffffffff8) + 8;
    uVar8 = 0x19;
    if (uVar1 != 0x18) {
      uVar8 = uVar1;
    }
    pppppppuVar14 = operator_new(uVar8);
    local_210 = (char *)(uVar8 | 0x8000000000000000);
    local_220 = pppppppuVar14;
    uStack_218 = uVar2;
  }
  if (-1 < (long)uVar4) {
    pppppppuVar10 = &local_1f8;
  }
  if (-1 < (long)uVar5) {
    pppppppuVar9 = &local_1e0;
  }
  _memmove(pppppppuVar14,pppppppuVar9,sVar6);
  _memmove((void *)((long)pppppppuVar14 + sVar6),pppppppuVar10,sVar7);
  *(undefined1 *)((long)((long)pppppppuVar14 + sVar6) + sVar7) = 0;
  if ((long)local_1a0 < 0) {
    operator_delete(local_1b0);
  }
  puVar12 = PTR_s_instance_100f7db78;
  uStack_1a8 = uStack_218;
  local_1b0 = local_220;
  local_1a0 = local_210;
  if ((param_1[0x20] == (tag_ItemData)0x1) && (((byte)param_1[0x40] & 1) != 0)) {
    if ((char)param_1[0x5f] < '\0') {
      FUN_10000f614(&local_220,*(undefined8 *)(param_1 + 0x48),*(undefined8 *)(param_1 + 0x50));
      uVar15 = _DAT_100fe7634;
      if (((byte)param_1[0x20] & 1) == 0) {
        uVar15 = 0xffa2a2a2;
      }
    }
    else {
      uStack_218 = *(ulong *)(param_1 + 0x50);
      local_220 = *(undefined8 ********)(param_1 + 0x48);
      local_210 = *(char **)(param_1 + 0x58);
      uVar15 = _DAT_100fe7634;
    }
    GetHtmlString(&local_220,&local_1e0,0,uVar15);
    if ((long)local_210 < 0) {
      operator_delete(local_220);
    }
    pppppppuVar10 = local_1e0;
    if (-1 < (long)local_1d0) {
      pppppppuVar10 = &local_1e0;
    }
    std::string::append((char *)&local_1b0,(ulong)pppppppuVar10);
  }
  pppppppuVar10 = local_1b0;
  if (-1 < (long)local_1a0) {
    pppppppuVar10 = &local_1b0;
  }
  BaseMenu::SetSWFText
            ((BaseMenu *)(*(long *)puVar12 + 8),*(undefined8 *)(this + 8),pppppppuVar10,0,0,0);
  if ((long)local_1e8 < 0) {
    operator_delete(local_1f8);
  }
  if ((long)local_1d0 < 0) {
    operator_delete(local_1e0);
  }
  if (local_1b8 < 0) {
    operator_delete(local_1c8);
  }
  if ((long)local_1a0 < 0) {
    operator_delete(local_1b0);
  }
  gameswf::as_value::drop_refs((as_value *)local_198);
LAB_10021bd60:
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_80) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

// ==== SetMailContent @ 100271e28 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* DlgMailRead::SetMailContent(MailContent&, Item*) */

void __thiscall DlgMailRead::SetMailContent(DlgMailRead *this,MailContent *param_1,Item *param_2)

{
  char *****pppppcVar1;
  undefined8 ***pppuVar2;
  int iVar3;
  int iVar4;
  undefined *puVar5;
  undefined4 *puVar6;
  undefined8 **ppuVar7;
  char *pcVar8;
  undefined8 uVar9;
  ButtonUnit *pBVar10;
  undefined8 *puVar11;
  string *psVar12;
  long *plVar13;
  DlgMailAttach *this_00;
  string *psVar14;
  long lVar15;
  uint uVar16;
  ulong uVar17;
  long lVar18;
  double dVar19;
  undefined4 *local_788;
  undefined8 *local_780;
  undefined8 *local_778;
  undefined8 *local_770;
  undefined8 **local_768;
  undefined8 **local_760;
  undefined8 **local_758;
  char ****local_750;
  undefined8 local_748;
  ulong local_740;
  void *local_738;
  undefined8 uStack_730;
  long local_728;
  undefined8 **local_720;
  undefined4 **ppuStack_718;
  undefined8 **local_710;
  undefined8 *local_708;
  char acStack_700 [128];
  char acStack_680 [1024];
  undefined8 ***local_280;
  undefined8 **ppuStack_278;
  undefined8 ***local_270;
  ulong local_268;
  undefined8 local_260;
  undefined8 uStack_258;
  undefined8 uStack_250;
  undefined8 uStack_248;
  undefined8 local_240;
  undefined8 uStack_238;
  undefined8 uStack_230;
  undefined8 uStack_228;
  undefined8 local_220;
  undefined8 uStack_218;
  undefined8 uStack_210;
  undefined8 uStack_208;
  undefined8 local_200;
  undefined8 uStack_1f8;
  undefined8 local_1f0;
  undefined8 uStack_1e8;
  undefined8 uStack_1e0;
  undefined8 uStack_1d8;
  undefined8 local_1d0;
  long local_78;
  
  puVar5 = PTR_s_instance_100f7db78;
  local_78 = *(long *)PTR____stack_chk_guard_100f7c500;
  lVar18 = *(long *)(*(long *)PTR_s_instance_100f7db88 + 400);
  BaseMenu::SetSWFText
            ((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),*(undefined8 *)(this + 0x260),"",0,
             0,0);
  BaseMenu::SetSWFText((BaseMenu *)(*(long *)puVar5 + 8),*(undefined8 *)(this + 0x268),"",0,0,0);
  BaseMenu::SetSWFText((BaseMenu *)(*(long *)puVar5 + 8),*(undefined8 *)(this + 0x270),"",0,0,0);
  BaseMenu::SetSWFText((BaseMenu *)(*(long *)puVar5 + 8),*(undefined8 *)(this + 0x280),"",0,0,0);
  local_738 = (void *)0x0;
  uStack_730 = 0;
  local_728 = 0;
  local_750 = (char ****)0x0;
  local_748 = 0;
  local_740 = 0;
  local_768 = (undefined8 **)0x0;
  local_760 = (undefined8 **)0x0;
  local_758 = (undefined8 **)0x0;
  CStringManager::GetString(0x2c9);
  _snprintf(acStack_680,0x200,"%s %s");
  BaseMenu::SetSWFTextLengthProtect
            ((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),*(undefined8 *)(this + 0x260),
             acStack_680,DAT_100fe9d88,1);
  std::string::operator=((string *)&local_738,(string *)(lVar18 + 0x530));
  TextParserImpl::Parse
            (*(TextParserImpl **)PTR_s_instance_100f7db10,(string *)&local_738,(string *)&local_750)
  ;
  pppppcVar1 = (char *****)local_750;
  if (-1 < (long)local_740) {
    pppppcVar1 = &local_750;
  }
  BaseMenu::SetSWFTextLengthProtect
            ((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),*(undefined8 *)(this + 0x268),
             pppppcVar1,DAT_100fe9d88,1);
  iVar4 = *(int *)(lVar18 + 0x564);
  iVar3 = iVar4 / 0xe10;
  CStringManager::UniformTime
            (acStack_700,0x80,-1,-1,iVar4 / 0x15180,
             iVar3 + (((uint)(iVar3 / 6 + (iVar3 >> 0x1f)) >> 2) - (iVar3 >> 0x1f)) * -0x18,
             (iVar4 / 0x3c) % 0x3c,iVar4 % 0x3c);
  pcVar8 = (char *)CStringManager::GetString(0x2d0);
  _sprintf(acStack_680,pcVar8);
  BaseMenu::SetSWFText
            ((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),*(undefined8 *)(this + 0x270),
             acStack_680,ram0x000100fe9d40,0,0);
  (**(code **)(**(long **)(this + 0x18) + 0xa8))();
  std::string::operator=((string *)&local_738,(string *)(lVar18 + 0x548));
  psVar12 = (string *)&local_750;
  TextParserImpl::Parse
            (*(TextParserImpl **)PTR_s_instance_100f7db10,(string *)&local_738,psVar12,
             (vector *)&local_768);
  if ((ulong)((long)local_760 - (long)local_768) < 9) {
    if (((long)local_760 - (long)local_768 == 8) && (*(int *)(param_1 + 4) == 2)) {
      if (*(int *)(lVar18 + 0x560) < 1) {
        if ((long)local_740 < 0) {
          *(char *)local_750 = '\0';
          local_748 = 0;
        }
        else {
          local_750 = (char ****)((ulong)local_750 & 0xffffffffffffff00);
          local_740 = local_740 & 0xffffffffffffff;
        }
        CStringManager::GetString(0x826);
        std::string::assign((char *)&local_750);
      }
      else {
        CStringManager::GetString(0x4de);
        _sprintf(acStack_680,"%d %s");
        local_760 = local_768;
        std::string::operator=((string *)&local_738,(string *)&local_750);
        local_780 = operator_new(0x28);
        *(undefined4 *)local_780 = 0;
        local_780[2] = 0;
        local_780[3] = 0;
        local_780[1] = 0;
        *(undefined4 *)(local_780 + 4) = 0;
        Item::GetName(param_2);
        std::string::assign((char *)(local_780 + 1));
        local_720 = local_760;
        local_280 = &local_720;
        ppuStack_278 = &local_780;
        local_270 = &local_768;
        if (local_760 < local_758) {
          *local_760 = local_780;
          local_760 = local_760 + 1;
        }
        else {
          FUN_100015a00(&local_280);
          local_760 = local_720;
        }
        local_708 = operator_new(0x28);
        *(undefined4 *)local_708 = 0;
        local_708[2] = 0;
        local_708[3] = 0;
        *(undefined4 *)(local_708 + 4) = 0;
        pcVar8 = (char *)(local_708 + 1);
        pcVar8[0] = '\0';
        pcVar8[1] = '\0';
        pcVar8[2] = '\0';
        pcVar8[3] = '\0';
        pcVar8[4] = '\0';
        pcVar8[5] = '\0';
        pcVar8[6] = '\0';
        pcVar8[7] = '\0';
        std::string::assign(pcVar8);
        *(undefined4 *)local_708 = 0;
        local_720 = local_760;
        local_280 = &local_720;
        ppuStack_278 = &local_708;
        local_270 = &local_768;
        if (local_760 < local_758) {
          *local_760 = local_708;
          local_760 = local_760 + 1;
        }
        else {
          FUN_100015a00(&local_280);
          local_760 = local_720;
        }
        TextParserImpl::Parse
                  (*(TextParserImpl **)PTR_s_instance_100f7db10,(string *)&local_738,
                   (string *)&local_750,(vector *)&local_768);
      }
    }
  }
  else {
    local_780 = (undefined8 *)0x0;
    local_778 = (undefined8 *)0x0;
    local_770 = (undefined8 *)0x0;
    if (local_760 != local_768) {
      uVar17 = 0;
      do {
        ppuVar7 = local_768;
        local_788 = operator_new(0x28);
        *local_788 = 0;
        *(undefined8 *)(local_788 + 4) = 0;
        *(undefined8 *)(local_788 + 6) = 0;
        *(undefined8 *)(local_788 + 2) = 0;
        local_788[8] = 0;
        uVar16 = (uint)uVar17;
        if (uVar16 == 0) {
          Item::GetNameWithPrefix
                    ((Item *)(ulong)*(uint *)(ppuVar7[uVar17] + 4),*(int *)(ppuVar7[1] + 4),
                     (int)psVar12);
          puVar6 = local_788;
          if (*(char *)((long)local_788 + 0x1f) < '\0') {
            operator_delete(*(void **)(local_788 + 2));
            *(undefined8 *)(puVar6 + 2) = 0;
            *(undefined8 *)(puVar6 + 4) = 0;
            *(undefined8 *)(puVar6 + 6) = 0;
          }
          *(undefined8 ***)(puVar6 + 6) = local_710;
          *(undefined4 ***)(puVar6 + 4) = ppuStack_718;
          *(undefined8 ***)(puVar6 + 2) = local_720;
          uVar16 = 1;
        }
        else {
          iVar4 = *(int *)(param_1 + 4);
          if (iVar4 == 6) {
            uVar16 = uVar16 + 1;
            psVar14 = (string *)(ulong)*(uint *)(ppuVar7[uVar16] + 4);
            if (*(int *)(ppuVar7[uVar17] + 4) == 0) {
              CStringManager::FormatMoney((char *)&local_280,0x80,*(uint *)(ppuVar7[uVar16] + 4));
              psVar12 = psVar14;
            }
            else {
              CStringManager::GetString(0x803);
              _sprintf((char *)&local_280,"%d %s");
            }
            std::string::assign((char *)(local_788 + 2));
          }
          else {
            if (iVar4 == 2) {
              CStringManager::GetString(0x4de);
              _sprintf((char *)&local_280,"%d %s");
            }
            else {
              if (iVar4 != 1) goto LAB_10027225c;
              psVar12 = (string *)(ulong)*(uint *)(ppuVar7[uVar17] + 4);
              CStringManager::FormatMoney((char *)&local_280,0x80,*(uint *)(ppuVar7[uVar17] + 4));
            }
            std::string::assign((char *)(local_788 + 2));
          }
        }
LAB_10027225c:
        local_708 = local_778;
        local_720 = &local_708;
        ppuStack_718 = &local_788;
        local_710 = &local_780;
        if (local_778 < local_770) {
          *local_778 = local_788;
          local_778 = local_778 + 1;
        }
        else {
          FUN_100015a00(&local_720);
          local_778 = local_708;
        }
        uVar17 = (ulong)(uVar16 + 1);
      } while (uVar17 < (ulong)((long)local_760 - (long)local_768 >> 3));
    }
    std::string::operator=((string *)&local_738,(string *)&local_750);
    TextParserImpl::Parse
              (*(TextParserImpl **)PTR_s_instance_100f7db10,(string *)&local_738,
               (string *)&local_750,(vector *)&local_780);
    if (local_780 != (undefined8 *)0x0) {
      local_778 = local_780;
      operator_delete(local_780);
    }
  }
  local_780 = (undefined8 *)((ulong)local_780 & 0xffffffff00000000);
  pppppcVar1 = (char *****)local_750;
  if (-1 < (long)local_740) {
    pppppcVar1 = &local_750;
  }
  uVar9 = filterString((char *)pppppcVar1,(int *)&local_780,CStringManager::m_nLanguage == 1);
  BaseMenu::SetSWFText
            ((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),*(undefined8 *)(this + 0x280),uVar9
             ,0,0,0);
  local_720 = (undefined8 **)((ulong)local_720 & 0xffffffffffff0000);
  plVar13 = *(long **)(this + 0x280);
  local_280 = (undefined8 ***)CONCAT62(local_280._2_6_,1);
  gameswf::tu_string::resize((tu_string *)&local_280,10);
  pppuVar2 = local_270;
  if (local_280._0_1_ != (tu_string)0xff) {
    pppuVar2 = (undefined8 ***)((ulong)&local_280 | 1);
  }
  *pppuVar2 = (undefined8 **)s_textHeight_100c97b75._0_8_;
  builtin_strncpy((char *)((long)pppuVar2 + 7),"ght",4);
  local_268 = local_268 & 0xfffffffffe000000 | 0xffffff;
  (**(code **)(*plVar13 + 0x40))(plVar13,&local_280,&local_720);
  if (local_280._0_1_ == (tu_string)0xff) {
    gameswf::free_internal(local_270,(long)(int)ppuStack_278);
  }
  dVar19 = (double)gameswf::as_value::to_number((as_value *)&local_720);
  (**(code **)(**(long **)(this + 0x18) + 0x48))((float)dVar19 + _scaling_Y * 20.0);
  iVar4 = *(int *)(lVar18 + 0x578);
  pBVar10 = (ButtonUnit *)
            ButtonUnitGroup::GetButton
                      ((ButtonUnitGroup *)(this + 0x340),*(character **)(this + 0x298));
  ButtonUnit::EnableButton(pBVar10,iVar4 != 0);
  iVar4 = *(int *)(lVar18 + 0x50c);
  pBVar10 = (ButtonUnit *)
            ButtonUnitGroup::GetButton
                      ((ButtonUnitGroup *)(this + 0x340),*(character **)(this + 0x290));
  ButtonUnit::EnableButton(pBVar10,iVar4 == 0);
  this_00 = *(DlgMailAttach **)(*(long *)PTR_s_instance_100f7db78 + 0x4d8);
  if (*(int *)(lVar18 + 0x560) < 1) {
    DlgMailAttach::SetOwner(this_00,(DlgBase *)this);
    DlgMailAttach::ClearAttachment(this_00);
    puVar11 = (undefined8 *)
              ButtonUnitGroup::GetButton
                        ((ButtonUnitGroup *)(this + 0x340),*(character **)(this + 0x2a0));
    ppuStack_278 = (undefined8 **)puVar11[1];
    local_280 = (undefined8 ***)*puVar11;
    local_268 = puVar11[3];
    local_270 = (undefined8 ***)puVar11[2];
    uStack_258 = puVar11[5];
    local_260 = puVar11[4];
    uStack_248 = puVar11[7];
    uStack_250 = puVar11[6];
    uStack_238 = puVar11[9];
    local_240 = puVar11[8];
    uStack_228 = puVar11[0xb];
    uStack_230 = puVar11[10];
    uStack_218 = puVar11[0xd];
    local_220 = puVar11[0xc];
    uStack_208 = puVar11[0xf];
    uStack_210 = puVar11[0xe];
    uStack_1f8 = puVar11[0x11];
    local_200 = puVar11[0x10];
    uStack_1e8 = puVar11[0x13];
    local_1f0 = puVar11[0x12];
    uStack_1d8 = puVar11[0x15];
    uStack_1e0 = puVar11[0x14];
    local_1d0 = puVar11[0x16];
    ButtonUnit::EnableButton((ButtonUnit *)&local_280,false);
  }
  else {
    DlgMailAttach::SetOwner(this_00,(DlgBase *)this);
    DlgMailAttach::ClearAttachment(this_00);
    if (0 < *(int *)(lVar18 + 0x560)) {
      lVar15 = 0;
      do {
        DlgMailAttach::AddAttach(this_00,param_2,-1);
        lVar15 = lVar15 + 1;
        param_2 = param_2 + 0x100;
      } while (lVar15 < *(int *)(lVar18 + 0x560));
    }
    (**(code **)(*(long *)this_00 + 0x88))(this_00,1,1);
    puVar11 = (undefined8 *)
              ButtonUnitGroup::GetButton
                        ((ButtonUnitGroup *)(this + 0x340),*(character **)(this + 0x2a0));
    ppuStack_278 = (undefined8 **)puVar11[1];
    local_280 = (undefined8 ***)*puVar11;
    local_268 = puVar11[3];
    local_270 = (undefined8 ***)puVar11[2];
    uStack_258 = puVar11[5];
    local_260 = puVar11[4];
    uStack_248 = puVar11[7];
    uStack_250 = puVar11[6];
    uStack_238 = puVar11[9];
    local_240 = puVar11[8];
    uStack_228 = puVar11[0xb];
    uStack_230 = puVar11[10];
    uStack_218 = puVar11[0xd];
    local_220 = puVar11[0xc];
    uStack_208 = puVar11[0xf];
    uStack_210 = puVar11[0xe];
    uStack_1f8 = puVar11[0x11];
    local_200 = puVar11[0x10];
    uStack_1e8 = puVar11[0x13];
    local_1f0 = puVar11[0x12];
    uStack_1d8 = puVar11[0x15];
    uStack_1e0 = puVar11[0x14];
    local_1d0 = puVar11[0x16];
    ButtonUnit::EnableButton((ButtonUnit *)&local_280,true);
  }
  iVar4 = *(int *)(lVar18 + 0x56c);
  if (iVar4 < 1) {
    *(undefined1 *)(*(long *)(this + 0x2b0) + 0x103) = 0;
  }
  else {
    iVar3 = *(int *)(lVar18 + 0x50c);
    *(undefined1 *)(*(long *)(this + 0x2b0) + 0x103) = 1;
    if (iVar3 == 8) {
      *(undefined1 *)(*(long *)(this + 0x2d0) + 0x103) = 0;
      if (*(long *)(this + 0x330) != 0) {
        *(undefined1 *)(*(long *)(this + 0x330) + 0x103) = 1;
      }
      _snprintf((char *)&local_280,0x200,"%d");
      BaseMenu::SetSWFText
                ((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),*(undefined8 *)(this + 0x338),
                 &local_280,0,0,0);
    }
    else {
      *(undefined1 *)(*(long *)(this + 0x2d0) + 0x103) = 1;
      if (*(long *)(this + 0x330) != 0) {
        *(undefined1 *)(*(long *)(this + 0x330) + 0x103) = 0;
      }
      BuySellComm::tag_Price::SetPriceProtectLength((tag_Price *)(this + 0x2c8),iVar4);
    }
  }
  (**(code **)(*(long *)this + 0x88))(this,1,1);
  gameswf::as_value::drop_refs((as_value *)&local_720);
  if (local_768 != (undefined8 **)0x0) {
    local_760 = local_768;
    operator_delete(local_768);
  }
  if ((long)local_740 < 0) {
    operator_delete(local_750);
  }
  if (local_728 < 0) {
    operator_delete(local_738);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_78) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}

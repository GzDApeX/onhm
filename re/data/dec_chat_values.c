// ==== SendChatMessage @ 100059a90 ====

/* WARNING: Removing unreachable block (ram,0x000100059ca4) */
/* WARNING: Type propagation algorithm not settling */
/* CGameSession::SendChatMessage(ChatSystem::MessageType, unsigned long long, char const*, char
   const*) */

void __thiscall
CGameSession::SendChatMessage
          (CGameSession *this,int param_2,undefined8 param_3,undefined8 param_4,char *param_5)

{
  ulong uVar1;
  char *******pppppppcVar2;
  size_t sVar3;
  int iVar4;
  long lVar5;
  long lVar6;
  size_t sVar7;
  ulong uVar8;
  undefined8 in_stack_fffffffffffffd00;
  undefined4 local_2b8 [2];
  void *local_2b0;
  undefined8 uStack_2a8;
  long lStack_2a0;
  void *local_298;
  undefined8 local_290;
  long lStack_288;
  void *local_280;
  undefined8 uStack_278;
  long local_270;
  void *pvStack_268;
  undefined8 uStack_260;
  long lStack_258;
  void *local_250;
  undefined8 uStack_248;
  long local_240;
  char *******local_238;
  ulong local_230;
  ulong local_228;
  undefined8 local_220;
  undefined8 uStack_218;
  undefined8 uStack_210;
  undefined8 uStack_208;
  undefined8 local_200;
  undefined8 uStack_1f8;
  undefined8 uStack_1f0;
  undefined8 uStack_1e8;
  undefined8 local_1e0;
  undefined8 uStack_1d8;
  undefined8 uStack_1d0;
  undefined8 uStack_1c8;
  undefined4 local_1c0;
  undefined **local_1b0;
  ulong local_1a8;
  int *local_1a0;
  undefined8 local_198;
  long local_190;
  ulong uStack_188;
  undefined2 local_180;
  int local_17c;
  undefined8 local_178;
  undefined2 uStack_170;
  long local_78;
  
  local_78 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (((param_2 - 7U < 0xfffffffe) || (this[0x650] != (CGameSession)0x1)) ||
     (this[0x631] != (CGameSession)0x1)) {
LAB_100059b60:
    local_238 = (char *******)0x0;
    local_230 = 0;
    local_228 = 0;
    iVar4 = FUN_10005a30c(param_4,&local_238);
    if (iVar4 == 0) {
      local_2b8[0] = 0;
      uStack_2a8 = 0;
      local_2b0 = (void *)0x0;
      local_298 = (void *)0x0;
      lStack_2a0 = 0;
      lStack_288 = 0;
      local_290 = 0;
      uStack_278 = 0;
      local_280 = (void *)0x0;
      pvStack_268 = (void *)0x0;
      local_270 = 0;
      lStack_258 = 0;
      uStack_260 = 0;
      uStack_248 = 0;
      local_250 = (void *)0x0;
      local_240 = 0;
      pppppppcVar2 = local_238;
      if (-1 < (long)local_228) {
        pppppppcVar2 = (char *******)&local_238;
      }
      iVar4 = ChineseContentPolicy::Evaluate((char *)pppppppcVar2,(Match *)local_2b8);
      if (iVar4 == 1) {
        if ((*(long *)PTR_s_instance_100f7db78 == 0) ||
           (lVar6 = *(long *)(*(long *)PTR_s_instance_100f7db78 + 0x3d0), lVar6 == 0)) {
          Game::SetWarning(*(Game **)PTR_s_instance_100f7db88,s__100c9136c,false,true,2,false);
        }
        else {
          DlgMsgBox::ShowMsg(lVar6,s__100c9136c,0,10,2,1,0,0,
                             CONCAT62((uint6)((ulong)in_stack_fffffffffffffd00 >> 0x10) &
                                      0xffffffffff00,1),"","",0,0x10,DAT_100fdb7f0,DAT_100fdb7f0,0);
        }
      }
      else {
        local_198 = 0;
        INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
        local_180 = 0x420;
        local_1b0 = &PTR_FUN_100e709f8;
        local_1a8 = 0x100;
        uVar8 = local_230;
        if (-1 < (long)local_228) {
          uVar8 = local_228 >> 0x38;
        }
        uStack_188 = 0xe;
        uStack_170 = (undefined2)uVar8;
        lVar6 = 0xe;
        uVar8 = uVar8 & 0xffff;
        local_1a0 = &local_17c;
        local_17c = param_2;
        local_178 = param_3;
        if (uVar8 != 0) {
          pppppppcVar2 = local_238;
          if (-1 < (long)local_228) {
            pppppppcVar2 = (char *******)&local_238;
          }
          uVar1 = uVar8 + 0xe;
          local_190 = lVar6;
          if (0x100 < uVar1) {
            (*(code *)PTR_FUN_100e70a10)(&local_1b0,uVar1);
          }
          if (uStack_188 < uVar1) {
            uStack_188 = uVar1;
          }
          _memcpy((void *)((long)local_1a0 + local_190),pppppppcVar2,uVar8);
          lVar6 = local_190 + uVar8;
        }
        local_190 = lVar6;
        if ((param_2 == 4) && (*(long *)(this + 0x5c0) != 0)) {
          local_1c0 = 0;
          uStack_1d8 = 0;
          local_1e0 = 0;
          uStack_1c8 = 0;
          uStack_1d0 = 0;
          uStack_1f8 = 0;
          local_200 = 0;
          uStack_1e8 = 0;
          uStack_1f0 = 0;
          uStack_218 = 0;
          local_220 = 0;
          uStack_208 = 0;
          uStack_210 = 0;
          _snprintf((char *)&local_220,99,"%d");
          sVar7 = _strlen((char *)&local_220);
          sVar3 = sVar7;
          if (0x27ff < sVar7) {
            sVar3 = 0x2800;
          }
          uVar8 = local_190 + 2;
          if (local_1a8 < uVar8) {
            (*(code *)local_1b0[3])(&local_1b0,uVar8);
          }
          if (uStack_188 < uVar8) {
            uStack_188 = uVar8;
          }
          *(short *)((long)local_1a0 + local_190) = (short)sVar3;
          local_190 = local_190 + 2;
          if (sVar7 != 0) {
            uVar8 = local_190 + sVar3;
            if (local_1a8 < uVar8) {
              (*(code *)local_1b0[3])(&local_1b0,uVar8);
            }
            if (uStack_188 < uVar8) {
              uStack_188 = uVar8;
            }
            _memcpy((void *)((long)local_1a0 + local_190),&local_220,sVar3);
            local_190 = local_190 + sVar3;
          }
        }
        else {
          sVar7 = _strlen(param_5);
          sVar3 = sVar7;
          if (0x27ff < sVar7) {
            sVar3 = 0x2800;
          }
          uVar8 = lVar6 + 2;
          if (local_1a8 < uVar8) {
            (*(code *)local_1b0[3])(&local_1b0,uVar8);
          }
          if (uStack_188 < uVar8) {
            uStack_188 = uVar8;
          }
          *(short *)((long)local_1a0 + local_190) = (short)sVar3;
          local_190 = local_190 + 2;
          if (sVar7 != 0) {
            uVar8 = local_190 + sVar3;
            if (local_1a8 < uVar8) {
              (*(code *)local_1b0[3])(&local_1b0,uVar8);
            }
            if (uStack_188 < uVar8) {
              uStack_188 = uVar8;
            }
            _memcpy((void *)((long)local_1a0 + local_190),param_5,sVar3);
            local_190 = local_190 + sVar3;
          }
        }
        CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_1b0);
        local_1b0 = &PTR_FUN_100e709f8;
        if ((local_1a0 != (int *)0x0) && (local_1a0 != &local_17c)) {
          operator_delete__(local_1a0);
        }
        INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
      }
      if (local_240 < 0) {
        operator_delete(local_250);
      }
      if (lStack_258 < 0) {
        operator_delete(pvStack_268);
      }
      if (local_270 < 0) {
        operator_delete(local_280);
      }
      if (lStack_288 < 0) {
        operator_delete(local_298);
      }
      if (lStack_2a0 < 0) {
        operator_delete(local_2b0);
      }
    }
    if ((long)local_228 < 0) {
      operator_delete(local_238);
    }
    if (*(long *)PTR____stack_chk_guard_100f7c500 == local_78) {
      return;
    }
  }
  else {
    uVar8 = *(ulong *)(this + 0x638);
    if (uVar8 != 0) {
      lVar5 = System::GetClientRealTime();
      lVar6 = lVar5 - *(long *)(this + 0x648);
      if (lVar6 == 0 || lVar5 < *(long *)(this + 0x648)) {
        lVar6 = 0;
      }
      if (uVar8 <= (ulong)(lVar6 + *(long *)(this + 0x640))) goto LAB_100059b60;
    }
    if (*(long *)PTR____stack_chk_guard_100f7c500 == local_78) {
      ShowChatMuteWarning(this);
      return;
    }
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}



// ==== HandleChatMessage @ 10005ba9c ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CGameSession::HandleChatMessage(INetPacket&) */

void __thiscall CGameSession::HandleChatMessage(CGameSession *this,INetPacket *param_1)

{
  bool bVar1;
  undefined8 *****pppppuVar2;
  undefined8 *****pppppuVar3;
  char *****pppppcVar4;
  uint uVar5;
  undefined *puVar6;
  bool bVar7;
  bool bVar8;
  int iVar9;
  int iVar10;
  ulong uVar11;
  CTableCache *pCVar12;
  undefined8 uVar13;
  void *pvVar14;
  undefined8 *****pppppuVar15;
  uint uVar16;
  ulong uVar17;
  long lVar18;
  uint uVar19;
  undefined4 uVar20;
  long lVar21;
  ulong uVar22;
  ulong uVar23;
  ulong uVar24;
  TextParserImpl *unaff_x19;
  TextParserImpl *pTVar25;
  void *unaff_x21;
  void *unaff_x24;
  uint uVar26;
  void *unaff_x25;
  undefined4 uVar27;
  MapInfo aMStack_ee0 [48];
  void *local_eb0;
  char local_e99;
  void *local_e98;
  char local_e81;
  undefined1 auStack_e60 [8];
  int local_e58;
  int local_e54;
  CreatureAppearance aCStack_d1c [4];
  undefined4 local_d18;
  undefined8 ****local_d00;
  undefined8 uStack_cf8;
  ulong local_cf0;
  void *local_ce8;
  undefined1 local_ce0;
  char local_cd1;
  undefined8 ****local_cd0;
  undefined8 local_cc8;
  ulong local_cc0;
  undefined8 ****local_cb8;
  undefined8 local_cb0;
  ulong local_ca8;
  char ****local_ca0;
  undefined8 local_c98;
  ulong local_c90;
  undefined8 ****local_c88;
  undefined8 uStack_c80;
  ulong local_c78;
  undefined1 auStack_c70 [1024];
  undefined8 local_870;
  undefined8 uStack_868;
  undefined8 local_860;
  undefined8 uStack_858;
  undefined8 local_850;
  undefined8 uStack_848;
  undefined8 local_840;
  undefined8 uStack_838;
  undefined8 local_830;
  undefined8 uStack_828;
  undefined8 local_820;
  undefined8 uStack_818;
  undefined8 local_810;
  undefined8 uStack_808;
  undefined8 local_800;
  undefined8 uStack_7f8;
  undefined1 auStack_468 [1024];
  long local_68;
  
  local_68 = *(long *)PTR____stack_chk_guard_100f7c500;
  uStack_c80 = 0;
  local_c88 = (undefined8 *****)0x0;
  local_c78 = 0;
  local_c98 = 0;
  local_ca0 = (char ****)0x0;
  local_c90 = 0;
  local_cb0 = 0;
  local_cb8 = (undefined8 *****)0x0;
  local_ca8 = 0;
  local_cc8 = 0;
  local_cd0 = (undefined8 *****)0x0;
  local_cc0 = 0;
  uVar11 = *(long *)(param_1 + 0x18) + 8;
  if (uVar11 <= *(ulong *)(param_1 + 0x28)) {
    unaff_x19 = *(TextParserImpl **)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar11;
  }
  uVar11 = DlgChatControl::IsPlayerMaskOff((ulonglong)unaff_x19);
  if ((uVar11 & 1) != 0) goto LAB_10005c73c;
  uVar19 = (uint)((ulong)unaff_x19 >> 0x20);
  if (((uVar19 ^ 0xffffffff) & 0x20a) == 0) {
    uVar11 = *(long *)(param_1 + 0x18) + 2;
    if (*(ulong *)(param_1 + 0x28) < uVar11) {
      uVar19 = 0;
      if ((long)local_c78 < 0) goto LAB_10005bbc8;
LAB_10005bb60:
      local_c88 = (undefined8 ****)((ulong)local_c88 & 0xffffffffffffff00);
      local_c78 = local_c78 & 0xffffffffffffff;
    }
    else {
      uVar19 = (uint)*(ushort *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
      *(ulong *)(param_1 + 0x18) = uVar11;
      if (-1 < (long)local_c78) goto LAB_10005bb60;
LAB_10005bbc8:
      *(undefined1 *)local_c88 = 0;
      uStack_c80 = 0;
    }
    if ((uVar19 != 0) &&
       (uVar11 = (ulong)uVar19,
       uVar11 <= (ulong)(*(long *)(param_1 + 0x28) - *(long *)(param_1 + 0x18)))) {
      if ((long)local_c78 < 0) {
        *(undefined1 *)local_c88 = 0;
        uStack_c80 = 0;
      }
      else {
        local_c88 = (undefined8 ****)((ulong)local_c88 & 0xffffffffffffff00);
        local_c78 = local_c78 & 0xffffffffffffff;
      }
      unaff_x21 = operator_new__(uVar11);
      unaff_x24 = (void *)(*(long *)(param_1 + 0x18) + uVar11);
      if (unaff_x24 <= *(void **)(param_1 + 0x28)) {
        _memcpy(unaff_x21,(void *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),uVar11);
        *(void **)(param_1 + 0x18) = unaff_x24;
      }
      std::string::append((char *)&local_c88,(ulong)unaff_x21);
      operator_delete__(unaff_x21);
    }
    if ((int)unaff_x19 == -1) {
      uStack_7f8 = 0;
      local_800 = 0;
      uStack_808 = 0;
      local_810 = 0;
      uStack_818 = 0;
      local_820 = 0;
      uStack_828 = 0;
      local_830 = 0;
      uStack_838 = 0;
      local_840 = 0;
      uStack_848 = 0;
      local_850 = 0;
      uStack_858 = 0;
      local_860 = 0;
      uStack_868 = 0;
      local_870 = 0;
      iVar9 = CDbStringMgr<String_Mail>::GetUtf8String
                        (0x200,&local_870,*(undefined4 *)PTR_m_curLang_100f7d578);
      if (iVar9 != 0) {
        std::string::assign((char *)&local_c88);
      }
    }
  }
  else if (((uVar19 ^ 0xffffffff) & 0x40a) == 0) {
    unaff_x21 = (void *)(ulong)*(uint *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 4;
    CDbStringMgr<String_Creature>::GetUtf8String
              (unaff_x21,auStack_468,*(undefined4 *)PTR_m_curLang_100f7d650);
    std::string::assign((char *)&local_c88);
  }
  pTVar25 = *(TextParserImpl **)PTR_s_instance_100f7db10;
  if (pTVar25 != (TextParserImpl *)0x0) {
    local_cd1 = '\b';
    local_ce8 = (void *)0x656d614e6d6f7266;
    local_ce0 = 0;
    if ((long)local_c78 < 0) {
      FUN_10000f614(&local_d00,local_c88,uStack_c80);
    }
    else {
      uStack_cf8 = uStack_c80;
      local_d00 = local_c88;
      local_cf0 = local_c78;
    }
    TextParserImpl::SetLocalMsg(pTVar25,&local_ce8,&local_d00);
    if ((long)local_cf0 < 0) {
      operator_delete(local_d00);
    }
    if (local_cd1 < '\0') {
      operator_delete(local_ce8);
    }
  }
  lVar21 = *(long *)(param_1 + 0x18);
  uVar11 = lVar21 + 8;
  uVar23 = *(ulong *)(param_1 + 0x28);
  if (uVar11 <= uVar23) {
    lVar18 = *(long *)(param_1 + 0x10);
    pTVar25 = *(TextParserImpl **)(lVar18 + lVar21);
    *(ulong *)(param_1 + 0x18) = uVar11;
    uVar19 = (uint)((ulong)pTVar25 >> 0x20);
    if (((uVar19 ^ 0xffffffff) & 0x20a) == 0) {
      if (uVar23 < lVar21 + 10U) {
        uVar19 = 0;
        if ((long)local_c90 < 0) goto LAB_10005bea4;
LAB_10005bd94:
        local_ca0 = (char ****)((ulong)local_ca0 & 0xffffffffffffff00);
        local_c90 = local_c90 & 0xffffffffffffff;
      }
      else {
        uVar19 = (uint)*(ushort *)(lVar18 + uVar11);
        *(ulong *)(param_1 + 0x18) = lVar21 + 10U;
        if (-1 < (long)local_c90) goto LAB_10005bd94;
LAB_10005bea4:
        *(char *)local_ca0 = '\0';
        local_c98 = 0;
      }
      if ((uVar19 != 0) &&
         (unaff_x21 = (void *)(ulong)uVar19,
         unaff_x21 <= (void *)(*(long *)(param_1 + 0x28) - *(long *)(param_1 + 0x18)))) {
        if ((long)local_c90 < 0) {
          *(char *)local_ca0 = '\0';
          local_c98 = 0;
        }
        else {
          local_ca0 = (char ****)((ulong)local_ca0 & 0xffffffffffffff00);
          local_c90 = local_c90 & 0xffffffffffffff;
        }
        unaff_x24 = operator_new__((ulong)unaff_x21);
        unaff_x25 = (void *)(*(long *)(param_1 + 0x18) + (long)unaff_x21);
        if (unaff_x25 <= *(void **)(param_1 + 0x28)) {
          _memcpy(unaff_x24,(void *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),
                  (size_t)unaff_x21);
          *(void **)(param_1 + 0x18) = unaff_x25;
        }
        std::string::append((char *)&local_ca0,(ulong)unaff_x24);
        operator_delete__(unaff_x24);
      }
      if ((int)pTVar25 == -1) {
        uStack_7f8 = 0;
        local_800 = 0;
        uStack_808 = 0;
        local_810 = 0;
        uStack_818 = 0;
        local_820 = 0;
        uStack_828 = 0;
        local_830 = 0;
        uStack_838 = 0;
        local_840 = 0;
        uStack_848 = 0;
        local_850 = 0;
        uStack_858 = 0;
        local_860 = 0;
        uStack_868 = 0;
        local_870 = 0;
        iVar9 = CDbStringMgr<String_Mail>::GetUtf8String
                          (0x200,&local_870,*(undefined4 *)PTR_m_curLang_100f7d578);
        if (iVar9 != 0) {
          std::string::assign((char *)&local_ca0);
        }
      }
    }
    else if (((uVar19 ^ 0xffffffff) & 0x40a) == 0) {
      if (lVar21 + 0xcU <= uVar23) {
        unaff_x21 = (void *)(ulong)*(uint *)(lVar18 + uVar11);
        *(ulong *)(param_1 + 0x18) = lVar21 + 0xcU;
      }
      CDbStringMgr<String_Creature>::GetUtf8String
                (unaff_x21,auStack_468,*(undefined4 *)PTR_m_curLang_100f7d650);
      std::string::assign((char *)&local_ca0);
    }
  }
  uVar17 = *(ulong *)(param_1 + 0x18);
  uVar11 = uVar17 + 4;
  uVar23 = *(ulong *)(param_1 + 0x28);
  if (uVar11 <= uVar23) {
    unaff_x21 = (void *)(ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar17);
    *(ulong *)(param_1 + 0x18) = uVar11;
    uVar17 = uVar11;
  }
  uVar11 = uVar17 + 2;
  if (uVar23 < uVar11) {
    uVar19 = 0;
    uVar11 = uVar17;
    if ((long)local_ca8 < 0) goto LAB_10005bdf4;
LAB_10005bdcc:
    local_cb8 = (undefined8 ****)((ulong)local_cb8 & 0xffffffffffffff00);
    local_ca8 = local_ca8 & 0xffffffffffffff;
  }
  else {
    uVar19 = (uint)*(ushort *)(*(long *)(param_1 + 0x10) + uVar17);
    *(ulong *)(param_1 + 0x18) = uVar11;
    if (-1 < (long)local_ca8) goto LAB_10005bdcc;
LAB_10005bdf4:
    *(undefined1 *)local_cb8 = 0;
    local_cb0 = 0;
    uVar23 = *(ulong *)(param_1 + 0x28);
    uVar11 = *(ulong *)(param_1 + 0x18);
  }
  if ((uVar19 != 0) && (unaff_x24 = (void *)(ulong)uVar19, unaff_x24 <= (void *)(uVar23 - uVar11)))
  {
    if ((long)local_ca8 < 0) {
      *(undefined1 *)local_cb8 = 0;
      local_cb0 = 0;
    }
    else {
      local_cb8 = (undefined8 ****)((ulong)local_cb8 & 0xffffffffffffff00);
      local_ca8 = local_ca8 & 0xffffffffffffff;
    }
    unaff_x25 = operator_new__((ulong)unaff_x24);
    uVar11 = *(long *)(param_1 + 0x18) + (long)unaff_x24;
    if (uVar11 <= *(ulong *)(param_1 + 0x28)) {
      _memcpy(unaff_x25,(void *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),
              (size_t)unaff_x24);
      *(ulong *)(param_1 + 0x18) = uVar11;
    }
    std::string::append((char *)&local_cb8,(ulong)unaff_x25);
    operator_delete__(unaff_x25);
    uVar23 = *(ulong *)(param_1 + 0x28);
    uVar11 = *(ulong *)(param_1 + 0x18);
  }
  uVar19 = (uint)unaff_x21;
  if ((uVar23 - uVar11 < 4) || (uVar17 = uVar11 + 4, uVar23 < uVar17)) {
    uVar27 = 0;
    uVar17 = uVar11;
    if (pTVar25 == (TextParserImpl *)0x0 && unaff_x19 == (TextParserImpl *)0x0) goto LAB_10005bf84;
LAB_10005bff0:
    if ((pTVar25 == (TextParserImpl *)0x0 && unaff_x19 == (TextParserImpl *)0x0) && (uVar19 == 0xe))
    {
      if (uVar23 - uVar11 == 0x18) {
        uVar17 = uVar11 + 4;
        if (uVar23 < uVar17) {
          bVar8 = uVar23 < uVar17;
          uVar26 = 0;
          uVar22 = uVar17;
          uVar24 = uVar17;
          uVar17 = uVar11;
          uVar16 = 0;
          if (bVar8) goto LAB_10005c1d8;
LAB_10005c024:
          iVar9 = *(int *)(*(long *)(param_1 + 0x10) + uVar17);
          *(ulong *)(param_1 + 0x18) = uVar24;
          uVar11 = (ulong)(iVar9 == 1);
          uVar22 = uVar24 + 4;
          if (uVar23 < uVar22) goto LAB_10005c1e8;
LAB_10005c044:
          uVar16 = (uint)uVar11;
          unaff_x25 = (void *)(ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar24);
          *(ulong *)(param_1 + 0x18) = uVar22;
          uVar11 = uVar22 + 4;
          uVar24 = uVar22;
          uVar22 = uVar11;
          if (uVar23 < uVar11) goto LAB_10005c1f8;
LAB_10005c05c:
          this = (CGameSession *)(ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar24);
          *(ulong *)(param_1 + 0x18) = uVar11;
          uVar22 = uVar11 + 4;
          uVar17 = uVar22;
          uVar24 = uVar11;
          if (uVar23 < uVar22) goto LAB_10005c208;
LAB_10005c074:
          unaff_x24 = (void *)(ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar24);
          *(ulong *)(param_1 + 0x18) = uVar17;
          uVar22 = uVar17 + 4;
          if (uVar23 < uVar22) goto LAB_10005c218;
LAB_10005c08c:
          uVar5 = *(uint *)(*(long *)(param_1 + 0x10) + uVar17);
          uVar23 = (ulong)uVar5;
          *(ulong *)(param_1 + 0x18) = uVar22;
          if ((int)uVar5 < 0x78) {
            if (uVar5 == 0x1e) {
              iVar9 = 0x2117;
            }
            else if (uVar5 == 0x3c) {
              iVar9 = 0x2116;
            }
            else {
LAB_10005c544:
              iVar9 = 0;
            }
          }
          else if (uVar5 == 0x78) {
            iVar9 = 0x2115;
          }
          else if (uVar5 == 0xf0) {
            iVar9 = 0x2113;
          }
          else {
            if (uVar5 != 0xb4) goto LAB_10005c544;
            iVar9 = 0x2114;
          }
        }
        else {
          iVar9 = *(int *)(*(long *)(param_1 + 0x10) + uVar11);
          *(ulong *)(param_1 + 0x18) = uVar17;
          bVar8 = iVar9 == 0x31434257;
          uVar26 = (uint)bVar8;
          uVar22 = uVar11 + 8;
          uVar24 = uVar22;
          uVar16 = (uint)bVar8;
          if (uVar22 <= uVar23) goto LAB_10005c024;
LAB_10005c1d8:
          uVar26 = uVar16;
          uVar24 = uVar17;
          if (uVar22 <= uVar23) goto LAB_10005c044;
LAB_10005c1e8:
          uVar16 = (uint)uVar11;
          uVar11 = uVar22;
          if (uVar22 <= uVar23) goto LAB_10005c05c;
LAB_10005c1f8:
          uVar17 = uVar22;
          uVar11 = uVar24;
          if (uVar22 <= uVar23) goto LAB_10005c074;
LAB_10005c208:
          uVar17 = uVar11;
          if (uVar22 <= uVar23) goto LAB_10005c08c;
LAB_10005c218:
          iVar9 = 0;
        }
        if ((uVar26 & uVar16) != 0) {
          pppppuVar15 = (undefined8 *****)0x0;
          uVar20 = 0xffffffff;
          uVar26 = (int)unaff_x25 - 0xef8;
          if ((uVar26 < 0xd) && ((1 << (ulong)(uVar26 & 0x1f) & 0x1809U) != 0)) {
            pppppuVar15 = (undefined8 *****)0x0;
            iVar10 = (int)uVar23;
            if (iVar10 < 0x78) {
              if ((iVar10 == 0x1e) || (iVar10 == 0x3c)) goto LAB_10005c3ec;
            }
            else if ((iVar10 == 0x78) || ((iVar10 == 0xf0 || (iVar10 == 0xb4)))) {
LAB_10005c3ec:
              iVar10 = CStringManager::TestString(iVar9);
              if (iVar10 != 0) {
                CreatureAppearance::CreatureAppearance(aCStack_d1c);
                FUN_1000459c4(auStack_e60);
                MapInfo::MapInfo(aMStack_ee0);
                _bzero(&local_870,0x400);
                _bzero(auStack_c70,0x400);
                puVar6 = PTR_s_instance_100f7da60;
                pCVar12 = DatabaseMgr::GetTable<CreatureAppearance>
                                    (*(DatabaseMgr **)PTR_s_instance_100f7da60);
                iVar10 = (**(code **)(*(long *)pCVar12 + 0x18))(pCVar12,unaff_x25,aCStack_d1c);
                if (iVar10 != 0) {
                  pCVar12 = DatabaseMgr::GetTable<Zone>(*(DatabaseMgr **)puVar6);
                  iVar10 = (**(code **)(*(long *)pCVar12 + 0x18))(pCVar12,this,auStack_e60);
                  if (iVar10 != 0) {
                    pCVar12 = DatabaseMgr::GetTable<MapInfo>(*(DatabaseMgr **)puVar6);
                    iVar10 = (**(code **)(*(long *)pCVar12 + 0x18))(pCVar12,unaff_x24,aMStack_ee0);
                    if ((((iVar10 != 0) && (local_e54 == (int)unaff_x24)) && (local_e58 == -1)) &&
                       ((iVar10 = CDbStringMgr<String_Creature>::GetUtf8String
                                            (local_d18,&local_870,0x400,
                                             *(undefined4 *)PTR_m_curLang_100f7d650), iVar10 != 0 &&
                        (iVar10 = CDbStringMgr<String_Zones>::GetUtf8String
                                            (this,auStack_c70,0x400,
                                             *(undefined4 *)PTR_m_curLang_100f7d5f0), iVar10 != 0)))
                       ) {
                      uVar13 = CStringManager::GetString(iVar9);
                      FUN_10005cbf8(uVar13,&local_870,auStack_c70,&local_cb8);
                    }
                  }
                }
                if (local_e81 < '\0') {
                  operator_delete(local_e98);
                }
                if (local_e99 < '\0') {
                  operator_delete(local_eb0);
                }
                FUN_1000458e8(auStack_e60);
              }
              goto LAB_10005c694;
            }
          }
          goto LAB_10005c69c;
        }
      }
LAB_10005c694:
      pppppuVar15 = (undefined8 *****)0x0;
      uVar20 = 0xffffffff;
    }
    else {
      if (0xe < uVar19) goto LAB_10005c73c;
      if ((uVar19 == 0xc) || (uVar19 == 5)) {
        uVar17 = uVar11 + 2;
        if (uVar23 < uVar17) {
          uVar22 = 0;
          uVar17 = uVar11;
        }
        else {
          uVar22 = (ulong)*(ushort *)(*(long *)(param_1 + 0x10) + uVar11);
          *(ulong *)(param_1 + 0x18) = uVar17;
        }
        if ((long)local_cc0 < 0) {
          *(undefined1 *)local_cd0 = 0;
          local_cc8 = 0;
          uVar17 = *(ulong *)(param_1 + 0x18);
          uVar23 = *(ulong *)(param_1 + 0x28);
        }
        else {
          local_cd0 = (undefined8 ****)((ulong)local_cd0 & 0xffffffffffffff00);
          local_cc0 = local_cc0 & 0xffffffffffffff;
        }
        if (((int)uVar22 != 0) && (uVar22 <= uVar23 - uVar17)) {
          if ((long)local_cc0 < 0) {
            *(undefined1 *)local_cd0 = 0;
            local_cc8 = 0;
          }
          else {
            local_cd0 = (undefined8 ****)((ulong)local_cd0 & 0xffffffffffffff00);
            local_cc0 = local_cc0 & 0xffffffffffffff;
          }
          pvVar14 = operator_new__(uVar22);
          uVar11 = *(long *)(param_1 + 0x18) + uVar22;
          if (uVar11 <= *(ulong *)(param_1 + 0x28)) {
            _memcpy(pvVar14,(void *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),uVar22);
            *(ulong *)(param_1 + 0x18) = uVar11;
          }
          std::string::append((char *)&local_cd0,(ulong)pvVar14);
          operator_delete__(pvVar14);
          uVar17 = *(ulong *)(param_1 + 0x18);
          uVar23 = *(ulong *)(param_1 + 0x28);
        }
        pppppuVar15 = (undefined8 *****)local_cd0;
        if (-1 < (long)local_cc0) {
          pppppuVar15 = &local_cd0;
        }
        uVar11 = uVar17 + 4;
        if (uVar23 < uVar11) {
          uVar20 = 0xffffffff;
          uVar11 = uVar17;
        }
        else {
          uVar20 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar17);
          *(ulong *)(param_1 + 0x18) = uVar11;
        }
      }
      else {
        pppppuVar15 = (undefined8 *****)0x0;
        uVar20 = 0xffffffff;
      }
      if ((uVar19 == 6) && (uVar11 + 4 <= uVar23)) {
        uVar20 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar11);
        *(ulong *)(param_1 + 0x18) = uVar11 + 4;
      }
    }
  }
  else {
    uVar27 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar11);
    *(ulong *)(param_1 + 0x18) = uVar17;
    uVar11 = uVar17;
    if (pTVar25 != (TextParserImpl *)0x0 || unaff_x19 != (TextParserImpl *)0x0) goto LAB_10005bff0;
LAB_10005bf84:
    uVar11 = uVar17;
    if (uVar19 != 9) goto LAB_10005bff0;
    if (uVar23 - uVar17 != 0x10) goto LAB_10005c694;
    uVar11 = uVar17 + 4;
    if (uVar23 < uVar11) {
      bVar1 = uVar23 < uVar11;
      bVar8 = false;
      uVar22 = uVar11;
      uVar24 = uVar11;
      uVar11 = uVar17;
      bVar7 = false;
      if (bVar1) goto LAB_10005c114;
LAB_10005bfb4:
      bVar8 = bVar7;
      iVar9 = *(int *)(*(long *)(param_1 + 0x10) + uVar11);
      *(ulong *)(param_1 + 0x18) = uVar24;
      uVar17 = (ulong)(iVar9 != 1);
      uVar22 = uVar24 + 4;
      if (uVar23 < uVar22) goto LAB_10005c124;
LAB_10005bfd4:
      uVar26 = (uint)uVar17;
      unaff_x24 = (void *)(ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar24);
      *(ulong *)(param_1 + 0x18) = uVar22;
      uVar11 = uVar22 + 4;
      uVar24 = uVar22;
    }
    else {
      iVar9 = *(int *)(*(long *)(param_1 + 0x10) + uVar17);
      *(ulong *)(param_1 + 0x18) = uVar11;
      bVar8 = iVar9 != 0x314e544d;
      uVar22 = uVar17 + 8;
      uVar24 = uVar22;
      bVar7 = bVar8;
      if (uVar22 <= uVar23) goto LAB_10005bfb4;
LAB_10005c114:
      uVar24 = uVar11;
      if (uVar22 <= uVar23) goto LAB_10005bfd4;
LAB_10005c124:
      uVar26 = (uint)uVar17;
      uVar11 = uVar22;
    }
    if (uVar11 <= uVar23) {
      unaff_x25 = (void *)(ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar24);
      *(ulong *)(param_1 + 0x18) = uVar11;
    }
    pppppuVar15 = (undefined8 *****)0x0;
    uVar20 = 0xffffffff;
    if ((!bVar8 && (uVar26 & 1) == 0) && (uVar26 = (uint)unaff_x25, uVar26 < 0x93a81)) {
      iVar9 = (int)unaff_x24;
      if (iVar9 - 0x2111U < 2) {
        if (uVar26 != 0) goto LAB_10005c3d4;
        if (iVar9 == 0x2112) {
          unaff_x25 = (void *)0x0;
          *(undefined2 *)(this + 0x5c8) = 0x100;
        }
        else {
          unaff_x25 = (void *)0x0;
        }
      }
      else if (iVar9 == 0x2110) {
        if (uVar26 == 0) goto LAB_10005c3d4;
      }
      else {
        if ((iVar9 != 0x210f) || (uVar26 == 0)) {
LAB_10005c3d4:
          pppppuVar15 = (undefined8 *****)0x0;
          goto LAB_10005c69c;
        }
        uVar16 = (uint)(((ulong)unaff_x25 & 0xffffffff) / 0x3c);
        if (uVar26 + uVar16 * -0x3c != 0) {
          uVar16 = (int)(((ulong)unaff_x25 & 0xffffffff) / 0x3c) + 1;
        }
        unaff_x25 = (void *)(ulong)uVar16;
      }
      iVar10 = CStringManager::TestString(iVar9);
      if (iVar10 != 0) {
        _snprintf((char *)&local_870,0x10,"%u");
        uVar13 = CStringManager::GetString(iVar9);
        iVar9 = FUN_10005c9f0(unaff_x24,unaff_x25,uVar13,&local_870,&local_cb8);
        if ((iVar9 != 0) &&
           (lVar21 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0), lVar21 != 0)) {
          pppppuVar15 = (undefined8 *****)local_cb8;
          if (-1 < (long)local_ca8) {
            pppppuVar15 = &local_cb8;
          }
          Hero::ReportError(pppppuVar15,ram0x000100fdb7f8,1,5000);
        }
      }
      goto LAB_10005c694;
    }
  }
LAB_10005c69c:
  puVar6 = PTR_s_instance_100f7db78;
  if (*(long *)PTR_s_instance_100f7db78 != 0) {
    pppppuVar2 = (undefined8 *****)local_c88;
    if (-1 < (long)local_c78) {
      pppppuVar2 = &local_c88;
    }
    pppppcVar4 = (char *****)local_ca0;
    if (-1 < (long)local_c90) {
      pppppcVar4 = &local_ca0;
    }
    pppppuVar3 = (undefined8 *****)local_cb8;
    if (-1 < (long)local_ca8) {
      pppppuVar3 = &local_cb8;
    }
    IGM::ReceiveMsg(*(long *)PTR_s_instance_100f7db78,unaff_x21,unaff_x19,pppppuVar2,pTVar25,
                    pppppcVar4,pppppuVar3,pppppuVar15,CONCAT44(uVar27,uVar20));
  }
  if (uVar19 == 2) {
    pppppcVar4 = (char *****)local_ca0;
    if (-1 < (long)local_c90) {
      pppppcVar4 = &local_ca0;
    }
    if (unaff_x19 != *(TextParserImpl **)(*(long *)PTR_s_instance_100f7dbe0 + 0x88)) {
      pTVar25 = unaff_x19;
    }
    DlgChatExpand::SetLastWhisper
              (*(DlgChatExpand **)(*(long *)puVar6 + 0x538),(ulonglong)pTVar25,(char *)pppppcVar4);
  }
LAB_10005c73c:
  if ((long)local_cc0 < 0) {
    operator_delete(local_cd0);
  }
  if ((long)local_ca8 < 0) {
    operator_delete(local_cb8);
  }
  if ((long)local_c90 < 0) {
    operator_delete(local_ca0);
  }
  if ((long)local_c78 < 0) {
    operator_delete(local_c88);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_68) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ==== HandleObjectValueUpdate @ 100025fb0 ====

/* CGameSession::HandleObjectValueUpdate(INetPacket&) */

void __thiscall CGameSession::HandleObjectValueUpdate(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  long *plVar2;
  ulong uVar3;
  
  uVar1 = *(long *)(param_1 + 0x18) + 8;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    uVar3 = *(ulong *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
    if (((uVar3 ^ 0xffffffffffffffff) & 0xa00000000) == 0) {
      plVar2 = (long *)ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,uVar3);
    }
    else {
      if (uVar3 >> 0x20 != 4) {
        return;
      }
      plVar2 = (long *)ItemStorage::GetItemByGuid
                                 (*(ItemStorage **)(*(long *)(this + 0x5c0) + 0x8900),uVar3);
    }
    if (plVar2 != (long *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x000100026044. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (**(code **)(*plVar2 + 0x20))(plVar2,param_1);
      return;
    }
  }
  return;
}



// ==== HandleGetExp @ 100025e74 ====

/* CGameSession::HandleGetExp(INetPacket&) */

void __thiscall CGameSession::HandleGetExp(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  undefined *puVar2;
  long *plVar3;
  ItemMsgPacket *pIVar4;
  ulong uVar5;
  int unaff_w21;
  byte bVar6;
  
  plVar3 = (long *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  uVar5 = *(ulong *)(param_1 + 0x18);
  uVar1 = uVar5 + 4;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    unaff_w21 = *(int *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar5 = uVar1;
  }
  if (*(ulong *)(param_1 + 0x28) < uVar5 + 1) {
    bVar6 = 0;
  }
  else {
    bVar6 = *(byte *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar5 + 1;
  }
  puVar2 = PTR_s_instance_100f7da90;
  if (unaff_w21 != 0) {
    pIVar4 = operator_new(0x28);
    *(undefined8 *)(pIVar4 + 8) = 0;
    *(undefined8 *)pIVar4 = 0;
    *(undefined8 *)(pIVar4 + 0x18) = 0;
    *(undefined8 *)(pIVar4 + 0x10) = 0;
    *(undefined8 *)(pIVar4 + 0x20) = 0;
    *(undefined4 *)pIVar4 = 0x11;
    *(int *)(pIVar4 + 4) = unaff_w21;
    Draw2dMsgMgr::AddMsgPack(*(Draw2dMsgMgr **)puVar2,pIVar4,false);
  }
  if ((bVar6 & 1) == 0) {
    return;
  }
  (**(code **)(*plVar3 + 0x370))(plVar3);
  if ((4 < *(uint *)(plVar3[3] + 0xc)) &&
     (plVar3 = *(long **)(*(long *)PTR_s_instance_100f7db78 + 0x5d0), plVar3 != (long *)0x0)) {
    (**(code **)(*plVar3 + 0x88))(plVar3,1,1);
  }
  pIVar4 = operator_new(0x28);
  *(undefined8 *)(pIVar4 + 8) = 0;
  *(undefined8 *)pIVar4 = 0;
  *(undefined8 *)(pIVar4 + 0x18) = 0;
  *(undefined8 *)(pIVar4 + 0x10) = 0;
  *(undefined8 *)(pIVar4 + 0x20) = 0;
  *(undefined4 *)pIVar4 = 0x12;
  Draw2dMsgMgr::AddMsgPack(*(Draw2dMsgMgr **)puVar2,pIVar4,false);
  return;
}



// ==== HandleMaxLevelInfo @ 1000263cc ====

/* CGameSession::HandleMaxLevelInfo(INetPacket&) */

void __thiscall CGameSession::HandleMaxLevelInfo(CGameSession *this,INetPacket *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
  *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 4;
  DlgStore::CallBackMaxFreeLevel(iVar1);
  return;
}




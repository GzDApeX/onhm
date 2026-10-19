// ==== ReceiveMsg @ 1001fcf74 ====

/* WARNING: Type propagation algorithm not settling */
/* DlgChatText::ReceiveMsg(ChatSystem::MessageType, unsigned long long, char const*, unsigned long
   long, char const*, char const*, char const*, int, unsigned int) */

void DlgChatText::ReceiveMsg
               (undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
               undefined8 param_5,undefined8 param_6,char *param_7,undefined8 param_8,
               undefined4 param_9)

{
  wchar_t wVar1;
  undefined *puVar2;
  int iVar3;
  uint uVar4;
  DlgChatText *this;
  ulong uVar5;
  CDirtyWordMgr *this_00;
  size_t sVar6;
  undefined8 *******pppppppuVar7;
  HyperlinkImpl *this_01;
  undefined8 *******pppppppuVar8;
  undefined8 *******pppppppuVar9;
  ulong uVar10;
  ulong uVar11;
  DlgChatControl *this_02;
  long *plVar12;
  bool bVar13;
  undefined4 uVar14;
  undefined1 auVar15 [16];
  undefined4 local_2110 [2];
  void *local_2108;
  undefined8 uStack_2100;
  long local_20f8;
  void *pvStack_20f0;
  undefined8 local_20e8;
  long lStack_20e0;
  void *local_20d8;
  undefined8 uStack_20d0;
  long local_20c8;
  void *pvStack_20c0;
  undefined8 local_20b8;
  long lStack_20b0;
  void *local_20a8;
  undefined8 uStack_20a0;
  long local_2098;
  undefined8 *******local_2090;
  ulong uStack_2088;
  undefined8 local_2080;
  wchar_t local_2078 [1024];
  undefined8 *******local_1078;
  ulong uStack_1070;
  undefined8 local_1068;
  long local_78;
  
  auVar15 = (*(code *)PTR____chkstk_darwin_100f7c490)();
  plVar12 = (long *)PTR_s_instance_100f7db78;
  this = auVar15._0_8_;
  local_78 = *(long *)PTR____stack_chk_guard_100f7c500;
  this_02 = *(DlgChatControl **)(*(long *)PTR_s_instance_100f7db78 + 0x288);
  if ((this_02 == (DlgChatControl *)0x0) ||
     (uVar5 = DlgChatControl::IsMessageChannelMaskOff(this_02), (uVar5 & 1) != 0))
  goto LAB_1001fd5c0;
  local_2090 = (undefined8 *******)0x0;
  uStack_2088 = 0;
  local_2080 = 0;
  if (param_7 == (char *)0x0) {
    uVar4 = 0;
LAB_1001fd1e4:
    pppppppuVar9 = local_2090;
    uVar5 = uStack_2088;
    if (-1 < (char)uVar4) {
      uVar5 = (ulong)uVar4;
    }
    uVar11 = uVar5 & 0xffffffff;
    if (0 < (int)uVar5) {
      pppppppuVar8 = local_2090;
      if (-1 < (char)uVar4) {
        pppppppuVar8 = &local_2090;
      }
      do {
        if (*(char *)((long)pppppppuVar8 + (uVar11 - 1)) != '\n') {
          iVar3 = (int)uVar11;
          uVar5 = uVar11;
          goto joined_r0x0001001fd254;
        }
        uVar11 = uVar11 - 1;
        uVar5 = uVar11;
      } while (0 < (int)uVar11);
    }
    iVar3 = (int)uVar5;
    if (uVar11 == 0) {
      if (uVar4 >> 7 != 0) {
        *(undefined1 *)local_2090 = 0;
        uStack_2088 = 0;
        goto LAB_1001fd33c;
      }
      local_2090 = (undefined8 *******)((ulong)local_2090 & 0xffffffffffffff00);
      local_2080 = local_2080 & 0xffffffffffffff;
      pppppppuVar9 = &local_2090;
    }
    else {
joined_r0x0001001fd254:
      if (uVar4 >> 7 == 0) {
        if (iVar3 < (int)uVar4) {
          pppppppuVar8 = &local_2090;
          uVar10 = (ulong)uVar4;
LAB_1001fd264:
          if ((ulong)(long)(int)uVar11 <= uVar10) {
            uVar10 = (long)(int)uVar11;
          }
          if (0x7ffffffffffffff6 < uVar10) {
                    /* WARNING: Subroutine does not return */
            FUN_100009bf0();
          }
          if (uVar10 < 0x17) {
            local_1068 = CONCAT17((char)uVar10,(undefined7)local_1068);
            pppppppuVar7 = &local_1078;
          }
          else {
            uVar5 = (uVar10 & 0x7ffffffffffffff8) + 8;
            uVar11 = 0x19;
            if (uVar5 != 0x18) {
              uVar11 = uVar5;
            }
            pppppppuVar7 = operator_new(uVar11);
            local_1068 = uVar11 | 0x8000000000000000;
            plVar12 = (long *)PTR_s_instance_100f7db78;
            local_1078 = pppppppuVar7;
            uStack_1070 = uVar10;
          }
          _memmove(pppppppuVar7,pppppppuVar8,uVar10);
          *(undefined1 *)((long)pppppppuVar7 + uVar10) = 0;
          if (uVar4 >> 7 != 0) {
            operator_delete(pppppppuVar9);
          }
          uStack_2088 = uStack_1070;
          local_2090 = local_1078;
          local_2080 = local_1068;
        }
      }
      else {
        pppppppuVar8 = local_2090;
        uVar10 = uStack_2088;
        if ((int)uVar5 < (int)uStack_2088) goto LAB_1001fd264;
      }
LAB_1001fd33c:
      pppppppuVar9 = local_2090;
      if (-1 < (long)local_2080) {
        pppppppuVar9 = &local_2090;
      }
    }
    uVar4 = DlgChatControl::OnMessageHandler
                      (this_02,auVar15._8_8_,param_3,param_4,param_5,param_6,pppppppuVar9,param_8,
                       param_9);
    if ((((byte)this_02[0x368] & 1) == 0) && (((uVar4 ^ 1) & 1) == 0)) {
      if ((*(long *)(this + 0x278) != 0) &&
         (((*(long *)(this + 0x270) != 0 && (*(long *)(*plVar12 + 0x288) != 0)) &&
          (this_01 = *(HyperlinkImpl **)(*(long *)(*plVar12 + 0x288) + 0x308),
          this_01 != (HyperlinkImpl *)0x0)))) {
        uVar14 = HyperlinkImpl::ConfigureAndUpdateSecondaryTextWindow
                           (this_01,*(float *)(this + 0x348),-9.0);
        *(undefined4 *)(this + 0x340) = uVar14;
        _AnchorTextChatToMaskBottom(this);
      }
      if (*(DlgChatPop **)(this + 600) != (DlgChatPop *)0x0) {
        pppppppuVar9 = local_2090;
        if (-1 < (long)local_2080) {
          pppppppuVar9 = &local_2090;
        }
        DlgChatPop::_SetChatBox
                  (*(DlgChatPop **)(this + 600),auVar15._8_8_,param_3,param_4,pppppppuVar9);
      }
      if ((*(byte *)(*(long *)(this + 0x268) + 0x103) & 1) == 0) {
        plVar12 = *(long **)(*plVar12 + 0x308);
        uVar5 = (**(code **)(*(long *)this_02 + 0xa0))(this_02);
        if (((uVar5 & 1) == 0) &&
           (uVar5 = (**(code **)(*plVar12 + 0xa0))(plVar12), (uVar5 & 1) == 0)) {
          DlgChatControl::SetTextInTextPad(this_02);
          (**(code **)(*(long *)this + 0x88))(this,1,1);
          *(undefined4 *)(this + 0x3dc) = 0;
          this[0x3d8] = (DlgChatText)0x1;
        }
      }
      else {
        if (this[0x3d8] == (DlgChatText)0x1) {
          *(undefined4 *)(this + 0x3dc) = 0;
        }
        else if (((this[0x3f4] != (DlgChatText)0x1) || (this[0x408] == (DlgChatText)0x1)) &&
                ((*(byte *)(*(long *)(this + 0x260) + 0x103) & 1) == 0)) {
          *(undefined4 *)(this + 0x3dc) = 0;
          this[0x3d8] = (DlgChatText)0x1;
        }
        if ((this[0x3e9] == (DlgChatText)0x1) && (((byte)this[1000] & 1) == 0)) {
          this[0x3e9] = (DlgChatText)0x0;
          local_2078[0]._0_2_ = 0;
          gameswf::as_value::set_double((as_value *)local_2078,100.0);
          plVar12 = *(long **)(this + 0x268);
          FUN_100194b68(&local_1078,"_alpha");
          (**(code **)(*plVar12 + 0x38))(plVar12,&local_1078,local_2078);
          FUN_1000c8eac(&local_1078);
          gameswf::as_value::set_double((as_value *)local_2078,0.0);
          plVar12 = *(long **)(this + 0x2b0);
          if (plVar12 != (long *)0x0) {
            FUN_100194b68(&local_1078,"_alpha");
            (**(code **)(*plVar12 + 0x38))(plVar12,&local_1078,local_2078);
            FUN_1000c8eac(&local_1078);
          }
          gameswf::as_value::drop_refs((as_value *)local_2078);
        }
      }
    }
  }
  else {
    if ((8 < (int)auVar15._8_4_) && ((auVar15._8_4_ & 0xfffffffe) != 0xc)) {
      std::string::assign((char *)&local_2090);
LAB_1001fd1e0:
      uVar4 = (uint)local_2080._7_1_;
      goto LAB_1001fd1e4;
    }
    local_2110[0] = 0;
    uStack_2100 = 0;
    local_2108 = (void *)0x0;
    pvStack_20f0 = (void *)0x0;
    local_20f8 = 0;
    lStack_20e0 = 0;
    local_20e8 = 0;
    uStack_20d0 = 0;
    local_20d8 = (void *)0x0;
    pvStack_20c0 = (void *)0x0;
    local_20c8 = 0;
    lStack_20b0 = 0;
    local_20b8 = 0;
    uStack_20a0 = 0;
    local_20a8 = (void *)0x0;
    local_2098 = 0;
    iVar3 = ChineseContentPolicy::Evaluate(param_7,(Match *)local_2110);
    if (iVar3 != 1) {
      this_00 = (CDirtyWordMgr *)CDirtyWordMgr::Get();
      CDirtyWordMgr::FilterBadWord(this_00,param_7,(char *)&local_1078,0x1000,false,true);
      utf82unicodeForDisplay((char *)&local_1078,local_2078,0x400);
      sVar6 = _wcslen(local_2078);
      puVar2 = PTR_s_instance_100f7dba8;
      if ((sVar6 & 0x3fffffffffffffff) != 0) {
        bVar13 = false;
        uVar5 = 1;
        uVar11 = 0;
        do {
          uVar10 = uVar5;
          wVar1 = local_2078[uVar11];
          if ((((wVar1 != L' ') && (wVar1 != L'\x3000')) && (L' ' < wVar1)) &&
             ((wVar1 != L'\xa0' &&
              (uVar5 = TTFMgr::checkTTFChar(*(TTFMgr **)puVar2,wVar1), (uVar5 & 1) == 0)))) {
            local_2078[uVar11] = L'□';
            bVar13 = true;
          }
          sVar6 = _wcslen(local_2078);
          plVar12 = (long *)PTR_s_instance_100f7db78;
          uVar5 = (ulong)((int)uVar10 + 1);
          uVar11 = uVar10;
        } while (uVar10 < (ulong)((long)(sVar6 << 2) >> 2));
        if (bVar13) {
          unicode2utf8(local_2078,(char *)&local_1078,0x1000);
        }
      }
      std::string::assign((char *)&local_2090);
      if (local_2098 < 0) {
        operator_delete(local_20a8);
      }
      if (lStack_20b0 < 0) {
        operator_delete(pvStack_20c0);
      }
      if (local_20c8 < 0) {
        operator_delete(local_20d8);
      }
      if (lStack_20e0 < 0) {
        operator_delete(pvStack_20f0);
      }
      if (local_20f8 < 0) {
        operator_delete(local_2108);
      }
      goto LAB_1001fd1e0;
    }
    if (local_2098 < 0) {
      operator_delete(local_20a8);
    }
    if (lStack_20b0 < 0) {
      operator_delete(pvStack_20c0);
    }
    if (local_20c8 < 0) {
      operator_delete(local_20d8);
    }
    if (lStack_20e0 < 0) {
      operator_delete(pvStack_20f0);
    }
    if (local_20f8 < 0) {
      operator_delete(local_2108);
    }
  }
  if ((long)local_2080 < 0) {
    operator_delete(local_2090);
  }
LAB_1001fd5c0:
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_78) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}

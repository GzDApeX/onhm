// ==== HandleLoginResp @ 10001dbf8 ====

/* CGameSession::HandleLoginResp(INetPacket&) */

void __thiscall CGameSession::HandleLoginResp(CGameSession *this,INetPacket *param_1)

{
  undefined *puVar1;
  undefined *puVar2;
  uint uVar3;
  int iVar4;
  char *pcVar5;
  DlgLogin *pDVar6;
  ulong uVar7;
  long *plVar8;
  CGameSession *pCVar9;
  int iVar10;
  undefined8 *puVar11;
  int iVar12;
  ulong unaff_x20;
  long lVar13;
  undefined **local_190;
  undefined8 uStack_188;
  undefined8 local_180;
  undefined8 uStack_178;
  undefined8 local_170;
  undefined8 uStack_168;
  undefined2 local_160;
  undefined2 uStack_15e;
  undefined4 uStack_15c;
  undefined4 uStack_158;
  undefined4 uStack_154;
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
  undefined7 uStack_a8;
  undefined1 local_a1;
  undefined7 uStack_a0;
  undefined8 uStack_99;
  long local_58;
  
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  uVar7 = *(long *)(param_1 + 0x18) + 4;
  if (uVar7 <= *(ulong *)(param_1 + 0x28)) {
    unaff_x20 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar7;
  }
  puVar2 = PTR_s_instance_100f7db88;
  lVar13 = *(long *)(*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x110) + 0x58);
  uVar3 = IsResumeTokenCheckWindow(this);
  iVar12 = (int)unaff_x20;
  if ((iVar12 == 0x4009) && (uVar3 != 0)) {
    ClearResumeTokenCheckWindow(this);
    InvalidateRuntimeCredentials((char *)this);
    puVar11 = (undefined8 *)PTR_s_instance_100f7db80;
    if (*(long *)PTR_s_instance_100f7db80 != 0) {
      pcVar5 = *(char **)(*(long *)PTR_s_instance_100f7db80 + 600);
joined_r0x00010001e0c0:
      PTR_s_instance_100f7db80 = (undefined *)puVar11;
      if (pcVar5 != (char *)0x0) {
        DlgLogin::InvalidateRuntimeGameSession(pcVar5);
      }
    }
LAB_10001deec:
    if (*(IGM **)PTR_s_instance_100f7db78 != (IGM *)0x0) {
      if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
        IGM::ReceivePlayerKicked(*(IGM **)PTR_s_instance_100f7db78,true,0x3103);
        return;
      }
      goto LAB_10001e38c;
    }
    if ((LGM *)*puVar11 != (LGM *)0x0) {
      if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
        LGM::ReceivePlayerKicked((LGM *)*puVar11,true,0x3103);
        return;
      }
      goto LAB_10001e38c;
    }
  }
  else if ((iVar12 == 0x4001 & uVar3) == 1) {
    ClearResumeTokenCheckWindow(this);
LAB_10001dd50:
    puVar1 = PTR_s_instance_100f7db80;
    if ((*(long *)(this + 0x116e8) == 0) || (lVar13 == 0)) {
      if (*(long *)(this + 0x116e8) != 0) goto LAB_10001de94;
    }
    else {
      if (*(int *)(lVar13 + 8) == 5) {
        if (iVar12 == 0x4001) {
          _s_accountLevel = *(undefined4 *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
          *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 4;
          _printf("CGameSession::HandleLoginResp: autoreconn: level:%d\n");
          local_180 = (undefined4 *)((ulong)local_180 & 0xffffffffffffff);
          local_190 = (undefined **)((ulong)local_190 & 0xffffffffffffff00);
          WebLog(this,4,0,&local_190,0);
          if ((long)local_180 < 0) {
            operator_delete(local_190);
          }
          this[0x630] = (CGameSession)0x1;
          _puts("\t\t!!!RECONNECT MSG: RECEIVE LoginResp SendSelectCharacter");
          if (__canPlay == '\x01') {
            uStack_178 = 0;
            local_160 = 0x43;
            INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
            local_190 = &PTR_FUN_100e709f8;
            uStack_188 = 0x100;
            uStack_15c = (undefined4)*(undefined8 *)(*(long *)(this + 0x116e8) + 0x98);
            uStack_158 = (undefined4)
                         ((ulong)*(undefined8 *)(*(long *)(this + 0x116e8) + 0x98) >> 0x20);
            uStack_168 = 8;
            local_170 = 8;
            local_180 = &uStack_15c;
            CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_190);
            local_190 = &PTR_FUN_100e709f8;
            if ((local_180 != (undefined4 *)0x0) && (local_180 != &uStack_15c)) {
              operator_delete__(local_180);
            }
            INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
          }
        }
        else {
          _printf("\t\t!!!RECONNECT MSG: RECEIVE LoginResp ERROR %d\n");
          if ((iVar12 - 0x4004U < 6) && ((1 << (ulong)(iVar12 - 0x4004U & 0x1f) & 0x29U) != 0)) {
            InvalidateRuntimeCredentials((char *)this);
            puVar11 = (undefined8 *)PTR_s_instance_100f7db80;
            if (*(long *)PTR_s_instance_100f7db80 != 0) {
              pcVar5 = *(char **)(*(long *)PTR_s_instance_100f7db80 + 600);
              goto joined_r0x00010001e0c0;
            }
            goto LAB_10001deec;
          }
          FUN_10001e3dc(&local_190,"");
          WebLog(this,4,unaff_x20,&local_190,0);
          if (local_180._7_1_ < '\0') {
            operator_delete(local_190);
          }
          uStack_99 = 0;
          uStack_a0 = 0;
          uStack_b8 = 0;
          local_c0 = 0;
          uStack_a8 = 0;
          local_a1 = 0;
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
          uStack_154 = 0;
          local_160 = 0;
          uStack_15e = 0;
          uStack_15c = 0;
          uStack_148 = 0;
          uStack_150 = 0;
          uStack_178 = 0;
          local_180 = (undefined4 *)0x0;
          uStack_168 = 0;
          local_170 = 0;
          iVar4 = 0x4009;
          if (iVar12 != 0x400a) {
            iVar4 = iVar12;
          }
          uStack_188 = 0;
          local_190 = (undefined **)0x0;
          GetSafeErrorMessage(iVar4,&local_190,0xff);
          Game::SetWarning(*(Game **)puVar2,(char *)&local_190,true,true,0,false);
          DropReconnectMgr(this);
          if (*(IGM **)(*(long *)puVar2 + 0x178) != (IGM *)0x0) {
            IGM::SetReconnectMsg(*(IGM **)(*(long *)puVar2 + 0x178),0,true,true);
          }
        }
        goto LAB_10001e358;
      }
LAB_10001de94:
      if ((iVar12 - 0x4004U < 6) && ((1 << (ulong)(iVar12 - 0x4004U & 0x1f) & 0x29U) != 0)) {
        InvalidateRuntimeCredentials((char *)this);
        puVar11 = (undefined8 *)PTR_s_instance_100f7db80;
        if (*(long *)PTR_s_instance_100f7db80 != 0) {
          pcVar5 = *(char **)(*(long *)PTR_s_instance_100f7db80 + 600);
          goto joined_r0x00010001e0c0;
        }
        goto LAB_10001deec;
      }
    }
    if (iVar12 == 0x4001) {
      uVar7 = *(long *)(param_1 + 0x18) + 4;
      if (uVar7 <= *(ulong *)(param_1 + 0x28)) {
        unaff_x20 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
        *(ulong *)(param_1 + 0x18) = uVar7;
      }
      _s_accountLevel = (undefined4)unaff_x20;
      this[0x630] = (CGameSession)0x1;
      SendGetAccountGoldCount(this);
      _printf("CGameSession::HandleLoginResp: level:%d\n");
      local_180 = (undefined4 *)((ulong)local_180 & 0xffffffffffffff);
      local_190 = (undefined **)((ulong)local_190 & 0xffffffffffffff00);
      WebLog(this,4,0,&local_190,0);
      if ((long)local_180 < 0) {
        operator_delete(local_190);
      }
      if (*(LGM **)(*(long *)puVar2 + 0x180) != (LGM *)0x0) {
        LGM::SetPlayerQueueOver(*(LGM **)(*(long *)puVar2 + 0x180),true);
        SendGetPriceOfRuneConsumptionList(this);
        if (this[0x118c8] == (CGameSession)0x1) {
          pCVar9 = this + 0x118d0;
          if ((char)this[0x118e7] < '\0') {
            if (*(long *)(this + 0x118d8) != 0) {
              pCVar9 = *(CGameSession **)pCVar9;
              goto LAB_10001e320;
            }
          }
          else if (this[0x118e7] != (CGameSession)0x0) {
LAB_10001e320:
            SendCreateCharacter((char *)this,(uchar)pCVar9,(uchar)this[0x118e8],
                                (ushort)(byte)this[0x118e9],(uchar)*(undefined2 *)(this + 0x118ea),
                                (uchar)this[0x118ec],(uchar)this[0x118ed],(uchar)this[0x118ee],
                                (uchar)*(undefined2 *)(this + 0x118ef));
            goto LAB_10001e358;
          }
        }
        SendReqListCharacter(this);
      }
    }
    else {
      if ((*(long *)PTR_s_instance_100f7db80 == 0) ||
         (pDVar6 = *(DlgLogin **)(*(long *)PTR_s_instance_100f7db80 + 600),
         pDVar6 == (DlgLogin *)0x0)) {
        iVar4 = 0;
      }
      else {
        iVar4 = DlgLogin::IsLoginAttemptInFlight(pDVar6);
      }
      local_180 = (undefined4 *)((ulong)local_180 & 0xffffffffffffff);
      local_190 = (undefined **)((ulong)local_190 & 0xffffffffffffff00);
      WebLog(this,4,unaff_x20,&local_190,0);
      if ((long)local_180 < 0) {
        operator_delete(local_190);
      }
      _printf("CGameSession::HandleLoginResp: fail: gError:%d\n");
      this[0x118c8] = (CGameSession)0x0;
      uStack_99 = 0;
      uStack_a0 = 0;
      uStack_b8 = 0;
      local_c0 = 0;
      uStack_a8 = 0;
      local_a1 = 0;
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
      uStack_154 = 0;
      local_160 = 0;
      uStack_15e = 0;
      uStack_15c = 0;
      uStack_148 = 0;
      uStack_150 = 0;
      uStack_178 = 0;
      local_180 = (undefined4 *)0x0;
      uStack_168 = 0;
      local_170 = 0;
      uStack_188 = 0;
      local_190 = (undefined **)0x0;
      if (iVar12 < 0x400a) {
        uVar7 = unaff_x20;
        if (iVar12 == 0x4004) goto LAB_10001e17c;
        iVar10 = 0x4007;
LAB_10001e170:
        uVar7 = unaff_x20;
        if (iVar12 == iVar10) goto LAB_10001e17c;
        GetSafeErrorMessage(unaff_x20,&local_190,0xff);
        if (iVar12 != 0x4002) goto LAB_10001e190;
        _g_lastErrorMsgShowed = 0;
        _g_lastErrorCode = iVar12;
        onhm_ios_auth::RejectWorldVersion();
      }
      else {
        uVar7 = 0x4009;
        if (iVar12 != 0x400a) {
          iVar10 = 0x4011;
          goto LAB_10001e170;
        }
LAB_10001e17c:
        GetSafeErrorMessage(uVar7,&local_190,0xff);
LAB_10001e190:
        _g_lastErrorMsgShowed = 1;
        _g_lastErrorCode = iVar12;
      }
      Game::SetWarning(*(Game **)puVar2,(char *)&local_190,false,true,0,false);
      if (*(UIWaitMgr **)PTR_s_instance_100f7dbe8 != (UIWaitMgr *)0x0) {
        UIWaitMgr::CancelAll(*(UIWaitMgr **)PTR_s_instance_100f7dbe8);
      }
      if (this[0x118c8] == (CGameSession)0x1) {
        this[0x118c8] = (CGameSession)0x0;
        if ((*(long *)puVar1 != 0) &&
           (plVar8 = *(long **)(*(long *)puVar1 + 0x2c8), plVar8 != (long *)0x0)) {
          (**(code **)(*plVar8 + 0x88))(plVar8,1,1);
          goto LAB_10001e358;
        }
      }
      if (iVar4 == 0) {
        BackToCharacterList(this);
      }
      else {
        ReturnToLogin((void *)0x0);
      }
    }
  }
  else {
    if ((((iVar12 != 0x4012) || (*(long *)PTR_s_instance_100f7db80 == 0)) ||
        (pDVar6 = *(DlgLogin **)(*(long *)PTR_s_instance_100f7db80 + 600), pDVar6 == (DlgLogin *)0x0
        )) || (iVar4 = DlgLogin::IsLoginAttemptInFlight(pDVar6), iVar4 == 0)) goto LAB_10001dd50;
    local_180 = (undefined4 *)((ulong)local_180 & 0xffffffffffffff);
    local_190 = (undefined **)((ulong)local_190 & 0xffffffffffffff00);
    WebLog(this,4,0x4012,&local_190,0);
    if ((long)local_180 < 0) {
      operator_delete(local_190);
    }
    DlgLogin::AbortInteractiveLoginWithError((uint)pDVar6,(char *)0x4012);
  }
LAB_10001e358:
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
    return;
  }
LAB_10001e38c:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

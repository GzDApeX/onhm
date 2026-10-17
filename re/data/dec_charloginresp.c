// ==== HandleCharacterLoginResp @ 10001e728 ====

/* CGameSession::HandleCharacterLoginResp(INetPacket&) */

undefined8 * __thiscall
CGameSession::HandleCharacterLoginResp(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  undefined *puVar2;
  uint uVar3;
  int iVar4;
  char *pcVar5;
  undefined8 *puVar6;
  Hero *this_00;
  void *pvVar7;
  undefined8 *extraout_x0;
  ulong uVar8;
  long *plVar9;
  ulong unaff_x21;
  ulonglong uVar10;
  undefined8 uVar11;
  ulong uVar12;
  long lVar13;
  ulong uVar14;
  undefined8 in_stack_fffffffffffffe10;
  undefined8 local_1a8;
  undefined4 local_1a0;
  undefined8 local_198;
  undefined4 local_190;
  char local_181;
  void *local_180;
  undefined8 uStack_178;
  ulong local_170;
  undefined8 uStack_168;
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
  undefined8 local_110;
  undefined8 uStack_108;
  undefined8 uStack_100;
  undefined8 uStack_f8;
  undefined8 local_f0;
  undefined8 uStack_e8;
  undefined8 uStack_e0;
  undefined8 uStack_d8;
  undefined8 local_d0;
  undefined8 uStack_c8;
  undefined8 uStack_c0;
  undefined8 uStack_b8;
  undefined8 local_b0;
  undefined8 uStack_a8;
  undefined8 uStack_a0;
  undefined7 uStack_98;
  undefined1 local_91;
  undefined7 uStack_90;
  undefined8 uStack_89;
  long local_78;
  
  local_78 = *(long *)PTR____stack_chk_guard_100f7c500;
  uVar12 = *(long *)(param_1 + 0x18) + 4;
  if (uVar12 <= *(ulong *)(param_1 + 0x28)) {
    unaff_x21 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar12;
  }
  UIWaitMgr::CancelWait(*(UIWaitMgr **)PTR_s_instance_100f7dbe8,0x43);
  puVar2 = PTR_s_instance_100f7db88;
  lVar13 = *(long *)(*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x110) + 0x58);
  uVar3 = IsResumeTokenCheckWindow(this);
  iVar4 = (int)unaff_x21;
  if ((iVar4 == 0x4009) && (uVar3 != 0)) {
    ClearResumeTokenCheckWindow(this);
    InvalidateRuntimeCredentials((char *)this);
    puVar2 = PTR_s_instance_100f7db80;
    if ((*(long *)PTR_s_instance_100f7db80 != 0) &&
       (pcVar5 = *(char **)(*(long *)PTR_s_instance_100f7db80 + 600), pcVar5 != (char *)0x0)) {
      DlgLogin::InvalidateRuntimeGameSession(pcVar5);
    }
    if (*(IGM **)PTR_s_instance_100f7db78 != (IGM *)0x0) {
      if (*(long *)PTR____stack_chk_guard_100f7c500 == local_78) {
        puVar6 = (undefined8 *)
                 IGM::ReceivePlayerKicked(*(IGM **)PTR_s_instance_100f7db78,true,0x3103);
        return puVar6;
      }
      goto LAB_10001f1a0;
    }
    puVar6 = (undefined8 *)0x0;
    if (*(LGM **)puVar2 != (LGM *)0x0) {
      if (*(long *)PTR____stack_chk_guard_100f7c500 == local_78) {
        puVar6 = (undefined8 *)LGM::ReceivePlayerKicked(*(LGM **)puVar2,true,0x3103);
        return puVar6;
      }
      goto LAB_10001f1a0;
    }
  }
  else {
    if ((iVar4 == 0x4001 & uVar3) == 1) {
      ClearResumeTokenCheckWindow(this);
    }
    if (((*(long *)(this + 0x116e8) == 0) || (lVar13 == 0)) || (*(int *)(lVar13 + 8) != 5)) {
      if (iVar4 == 0x4008) {
        if (*(long *)PTR____stack_chk_guard_100f7c500 == local_78) {
          uVar3 = _puts("\t\t!!!RECONNECT MSG: RECEIVE LoginResp QUEUE");
          return (undefined8 *)(ulong)uVar3;
        }
        goto LAB_10001f1a0;
      }
      if (iVar4 == 0x4001) {
        Game::UnloadCurrentWorld(*(Game **)puVar2);
        if (*(LGM **)(*(long *)puVar2 + 0x180) != (LGM *)0x0) {
          LGM::DestoryLoginModel(*(LGM **)(*(long *)puVar2 + 0x180));
          LGM::EnableEnter(*(LGM **)(*(long *)puVar2 + 0x180),true);
        }
        this_00 = operator_new(0x8bb0);
        Hero::Hero(this_00,0x120a);
        *(Hero **)(this + 0x5c0) = this_00;
        local_170 = local_170 & 0xffffffffffffff;
        local_180 = (void *)((ulong)local_180 & 0xffffffffffffff00);
        WebLog(this,5,0,&local_180,0);
        if ((long)local_170 < 0) {
          operator_delete(local_180);
        }
        this[0x5e8] = (CGameSession)0x1;
        local_198 = (void *)0x0;
        local_190 = 0;
        uStack_178 = 0;
        uVar8 = *(ulong *)(param_1 + 0x18);
        uVar12 = uVar8 + 8;
        uVar14 = *(ulong *)(param_1 + 0x28);
        if (uVar14 < uVar12) {
          uVar10 = 0;
          uVar12 = uVar8;
        }
        else {
          uVar10 = *(ulonglong *)(*(long *)(param_1 + 0x10) + uVar8);
          *(ulong *)(param_1 + 0x18) = uVar12;
        }
        uVar8 = uVar12 + 2;
        if (uVar8 <= uVar14) {
          *(ulong *)(param_1 + 0x18) = uVar8;
          uVar12 = uVar8;
        }
        uVar8 = uVar12 + 4;
        if (uVar8 <= uVar14) {
          local_198 = (void *)(ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar12);
          *(ulong *)(param_1 + 0x18) = uVar8;
          uVar1 = uVar12 + 8;
          uVar12 = uVar8;
          uVar8 = uVar1;
        }
        uVar1 = uVar8;
        if (uVar8 <= uVar14) {
          local_198 = (void *)CONCAT44(*(undefined4 *)(*(long *)(param_1 + 0x10) + uVar12),
                                       SUB84(local_198,0));
          *(ulong *)(param_1 + 0x18) = uVar8;
          uVar1 = uVar8 + 4;
          uVar12 = uVar8;
        }
        if (uVar1 <= uVar14) {
          local_190 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar12);
          *(ulong *)(param_1 + 0x18) = uVar1;
          uVar12 = uVar1;
        }
        uVar8 = uVar12 + 2;
        if (uVar14 < uVar8) {
          local_180 = (void *)0x0;
          local_170 = 0;
        }
        else {
          uVar12 = (ulong)*(ushort *)(*(long *)(param_1 + 0x10) + uVar12);
          *(ulong *)(param_1 + 0x18) = uVar8;
          local_180 = (void *)0x0;
          local_170 = 0;
          if ((uVar12 != 0) && (uVar12 <= uVar14 - uVar8)) {
            pvVar7 = operator_new__(uVar12);
            if (uVar8 + uVar12 <= uVar14) {
              _memcpy(pvVar7,(void *)(*(long *)(param_1 + 0x10) + uVar8),uVar12);
              *(ulong *)(param_1 + 0x18) = uVar8 + uVar12;
            }
            std::string::append((char *)&local_180,(ulong)pvVar7);
            operator_delete__(pvVar7);
          }
        }
        (**(code **)(**(long **)(this + 0x5c0) + 0x68))(*(long **)(this + 0x5c0),&local_198);
        lVar13 = *(long *)(this + 0x5c0);
        *(ulonglong *)(lVar13 + 8) = uVar10;
        std::string::assign((char *)(lVar13 + 0x1d8));
        (**(code **)(**(long **)(this + 0x5c0) + 0x98))(*(long **)(this + 0x5c0),1);
        Game::EnterGame(*(Game **)puVar2,uVar10);
        puVar6 = (undefined8 *)SendGetGuildMemberInfo(this);
        goto LAB_10001f020;
      }
      uStack_89 = 0;
      uStack_90 = 0;
      uStack_a8 = 0;
      local_b0 = 0;
      uStack_98 = 0;
      local_91 = 0;
      uStack_a0 = 0;
      uStack_c8 = 0;
      local_d0 = 0;
      uStack_b8 = 0;
      uStack_c0 = 0;
      uStack_e8 = 0;
      local_f0 = 0;
      uStack_d8 = 0;
      uStack_e0 = 0;
      uStack_108 = 0;
      local_110 = 0;
      uStack_f8 = 0;
      uStack_100 = 0;
      uStack_118 = 0;
      local_120 = 0;
      uStack_138 = 0;
      local_140 = 0;
      uStack_128 = 0;
      uStack_130 = 0;
      uStack_158 = 0;
      local_160 = 0;
      uStack_148 = 0;
      uStack_150 = 0;
      uStack_178 = 0;
      local_180 = (void *)0x0;
      uStack_168 = 0;
      local_170 = 0;
      GetSafeErrorMessage(unaff_x21,&local_180,0xff);
      local_181 = '\0';
      local_198 = (void *)((ulong)local_198 & 0xffffffffffffff00);
      WebLog(this,5,unaff_x21,&local_198,0);
      if (local_181 < '\0') {
        operator_delete(local_198);
      }
      if (iVar4 == 0x4010) {
        _g_lastErrorCode = 0x4010;
      }
      else if ((iVar4 == 0x400f) && (lVar13 = *(long *)PTR_s_instance_100f7db80, lVar13 != 0)) {
        uVar11 = *(undefined8 *)(lVar13 + 0x278);
        puVar6 = operator_new(0x20);
        *puVar6 = &PTR_FUN_100e70a98;
        puVar6[1] = DlgCreatePlayer::MsgBoxCallback;
        puVar6[2] = 0;
        puVar6[3] = uVar11;
        lVar13 = *(long *)(lVar13 + 0x2a8);
        if (lVar13 != 0) {
          uVar11 = CStringManager::GetString(0x266);
          puVar6 = (undefined8 *)
                   DlgMsgBox::ShowMsg(lVar13,uVar11,puVar6,6,2,0,0,0,
                                      CONCAT62((uint6)((ulong)in_stack_fffffffffffffe10 >> 0x10) &
                                               0xffffffffff00,0x101),"","",0,0x10,DAT_100fda8b0,
                                      DAT_100fda8b0,0);
        }
        goto LAB_10001f12c;
      }
      Game::SetWarning(*(Game **)puVar2,(char *)&local_180,true,true,0,false);
      if (*(LGM **)(*(long *)puVar2 + 0x180) != (LGM *)0x0) {
        LGM::EnableEnter(*(LGM **)(*(long *)puVar2 + 0x180),true);
      }
      puVar6 = (undefined8 *)(**(code **)(*(long *)this + 0x20))(this);
    }
    else if (iVar4 == 0x4001) {
      this[0x5e8] = (CGameSession)0x1;
      local_1a8 = 0;
      local_1a0 = 0;
      uStack_178 = 0;
      uVar8 = *(ulong *)(param_1 + 0x18);
      uVar12 = uVar8 + 8;
      uVar14 = *(ulong *)(param_1 + 0x28);
      if (uVar14 < uVar12) {
        lVar13 = 0;
        uVar12 = uVar8;
      }
      else {
        lVar13 = *(long *)(*(long *)(param_1 + 0x10) + uVar8);
        *(ulong *)(param_1 + 0x18) = uVar12;
      }
      uVar8 = uVar12 + 2;
      if (uVar14 < uVar8) {
        uVar3 = 0;
        uVar8 = uVar12;
      }
      else {
        uVar3 = (uint)*(ushort *)(*(long *)(param_1 + 0x10) + uVar12);
        *(ulong *)(param_1 + 0x18) = uVar8;
      }
      uVar12 = uVar8 + 4;
      if (uVar12 <= uVar14) {
        local_1a8 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar8);
        *(ulong *)(param_1 + 0x18) = uVar12;
        uVar1 = uVar8 + 8;
        uVar8 = uVar12;
        uVar12 = uVar1;
      }
      uVar1 = uVar12;
      if (uVar12 <= uVar14) {
        local_1a8 = CONCAT44(*(undefined4 *)(*(long *)(param_1 + 0x10) + uVar8),
                             (undefined4)local_1a8);
        *(ulong *)(param_1 + 0x18) = uVar12;
        uVar1 = uVar12 + 4;
        uVar8 = uVar12;
      }
      if (uVar1 <= uVar14) {
        local_1a0 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar8);
        *(ulong *)(param_1 + 0x18) = uVar1;
        uVar8 = uVar1;
      }
      uVar12 = uVar8 + 2;
      if (uVar14 < uVar12) {
        local_180 = (void *)0x0;
        local_170 = 0;
      }
      else {
        uVar8 = (ulong)*(ushort *)(*(long *)(param_1 + 0x10) + uVar8);
        *(ulong *)(param_1 + 0x18) = uVar12;
        local_180 = (void *)0x0;
        local_170 = 0;
        if ((uVar8 != 0) && (uVar8 <= uVar14 - uVar12)) {
          pvVar7 = operator_new__(uVar8);
          if (uVar12 + uVar8 <= uVar14) {
            _memcpy(pvVar7,(void *)(*(long *)(param_1 + 0x10) + uVar12),uVar8);
            *(ulong *)(param_1 + 0x18) = uVar12 + uVar8;
          }
          std::string::append((char *)&local_180,(ulong)pvVar7);
          operator_delete__(pvVar7);
        }
      }
      if ((*(long *)(this + 0x5c0) == 0) || (*(long *)(*(long *)(this + 0x5c0) + 8) != lVar13)) {
        (**(code **)(*(long *)this + 0x20))(this);
        DropReconnectMgr(this);
        _puts("\t\t!!!RECONNECT MSG: RECEIVE CharacterLoginResp ERROR NO HERO OR MAPID WRONG");
        puVar6 = (undefined8 *)Game::SetLogout(*(Game **)puVar2);
      }
      else {
        _puts("\t\t!!!RECONNECT MSG: RECEIVE CharacterLoginResp OK");
        FUN_10001e3dc(&local_198,"");
        WebLog(this,5,0,&local_198,0);
        if (local_181 < '\0') {
          operator_delete(local_198);
        }
        (**(code **)(**(long **)(this + 0x5c0) + 0x68))(*(long **)(this + 0x5c0),&local_1a8);
        std::string::assign((char *)(*(long *)(this + 0x5c0) + 0x1d8));
        (**(code **)(**(long **)(this + 0x5c0) + 0x98))(*(long **)(this + 0x5c0),1);
        if (*(uint *)(*(long *)(this + 0x5c0) + 0x1c4) != uVar3) {
          Game::UnloadCurrentWorld(*(Game **)puVar2);
        }
        SendGetGuildMemberInfo(this);
        if (*(long *)PTR_s_instance_100f7dba0 != 0) {
          plVar9 = *(long **)(*(long *)PTR_s_instance_100f7dba0 + 0x240);
          iVar4 = (**(code **)(*plVar9 + 0xa0))(plVar9);
          if ((((iVar4 != 0) && (*(int *)((long)plVar9 + 0xc7c) == 0)) &&
              ((iVar4 = CStoreLotto::GetCurEffState((CStoreLotto *)(plVar9 + 0x67)), iVar4 == -1 ||
               (iVar4 = CStoreLotto::GetCurEffState((CStoreLotto *)(plVar9 + 0x67)), iVar4 == 0))))
             && (iVar4 = CStoreLotto::GetCurNumBox((CStoreLotto *)(plVar9 + 0x67)), iVar4 < 1)) {
            CStoreLotto::SetNeedRefresh((CStoreLotto *)(plVar9 + 0x67),true);
          }
        }
        puVar6 = (undefined8 *)0x0;
        if (*(CLeaderBoard **)PTR_s_instance_100f7da78 != (CLeaderBoard *)0x0) {
          CLeaderBoard::Reset(*(CLeaderBoard **)PTR_s_instance_100f7da78);
          puVar6 = (undefined8 *)SendGetDailyEventList(*(CGameSession **)PTR_s_instance_100f7da70);
        }
      }
LAB_10001f020:
      if ((long)local_170 < 0) {
        operator_delete(local_180);
        puVar6 = extraout_x0;
      }
    }
    else {
      uStack_89 = 0;
      uStack_90 = 0;
      uStack_a8 = 0;
      local_b0 = 0;
      uStack_98 = 0;
      local_91 = 0;
      uStack_a0 = 0;
      uStack_c8 = 0;
      local_d0 = 0;
      uStack_b8 = 0;
      uStack_c0 = 0;
      uStack_e8 = 0;
      local_f0 = 0;
      uStack_d8 = 0;
      uStack_e0 = 0;
      uStack_108 = 0;
      local_110 = 0;
      uStack_f8 = 0;
      uStack_100 = 0;
      uStack_118 = 0;
      local_120 = 0;
      uStack_138 = 0;
      local_140 = 0;
      uStack_128 = 0;
      uStack_130 = 0;
      uStack_158 = 0;
      local_160 = 0;
      uStack_148 = 0;
      uStack_150 = 0;
      uStack_178 = 0;
      local_180 = (void *)0x0;
      uStack_168 = 0;
      local_170 = 0;
      GetSafeErrorMessage(unaff_x21,&local_180,0xff);
      uVar12 = unaff_x21;
      _printf("\t\t!!!RECONNECT MSG: RECEIVE CharacterLoginResp ERROR %d\n");
      local_181 = '\0';
      local_198 = (void *)((ulong)local_198 & 0xffffffffffffff00);
      WebLog(this,5,unaff_x21,&local_198,0);
      if (local_181 < '\0') {
        operator_delete(local_198);
      }
      if (iVar4 == 0x400f) {
        lVar13 = *(long *)PTR_s_instance_100f7db80;
        if (lVar13 == 0) goto LAB_10001f0dc;
        uVar11 = *(undefined8 *)(lVar13 + 0x278);
        puVar6 = operator_new(0x20);
        *puVar6 = &PTR_FUN_100e70a98;
        puVar6[1] = DlgCreatePlayer::MsgBoxCallback;
        puVar6[2] = 0;
        puVar6[3] = uVar11;
        lVar13 = *(long *)(lVar13 + 0x2a8);
        if (lVar13 != 0) {
          uVar11 = CStringManager::GetString(0x266);
          puVar6 = (undefined8 *)
                   DlgMsgBox::ShowMsg(lVar13,uVar11,puVar6,6,2,0,0,0,
                                      CONCAT62((uint6)(uVar12 >> 0x10) & 0xffffffffff00,0x101),"",""
                                      ,0,0x10,DAT_100fda8b0,DAT_100fda8b0,0);
        }
      }
      else if (iVar4 == 0x4006) {
        puVar6 = (undefined8 *)
                 ReconnectMgr::OnReConenectResp(*(ReconnectMgr **)(this + 0x116e8),0x4006);
      }
      else {
LAB_10001f0dc:
        Game::SetWarning(*(Game **)puVar2,(char *)&local_180,true,true,0,false);
        (**(code **)(*(long *)this + 0x20))(this);
        DropReconnectMgr(this);
        puVar6 = (undefined8 *)0x0;
        if (*(IGM **)(*(long *)puVar2 + 0x178) != (IGM *)0x0) {
          puVar6 = (undefined8 *)
                   IGM::SetReconnectMsg(*(IGM **)(*(long *)puVar2 + 0x178),0,true,true);
        }
      }
    }
  }
LAB_10001f12c:
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_78) {
    return puVar6;
  }
LAB_10001f1a0:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}




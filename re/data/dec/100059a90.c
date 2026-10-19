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

// ==== SendJoinLocalChannel @ 100041218 ====

/* CGameSession::SendJoinLocalChannel(float, float, float) */

void __thiscall
CGameSession::SendJoinLocalChannel(CGameSession *this,float param_1,float param_2,float param_3)

{
  ulong uVar1;
  ulong uVar2;
  ulong uVar3;
  undefined8 *****pppppuVar4;
  undefined2 uVar5;
  undefined8 ****local_320;
  ulong local_318;
  ulong local_310;
  int local_308 [80];
  undefined8 local_1c8;
  ulong local_1c0;
  undefined2 *local_1b8;
  undefined8 uStack_1b0;
  long local_1a8;
  ulong uStack_1a0;
  undefined2 local_198;
  undefined2 local_194 [130];
  char acStack_90 [32];
  long local_70;
  
  local_70 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (this[0x3fc] == (CGameSession)0x1 && *(long *)PTR_s_instance_100f7dbc0 != 0) {
    local_1c8 = (undefined **)CONCAT44(param_2,param_1);
    local_1c0 = CONCAT44(local_1c0._4_4_,param_3);
    ZoneMgr::GetTopZoneForLoading(local_308,*(long *)PTR_s_instance_100f7dbc0,&local_1c8);
    if ((local_308[0] != 0) && (local_308[0] != *(int *)(this + 0x3f8))) {
      if (0 < *(int *)(this + 0x3f8)) {
        _sprintf(acStack_90,"%d");
        local_320 = (undefined8 *****)0x0;
        local_318 = 0;
        local_310 = 0;
        std::string::append((char *)&local_320);
        local_198 = 0x888;
        INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
        uVar2 = local_318;
        if (-1 < (long)local_310) {
          uVar2 = local_310 >> 0x38;
        }
        uStack_1b0 = 0;
        local_1c8 = &PTR_FUN_100e709f8;
        local_1c0 = 0x100;
        uVar5 = (undefined2)uVar2;
        uStack_1a0 = 2;
        local_1a8 = 2;
        uVar2 = uVar2 & 0xffff;
        local_1b8 = local_194;
        local_194[0] = uVar5;
        if (uVar2 != 0) {
          pppppuVar4 = (undefined8 *****)local_320;
          if (-1 < (long)local_310) {
            pppppuVar4 = &local_320;
          }
          uVar1 = uVar2 + 2;
          if (0xfe < uVar2) {
            uVar3 = uVar1;
            if (uVar1 < 0x201) {
              uVar3 = 0x200;
            }
            local_1b8 = operator_new__(uVar3);
            *local_1b8 = uVar5;
            local_1c0 = uVar3;
          }
          uStack_1a0 = uVar1;
          _memcpy(local_1b8 + 1,pppppuVar4,uVar2);
          local_1a8 = local_1a8 + uVar2;
        }
        CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_1c8);
        local_1c8 = &PTR_FUN_100e709f8;
        if ((local_1b8 != (undefined2 *)0x0) && (local_1b8 != local_194)) {
          operator_delete__(local_1b8);
        }
        INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
        if ((long)local_310 < 0) {
          operator_delete(local_320);
        }
      }
      *(int *)(this + 0x3f8) = local_308[0];
      _sprintf(acStack_90,"%d");
      local_320 = (undefined8 *****)0x0;
      local_318 = 0;
      local_310 = 0;
      std::string::append((char *)&local_320);
      local_198 = 0x886;
      INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
      uVar2 = local_318;
      if (-1 < (long)local_310) {
        uVar2 = local_310 >> 0x38;
      }
      uStack_1b0 = 0;
      local_1c8 = &PTR_FUN_100e709f8;
      local_1c0 = 0x100;
      uVar5 = (undefined2)uVar2;
      uStack_1a0 = 2;
      local_1a8 = 2;
      uVar2 = uVar2 & 0xffff;
      local_1b8 = local_194;
      local_194[0] = uVar5;
      if (uVar2 != 0) {
        pppppuVar4 = (undefined8 *****)local_320;
        if (-1 < (long)local_310) {
          pppppuVar4 = &local_320;
        }
        uVar1 = uVar2 + 2;
        if (0xfe < uVar2) {
          uVar3 = uVar1;
          if (uVar1 < 0x201) {
            uVar3 = 0x200;
          }
          local_1b8 = operator_new__(uVar3);
          *local_1b8 = uVar5;
          local_1c0 = uVar3;
        }
        uStack_1a0 = uVar1;
        _memcpy(local_1b8 + 1,pppppuVar4,uVar2);
        local_1a8 = local_1a8 + uVar2;
      }
      CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_1c8);
      local_1c8 = &PTR_FUN_100e709f8;
      if ((local_1b8 != (undefined2 *)0x0) && (local_1b8 != local_194)) {
        operator_delete__(local_1b8);
      }
      INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
      if ((long)local_310 < 0) {
        operator_delete(local_320);
      }
    }
    FUN_1000458e8(local_308);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_70) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

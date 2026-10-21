// ==== SendLeaveLocalChannel @ 100041590 ====

/* CGameSession::SendLeaveLocalChannel() */

void __thiscall CGameSession::SendLeaveLocalChannel(CGameSession *this)

{
  ulong uVar1;
  ulong uVar2;
  undefined8 ***pppuVar3;
  ulong uVar4;
  undefined2 uVar5;
  ZoneMgr *this_00;
  undefined8 **local_318;
  ulong local_310;
  ulong local_308;
  int local_300 [80];
  undefined **local_1c0;
  ulong local_1b8;
  undefined2 *local_1b0;
  undefined8 local_1a8;
  long local_1a0;
  ulong uStack_198;
  undefined2 local_190;
  undefined2 local_18c [130];
  char acStack_88 [32];
  long local_68;
  
  local_68 = *(long *)PTR____stack_chk_guard_100f7c500;
  this_00 = *(ZoneMgr **)PTR_s_instance_100f7dbc0;
  if (this_00 != (ZoneMgr *)0x0) {
    FUN_1000459c4(local_300);
    ZoneMgr::GetZoneByID(this_00,*(uint *)(this + 0x3f8),(Zone *)local_300);
    if (local_300[0] != 0) {
      _sprintf(acStack_88,"%d");
      local_318 = (undefined8 ***)0x0;
      local_310 = 0;
      local_308 = 0;
      std::string::append((char *)&local_318);
      local_1a8 = 0;
      local_190 = 0x888;
      INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
      uVar2 = local_310;
      if (-1 < (long)local_308) {
        uVar2 = local_308 >> 0x38;
      }
      local_1c0 = &PTR_FUN_100e709f8;
      local_1b8 = 0x100;
      uVar5 = (undefined2)uVar2;
      uStack_198 = 2;
      local_1a0 = 2;
      uVar2 = uVar2 & 0xffff;
      local_1b0 = local_18c;
      local_18c[0] = uVar5;
      if (uVar2 != 0) {
        pppuVar3 = (undefined8 ***)local_318;
        if (-1 < (long)local_308) {
          pppuVar3 = &local_318;
        }
        uVar1 = uVar2 + 2;
        if (0xfe < uVar2) {
          uVar4 = uVar1;
          if (uVar1 < 0x201) {
            uVar4 = 0x200;
          }
          local_1b0 = operator_new__(uVar4);
          *local_1b0 = uVar5;
          local_1b8 = uVar4;
        }
        uStack_198 = uVar1;
        _memcpy(local_1b0 + 1,pppuVar3,uVar2);
        local_1a0 = local_1a0 + uVar2;
      }
      CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_1c0);
      local_1c0 = &PTR_FUN_100e709f8;
      if ((local_1b0 != (undefined2 *)0x0) && (local_1b0 != local_18c)) {
        operator_delete__(local_1b0);
      }
      INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
      if ((long)local_308 < 0) {
        operator_delete(local_318);
      }
    }
    FUN_1000458e8(local_300);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

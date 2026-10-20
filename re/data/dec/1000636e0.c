// ==== SendArenaGetSearchFromTopList @ 1000636e0 ====

/* CGameSession::SendArenaGetSearchFromTopList(std::string, bool) */

void __thiscall
CGameSession::SendArenaGetSearchFromTopList
          (CGameSession *this,undefined8 *param_2,undefined1 param_3)

{
  ulong uVar1;
  undefined8 *puVar2;
  ulong uVar3;
  byte bVar4;
  undefined2 uVar5;
  ulong uVar6;
  undefined **local_1a8;
  ulong local_1a0;
  undefined2 *local_198;
  undefined8 local_190;
  long local_188;
  ulong uStack_180;
  undefined2 local_178;
  undefined2 local_174 [130];
  long local_70;
  
  local_70 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (*(long *)(this + 0x5c0) != 0) {
    local_190 = 0;
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
    local_178 = 0x81a;
    bVar4 = *(byte *)((long)param_2 + 0x17);
    uVar6 = param_2[1];
    if (-1 < (char)bVar4) {
      uVar6 = (ulong)bVar4;
    }
    local_1a8 = &PTR_FUN_100e709f8;
    local_1a0 = 0x100;
    uVar5 = (undefined2)uVar6;
    uStack_180 = 2;
    local_188 = 2;
    uVar6 = uVar6 & 0xffff;
    local_198 = local_174;
    local_174[0] = uVar5;
    if (uVar6 == 0) {
      uVar6 = 3;
    }
    else {
      puVar2 = (void *)*param_2;
      if (-1 < (char)bVar4) {
        puVar2 = param_2;
      }
      uVar1 = uVar6 + 2;
      if (0xfe < uVar6) {
        uVar3 = uVar1;
        if (uVar1 < 0x201) {
          uVar3 = 0x200;
        }
        local_198 = operator_new__(uVar3);
        *local_198 = uVar5;
        local_1a0 = uVar3;
      }
      uStack_180 = uVar1;
      _memcpy(local_198 + 1,puVar2,uVar6);
      local_188 = local_188 + uVar6;
      uVar6 = local_188 + 1;
      if (local_1a0 < uVar6) {
        (*(code *)local_1a8[3])(&local_1a8,uVar6);
      }
    }
    if (uStack_180 < uVar6) {
      uStack_180 = uVar6;
    }
    *(undefined1 *)((long)local_198 + local_188) = param_3;
    local_188 = local_188 + 1;
    CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_1a8);
    local_1a8 = &PTR_FUN_100e709f8;
    if ((local_198 != (undefined2 *)0x0) && (local_198 != local_174)) {
      operator_delete__(local_198);
    }
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_70) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}

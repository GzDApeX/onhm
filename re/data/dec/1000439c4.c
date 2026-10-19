// ==== SendChatGetPlayerInfo @ 1000439c4 ====

/* CGameSession::SendChatGetPlayerInfo(std::string) */

void __thiscall CGameSession::SendChatGetPlayerInfo(CGameSession *this,undefined8 *param_2)

{
  ulong uVar1;
  ulong uVar2;
  undefined8 *puVar3;
  ulong uVar4;
  byte bVar5;
  undefined2 uVar6;
  undefined **local_1a0;
  ulong local_198;
  undefined2 *local_190;
  undefined8 local_188;
  long local_180;
  ulong uStack_178;
  undefined2 local_170;
  undefined2 local_16c [130];
  long local_68;
  
  local_68 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (*(long *)(this + 0x5c0) != 0) {
    local_188 = 0;
    local_170 = 0;
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
    bVar5 = *(byte *)((long)param_2 + 0x17);
    uVar2 = param_2[1];
    if (-1 < (char)bVar5) {
      uVar2 = (ulong)bVar5;
    }
    local_1a0 = &PTR_FUN_100e709f8;
    local_198 = 0x100;
    uVar6 = (undefined2)uVar2;
    uStack_178 = 2;
    local_180 = 2;
    uVar2 = uVar2 & 0xffff;
    local_190 = local_16c;
    local_16c[0] = uVar6;
    if (uVar2 != 0) {
      puVar3 = (void *)*param_2;
      if (-1 < (char)bVar5) {
        puVar3 = param_2;
      }
      uVar1 = uVar2 + 2;
      if (0xfe < uVar2) {
        uVar4 = uVar1;
        if (uVar1 < 0x201) {
          uVar4 = 0x200;
        }
        local_190 = operator_new__(uVar4);
        *local_190 = uVar6;
        local_198 = uVar4;
      }
      uStack_178 = uVar1;
      _memcpy(local_190 + 1,puVar3,uVar2);
      local_180 = local_180 + uVar2;
    }
    local_170 = 0x425;
    CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_1a0);
    local_1a0 = &PTR_FUN_100e709f8;
    if ((local_190 != (undefined2 *)0x0) && (local_190 != local_16c)) {
      operator_delete__(local_190);
    }
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

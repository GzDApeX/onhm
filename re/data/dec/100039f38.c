// ==== SendGuildChangeTip @ 100039f38 ====

/* CGameSession::SendGuildChangeTip(char const*) */

void __thiscall CGameSession::SendGuildChangeTip(CGameSession *this,char *param_1)

{
  size_t sVar1;
  ulong uVar2;
  int iVar3;
  undefined2 uVar4;
  size_t sVar5;
  ulong uVar6;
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
  if ((*(long *)(this + 0x5c0) != 0) &&
     (iVar3 = *(int *)(*(long *)(this + 0x5c0) + 0x2b40), iVar3 != 0)) {
    local_188 = 0;
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
    local_1a0 = &PTR_FUN_100e709f8;
    local_170 = 0x86c;
    sVar5 = _strlen(param_1);
    sVar1 = sVar5;
    if (0x27ff < sVar5) {
      sVar1 = 0x2800;
    }
    local_198 = 0x100;
    uVar4 = (undefined2)sVar1;
    uStack_178 = 2;
    local_180 = 2;
    local_190 = local_16c;
    local_16c[0] = uVar4;
    if (sVar5 == 0) {
      uVar6 = 6;
    }
    else {
      uVar6 = sVar1 + 2;
      if (0xfe < sVar5) {
        uVar2 = uVar6;
        if (uVar6 < 0x201) {
          uVar2 = 0x200;
        }
        local_190 = operator_new__(uVar2);
        *local_190 = uVar4;
        local_198 = uVar2;
      }
      uStack_178 = uVar6;
      _memcpy(local_190 + 1,param_1,sVar1);
      local_180 = local_180 + sVar1;
      uVar6 = local_180 + 4;
      if (local_198 < uVar6) {
        (*(code *)local_1a0[3])(&local_1a0,uVar6);
      }
    }
    if (uStack_178 < uVar6) {
      uStack_178 = uVar6;
    }
    *(int *)((long)local_190 + local_180) = iVar3;
    local_180 = local_180 + 4;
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

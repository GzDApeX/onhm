// ==== SendAddGuild @ 100039318 ====

/* CGameSession::SendAddGuild(char const*, unsigned long long) */

void __thiscall CGameSession::SendAddGuild(CGameSession *this,char *param_1,ulonglong param_2)

{
  long lVar1;
  size_t sVar2;
  ulong uVar3;
  undefined4 uVar4;
  undefined2 uVar5;
  size_t sVar6;
  ulong uVar7;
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
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
    local_1a0 = &PTR_FUN_100e709f8;
    local_170 = 0x856;
    sVar6 = _strlen(param_1);
    sVar2 = sVar6;
    if (0x27ff < sVar6) {
      sVar2 = 0x2800;
    }
    local_198 = 0x100;
    uVar5 = (undefined2)sVar2;
    uStack_178 = 2;
    local_180 = 2;
    local_190 = local_16c;
    local_16c[0] = uVar5;
    if (sVar6 == 0) {
      uVar7 = 10;
    }
    else {
      uVar7 = sVar2 + 2;
      if (0xfe < sVar6) {
        uVar3 = uVar7;
        if (uVar7 < 0x201) {
          uVar3 = 0x200;
        }
        local_190 = operator_new__(uVar3);
        *local_190 = uVar5;
        local_198 = uVar3;
      }
      uStack_178 = uVar7;
      _memcpy(local_190 + 1,param_1,sVar2);
      local_180 = local_180 + sVar2;
      uVar7 = local_180 + 8;
      if (local_198 < uVar7) {
        (*(code *)local_1a0[3])(&local_1a0,uVar7);
      }
    }
    if (uStack_178 < uVar7) {
      uStack_178 = uVar7;
    }
    *(ulonglong *)((long)local_190 + local_180) = param_2;
    lVar1 = local_180 + 8;
    uVar4 = *(undefined4 *)(*(long *)(*(long *)(this + 0x5c0) + 0x18) + 0xc);
    uVar7 = local_180 + 0xc;
    local_180 = lVar1;
    if (local_198 < uVar7) {
      (*(code *)local_1a0[3])(&local_1a0,uVar7);
    }
    if (uStack_178 < uVar7) {
      uStack_178 = uVar7;
    }
    *(undefined4 *)((long)local_190 + local_180) = uVar4;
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

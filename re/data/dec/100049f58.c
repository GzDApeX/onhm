// ==== SendLogon @ 100049f58 ====

/* CGlobalSession::SendLogon(std::string const&, std::string const&) */

void __thiscall CGlobalSession::SendLogon(CGlobalSession *this,string *param_1,string *param_2)

{
  ulong uVar1;
  string *psVar2;
  string sVar3;
  undefined2 uVar4;
  ulong uVar5;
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
  local_190 = 0;
  local_178 = 0;
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
  sVar3 = param_1[0x17];
  uVar6 = *(ulong *)(param_1 + 8);
  if (-1 < (char)sVar3) {
    uVar6 = (ulong)(byte)sVar3;
  }
  local_1a8 = &PTR_FUN_100e709f8;
  local_1a0 = 0x100;
  uVar4 = (undefined2)uVar6;
  uStack_180 = 2;
  local_188 = 2;
  uVar6 = uVar6 & 0xffff;
  local_198 = local_174;
  local_174[0] = uVar4;
  if (uVar6 == 0) {
    uVar6 = *(ulong *)(param_2 + 8);
    if (-1 < (char)param_2[0x17]) {
      uVar6 = (ulong)(byte)param_2[0x17];
    }
    uVar5 = 4;
  }
  else {
    psVar2 = *(string **)param_1;
    if (-1 < (char)sVar3) {
      psVar2 = param_1;
    }
    uVar5 = uVar6 + 2;
    if (0xfe < uVar6) {
      uVar1 = uVar5;
      if (uVar5 < 0x201) {
        uVar1 = 0x200;
      }
      local_198 = operator_new__(uVar1);
      *local_198 = uVar4;
      local_1a0 = uVar1;
    }
    uStack_180 = uVar5;
    _memcpy(local_198 + 1,psVar2,uVar6);
    local_188 = local_188 + uVar6;
    uVar5 = local_188 + 2;
    uVar6 = *(ulong *)(param_2 + 8);
    if (-1 < (char)param_2[0x17]) {
      uVar6 = (ulong)(byte)param_2[0x17];
    }
    if (local_1a0 < uVar5) {
      (*(code *)local_1a8[3])(&local_1a8,uVar5);
    }
  }
  if (uStack_180 < uVar5) {
    uStack_180 = uVar5;
  }
  *(short *)((long)local_198 + local_188) = (short)uVar6;
  local_188 = local_188 + 2;
  uVar6 = uVar6 & 0xffff;
  if (uVar6 != 0) {
    psVar2 = *(string **)param_2;
    if (-1 < (char)param_2[0x17]) {
      psVar2 = param_2;
    }
    uVar5 = local_188 + uVar6;
    if (local_1a0 < uVar5) {
      (*(code *)local_1a8[3])(&local_1a8,uVar5);
    }
    if (uStack_180 < uVar5) {
      uStack_180 = uVar5;
    }
    _memcpy((void *)((long)local_198 + local_188),psVar2,uVar6);
    local_188 = local_188 + uVar6;
  }
  uVar6 = local_188 + 4;
  if (local_1a0 < uVar6) {
    (*(code *)local_1a8[3])(&local_1a8,uVar6);
  }
  if (uStack_180 < uVar6) {
    uStack_180 = uVar6;
  }
  *(undefined4 *)((long)local_198 + local_188) = 0x79;
  local_188 = local_188 + 4;
  CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_1a8);
  local_1a8 = &PTR_FUN_100e709f8;
  if ((local_198 != (undefined2 *)0x0) && (local_198 != local_174)) {
    operator_delete__(local_198);
  }
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_70) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

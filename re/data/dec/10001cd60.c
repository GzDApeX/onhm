// ==== SendCreateCharacter @ 10001cd60 ====

/* CGameSession::SendCreateCharacter(char const*, unsigned char, unsigned char, unsigned short,
   unsigned char, unsigned char, unsigned char, unsigned char, unsigned char) */

void CGameSession::SendCreateCharacter
               (char *param_1,uchar param_2,uchar param_3,ushort param_4,uchar param_5,uchar param_6
               ,uchar param_7,uchar param_8,uchar param_9)

{
  long lVar1;
  size_t sVar2;
  ulong uVar3;
  undefined2 uVar4;
  size_t sVar5;
  ulong uVar6;
  undefined1 in_stack_00000001;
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
  local_178 = 0x47;
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
  local_1a8 = &PTR_FUN_100e709f8;
  sVar5 = _strlen((char *)(ulong)param_2);
  sVar2 = sVar5;
  if (0x27ff < sVar5) {
    sVar2 = 0x2800;
  }
  local_1a0 = 0x100;
  uVar4 = (undefined2)sVar2;
  uStack_180 = 2;
  local_188 = 2;
  local_198 = local_174;
  local_174[0] = uVar4;
  if (sVar5 == 0) {
    uVar6 = 3;
  }
  else {
    uVar6 = sVar2 + 2;
    if (0xfe < sVar5) {
      uVar3 = uVar6;
      if (uVar6 < 0x201) {
        uVar3 = 0x200;
      }
      local_198 = operator_new__(uVar3);
      *local_198 = uVar4;
      local_1a0 = uVar3;
    }
    uStack_180 = uVar6;
    _memcpy(local_198 + 1,(char *)(ulong)param_2,sVar2);
    local_188 = local_188 + sVar2;
    uVar6 = local_188 + 1;
    if (local_1a0 < uVar6) {
      (*(code *)local_1a8[3])(&local_1a8,uVar6);
    }
  }
  if (uStack_180 < uVar6) {
    uStack_180 = uVar6;
  }
  *(uchar *)((long)local_198 + local_188) = param_3;
  lVar1 = local_188 + 1;
  uVar6 = local_188 + 2;
  local_188 = lVar1;
  if (local_1a0 < uVar6) {
    (*(code *)local_1a8[3])(&local_1a8,uVar6);
  }
  if (uStack_180 < uVar6) {
    uStack_180 = uVar6;
  }
  *(char *)((long)local_198 + local_188) = (char)param_4;
  lVar1 = local_188 + 1;
  uVar6 = local_188 + 3;
  local_188 = lVar1;
  if (local_1a0 < uVar6) {
    (*(code *)local_1a8[3])(&local_1a8,uVar6);
  }
  if (uStack_180 < uVar6) {
    uStack_180 = uVar6;
  }
  *(ushort *)((long)local_198 + local_188) = (ushort)param_5;
  lVar1 = local_188 + 2;
  uVar6 = local_188 + 3;
  local_188 = lVar1;
  if (local_1a0 < uVar6) {
    (*(code *)local_1a8[3])(&local_1a8,uVar6);
  }
  if (uStack_180 < uVar6) {
    uStack_180 = uVar6;
  }
  *(uchar *)((long)local_198 + local_188) = param_6;
  lVar1 = local_188 + 1;
  uVar6 = local_188 + 2;
  local_188 = lVar1;
  if (local_1a0 < uVar6) {
    (*(code *)local_1a8[3])(&local_1a8,uVar6);
  }
  if (uStack_180 < uVar6) {
    uStack_180 = uVar6;
  }
  *(uchar *)((long)local_198 + local_188) = param_7;
  lVar1 = local_188 + 1;
  uVar6 = local_188 + 2;
  local_188 = lVar1;
  if (local_1a0 < uVar6) {
    (*(code *)local_1a8[3])(&local_1a8,uVar6);
  }
  if (uStack_180 < uVar6) {
    uStack_180 = uVar6;
  }
  *(uchar *)((long)local_198 + local_188) = param_8;
  lVar1 = local_188 + 1;
  uVar6 = local_188 + 2;
  local_188 = lVar1;
  if (local_1a0 < uVar6) {
    (*(code *)local_1a8[3])(&local_1a8,uVar6);
  }
  if (uStack_180 < uVar6) {
    uStack_180 = uVar6;
  }
  *(uchar *)((long)local_198 + local_188) = param_9;
  lVar1 = local_188 + 1;
  uVar6 = local_188 + 2;
  local_188 = lVar1;
  if (local_1a0 < uVar6) {
    (*(code *)local_1a8[3])(&local_1a8,uVar6);
  }
  if (uStack_180 < uVar6) {
    uStack_180 = uVar6;
  }
  *(undefined1 *)((long)local_198 + local_188) = in_stack_00000001;
  local_188 = local_188 + 1;
  CClientSession::SendPacket((CClientSession *)param_1,(INetPacket *)&local_1a8);
  __canPlay = 0;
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

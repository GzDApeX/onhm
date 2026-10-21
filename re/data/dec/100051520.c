// ==== SendPersonalLoot @ 100051520 ====

/* CGameSession::SendPersonalLoot(unsigned char, unsigned long long, unsigned long long, unsigned
   int, unsigned long long, unsigned short) */

void __thiscall
CGameSession::SendPersonalLoot
          (CGameSession *this,uchar param_1,ulonglong param_2,ulonglong param_3,uint param_4,
          ulonglong param_5,ushort param_6)

{
  ulong uVar1;
  long lVar2;
  undefined4 uVar3;
  uchar uVar4;
  undefined1 uVar5;
  undefined **local_1a8;
  ulong local_1a0;
  undefined1 *puStack_198;
  undefined8 uStack_190;
  long local_188;
  ulong local_180;
  undefined2 local_178;
  undefined1 auStack_174 [260];
  long local_70;
  
  local_70 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (param_1 != '\x06') {
    local_180 = 0;
    puStack_198 = (undefined1 *)0x0;
    local_1a0 = 0;
    local_188 = 0;
    uStack_190 = 0;
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
    local_1a8 = &PTR_FUN_100e709f8;
    local_178 = 0xb10;
    uVar4 = (uchar)CStringManager::m_nLanguage;
    uVar3 = PersonalLoot::RegisterRequest(param_1,param_2,param_3,param_6,uVar4);
    uVar5 = 4;
    if (DAT_100fdb560 == '\0') {
      uVar5 = 5;
    }
    uVar1 = local_188 + 1;
    if (local_1a0 < uVar1) {
      (*(code *)local_1a8[3])(&local_1a8,uVar1);
    }
    if (local_180 < uVar1) {
      local_180 = uVar1;
    }
    puStack_198[local_188] = uVar5;
    lVar2 = local_188 + 1;
    uVar1 = local_188 + 2;
    local_188 = lVar2;
    if (local_1a0 < uVar1) {
      (*(code *)local_1a8[3])(&local_1a8,uVar1);
    }
    if (local_180 < uVar1) {
      local_180 = uVar1;
    }
    puStack_198[local_188] = param_1;
    lVar2 = local_188 + 1;
    uVar1 = local_188 + 9;
    local_188 = lVar2;
    if (local_1a0 < uVar1) {
      (*(code *)local_1a8[3])(&local_1a8,uVar1);
    }
    if (local_180 < uVar1) {
      local_180 = uVar1;
    }
    *(ulonglong *)(puStack_198 + local_188) = param_2;
    lVar2 = local_188 + 8;
    uVar1 = local_188 + 0x10;
    local_188 = lVar2;
    if (local_1a0 < uVar1) {
      (*(code *)local_1a8[3])(&local_1a8,uVar1);
    }
    if (local_180 < uVar1) {
      local_180 = uVar1;
    }
    *(ulonglong *)(puStack_198 + local_188) = param_3;
    lVar2 = local_188 + 8;
    uVar1 = local_188 + 0xc;
    local_188 = lVar2;
    if (local_1a0 < uVar1) {
      (*(code *)local_1a8[3])(&local_1a8,uVar1);
    }
    if (local_180 < uVar1) {
      local_180 = uVar1;
    }
    *(undefined4 *)(puStack_198 + local_188) = uVar3;
    lVar2 = local_188 + 4;
    uVar1 = local_188 + 8;
    local_188 = lVar2;
    if (local_1a0 < uVar1) {
      (*(code *)local_1a8[3])(&local_1a8,uVar1);
    }
    if (local_180 < uVar1) {
      local_180 = uVar1;
    }
    *(uint *)(puStack_198 + local_188) = param_4;
    lVar2 = local_188 + 4;
    uVar1 = local_188 + 0xc;
    local_188 = lVar2;
    if (local_1a0 < uVar1) {
      (*(code *)local_1a8[3])(&local_1a8,uVar1);
    }
    if (local_180 < uVar1) {
      local_180 = uVar1;
    }
    *(ulonglong *)(puStack_198 + local_188) = param_5;
    lVar2 = local_188 + 8;
    uVar1 = local_188 + 10;
    local_188 = lVar2;
    if (local_1a0 < uVar1) {
      (*(code *)local_1a8[3])(&local_1a8,uVar1);
    }
    if (local_180 < uVar1) {
      local_180 = uVar1;
    }
    *(ushort *)(puStack_198 + local_188) = param_6;
    lVar2 = local_188 + 2;
    uVar1 = local_188 + 3;
    local_188 = lVar2;
    if (local_1a0 < uVar1) {
      (*(code *)local_1a8[3])(&local_1a8,uVar1);
    }
    if (local_180 < uVar1) {
      local_180 = uVar1;
    }
    puStack_198[local_188] = uVar4;
    lVar2 = local_188 + 1;
    uVar1 = local_188 + 2;
    local_188 = lVar2;
    if (local_1a0 < uVar1) {
      (*(code *)local_1a8[3])(&local_1a8,uVar1);
    }
    if (local_180 < uVar1) {
      local_180 = uVar1;
    }
    puStack_198[local_188] = 0;
    local_188 = local_188 + 1;
    CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_1a8);
    local_1a8 = &PTR_FUN_100e709f8;
    if ((puStack_198 != (undefined1 *)0x0) && (puStack_198 != auStack_174)) {
      operator_delete__(puStack_198);
    }
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_70) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

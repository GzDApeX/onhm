// ==== HandleMacChecksum @ 100029244 ====

/* CGameSession::HandleMacChecksum(INetPacket&) */

void CGameSession::HandleMacChecksum(INetPacket *param_1)

{
  ulong uVar1;
  size_t sVar2;
  char *pcVar3;
  size_t sVar4;
  char local_1a0 [16];
  undefined **local_190;
  ulong local_188;
  undefined1 *puStack_180;
  undefined8 local_178;
  long lStack_170;
  ulong local_168;
  undefined2 local_160;
  undefined1 auStack_15c [260];
  long local_58;
  
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  local_168 = 0;
  lStack_170 = 0;
  local_178 = 0;
  puStack_180 = (undefined1 *)0x0;
  local_188 = 0;
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
  local_190 = &PTR_FUN_100e709f8;
  local_160 = 0x1c;
  builtin_strncpy(local_1a0,"cccccccccc",0xb);
  pcVar3 = (char *)Game::GetMd5MacAddr();
  pcVar3 = (char *)Game::GetMd5MacAddrChecksum(local_1a0,pcVar3);
  sVar4 = _strlen(pcVar3);
  sVar2 = sVar4;
  if (0x27ff < sVar4) {
    sVar2 = 0x2800;
  }
  uVar1 = lStack_170 + 2;
  if (local_188 < uVar1) {
    (*(code *)local_190[3])(&local_190,uVar1);
  }
  if (local_168 < uVar1) {
    local_168 = uVar1;
  }
  *(short *)(puStack_180 + lStack_170) = (short)sVar2;
  lStack_170 = lStack_170 + 2;
  if (sVar4 != 0) {
    uVar1 = lStack_170 + sVar2;
    if (local_188 < uVar1) {
      (*(code *)local_190[3])(&local_190,uVar1);
    }
    if (local_168 < uVar1) {
      local_168 = uVar1;
    }
    _memcpy(puStack_180 + lStack_170,pcVar3,sVar2);
    lStack_170 = lStack_170 + sVar2;
  }
  CClientSession::SendPacket((CClientSession *)param_1,(INetPacket *)&local_190);
  local_190 = &PTR_FUN_100e709f8;
  if ((puStack_180 != (undefined1 *)0x0) && (puStack_180 != auStack_15c)) {
    operator_delete__(puStack_180);
  }
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

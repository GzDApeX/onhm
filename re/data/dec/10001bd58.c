// ==== SendLogon @ 10001bd58 ====

/* CGameSession::SendLogon(std::string const&, std::string const&) */

void __thiscall CGameSession::SendLogon(CGameSession *this,string *param_1,string *param_2)

{
  long lVar1;
  ulong uVar2;
  string *psVar3;
  size_t sVar4;
  CGameSession *pCVar5;
  string sVar6;
  undefined2 uVar7;
  undefined *puVar8;
  undefined1 uVar9;
  undefined4 uVar10;
  char *pcVar11;
  size_t sVar12;
  ulong uVar13;
  ulong uVar14;
  char local_2f0 [16];
  undefined **local_2e0;
  ulong local_2d8;
  undefined2 *local_2d0;
  undefined8 uStack_2c8;
  long local_2c0;
  ulong uStack_2b8;
  undefined2 local_2b0;
  undefined2 local_2ac [130];
  undefined **local_1a8;
  undefined8 local_1a0;
  undefined1 *puStack_198;
  undefined8 local_190;
  undefined8 uStack_188;
  undefined8 local_180;
  undefined2 local_178;
  undefined1 auStack_174 [260];
  long local_70;
  
  local_70 = *(long *)PTR____stack_chk_guard_100f7c500;
  local_180 = 0;
  uStack_188 = 0;
  local_190 = 0;
  puStack_198 = (undefined1 *)0x0;
  local_1a0 = 0;
  local_178 = 0x18;
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
  local_1a8 = &PTR_FUN_100e709f8;
  CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_1a8);
  local_2b0 = 4;
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
  sVar6 = param_1[0x17];
  uVar14 = *(ulong *)(param_1 + 8);
  if (-1 < (char)sVar6) {
    uVar14 = (ulong)(byte)sVar6;
  }
  uStack_2c8 = 0;
  local_2e0 = &PTR_FUN_100e709f8;
  local_2d8 = 0x100;
  uVar7 = (undefined2)uVar14;
  uStack_2b8 = 2;
  local_2c0 = 2;
  uVar14 = uVar14 & 0xffff;
  local_2d0 = local_2ac;
  local_2ac[0] = uVar7;
  if (uVar14 == 0) {
    uVar14 = *(ulong *)(param_2 + 8);
    if (-1 < (char)param_2[0x17]) {
      uVar14 = (ulong)(byte)param_2[0x17];
    }
    uVar13 = 4;
  }
  else {
    psVar3 = *(string **)param_1;
    if (-1 < (char)sVar6) {
      psVar3 = param_1;
    }
    uVar13 = uVar14 + 2;
    if (0xfe < uVar14) {
      uVar2 = uVar13;
      if (uVar13 < 0x201) {
        uVar2 = 0x200;
      }
      local_2d0 = operator_new__(uVar2);
      *local_2d0 = uVar7;
      local_2d8 = uVar2;
    }
    uStack_2b8 = uVar13;
    _memcpy(local_2d0 + 1,psVar3,uVar14);
    local_2c0 = local_2c0 + uVar14;
    uVar13 = local_2c0 + 2;
    uVar14 = *(ulong *)(param_2 + 8);
    if (-1 < (char)param_2[0x17]) {
      uVar14 = (ulong)(byte)param_2[0x17];
    }
    if (local_2d8 < uVar13) {
      (*(code *)local_2e0[3])(&local_2e0,uVar13);
    }
  }
  if (uStack_2b8 < uVar13) {
    uStack_2b8 = uVar13;
  }
  *(short *)((long)local_2d0 + local_2c0) = (short)uVar14;
  local_2c0 = local_2c0 + 2;
  uVar14 = uVar14 & 0xffff;
  if (uVar14 != 0) {
    psVar3 = *(string **)param_2;
    if (-1 < (char)param_2[0x17]) {
      psVar3 = param_2;
    }
    uVar13 = local_2c0 + uVar14;
    if (local_2d8 < uVar13) {
      (*(code *)local_2e0[3])(&local_2e0,uVar13);
    }
    if (uStack_2b8 < uVar13) {
      uStack_2b8 = uVar13;
    }
    _memcpy((void *)((long)local_2d0 + local_2c0),psVar3,uVar14);
    local_2c0 = local_2c0 + uVar14;
  }
  uVar14 = local_2c0 + 4;
  if (local_2d8 < uVar14) {
    (*(code *)local_2e0[3])(&local_2e0,uVar14);
  }
  if (uStack_2b8 < uVar14) {
    uStack_2b8 = uVar14;
  }
  *(undefined4 *)((long)local_2d0 + local_2c0) = 0x79;
  puVar8 = PTR_s_instance_100f7db88;
  local_2c0 = local_2c0 + 4;
  pcVar11 = (char *)Game::GetMd5MacAddr();
  sVar12 = _strlen(pcVar11);
  sVar4 = sVar12;
  if (0x27ff < sVar12) {
    sVar4 = 0x2800;
  }
  uVar14 = local_2c0 + 2;
  if (local_2d8 < uVar14) {
    (*(code *)local_2e0[3])(&local_2e0,uVar14);
  }
  if (uStack_2b8 < uVar14) {
    uStack_2b8 = uVar14;
  }
  *(short *)((long)local_2d0 + local_2c0) = (short)sVar4;
  local_2c0 = local_2c0 + 2;
  if (sVar12 != 0) {
    uVar14 = local_2c0 + sVar4;
    if (local_2d8 < uVar14) {
      (*(code *)local_2e0[3])(&local_2e0,uVar14);
    }
    if (uStack_2b8 < uVar14) {
      uStack_2b8 = uVar14;
    }
    _memcpy((void *)((long)local_2d0 + local_2c0),pcVar11,sVar4);
    local_2c0 = local_2c0 + sVar4;
  }
  builtin_strncpy(local_2f0,"cccccccccc",0xb);
  pcVar11 = (char *)Game::GetMd5MacAddrChecksum(local_2f0,pcVar11);
  sVar12 = _strlen(pcVar11);
  sVar4 = sVar12;
  if (0x27ff < sVar12) {
    sVar4 = 0x2800;
  }
  uVar14 = local_2c0 + 2;
  if (local_2d8 < uVar14) {
    (*(code *)local_2e0[3])(&local_2e0,uVar14);
  }
  if (uStack_2b8 < uVar14) {
    uStack_2b8 = uVar14;
  }
  *(short *)((long)local_2d0 + local_2c0) = (short)sVar4;
  local_2c0 = local_2c0 + 2;
  if (sVar12 != 0) {
    uVar14 = local_2c0 + sVar4;
    if (local_2d8 < uVar14) {
      (*(code *)local_2e0[3])(&local_2e0,uVar14);
    }
    if (uStack_2b8 < uVar14) {
      uStack_2b8 = uVar14;
    }
    _memcpy((void *)((long)local_2d0 + local_2c0),pcVar11,sVar4);
    local_2c0 = local_2c0 + sVar4;
  }
  uVar14 = *(ulong *)(this + 0x680);
  if (-1 < (char)this[0x68f]) {
    uVar14 = (ulong)(byte)this[0x68f];
  }
  uVar13 = local_2c0 + 2;
  if (local_2d8 < uVar13) {
    (*(code *)local_2e0[3])(&local_2e0,uVar13);
  }
  if (uStack_2b8 < uVar13) {
    uStack_2b8 = uVar13;
  }
  *(short *)((long)local_2d0 + local_2c0) = (short)uVar14;
  local_2c0 = local_2c0 + 2;
  uVar14 = uVar14 & 0xffff;
  if (uVar14 != 0) {
    pCVar5 = *(CGameSession **)(this + 0x678);
    if (-1 < (char)this[0x68f]) {
      pCVar5 = this + 0x678;
    }
    uVar13 = local_2c0 + uVar14;
    if (local_2d8 < uVar13) {
      (*(code *)local_2e0[3])(&local_2e0,uVar13);
    }
    if (uStack_2b8 < uVar13) {
      uStack_2b8 = uVar13;
    }
    _memcpy((void *)((long)local_2d0 + local_2c0),pCVar5,uVar14);
    local_2c0 = local_2c0 + uVar14;
  }
  pcVar11 = (char *)GetGLLiveServerVersion();
  sVar12 = _strlen(pcVar11);
  sVar4 = sVar12;
  if (0x27ff < sVar12) {
    sVar4 = 0x2800;
  }
  uVar14 = local_2c0 + 2;
  if (local_2d8 < uVar14) {
    (*(code *)local_2e0[3])(&local_2e0,uVar14);
  }
  if (uStack_2b8 < uVar14) {
    uStack_2b8 = uVar14;
  }
  *(short *)((long)local_2d0 + local_2c0) = (short)sVar4;
  local_2c0 = local_2c0 + 2;
  if (sVar12 != 0) {
    uVar14 = local_2c0 + sVar4;
    if (local_2d8 < uVar14) {
      (*(code *)local_2e0[3])(&local_2e0,uVar14);
    }
    if (uStack_2b8 < uVar14) {
      uStack_2b8 = uVar14;
    }
    _memcpy((void *)((long)local_2d0 + local_2c0),pcVar11,sVar4);
    local_2c0 = local_2c0 + sVar4;
  }
  uVar9 = _s_cheatEnable;
  uVar14 = local_2c0 + 1;
  if (local_2d8 < uVar14) {
    (*(code *)local_2e0[3])(&local_2e0,uVar14);
  }
  if (uStack_2b8 < uVar14) {
    uStack_2b8 = uVar14;
  }
  *(undefined1 *)((long)local_2d0 + local_2c0) = uVar9;
  uVar10 = _s_accountLevel;
  lVar1 = local_2c0 + 1;
  uVar14 = local_2c0 + 5;
  local_2c0 = lVar1;
  if (local_2d8 < uVar14) {
    (*(code *)local_2e0[3])(&local_2e0,uVar14);
  }
  if (uStack_2b8 < uVar14) {
    uStack_2b8 = uVar14;
  }
  *(undefined4 *)((long)local_2d0 + local_2c0) = uVar10;
  local_2c0 = local_2c0 + 4;
  uVar10 = (**(code **)(**(long **)puVar8 + 0x88))();
  uVar14 = local_2c0 + 4;
  if (local_2d8 < uVar14) {
    (*(code *)local_2e0[3])(&local_2e0,uVar14);
  }
  if (uStack_2b8 < uVar14) {
    uStack_2b8 = uVar14;
  }
  *(undefined4 *)((long)local_2d0 + local_2c0) = uVar10;
  uVar9 = UINetCheck::s_hasWiFi;
  lVar1 = local_2c0 + 4;
  uVar14 = local_2c0 + 5;
  local_2c0 = lVar1;
  if (local_2d8 < uVar14) {
    (*(code *)local_2e0[3])(&local_2e0,uVar14);
  }
  if (uStack_2b8 < uVar14) {
    uStack_2b8 = uVar14;
  }
  *(undefined1 *)((long)local_2d0 + local_2c0) = uVar9;
  local_2c0 = local_2c0 + 1;
  uVar10 = CPhysics::GetPhysicsCrc();
  uVar14 = local_2c0 + 4;
  if (local_2d8 < uVar14) {
    (*(code *)local_2e0[3])(&local_2e0,uVar14);
  }
  if (uStack_2b8 < uVar14) {
    uStack_2b8 = uVar14;
  }
  *(undefined4 *)((long)local_2d0 + local_2c0) = uVar10;
  local_2c0 = local_2c0 + 4;
  uVar10 = CPhysics::GetCrcChunkIdx();
  uVar14 = local_2c0 + 4;
  if (local_2d8 < uVar14) {
    (*(code *)local_2e0[3])(&local_2e0,uVar14);
  }
  if (uStack_2b8 < uVar14) {
    uStack_2b8 = uVar14;
  }
  *(undefined4 *)((long)local_2d0 + local_2c0) = uVar10;
  local_2c0 = local_2c0 + 4;
  uVar10 = CPhysics::GetChunkCrc();
  uVar14 = local_2c0 + 4;
  if (local_2d8 < uVar14) {
    (*(code *)local_2e0[3])(&local_2e0,uVar14);
  }
  if (uStack_2b8 < uVar14) {
    uStack_2b8 = uVar14;
  }
  *(undefined4 *)((long)local_2d0 + local_2c0) = uVar10;
  lVar1 = local_2c0 + 4;
  uVar14 = local_2c0 + 8;
  local_2c0 = lVar1;
  if (local_2d8 < uVar14) {
    (*(code *)local_2e0[3])(&local_2e0,uVar14);
  }
  if (uStack_2b8 < uVar14) {
    uStack_2b8 = uVar14;
  }
  *(undefined4 *)((long)local_2d0 + local_2c0) = 6;
  local_2c0 = local_2c0 + 4;
  pcVar11 = (char *)Game::GetDeviceIDFA();
  sVar12 = _strlen(pcVar11);
  sVar4 = sVar12;
  if (0x27ff < sVar12) {
    sVar4 = 0x2800;
  }
  uVar14 = local_2c0 + 2;
  if (local_2d8 < uVar14) {
    (*(code *)local_2e0[3])(&local_2e0,uVar14);
  }
  if (uStack_2b8 < uVar14) {
    uStack_2b8 = uVar14;
  }
  *(short *)((long)local_2d0 + local_2c0) = (short)sVar4;
  local_2c0 = local_2c0 + 2;
  if (sVar12 != 0) {
    uVar14 = local_2c0 + sVar4;
    if (local_2d8 < uVar14) {
      (*(code *)local_2e0[3])(&local_2e0,uVar14);
    }
    if (uStack_2b8 < uVar14) {
      uStack_2b8 = uVar14;
    }
    _memcpy((void *)((long)local_2d0 + local_2c0),pcVar11,sVar4);
    local_2c0 = local_2c0 + sVar4;
  }
  pcVar11 = (char *)Game::GetDeviceIDFV();
  sVar12 = _strlen(pcVar11);
  sVar4 = sVar12;
  if (0x27ff < sVar12) {
    sVar4 = 0x2800;
  }
  uVar14 = local_2c0 + 2;
  if (local_2d8 < uVar14) {
    (*(code *)local_2e0[3])(&local_2e0,uVar14);
  }
  if (uStack_2b8 < uVar14) {
    uStack_2b8 = uVar14;
  }
  *(short *)((long)local_2d0 + local_2c0) = (short)sVar4;
  local_2c0 = local_2c0 + 2;
  if (sVar12 != 0) {
    uVar14 = local_2c0 + sVar4;
    if (local_2d8 < uVar14) {
      (*(code *)local_2e0[3])(&local_2e0,uVar14);
    }
    if (uStack_2b8 < uVar14) {
      uStack_2b8 = uVar14;
    }
    _memcpy((void *)((long)local_2d0 + local_2c0),pcVar11,sVar4);
    local_2c0 = local_2c0 + sVar4;
  }
  CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_2e0);
  local_2e0 = &PTR_FUN_100e709f8;
  if ((local_2d0 != (undefined2 *)0x0) && (local_2d0 != local_2ac)) {
    operator_delete__(local_2d0);
  }
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  local_1a8 = &PTR_FUN_100e709f8;
  if ((puStack_198 != (undefined1 *)0x0) && (puStack_198 != auStack_174)) {
    operator_delete__(puStack_198);
  }
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_70) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

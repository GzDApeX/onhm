// ==== SendReportPlayer @ 100042578 ====

/* CGameSession::SendReportPlayer(std::string const&, std::string const&) */

void __thiscall CGameSession::SendReportPlayer(CGameSession *this,string *param_1,string *param_2)

{
  size_t sVar1;
  ulong uVar2;
  string *psVar3;
  string sVar4;
  undefined2 uVar5;
  undefined1 **ppuVar6;
  undefined8 *puVar7;
  int iVar8;
  void *pvVar9;
  uint uVar10;
  ulong uVar11;
  ulong uVar12;
  undefined1 *local_1c0;
  ulong uStack_1b8;
  undefined8 local_1b0;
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
  uVar12 = *(ulong *)(param_1 + 8);
  if (-1 < (char)param_1[0x17]) {
    uVar12 = (ulong)(byte)param_1[0x17];
  }
  if (uVar12 != 0) {
    if (((DAT_100fdb238 & 1) == 0) && (iVar8 = ___cxa_guard_acquire(&DAT_100fdb238), iVar8 != 0)) {
      FUN_10001e3dc(&DAT_100fdb220," \t");
      ___cxa_atexit(PTR__string_100f7c220,&DAT_100fdb220,0x100000000);
      ___cxa_guard_release(&DAT_100fdb238);
    }
    if ((char)param_1[0x17] < '\0') {
      FUN_10000f614(&local_1c0,*(undefined8 *)param_1,*(undefined8 *)(param_1 + 8));
    }
    else {
      uStack_1b8 = *(ulong *)(param_1 + 8);
      local_1c0 = *(undefined1 **)param_1;
      local_1b0 = *(ulong *)(param_1 + 0x10);
    }
    uVar12 = uStack_1b8;
    ppuVar6 = (undefined1 **)local_1c0;
    if (-1 < (long)local_1b0) {
      uVar12 = local_1b0 >> 0x38;
      ppuVar6 = &local_1c0;
    }
    sVar1 = DAT_100fdb228;
    puVar7 = DAT_100fdb220;
    if (-1 < (char)DAT_100fdb237) {
      sVar1 = (ulong)DAT_100fdb237;
      puVar7 = &DAT_100fdb220;
    }
    if (uVar12 != 0) {
      uVar11 = 0;
      do {
        pvVar9 = _memchr(puVar7,(int)*(char *)((long)ppuVar6 + uVar11),sVar1);
        if (pvVar9 == (void *)0x0) break;
        uVar11 = uVar11 + 1;
      } while (uVar12 != uVar11);
    }
    std::string::erase((ulong)&local_1c0,0);
    uVar12 = uStack_1b8;
    ppuVar6 = (undefined1 **)local_1c0;
    if (-1 < (long)local_1b0) {
      uVar12 = local_1b0 >> 0x38;
      ppuVar6 = &local_1c0;
    }
    puVar7 = DAT_100fdb220;
    sVar1 = DAT_100fdb228;
    if (-1 < (char)DAT_100fdb237) {
      puVar7 = &DAT_100fdb220;
      sVar1 = (ulong)DAT_100fdb237;
    }
    while ((uVar12 != 0 &&
           (pvVar9 = _memchr(puVar7,(int)*(char *)((long)ppuVar6 + (uVar12 - 1)),sVar1),
           pvVar9 != (void *)0x0))) {
      uVar12 = uVar12 - 1;
    }
    std::string::erase((ulong)&local_1c0,uVar12);
    uVar10 = (uint)(char)local_1b0._7_1_;
    uVar12 = uStack_1b8;
    if (-1 < (int)uVar10) {
      uVar12 = (ulong)local_1b0._7_1_;
    }
    if (uVar12 != 0) {
      local_188 = 0;
      local_170 = 0x51d;
      INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
      sVar4 = param_1[0x17];
      uVar12 = *(ulong *)(param_1 + 8);
      if (-1 < (char)sVar4) {
        uVar12 = (ulong)(byte)sVar4;
      }
      local_1a0 = &PTR_FUN_100e709f8;
      local_198 = 0x100;
      uVar5 = (undefined2)uVar12;
      uStack_178 = 2;
      local_180 = 2;
      uVar12 = uVar12 & 0xffff;
      local_190 = local_16c;
      local_16c[0] = uVar5;
      if (uVar12 == 0) {
        uVar12 = *(ulong *)(param_2 + 8);
        if (-1 < (char)param_2[0x17]) {
          uVar12 = (ulong)(byte)param_2[0x17];
        }
        uVar11 = 4;
      }
      else {
        psVar3 = *(string **)param_1;
        if (-1 < (char)sVar4) {
          psVar3 = param_1;
        }
        uVar11 = uVar12 + 2;
        if (0xfe < uVar12) {
          uVar2 = uVar11;
          if (uVar11 < 0x201) {
            uVar2 = 0x200;
          }
          local_190 = operator_new__(uVar2);
          *local_190 = uVar5;
          local_198 = uVar2;
        }
        uStack_178 = uVar11;
        _memcpy(local_190 + 1,psVar3,uVar12);
        local_180 = local_180 + uVar12;
        uVar11 = local_180 + 2;
        uVar12 = *(ulong *)(param_2 + 8);
        if (-1 < (char)param_2[0x17]) {
          uVar12 = (ulong)(byte)param_2[0x17];
        }
        if (local_198 < uVar11) {
          (*(code *)local_1a0[3])(&local_1a0,uVar11);
        }
      }
      if (uStack_178 < uVar11) {
        uStack_178 = uVar11;
      }
      *(short *)((long)local_190 + local_180) = (short)uVar12;
      local_180 = local_180 + 2;
      uVar12 = uVar12 & 0xffff;
      if (uVar12 != 0) {
        psVar3 = *(string **)param_2;
        if (-1 < (char)param_2[0x17]) {
          psVar3 = param_2;
        }
        uVar11 = local_180 + uVar12;
        if (local_198 < uVar11) {
          (*(code *)local_1a0[3])(&local_1a0,uVar11);
        }
        if (uStack_178 < uVar11) {
          uStack_178 = uVar11;
        }
        _memcpy((void *)((long)local_190 + local_180),psVar3,uVar12);
        local_180 = local_180 + uVar12;
      }
      CClientSession::SendPacket
                (*(CClientSession **)PTR_s_instance_100f7da70,(INetPacket *)&local_1a0);
      local_1a0 = &PTR_FUN_100e709f8;
      if ((local_190 != (undefined2 *)0x0) && (local_190 != local_16c)) {
        operator_delete__(local_190);
      }
      INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
      uVar10 = (uint)local_1b0._7_1_;
    }
    if ((uVar10 >> 7 & 1) != 0) {
      operator_delete(local_1c0);
    }
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_68) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}

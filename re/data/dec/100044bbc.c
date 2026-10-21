// ==== SendVerifyExchangeCode @ 100044bbc ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CGameSession::SendVerifyExchangeCode(unsigned long long, std::string const&) */

void __thiscall
CGameSession::SendVerifyExchangeCode(CGameSession *this,ulonglong param_1,string *param_2)

{
  ulong uVar1;
  ulong uVar2;
  string *psVar3;
  long lVar4;
  undefined **local_190;
  undefined8 local_188;
  ulonglong *local_180;
  undefined8 local_178;
  long local_170;
  ulong uStack_168;
  undefined2 local_160;
  ulonglong local_15c;
  undefined2 local_154;
  long local_58;
  
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  lVar4 = System::CurrentTimeMillis();
  if ((DAT_100fdb248 == 0) || (3000 < (ulong)(lVar4 - DAT_100fdb248))) {
    local_178 = 0;
    local_160 = 0xa5b;
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
    local_190 = &PTR_FUN_100e709f8;
    local_188 = 0x100;
    uVar2 = *(ulong *)(param_2 + 8);
    if (-1 < (char)param_2[0x17]) {
      uVar2 = (ulong)(byte)param_2[0x17];
    }
    uStack_168 = _UNK_100d09458;
    local_154 = (undefined2)uVar2;
    local_170 = _DAT_100d09450 + 2;
    uVar2 = uVar2 & 0xffff;
    DAT_100fdb248 = lVar4;
    local_180 = &local_15c;
    local_15c = param_1;
    if (uVar2 != 0) {
      psVar3 = *(string **)param_2;
      if (-1 < (char)param_2[0x17]) {
        psVar3 = param_2;
      }
      uVar1 = local_170 + uVar2;
      if (0x100 < uVar1) {
        (*(code *)PTR_FUN_100e70a10)(&local_190,uVar1);
      }
      if (uStack_168 < uVar1) {
        uStack_168 = uVar1;
      }
      _memcpy((void *)((long)local_180 + local_170),psVar3,uVar2);
      local_170 = local_170 + uVar2;
    }
    CClientSession::SendPacket
              (*(CClientSession **)PTR_s_instance_100f7da70,(INetPacket *)&local_190);
    local_190 = &PTR_FUN_100e709f8;
    if ((local_180 != (ulonglong *)0x0) && (local_180 != &local_15c)) {
      operator_delete__(local_180);
    }
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

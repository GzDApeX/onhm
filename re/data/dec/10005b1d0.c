// ==== SendSocialAddByName @ 10005b1d0 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CGameSession::SendSocialAddByName(std::string, bool) */

void __thiscall CGameSession::SendSocialAddByName(CGameSession *this,string *param_2,int param_3)

{
  ulong uVar1;
  ulong uVar2;
  string *psVar3;
  Hero *this_00;
  long lVar4;
  char *pcVar5;
  undefined **local_1a0;
  ulong local_198;
  undefined4 *local_190;
  undefined8 local_188;
  long local_180;
  ulong uStack_178;
  undefined2 local_170;
  undefined4 local_16c;
  undefined2 local_168;
  long local_68;
  
  local_68 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (param_3 != 0) {
    this_00 = (Hero *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    lVar4 = Hero::SocialGetByName(this_00,param_2,true);
    if (lVar4 != 0) {
      pcVar5 = (char *)CStringManager::GetString(0x55c);
      if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
        Hero::ReportError(pcVar5,0);
        return;
      }
      goto LAB_10005b41c;
    }
  }
  local_188 = 0;
  local_170 = 0x51f;
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
  local_1a0 = &PTR_FUN_100e709f8;
  local_198 = 0x100;
  local_16c = 2;
  uVar2 = *(ulong *)(param_2 + 8);
  if (-1 < (char)param_2[0x17]) {
    uVar2 = (ulong)(byte)param_2[0x17];
  }
  uStack_178 = _UNK_100d09598;
  local_168 = (undefined2)uVar2;
  local_180 = _DAT_100d09590 + 2;
  uVar2 = uVar2 & 0xffff;
  local_190 = &local_16c;
  if (uVar2 != 0) {
    psVar3 = *(string **)param_2;
    if (-1 < (char)param_2[0x17]) {
      psVar3 = param_2;
    }
    uVar1 = local_180 + uVar2;
    if (0x100 < uVar1) {
      (*(code *)PTR_FUN_100e70a10)(&local_1a0,uVar1);
    }
    if (uStack_178 < uVar1) {
      uStack_178 = uVar1;
    }
    _memcpy((void *)((long)local_190 + local_180),psVar3,uVar2);
    local_180 = local_180 + uVar2;
  }
  uVar2 = local_180 + 1;
  if (local_198 < uVar2) {
    (*(code *)local_1a0[3])(&local_1a0,uVar2);
  }
  if (uStack_178 < uVar2) {
    uStack_178 = uVar2;
  }
  *(char *)((long)local_190 + local_180) = (char)param_3;
  local_180 = local_180 + 1;
  CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_1a0);
  local_1a0 = &PTR_FUN_100e709f8;
  if ((local_190 != (undefined4 *)0x0) && (local_190 != &local_16c)) {
    operator_delete__(local_190);
  }
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
    return;
  }
LAB_10005b41c:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

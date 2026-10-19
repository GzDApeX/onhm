// ==== SendSocialAdd @ 10005b00c ====

/* WARNING: Removing unreachable block (ram,0x00010005b10c) */
/* CGameSession::SendSocialAdd(unsigned long long, bool) */

void __thiscall CGameSession::SendSocialAdd(CGameSession *this,ulonglong param_1,bool param_2)

{
  Hero *this_00;
  long lVar1;
  char *pcVar2;
  undefined **local_190;
  undefined8 local_188;
  undefined4 *local_180;
  undefined8 local_178;
  undefined8 local_170;
  undefined8 uStack_168;
  undefined2 local_160;
  undefined4 local_15c;
  ulonglong local_158;
  undefined1 uStack_150;
  long local_58;
  
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (param_2) {
    this_00 = (Hero *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    lVar1 = Hero::SocialGetByGuid(this_00,param_1,true);
    if (lVar1 != 0) {
      pcVar2 = (char *)CStringManager::GetString(0x55c);
      if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
        Hero::ReportError(pcVar2,0);
        return;
      }
      goto LAB_10005b1b8;
    }
  }
  local_178 = 0;
  local_160 = 0x51f;
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
  local_190 = &PTR_FUN_100e709f8;
  local_188 = 0x100;
  local_15c = 1;
  uStack_168 = 0xd;
  local_170 = 0xd;
  local_180 = &local_15c;
  local_158 = param_1;
  uStack_150 = param_2;
  CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_190);
  local_190 = &PTR_FUN_100e709f8;
  if ((local_180 != (undefined4 *)0x0) && (local_180 != &local_15c)) {
    operator_delete__(local_180);
  }
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
    return;
  }
LAB_10005b1b8:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

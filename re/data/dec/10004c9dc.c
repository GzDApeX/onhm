// ==== SendSplitItem @ 10004c9dc ====

/* WARNING: Removing unreachable block (ram,0x00010004ca74) */
/* WARNING: Removing unreachable block (ram,0x00010004cac4) */
/* CGameSession::SendSplitItem(int, unsigned long long, unsigned int, int) */

void __thiscall
CGameSession::SendSplitItem
          (CGameSession *this,int param_1,ulonglong param_2,uint param_3,int param_4)

{
  undefined **local_190;
  undefined8 local_188;
  int *local_180;
  undefined8 local_178;
  undefined8 local_170;
  undefined8 uStack_168;
  undefined2 local_160;
  int local_15c;
  ulonglong local_158;
  uint uStack_150;
  int iStack_14c;
  long local_58;
  
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
  local_160 = 0x322;
  local_178 = 0;
  local_188 = 0x100;
  local_190 = &PTR_FUN_100e709f8;
  uStack_168 = 0x14;
  local_170 = 0x14;
  local_180 = &local_15c;
  local_15c = param_1;
  local_158 = param_2;
  uStack_150 = param_3;
  iStack_14c = param_4;
  CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_190);
  local_190 = &PTR_FUN_100e709f8;
  if ((local_180 != (int *)0x0) && (local_180 != &local_15c)) {
    operator_delete__(local_180);
  }
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_58) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}

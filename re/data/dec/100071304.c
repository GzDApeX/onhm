// ==== SendPlayerTradeRequest @ 100071304 ====

/* CGameSession::SendPlayerTradeRequest(unsigned long long) */

void __thiscall CGameSession::SendPlayerTradeRequest(CGameSession *this,ulonglong param_1)

{
  undefined **local_170;
  undefined8 local_168;
  ulonglong *local_160;
  undefined8 local_158;
  undefined8 local_150;
  undefined8 uStack_148;
  undefined2 local_140;
  ulonglong local_13c;
  undefined4 local_134;
  long local_38;
  
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  local_158 = 0;
  local_140 = 0x687;
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
  local_170 = &PTR_FUN_100e709f8;
  local_168 = 0x100;
  local_134 = 1;
  uStack_148 = 0xc;
  local_150 = 0xc;
  local_160 = &local_13c;
  local_13c = param_1;
  CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_170);
  local_170 = &PTR_FUN_100e709f8;
  if ((local_160 != (ulonglong *)0x0) && (local_160 != &local_13c)) {
    operator_delete__(local_160);
  }
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

// ==== SendSubscribeVIP @ 100043fd0 ====

/* CGameSession::SendSubscribeVIP(unsigned long long, int) */

void __thiscall CGameSession::SendSubscribeVIP(CGameSession *this,ulonglong param_1,int param_2)

{
  undefined **local_170;
  undefined8 local_168;
  int *local_160;
  undefined8 local_158;
  undefined8 local_150;
  undefined8 uStack_148;
  undefined2 local_140;
  int local_13c;
  ulonglong local_138;
  long local_38;
  
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  local_158 = 0;
  local_140 = 0x58;
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
  local_170 = &PTR_FUN_100e709f8;
  local_168 = 0x100;
  uStack_148 = 0xc;
  local_150 = 0xc;
  local_160 = &local_13c;
  local_13c = param_2;
  local_138 = param_1;
  CClientSession::SendPacket(*(CClientSession **)PTR_s_instance_100f7da70,(INetPacket *)&local_170);
  local_170 = &PTR_FUN_100e709f8;
  if ((local_160 != (int *)0x0) && (local_160 != &local_13c)) {
    operator_delete__(local_160);
  }
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

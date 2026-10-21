// ==== SendPlayerTradeConfirm @ 1000715e0 ====

/* WARNING: Removing unreachable block (ram,0x000100071670) */
/* CGameSession::SendPlayerTradeConfirm(unsigned long long, bool) */

void __thiscall
CGameSession::SendPlayerTradeConfirm(CGameSession *this,ulonglong param_1,bool param_2)

{
  undefined **local_180;
  undefined8 local_178;
  ulonglong *local_170;
  undefined8 local_168;
  undefined8 local_160;
  undefined8 uStack_158;
  undefined2 local_150;
  ulonglong local_14c;
  undefined4 local_144;
  undefined1 uStack_140;
  long local_48;
  
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  local_168 = 0;
  local_150 = 0x687;
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
  local_180 = &PTR_FUN_100e709f8;
  local_178 = 0x100;
  local_144 = 4;
  uStack_158 = 0xd;
  local_160 = 0xd;
  local_170 = &local_14c;
  local_14c = param_1;
  uStack_140 = param_2;
  CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_180);
  local_180 = &PTR_FUN_100e709f8;
  if ((local_170 != (ulonglong *)0x0) && (local_170 != &local_14c)) {
    operator_delete__(local_170);
  }
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

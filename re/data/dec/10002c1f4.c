// ==== SendAnswerDuelRequest @ 10002c1f4 ====

/* WARNING: Removing unreachable block (ram,0x00010002c288) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CGameSession::SendAnswerDuelRequest(unsigned long long, bool, bool) */

void __thiscall
CGameSession::SendAnswerDuelRequest(CGameSession *this,ulonglong param_1,bool param_2,bool param_3)

{
  undefined **local_180;
  undefined8 local_178;
  ulonglong *local_170;
  undefined8 local_168;
  undefined8 local_160;
  ulong uStack_158;
  undefined2 local_150;
  ulonglong local_14c;
  undefined1 local_144;
  undefined1 uStack_143;
  long local_48;
  
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  local_168 = 0;
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
  local_150 = 0x198;
  local_180 = &PTR_FUN_100e709f8;
  local_178 = 0x100;
  uStack_158 = _UNK_100d094d8;
  if (_UNK_100d094d8 < 10) {
    uStack_158 = 10;
  }
  local_160 = 10;
  local_170 = &local_14c;
  local_14c = param_1;
  local_144 = param_2;
  uStack_143 = param_3;
  CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_180);
  local_180 = &PTR_FUN_100e709f8;
  if ((local_170 != (ulonglong *)0x0) && (local_170 != &local_14c)) {
    operator_delete__(local_170);
  }
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_48) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}

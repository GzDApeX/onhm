// ==== SendArenaGetTopPlayerData @ 100063588 ====

/* WARNING: Removing unreachable block (ram,0x000100063614) */
/* CGameSession::SendArenaGetTopPlayerData(int, int, int) */

void __thiscall
CGameSession::SendArenaGetTopPlayerData(CGameSession *this,int param_1,int param_2,int param_3)

{
  undefined **local_180;
  undefined8 local_178;
  int *local_170;
  undefined8 local_168;
  undefined8 local_160;
  undefined8 uStack_158;
  undefined2 local_150;
  int local_14c;
  int iStack_148;
  int iStack_144;
  long local_48;
  
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (*(long *)(this + 0x5c0) != 0) {
    local_168 = 0;
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
    local_150 = 0x818;
    local_180 = &PTR_FUN_100e709f8;
    local_178 = 0x100;
    uStack_158 = 0xc;
    local_160 = 0xc;
    local_170 = &local_14c;
    local_14c = param_1;
    iStack_148 = param_2;
    iStack_144 = param_3;
    CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_180);
    local_180 = &PTR_FUN_100e709f8;
    if ((local_170 != (int *)0x0) && (local_170 != &local_14c)) {
      operator_delete__(local_170);
    }
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

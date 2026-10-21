// ==== SendQuitGuild @ 10003954c ====

/* CGameSession::SendQuitGuild() */

void __thiscall CGameSession::SendQuitGuild(CGameSession *this)

{
  long lVar1;
  undefined **local_170;
  undefined8 local_168;
  undefined4 *local_160;
  undefined8 local_158;
  undefined8 local_150;
  undefined8 uStack_148;
  undefined2 local_140;
  undefined4 local_13c;
  int iStack_138;
  long local_38;
  
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  lVar1 = *(long *)(this + 0x5c0);
  if ((lVar1 != 0) && (*(int *)(lVar1 + 0x2b40) != 0)) {
    local_158 = 0;
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
    local_140 = 0x858;
    local_170 = &PTR_FUN_100e709f8;
    local_168 = 0x100;
    local_13c = (undefined4)*(undefined8 *)(lVar1 + 8);
    uStack_148 = 8;
    local_150 = 8;
    local_160 = &local_13c;
    iStack_138 = *(int *)(lVar1 + 0x2b40);
    CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_170);
    local_170 = &PTR_FUN_100e709f8;
    if ((local_160 != (undefined4 *)0x0) && (local_160 != &local_13c)) {
      operator_delete__(local_160);
    }
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

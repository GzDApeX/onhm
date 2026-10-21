// ==== SendGetGuildInfo @ 10003a6e0 ====

/* CGameSession::SendGetGuildInfo() */

void __thiscall CGameSession::SendGetGuildInfo(CGameSession *this)

{
  undefined **local_170;
  undefined8 local_168;
  undefined1 *puStack_160;
  undefined8 local_158;
  undefined8 uStack_150;
  undefined8 local_148;
  undefined2 local_140;
  undefined1 auStack_13c [260];
  long local_38;
  
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (*(long *)(this + 0x5c0) != 0) {
    *(undefined4 *)(*(long *)(this + 0x5c0) + 0x7eb0) = 0;
    local_148 = 0;
    uStack_150 = 0;
    local_158 = 0;
    puStack_160 = (undefined1 *)0x0;
    local_168 = 0;
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
    local_170 = &PTR_FUN_100e709f8;
    local_140 = 0x866;
    CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_170);
    local_170 = &PTR_FUN_100e709f8;
    if ((puStack_160 != (undefined1 *)0x0) && (puStack_160 != auStack_13c)) {
      operator_delete__(puStack_160);
    }
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

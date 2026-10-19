// ==== SendLoadMapFinish @ 10001d41c ====

/* CGameSession::SendLoadMapFinish() */

void __thiscall CGameSession::SendLoadMapFinish(CGameSession *this)

{
  undefined **local_170;
  undefined8 local_168;
  undefined2 *local_160;
  undefined8 local_158;
  undefined8 local_150;
  undefined8 uStack_148;
  undefined2 local_140;
  undefined2 local_13c [130];
  long local_38;
  
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  local_158 = 0;
  local_140 = 0x4e;
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
  local_170 = &PTR_FUN_100e709f8;
  local_168 = 0x100;
  local_13c[0] = (undefined2)*(undefined4 *)(*(long *)PTR_s_instance_100f7db88 + 0x160);
  uStack_148 = 2;
  local_150 = 2;
  local_160 = local_13c;
  CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_170);
  local_170 = &PTR_FUN_100e709f8;
  if ((local_160 != (undefined2 *)0x0) && (local_160 != local_13c)) {
    operator_delete__(local_160);
  }
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

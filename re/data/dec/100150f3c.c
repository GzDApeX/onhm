// ==== SetUnitTeleported @ 100150f3c ====

/* Unit::SetUnitTeleported() */

void __thiscall Unit::SetUnitTeleported(Unit *this)

{
  undefined **local_170;
  undefined8 local_168;
  undefined8 *local_160;
  undefined8 local_158;
  undefined8 local_150;
  undefined8 uStack_148;
  undefined2 local_140;
  undefined8 local_13c [32];
  long local_38;
  
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  *(uint *)(this + 0x578) = *(uint *)(this + 0x578) | 0x10;
  this[0x59c] = (Unit)0x1;
  local_158 = 0;
  local_140 = 0x506;
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
  local_13c[0] = *(undefined8 *)(this + 8);
  local_170 = &PTR_FUN_100e709f8;
  local_168 = 0x100;
  uStack_148 = 8;
  local_150 = 8;
  local_160 = local_13c;
  CClientSession::SendPacket(*(CClientSession **)PTR_s_instance_100f7da70,(INetPacket *)&local_170);
  local_170 = &PTR_FUN_100e709f8;
  if ((local_160 != (undefined8 *)0x0) && (local_160 != local_13c)) {
    operator_delete__(local_160);
  }
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

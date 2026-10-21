// ==== SendLandingOnGround @ 1001107f0 ====

/* Hero::SendLandingOnGround() */

void __thiscall Hero::SendLandingOnGround(Hero *this)

{
  undefined8 local_1c0;
  undefined8 uStack_1b8;
  undefined8 local_1b0;
  undefined8 uStack_1a8;
  undefined8 uStack_1a0;
  undefined8 uStack_198;
  undefined8 local_190;
  undefined **local_180;
  undefined8 local_178;
  undefined1 *puStack_170;
  undefined8 uStack_168;
  undefined2 uStack_160;
  undefined6 local_15e;
  undefined2 uStack_158;
  undefined8 uStack_156;
  undefined1 auStack_14c [260];
  long local_48;
  
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  uStack_156 = 0;
  uStack_158 = 0;
  uStack_160 = 0;
  local_15e = 0;
  uStack_168 = 0;
  puStack_170 = (undefined1 *)0x0;
  local_178 = 0;
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
  local_180 = &PTR_FUN_100e709f8;
  local_190 = 0;
  uStack_1a8 = 0;
  local_1b0 = 0;
  uStack_198 = 0;
  uStack_1a0 = 0;
  uStack_1b8 = 0;
  local_1c0 = 0;
  Unit::InitMoveInfo((Unit *)this,(MoveInfo *)&local_1c0);
  MoveInfo::write((MoveInfo *)&local_1c0,(INetPacket *)&local_180);
  uStack_156 = CONCAT26(0x226,(undefined6)uStack_156);
  CClientSession::SendPacket(*(CClientSession **)PTR_s_instance_100f7da70,(INetPacket *)&local_180);
  *(undefined4 *)(this + 0x7f20) = 0;
  *(undefined4 *)(this + 0x7f00) = 0;
  local_180 = &PTR_FUN_100e709f8;
  if ((puStack_170 != (undefined1 *)0x0) && (puStack_170 != auStack_14c)) {
    operator_delete__(puStack_170);
  }
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

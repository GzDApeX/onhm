// ==== SendAirAutorunLand @ 100110fb8 ====

/* Hero::SendAirAutorunLand() */

void __thiscall Hero::SendAirAutorunLand(Hero *this)

{
  int iVar1;
  undefined **local_180;
  undefined8 local_178;
  int *local_170;
  undefined8 local_168;
  undefined8 local_160;
  undefined8 uStack_158;
  undefined2 local_150;
  int local_14c [65];
  long local_48;
  
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  iVar1 = *(int *)(this + 0x7eec);
  if (iVar1 == 0) {
    *(undefined2 *)(this + 0x7efc) = 0;
    *(undefined8 *)(this + 0x7ef4) = 0;
  }
  else {
    local_168 = 0;
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
    local_150 = 0xae1;
    local_180 = &PTR_FUN_100e709f8;
    local_178 = 0x100;
    uStack_158 = 4;
    local_160 = 4;
    local_170 = local_14c;
    local_14c[0] = iVar1;
    CClientSession::SendPacket
              (*(CClientSession **)PTR_s_instance_100f7da70,(INetPacket *)&local_180);
    *(undefined8 *)(this + 0x7eec) = 0;
    *(undefined8 *)(this + 0x7ef4) = 0;
    *(undefined2 *)(this + 0x7efc) = 0;
    local_180 = &PTR_FUN_100e709f8;
    if ((local_170 != (int *)0x0) && (local_170 != local_14c)) {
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

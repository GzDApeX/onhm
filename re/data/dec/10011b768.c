// ==== RideDownMount @ 10011b768 ====

/* Hero::RideDownMount(bool) */

void __thiscall Hero::RideDownMount(Hero *this,bool param_1)

{
  DlgShortcutBar *this_00;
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
  Player::RideDownMount(SUB81(this,0));
  *(undefined4 *)(this + 0x8a60) = 0;
  if (param_1) {
    local_148 = 0;
    uStack_150 = 0;
    local_158 = 0;
    puStack_160 = (undefined1 *)0x0;
    local_168 = 0;
    local_140 = 0x903;
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
    local_170 = &PTR_FUN_100e709f8;
    CClientSession::SendPacket
              (*(CClientSession **)PTR_s_instance_100f7da70,(INetPacket *)&local_170);
    local_170 = &PTR_FUN_100e709f8;
    if ((puStack_160 != (undefined1 *)0x0) && (puStack_160 != auStack_13c)) {
      operator_delete__(puStack_160);
    }
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  }
  if ((*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178) != 0) &&
     (this_00 = *(DlgShortcutBar **)(*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178) + 0x2a0),
     this_00 != (DlgShortcutBar *)0x0)) {
    DlgShortcutBar::ShowMountSkill(this_00,false,0);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

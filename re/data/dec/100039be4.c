// ==== SendGuildRise @ 100039be4 ====

/* WARNING: Removing unreachable block (ram,0x000100039c80) */
/* CGameSession::SendGuildRise(unsigned int, unsigned int) */

void __thiscall CGameSession::SendGuildRise(CGameSession *this,uint param_1,uint param_2)

{
  undefined **local_180;
  undefined8 local_178;
  uint *local_170;
  undefined8 local_168;
  undefined8 local_160;
  undefined8 uStack_158;
  undefined2 local_150;
  uint local_14c;
  uint uStack_148;
  undefined4 uStack_144;
  long local_48;
  
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  if ((*(long *)(this + 0x5c0) != 0) && (*(int *)(*(long *)(this + 0x5c0) + 0x2b40) != 0)) {
    local_168 = 0;
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
    local_150 = 0x862;
    local_180 = &PTR_FUN_100e709f8;
    local_178 = 0x100;
    uStack_144 = *(undefined4 *)(*(long *)(this + 0x5c0) + 0x2b40);
    uStack_158 = 0xc;
    local_160 = 0xc;
    local_170 = &local_14c;
    local_14c = param_1;
    uStack_148 = param_2;
    CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_180);
    local_180 = &PTR_FUN_100e709f8;
    if ((local_170 != (uint *)0x0) && (local_170 != &local_14c)) {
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

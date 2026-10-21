// ==== SendChangeOutward @ 10003adc8 ====

/* WARNING: Removing unreachable block (ram,0x00010003ae70) */
/* WARNING: Removing unreachable block (ram,0x00010003aec8) */
/* WARNING: Removing unreachable block (ram,0x00010003af14) */
/* WARNING: Removing unreachable block (ram,0x00010003af60) */
/* WARNING: Removing unreachable block (ram,0x00010003afac) */
/* WARNING: Removing unreachable block (ram,0x00010003aff8) */
/* CGameSession::SendChangeOutward(unsigned int, unsigned int, unsigned int, unsigned int, unsigned
   int, unsigned int, unsigned int, unsigned int) */

void __thiscall
CGameSession::SendChangeOutward
          (CGameSession *this,uint param_1,uint param_2,uint param_3,uint param_4,uint param_5,
          uint param_6,uint param_7,uint param_8)

{
  undefined **local_1a0;
  undefined8 local_198;
  uint *local_190;
  undefined8 local_188;
  undefined8 local_180;
  undefined8 uStack_178;
  undefined2 local_170;
  uint local_16c;
  uint uStack_168;
  uint uStack_164;
  uint uStack_160;
  uint uStack_15c;
  uint uStack_158;
  uint uStack_154;
  uint uStack_150;
  long local_68;
  
  local_68 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (*(long *)(this + 0x5c0) != 0) {
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
    local_170 = 0xa04;
    local_188 = 0;
    local_198 = 0x100;
    local_1a0 = &PTR_FUN_100e709f8;
    uStack_178 = 0x20;
    uStack_150 = param_8;
    local_180 = 0x20;
    local_190 = &local_16c;
    local_16c = param_1;
    uStack_168 = param_2;
    uStack_164 = param_3;
    uStack_160 = param_4;
    uStack_15c = param_5;
    uStack_158 = param_6;
    uStack_154 = param_7;
    CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_1a0);
    local_1a0 = &PTR_FUN_100e709f8;
    if ((local_190 != (uint *)0x0) && (local_190 != &local_16c)) {
      operator_delete__(local_190);
    }
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_68) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}

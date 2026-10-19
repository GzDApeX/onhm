// ==== SendGetAuctionOfPlayerOrderByType @ 100037d38 ====

/* WARNING: Removing unreachable block (ram,0x000100037df4) */
/* WARNING: Removing unreachable block (ram,0x000100037e44) */
/* WARNING: Removing unreachable block (ram,0x000100037e90) */
/* WARNING: Removing unreachable block (ram,0x000100037edc) */
/* WARNING: Removing unreachable block (ram,0x000100037f28) */
/* WARNING: Removing unreachable block (ram,0x000100037f74) */
/* WARNING: Removing unreachable block (ram,0x000100037fc0) */
/* WARNING: Removing unreachable block (ram,0x00010003800c) */
/* WARNING: Removing unreachable block (ram,0x000100038058) */
/* WARNING: Removing unreachable block (ram,0x0001000380a4) */
/* WARNING: Removing unreachable block (ram,0x0001000380f0) */
/* WARNING: Removing unreachable block (ram,0x00010003813c) */
/* WARNING: Removing unreachable block (ram,0x000100038188) */
/* WARNING: Removing unreachable block (ram,0x0001000381d4) */
/* CGameSession::SendGetAuctionOfPlayerOrderByType(unsigned int, unsigned int, unsigned int,
   unsigned int, bool) */

void __thiscall
CGameSession::SendGetAuctionOfPlayerOrderByType
          (CGameSession *this,uint param_1,uint param_2,uint param_3,uint param_4,bool param_5)

{
  long lVar1;
  undefined **local_1a0;
  undefined8 local_198;
  undefined4 *local_190;
  undefined8 local_188;
  undefined8 local_180;
  undefined8 uStack_178;
  undefined2 local_170;
  undefined4 local_16c;
  uint uStack_168;
  undefined4 uStack_164;
  undefined4 uStack_160;
  undefined4 uStack_15c;
  undefined4 uStack_158;
  undefined4 uStack_154;
  undefined4 uStack_150;
  undefined4 uStack_14c;
  undefined4 uStack_148;
  undefined4 uStack_144;
  undefined4 uStack_140;
  uint uStack_13c;
  uint uStack_138;
  uint uStack_134;
  undefined1 uStack_130;
  long local_68;
  
  local_68 = *(long *)PTR____stack_chk_guard_100f7c500;
  lVar1 = *(long *)(this + 0x5c0);
  if (lVar1 != 0) {
    *(undefined1 *)(lVar1 + 0x7ebc) = 0;
    *(undefined8 *)(lVar1 + 0x7eb4) = 0;
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
    uStack_140 = 0;
    uStack_144 = 0;
    uStack_148 = 0;
    uStack_14c = 0;
    uStack_150 = 0;
    uStack_154 = 0;
    uStack_158 = 0;
    uStack_15c = 0;
    uStack_160 = 0;
    uStack_164 = 0;
    local_16c = 7;
    local_170 = 0x800;
    local_188 = 0;
    local_198 = 0x100;
    local_1a0 = &PTR_FUN_100e709f8;
    uStack_178 = 0x3d;
    local_180 = 0x3d;
    local_190 = &local_16c;
    uStack_168 = param_1;
    uStack_13c = param_2;
    uStack_138 = param_3;
    uStack_134 = param_4;
    uStack_130 = param_5;
    CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_1a0);
    local_1a0 = &PTR_FUN_100e709f8;
    if ((local_190 != (undefined4 *)0x0) && (local_190 != &local_16c)) {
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

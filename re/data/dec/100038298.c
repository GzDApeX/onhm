// ==== SendGetAuctionOfID @ 100038298 ====

/* WARNING: Removing unreachable block (ram,0x00010003833c) */
/* WARNING: Removing unreachable block (ram,0x00010003838c) */
/* WARNING: Removing unreachable block (ram,0x0001000383d8) */
/* WARNING: Removing unreachable block (ram,0x000100038424) */
/* WARNING: Removing unreachable block (ram,0x000100038470) */
/* WARNING: Removing unreachable block (ram,0x0001000384bc) */
/* WARNING: Removing unreachable block (ram,0x000100038508) */
/* WARNING: Removing unreachable block (ram,0x000100038554) */
/* WARNING: Removing unreachable block (ram,0x0001000385a0) */
/* WARNING: Removing unreachable block (ram,0x0001000385ec) */
/* WARNING: Removing unreachable block (ram,0x000100038638) */
/* WARNING: Removing unreachable block (ram,0x000100038684) */
/* WARNING: Removing unreachable block (ram,0x0001000386d0) */
/* WARNING: Removing unreachable block (ram,0x00010003871c) */
/* CGameSession::SendGetAuctionOfID(unsigned int) */

void __thiscall CGameSession::SendGetAuctionOfID(CGameSession *this,uint param_1)

{
  long lVar1;
  undefined **local_180;
  undefined8 local_178;
  undefined4 *local_170;
  undefined8 local_168;
  undefined8 local_160;
  undefined8 uStack_158;
  undefined2 local_150;
  undefined4 local_14c;
  uint uStack_148;
  undefined4 uStack_144;
  undefined4 uStack_140;
  undefined4 uStack_13c;
  undefined4 uStack_138;
  undefined4 uStack_134;
  undefined4 uStack_130;
  undefined4 uStack_12c;
  undefined4 uStack_128;
  undefined4 uStack_124;
  undefined4 uStack_120;
  undefined4 uStack_11c;
  undefined4 uStack_118;
  undefined4 uStack_114;
  undefined1 uStack_110;
  long local_48;
  
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  lVar1 = *(long *)(this + 0x5c0);
  if (lVar1 != 0) {
    *(undefined1 *)(lVar1 + 0x7ebc) = 0;
    *(undefined8 *)(lVar1 + 0x7eb4) = 0;
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
    uStack_114 = 0;
    uStack_118 = 0;
    uStack_11c = 0;
    uStack_120 = 0;
    uStack_124 = 0;
    uStack_128 = 0;
    uStack_12c = 0;
    uStack_130 = 0;
    uStack_134 = 0;
    uStack_138 = 0;
    uStack_13c = 0;
    uStack_140 = 0;
    uStack_144 = 0;
    local_14c = 10;
    local_150 = 0x800;
    local_168 = 0;
    local_178 = 0x100;
    local_180 = &PTR_FUN_100e709f8;
    uStack_158 = 0x3d;
    uStack_110 = 1;
    local_160 = 0x3d;
    local_170 = &local_14c;
    uStack_148 = param_1;
    CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_180);
    local_180 = &PTR_FUN_100e709f8;
    if ((local_170 != (undefined4 *)0x0) && (local_170 != &local_14c)) {
      operator_delete__(local_170);
    }
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_48) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}

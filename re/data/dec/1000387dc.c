// ==== SendGetAuctionOfTypeOrderByType @ 1000387dc ====

/* WARNING: Removing unreachable block (ram,0x0001000388bc) */
/* WARNING: Removing unreachable block (ram,0x000100038914) */
/* WARNING: Removing unreachable block (ram,0x000100038960) */
/* WARNING: Removing unreachable block (ram,0x0001000389ac) */
/* WARNING: Removing unreachable block (ram,0x0001000389f8) */
/* WARNING: Removing unreachable block (ram,0x000100038a44) */
/* WARNING: Removing unreachable block (ram,0x000100038a94) */
/* WARNING: Removing unreachable block (ram,0x000100038ae4) */
/* WARNING: Removing unreachable block (ram,0x000100038b34) */
/* WARNING: Removing unreachable block (ram,0x000100038b84) */
/* WARNING: Removing unreachable block (ram,0x000100038bd4) */
/* WARNING: Removing unreachable block (ram,0x000100038c20) */
/* WARNING: Removing unreachable block (ram,0x000100038c6c) */
/* WARNING: Removing unreachable block (ram,0x000100038cb8) */
/* CGameSession::SendGetAuctionOfTypeOrderByType(unsigned int, unsigned int, unsigned int, unsigned
   int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned
   int, unsigned int, unsigned int, unsigned int, unsigned int, bool) */

void CGameSession::SendGetAuctionOfTypeOrderByType
               (uint param_1,uint param_2,uint param_3,uint param_4,uint param_5,uint param_6,
               uint param_7,uint param_8,uint param_9,uint param_10,uint param_11,uint param_12,
               uint param_13,uint param_14,uint param_15,bool param_16)

{
  long lVar1;
  int in_stack_00000014;
  int in_stack_0000001c;
  undefined **local_1a8;
  undefined8 local_1a0;
  uint *local_198;
  undefined8 local_190;
  undefined8 local_188;
  undefined8 uStack_180;
  undefined2 local_178;
  uint local_174;
  uint uStack_170;
  uint uStack_16c;
  uint uStack_168;
  uint uStack_164;
  uint uStack_160;
  uint uStack_15c;
  uint uStack_158;
  uint uStack_150;
  uint uStack_148;
  uint uStack_140;
  undefined1 uStack_138;
  long local_70;
  
  local_70 = *(long *)PTR____stack_chk_guard_100f7c500;
  lVar1 = *(long *)((CClientSession *)(ulong)param_1 + 0x5c0);
  if (lVar1 != 0) {
    if ((((param_2 != 10) || (in_stack_00000014 != 10)) || (param_12 != 0)) ||
       (in_stack_0000001c != 1)) {
      *(undefined8 *)(lVar1 + 0x7eb4) = 0;
    }
    *(undefined1 *)(lVar1 + 0x7ebc) = 0;
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
    uStack_140 = param_12;
    uStack_148 = param_11;
    uStack_150 = param_10;
    uStack_158 = param_9;
    local_178 = 0x800;
    local_190 = 0;
    local_1a0 = 0x100;
    local_1a8 = &PTR_FUN_100e709f8;
    uStack_180 = 0x3d;
    uStack_138 = (undefined1)param_13;
    local_188 = 0x3d;
    local_198 = &local_174;
    local_174 = param_2;
    uStack_170 = param_3;
    uStack_16c = param_4;
    uStack_168 = param_5;
    uStack_164 = param_6;
    uStack_160 = param_7;
    uStack_15c = param_8;
    CClientSession::SendPacket((CClientSession *)(ulong)param_1,(INetPacket *)&local_1a8);
    local_1a8 = &PTR_FUN_100e709f8;
    if ((local_198 != (uint *)0x0) && (local_198 != &local_174)) {
      operator_delete__(local_198);
    }
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_70) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}

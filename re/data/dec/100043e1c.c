// ==== SendBlackMarketBid @ 100043e1c ====

/* WARNING: Removing unreachable block (ram,0x000100043eb8) */
/* WARNING: Removing unreachable block (ram,0x000100043f10) */
/* CGameSession::SendBlackMarketBid(unsigned char, unsigned char, unsigned int, bool) */

void __thiscall
CGameSession::SendBlackMarketBid
          (CGameSession *this,uchar param_1,uchar param_2,uint param_3,bool param_4)

{
  undefined **local_190;
  undefined8 local_188;
  uchar *local_180;
  undefined8 local_178;
  undefined8 local_170;
  undefined8 uStack_168;
  undefined2 local_160;
  uchar local_15c;
  uchar local_15b;
  uint uStack_15a;
  undefined1 uStack_156;
  long local_58;
  
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (*(long *)(this + 0x5c0) != 0) {
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
    local_160 = 0xaa0;
    local_178 = 0;
    local_188 = 0x100;
    local_190 = &PTR_FUN_100e709f8;
    uStack_168 = 7;
    local_170 = 7;
    local_180 = &local_15c;
    local_15c = param_1;
    local_15b = param_2;
    uStack_15a = param_3;
    uStack_156 = param_4;
    CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_190);
    local_190 = &PTR_FUN_100e709f8;
    if ((local_180 != (uchar *)0x0) && (local_180 != &local_15c)) {
      operator_delete__(local_180);
    }
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_58) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}

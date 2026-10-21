// ==== SendRuneConsumptionRequest @ 10003f3c0 ====

/* CGameSession::SendRuneConsumptionRequest(RuneStoneConsumptionType) */

void __thiscall CGameSession::SendRuneConsumptionRequest(CGameSession *this,uint param_2)

{
  undefined **local_170;
  undefined8 local_168;
  uint *local_160;
  undefined8 local_158;
  undefined8 local_150;
  undefined8 uStack_148;
  undefined2 local_140;
  uint local_13c [65];
  long local_38;
  
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (param_2 < 0xf) {
    local_158 = 0;
    local_140 = 0x2b;
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
    local_170 = &PTR_FUN_100e709f8;
    local_168 = 0x100;
    uStack_148 = 4;
    local_150 = 4;
    local_160 = local_13c;
    local_13c[0] = param_2;
    CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_170);
    local_170 = &PTR_FUN_100e709f8;
    if ((local_160 != (uint *)0x0) && (local_160 != local_13c)) {
      operator_delete__(local_160);
    }
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  }
  else {
    _printf("CGameSession::SendRuneConsumeptionRequest: invalid type:%d\n");
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

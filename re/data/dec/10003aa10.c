// ==== SendAcceptLottoItem @ 10003aa10 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CGameSession::SendAcceptLottoItem(unsigned int, bool) */

void __thiscall CGameSession::SendAcceptLottoItem(CGameSession *this,uint param_1,bool param_2)

{
  undefined **local_170;
  undefined8 local_168;
  undefined1 *local_160;
  undefined8 local_158;
  undefined8 local_150;
  undefined8 uStack_148;
  undefined2 local_140;
  undefined1 local_13c;
  uint local_13b;
  long local_38;
  
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (*(long *)(this + 0x5c0) != 0) {
    local_158 = 0;
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
    local_140 = 0x891;
    local_170 = &PTR_FUN_100e709f8;
    local_168 = 0x100;
    uStack_148 = _UNK_100d094e8;
    local_150 = 5;
    local_160 = &local_13c;
    local_13c = param_2;
    local_13b = param_1;
    CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_170);
    local_170 = &PTR_FUN_100e709f8;
    if ((local_160 != (undefined1 *)0x0) && (local_160 != &local_13c)) {
      operator_delete__(local_160);
    }
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

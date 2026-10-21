// ==== SendRandDungeonSelProfResp @ 10003b29c ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CGameSession::SendRandDungeonSelProfResp(int, bool) */

void __thiscall
CGameSession::SendRandDungeonSelProfResp(CGameSession *this,int param_1,bool param_2)

{
  undefined **local_170;
  undefined8 local_168;
  int *local_160;
  undefined8 local_158;
  undefined8 local_150;
  undefined8 uStack_148;
  undefined2 local_140;
  int local_13c;
  undefined1 local_138;
  long local_38;
  
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (*(long *)(this + 0x5c0) != 0) {
    local_158 = 0;
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
    local_140 = 0xa09;
    local_170 = &PTR_FUN_100e709f8;
    local_168 = 0x100;
    uStack_148 = _UNK_100d095a8;
    local_150 = 5;
    local_160 = &local_13c;
    local_13c = param_1;
    local_138 = param_2;
    CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_170);
    local_170 = &PTR_FUN_100e709f8;
    if ((local_160 != (int *)0x0) && (local_160 != &local_13c)) {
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

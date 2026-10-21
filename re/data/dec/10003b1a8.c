// ==== SendRandDungeonJoinQueue @ 10003b1a8 ====

/* CGameSession::SendRandDungeonJoinQueue(DungeonQueueType, DungeonSpecificMap) */

void __thiscall
CGameSession::SendRandDungeonJoinQueue(CGameSession *this,undefined4 param_2,undefined4 param_3)

{
  undefined **local_170;
  undefined8 local_168;
  undefined4 *local_160;
  undefined8 local_158;
  undefined8 local_150;
  undefined8 uStack_148;
  undefined2 local_140;
  undefined4 local_13c;
  undefined4 uStack_138;
  long local_38;
  
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (*(long *)(this + 0x5c0) != 0) {
    local_158 = 0;
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
    local_140 = 0xa07;
    local_170 = &PTR_FUN_100e709f8;
    local_168 = 0x100;
    uStack_148 = 8;
    local_150 = 8;
    local_160 = &local_13c;
    local_13c = param_2;
    uStack_138 = param_3;
    CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_170);
    local_170 = &PTR_FUN_100e709f8;
    if ((local_160 != (undefined4 *)0x0) && (local_160 != &local_13c)) {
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

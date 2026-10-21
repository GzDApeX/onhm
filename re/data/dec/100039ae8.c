// ==== SendGuildKick @ 100039ae8 ====

/* CGameSession::SendGuildKick(unsigned int) */

void __thiscall CGameSession::SendGuildKick(CGameSession *this,uint param_1)

{
  int iVar1;
  undefined **local_170;
  undefined8 local_168;
  uint *local_160;
  undefined8 local_158;
  undefined8 local_150;
  undefined8 uStack_148;
  undefined2 local_140;
  uint local_13c;
  int iStack_138;
  long local_38;
  
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  if ((*(long *)(this + 0x5c0) != 0) &&
     (iVar1 = *(int *)(*(long *)(this + 0x5c0) + 0x2b40), iVar1 != 0)) {
    local_158 = 0;
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
    local_140 = 0x860;
    local_170 = &PTR_FUN_100e709f8;
    local_168 = 0x100;
    uStack_148 = 8;
    local_150 = 8;
    local_160 = &local_13c;
    local_13c = param_1;
    iStack_138 = iVar1;
    CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_170);
    local_170 = &PTR_FUN_100e709f8;
    if ((local_160 != (uint *)0x0) && (local_160 != &local_13c)) {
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

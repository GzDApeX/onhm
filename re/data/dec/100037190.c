// ==== SendRequestObjectQuestStatus @ 100037190 ====

/* CGameSession::SendRequestObjectQuestStatus(LocatableObject const*) */

void __thiscall
CGameSession::SendRequestObjectQuestStatus(CGameSession *this,LocatableObject *param_1)

{
  uint uVar1;
  undefined **local_170;
  undefined8 local_168;
  undefined8 *local_160;
  undefined8 local_158;
  undefined8 local_150;
  undefined8 uStack_148;
  undefined2 local_140;
  undefined8 local_13c [32];
  long local_38;
  
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (((param_1 != (LocatableObject *)0x0) &&
      (((**(uint **)(param_1 + 0x18) ^ 0xffffffff) & 0x20a) != 0)) &&
     ((**(uint **)(param_1 + 0x18) != 0x40a ||
      ((uVar1 = *(int *)(param_1 + 0x760) - 0xef6,
       0x10 < uVar1 || (1 << (ulong)(uVar1 & 0x1f) & 0x1f0bfU) == 0 &&
       (1 < *(int *)(param_1 + 0x760) - 3999U)))))) {
    local_158 = 0;
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
    local_13c[0] = *(undefined8 *)(param_1 + 8);
    local_170 = &PTR_FUN_100e709f8;
    local_168 = 0x100;
    uStack_148 = 8;
    local_150 = 8;
    local_140 = 0x443;
    local_160 = local_13c;
    CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_170);
    local_170 = &PTR_FUN_100e709f8;
    if ((local_160 != (undefined8 *)0x0) && (local_160 != local_13c)) {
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

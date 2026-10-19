// ==== SendReceiveMoneyRequest @ 100160500 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* MailSystem::SendReceiveMoneyRequest() */

void __thiscall MailSystem::SendReceiveMoneyRequest(MailSystem *this)

{
  ulong uVar1;
  undefined4 uVar2;
  undefined **local_180;
  undefined8 local_178;
  undefined4 *local_170;
  undefined8 local_168;
  long local_160;
  ulong uStack_158;
  undefined2 local_150;
  undefined4 local_14c;
  undefined4 uStack_148;
  long local_48;
  
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  local_168 = 0;
  local_150 = 0x50e;
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
  local_180 = &PTR_FUN_100e709f8;
  local_178 = 0x100;
  uStack_158 = _UNK_100d09578;
  uStack_148 = (undefined4)*(undefined8 *)(*(long *)PTR_s_instance_100f7dbe0 + 0x88);
  local_14c = 7;
  local_160 = _DAT_100d09570 + 4;
  uVar2 = *(undefined4 *)(this + 0x508);
  uVar1 = _DAT_100d09570 + 8;
  local_170 = &local_14c;
  if (0x100 < uVar1) {
    (*(code *)PTR_FUN_100e70a10)(&local_180,uVar1);
  }
  if (uStack_158 < uVar1) {
    uStack_158 = uVar1;
  }
  *(undefined4 *)((long)local_170 + local_160) = uVar2;
  local_160 = local_160 + 4;
  CClientSession::SendPacket(*(CClientSession **)PTR_s_instance_100f7da70,(INetPacket *)&local_180);
  local_180 = &PTR_FUN_100e709f8;
  if ((local_170 != (undefined4 *)0x0) && (local_170 != &local_14c)) {
    operator_delete__(local_170);
  }
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

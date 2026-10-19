// ==== SendGetMailListRequest @ 1001600b8 ====

/* WARNING: Removing unreachable block (ram,0x000100160158) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* MailSystem::SendGetMailListRequest(bool) */

void __thiscall MailSystem::SendGetMailListRequest(MailSystem *this,bool param_1)

{
  undefined **local_180;
  undefined8 local_178;
  undefined4 *local_170;
  undefined8 local_168;
  undefined8 local_160;
  ulong uStack_158;
  undefined2 local_150;
  undefined4 local_14c;
  undefined1 local_148;
  undefined4 uStack_147;
  long local_48;
  
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  local_168 = 0;
  local_150 = 0x50e;
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
  local_180 = &PTR_FUN_100e709f8;
  local_178 = 0x100;
  local_14c = 0;
  uStack_158 = _UNK_100d095a8;
  uStack_147 = *(undefined4 *)(*(long *)PTR_s_instance_100f7dbe0 + 0x88);
  if (_UNK_100d095a8 < 9) {
    uStack_158 = 9;
  }
  local_160 = 9;
  local_170 = &local_14c;
  local_148 = param_1;
  CClientSession::SendPacket(*(CClientSession **)PTR_s_instance_100f7da70,(INetPacket *)&local_180);
  local_180 = &PTR_FUN_100e709f8;
  if ((local_170 != (undefined4 *)0x0) && (local_170 != &local_14c)) {
    operator_delete__(local_170);
  }
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_48) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}

// ==== SendReceiveMailAttachRequest @ 100160670 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* MailSystem::SendReceiveMailAttachRequest(int, unsigned int, unsigned int, unsigned int) */

void __thiscall
MailSystem::SendReceiveMailAttachRequest
          (MailSystem *this,int param_1,uint param_2,uint param_3,uint param_4)

{
  ulong uVar1;
  long lVar2;
  undefined **local_1a0;
  ulong local_198;
  undefined4 *local_190;
  undefined8 local_188;
  long local_180;
  ulong uStack_178;
  undefined2 local_170;
  undefined4 local_16c;
  undefined4 uStack_168;
  long local_68;
  
  local_68 = *(long *)PTR____stack_chk_guard_100f7c500;
  local_188 = 0;
  local_170 = 0x50e;
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
  local_1a0 = &PTR_FUN_100e709f8;
  local_198 = 0x100;
  uStack_178 = _UNK_100d09578;
  uStack_168 = (undefined4)*(undefined8 *)(*(long *)PTR_s_instance_100f7dbe0 + 0x88);
  local_16c = 5;
  local_180 = _DAT_100d09570 + 4;
  uVar1 = _DAT_100d09570 + 8;
  local_190 = &local_16c;
  if (0x100 < uVar1) {
    (*(code *)PTR_FUN_100e70a10)(&local_1a0,uVar1);
  }
  if (uStack_178 < uVar1) {
    uStack_178 = uVar1;
  }
  *(int *)((long)local_190 + local_180) = param_1;
  lVar2 = local_180 + 4;
  uVar1 = local_180 + 8;
  local_180 = lVar2;
  if (local_198 < uVar1) {
    (*(code *)local_1a0[3])(&local_1a0,uVar1);
  }
  if (uStack_178 < uVar1) {
    uStack_178 = uVar1;
  }
  *(uint *)((long)local_190 + local_180) = param_2;
  lVar2 = local_180 + 4;
  uVar1 = local_180 + 8;
  local_180 = lVar2;
  if (local_198 < uVar1) {
    (*(code *)local_1a0[3])(&local_1a0,uVar1);
  }
  if (uStack_178 < uVar1) {
    uStack_178 = uVar1;
  }
  *(uint *)((long)local_190 + local_180) = param_3;
  lVar2 = local_180 + 4;
  uVar1 = local_180 + 8;
  local_180 = lVar2;
  if (local_198 < uVar1) {
    (*(code *)local_1a0[3])(&local_1a0,uVar1);
  }
  if (uStack_178 < uVar1) {
    uStack_178 = uVar1;
  }
  *(uint *)((long)local_190 + local_180) = param_4;
  local_180 = local_180 + 4;
  CClientSession::SendPacket(*(CClientSession **)PTR_s_instance_100f7da70,(INetPacket *)&local_1a0);
  local_1a0 = &PTR_FUN_100e709f8;
  if ((local_190 != (undefined4 *)0x0) && (local_190 != &local_16c)) {
    operator_delete__(local_190);
  }
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

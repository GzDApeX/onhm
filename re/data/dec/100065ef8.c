// ==== FUN_100065ef8 @ 100065ef8 ====

void FUN_100065ef8(CClientSession *param_1,undefined2 param_2,undefined1 *param_3,long param_4)

{
  ulong uVar1;
  undefined1 uVar2;
  undefined **local_190;
  ulong local_188;
  undefined1 *puStack_180;
  undefined8 local_178;
  long lStack_170;
  ulong local_168;
  undefined2 local_160;
  undefined1 auStack_15c [260];
  long local_58;
  
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  local_168 = 0;
  lStack_170 = 0;
  local_178 = 0;
  puStack_180 = (undefined1 *)0x0;
  local_188 = 0;
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
  local_190 = &PTR_FUN_100e709f8;
  local_160 = param_2;
  do {
    uVar2 = *param_3;
    uVar1 = lStack_170 + 1;
    if (local_188 < uVar1) {
      (*(code *)local_190[3])(&local_190,uVar1);
    }
    if (local_168 < uVar1) {
      local_168 = uVar1;
    }
    puStack_180[lStack_170] = uVar2;
    lStack_170 = lStack_170 + 1;
    param_4 = param_4 + -1;
    param_3 = param_3 + 1;
  } while (param_4 != 0);
  CClientSession::SendPacket(param_1,(INetPacket *)&local_190);
  local_190 = &PTR_FUN_100e709f8;
  if ((puStack_180 != (undefined1 *)0x0) && (puStack_180 != auStack_15c)) {
    operator_delete__(puStack_180);
  }
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

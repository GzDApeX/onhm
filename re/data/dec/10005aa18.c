// ==== SendChatUIConfig @ 10005aa18 ====

/* CGameSession::SendChatUIConfig(signed char*, signed char*) */

void __thiscall CGameSession::SendChatUIConfig(CGameSession *this,signed *param_1,signed *param_2)

{
  ulong uVar1;
  signed sVar2;
  long lVar3;
  long lVar4;
  undefined **local_1a8;
  ulong local_1a0;
  undefined4 *local_198;
  undefined8 local_190;
  long local_188;
  ulong uStack_180;
  undefined2 local_178;
  undefined4 local_174 [65];
  long local_70;
  
  lVar4 = 0;
  local_70 = *(long *)PTR____stack_chk_guard_100f7c500;
  local_190 = 0;
  local_178 = 0x423;
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
  local_1a8 = &PTR_FUN_100e709f8;
  local_1a0 = 0x100;
  local_174[0] = 0xf;
  uStack_180 = 4;
  local_188 = 4;
  local_198 = local_174;
  lVar3 = local_188;
  do {
    local_188 = lVar3;
    sVar2 = param_1[lVar4];
    uVar1 = local_188 + 1;
    if (local_1a0 < uVar1) {
      (*(code *)local_1a8[3])(&local_1a8,uVar1);
    }
    if (uStack_180 < uVar1) {
      uStack_180 = uVar1;
    }
    *(signed *)((long)local_198 + local_188) = sVar2;
    lVar3 = local_188 + 1;
    this[lVar4 + 0x1196d] = *(CGameSession *)(param_1 + lVar4);
    lVar4 = lVar4 + 1;
  } while (lVar4 != 0xf);
  uVar1 = local_188 + 5;
  local_188 = lVar3;
  if (local_1a0 < uVar1) {
    (*(code *)local_1a8[3])(&local_1a8,uVar1);
  }
  if (uStack_180 < uVar1) {
    uStack_180 = uVar1;
  }
  lVar3 = 0;
  *(undefined4 *)((long)local_198 + local_188) = 0xc;
  local_188 = local_188 + 4;
  do {
    sVar2 = param_2[lVar3];
    uVar1 = local_188 + 1;
    if (local_1a0 < uVar1) {
      (*(code *)local_1a8[3])(&local_1a8,uVar1);
    }
    if (uStack_180 < uVar1) {
      uStack_180 = uVar1;
    }
    *(bool *)((long)local_198 + local_188) = sVar2 != (signed)0x0;
    local_188 = local_188 + 1;
    this[lVar3 + 0x11960] = (CGameSession)(sVar2 != (signed)0x0);
    lVar3 = lVar3 + 1;
  } while (lVar3 != 0xc);
  this[0x1196c] = (CGameSession)0x0;
  CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_1a8);
  local_1a8 = &PTR_FUN_100e709f8;
  if ((local_198 != (undefined4 *)0x0) && (local_198 != local_174)) {
    operator_delete__(local_198);
  }
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_70) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

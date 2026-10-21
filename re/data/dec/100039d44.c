// ==== SendGuildChangeRemark @ 100039d44 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CGameSession::SendGuildChangeRemark(unsigned int, char const*) */

void __thiscall CGameSession::SendGuildChangeRemark(CGameSession *this,uint param_1,char *param_2)

{
  ulong uVar1;
  size_t sVar2;
  undefined4 uVar3;
  size_t sVar4;
  undefined **local_190;
  ulong local_188;
  uint *local_180;
  undefined8 local_178;
  long local_170;
  ulong uStack_168;
  undefined2 local_160;
  uint local_15c [65];
  long local_58;
  
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  if ((*(long *)(this + 0x5c0) != 0) && (*(int *)(*(long *)(this + 0x5c0) + 0x2b40) != 0)) {
    local_178 = 0;
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
    local_160 = 0x864;
    local_190 = &PTR_FUN_100e709f8;
    local_188 = 0x100;
    local_180 = local_15c;
    local_15c[0] = param_1;
    sVar4 = _strlen(param_2);
    sVar2 = sVar4;
    if (0x27ff < sVar4) {
      sVar2 = 0x2800;
    }
    uStack_168 = _UNK_100d09598;
    local_170 = _DAT_100d09590;
    *(short *)(local_180 + 1) = (short)sVar2;
    local_170 = local_170 + 2;
    if (sVar4 != 0) {
      uVar1 = local_170 + sVar2;
      if (local_188 < uVar1) {
        (*(code *)local_190[3])(&local_190,uVar1);
      }
      if (uStack_168 < uVar1) {
        uStack_168 = uVar1;
      }
      _memcpy((void *)((long)local_180 + local_170),param_2,sVar2);
      local_170 = local_170 + sVar2;
    }
    uVar3 = *(undefined4 *)(*(long *)(this + 0x5c0) + 0x2b40);
    uVar1 = local_170 + 4;
    if (local_188 < uVar1) {
      (*(code *)local_190[3])(&local_190,uVar1);
    }
    if (uStack_168 < uVar1) {
      uStack_168 = uVar1;
    }
    *(undefined4 *)((long)local_180 + local_170) = uVar3;
    local_170 = local_170 + 4;
    CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_190);
    local_190 = &PTR_FUN_100e709f8;
    if ((local_180 != (uint *)0x0) && (local_180 != local_15c)) {
      operator_delete__(local_180);
    }
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

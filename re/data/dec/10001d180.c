// ==== SendDeleteCharacter @ 10001d180 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CGameSession::SendDeleteCharacter(unsigned long long, char const*) */

void __thiscall
CGameSession::SendDeleteCharacter(CGameSession *this,ulonglong param_1,char *param_2)

{
  ulong uVar1;
  size_t sVar2;
  size_t sVar3;
  undefined **local_190;
  ulong local_188;
  ulonglong *local_180;
  undefined8 local_178;
  long local_170;
  ulong uStack_168;
  undefined2 local_160;
  ulonglong local_15c [32];
  long local_58;
  
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  if ((param_1 >> 0x20 == 0x20a && param_2 != (char *)0x0) && (*param_2 != '\0')) {
    local_178 = 0;
    local_160 = 0x49;
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
    local_190 = &PTR_FUN_100e709f8;
    local_188 = 0x100;
    local_180 = local_15c;
    local_15c[0] = param_1;
    sVar3 = _strlen(param_2);
    sVar2 = sVar3;
    if (0x27ff < sVar3) {
      sVar2 = 0x2800;
    }
    uStack_168 = _UNK_100d09458;
    local_170 = _DAT_100d09450;
    *(short *)(local_180 + 1) = (short)sVar2;
    local_170 = local_170 + 2;
    if (sVar3 != 0) {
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
    CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_190);
    __canPlay = 0;
    local_190 = &PTR_FUN_100e709f8;
    if ((local_180 != (ulonglong *)0x0) && (local_180 != local_15c)) {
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

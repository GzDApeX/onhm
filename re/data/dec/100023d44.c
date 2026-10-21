// ==== HandleBanned @ 100023d44 ====

/* CGameSession::HandleBanned(INetPacket&) */

void __thiscall CGameSession::HandleBanned(CGameSession *this,INetPacket *param_1)

{
  undefined *puVar1;
  void *pvVar2;
  char *pcVar3;
  DlgMsgBox *this_00;
  uint uVar4;
  ulong uVar5;
  ulong uVar6;
  ulong uVar7;
  void *local_2a8;
  undefined8 uStack_2a0;
  ulong local_298;
  undefined1 *local_290;
  undefined8 local_288;
  ulong local_280;
  void *local_278;
  undefined8 uStack_270;
  long local_268;
  undefined8 local_260;
  undefined8 uStack_258;
  undefined8 uStack_250;
  undefined8 uStack_248;
  undefined8 local_240;
  undefined8 uStack_238;
  undefined8 uStack_230;
  undefined8 uStack_228;
  undefined8 local_220;
  undefined8 uStack_218;
  undefined8 uStack_210;
  undefined8 uStack_208;
  undefined8 local_200;
  undefined8 uStack_1f8;
  undefined8 uStack_1f0;
  undefined8 uStack_1e8;
  undefined8 local_1e0;
  undefined8 uStack_1d8;
  undefined8 uStack_1d0;
  undefined8 uStack_1c8;
  undefined8 local_1c0;
  undefined8 uStack_1b8;
  undefined8 uStack_1b0;
  undefined8 uStack_1a8;
  undefined8 local_1a0;
  undefined8 uStack_198;
  undefined8 uStack_190;
  undefined8 uStack_188;
  undefined8 local_180;
  undefined8 uStack_178;
  undefined8 uStack_170;
  undefined8 uStack_168;
  undefined8 local_160;
  undefined8 uStack_158;
  undefined8 uStack_150;
  undefined8 uStack_148;
  undefined8 local_140;
  undefined8 uStack_138;
  undefined8 uStack_130;
  undefined8 uStack_128;
  undefined8 local_120;
  undefined8 uStack_118;
  undefined8 uStack_110;
  undefined8 uStack_108;
  undefined8 local_100;
  undefined8 uStack_f8;
  undefined8 uStack_f0;
  undefined8 uStack_e8;
  undefined8 local_e0;
  undefined8 uStack_d8;
  undefined8 uStack_d0;
  undefined8 uStack_c8;
  undefined8 local_c0;
  undefined8 uStack_b8;
  undefined8 uStack_b0;
  undefined8 uStack_a8;
  undefined8 local_a0;
  undefined8 uStack_98;
  undefined8 uStack_90;
  undefined8 uStack_88;
  undefined8 local_80;
  undefined8 uStack_78;
  undefined8 uStack_70;
  undefined8 uStack_68;
  long local_58;
  
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  uStack_270 = 0;
  local_290 = (undefined1 *)0x0;
  local_288 = 0;
  local_280 = 0;
  local_2a8 = (void *)0x0;
  uStack_2a0 = 0;
  local_298 = 0;
  uVar6 = *(ulong *)(param_1 + 0x18) + 4;
  uVar7 = *(ulong *)(param_1 + 0x28);
  uVar5 = *(ulong *)(param_1 + 0x18);
  if (uVar6 <= uVar7) {
    *(ulong *)(param_1 + 0x18) = uVar6;
    uVar5 = uVar6;
  }
  uVar6 = uVar5 + 2;
  if (uVar7 < uVar6) {
    local_278 = (void *)0x0;
    local_268 = 0;
    uVar6 = uVar5;
  }
  else {
    uVar5 = (ulong)*(ushort *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar6;
    local_278 = (void *)0x0;
    local_268 = 0;
    if ((uVar5 != 0) && (uVar5 <= uVar7 - uVar6)) {
      pvVar2 = operator_new__(uVar5);
      if (uVar6 + uVar5 <= uVar7) {
        _memcpy(pvVar2,(void *)(*(long *)(param_1 + 0x10) + uVar6),uVar5);
        *(ulong *)(param_1 + 0x18) = uVar6 + uVar5;
      }
      std::string::append((char *)&local_278,(ulong)pvVar2);
      operator_delete__(pvVar2);
      uVar6 = *(ulong *)(param_1 + 0x18);
      uVar7 = *(ulong *)(param_1 + 0x28);
    }
  }
  uVar5 = uVar6 + 2;
  if (uVar7 < uVar5) {
    uVar4 = 0;
  }
  else {
    uVar4 = (uint)*(ushort *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar5;
    uVar6 = uVar5;
  }
  if ((long)local_280 < 0) {
    *local_290 = 0;
    local_288 = 0;
    uVar6 = *(ulong *)(param_1 + 0x18);
    uVar7 = *(ulong *)(param_1 + 0x28);
  }
  else {
    local_290 = (undefined1 *)((ulong)local_290 & 0xffffffffffffff00);
    local_280 = local_280 & 0xffffffffffffff;
  }
  if ((uVar4 != 0) && (uVar5 = (ulong)uVar4, uVar5 <= uVar7 - uVar6)) {
    if ((long)local_280 < 0) {
      *local_290 = 0;
      local_288 = 0;
    }
    else {
      local_290 = (undefined1 *)((ulong)local_290 & 0xffffffffffffff00);
      local_280 = local_280 & 0xffffffffffffff;
    }
    pvVar2 = operator_new__(uVar5);
    uVar6 = *(long *)(param_1 + 0x18) + uVar5;
    if (uVar6 <= *(ulong *)(param_1 + 0x28)) {
      _memcpy(pvVar2,(void *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),uVar5);
      *(ulong *)(param_1 + 0x18) = uVar6;
    }
    std::string::append((char *)&local_290,(ulong)pvVar2);
    operator_delete__(pvVar2);
    uVar6 = *(ulong *)(param_1 + 0x18);
    uVar7 = *(ulong *)(param_1 + 0x28);
  }
  uVar5 = uVar6 + 2;
  if (uVar7 < uVar5) {
    local_2a8 = (void *)((ulong)local_2a8._1_7_ << 8);
    local_298 = local_298 & 0xffffffffffffff;
  }
  else {
    uVar6 = (ulong)*(ushort *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar5;
    local_2a8 = (void *)((ulong)local_2a8._1_7_ << 8);
    local_298 = local_298 & 0xffffffffffffff;
    if ((uVar6 != 0) && (uVar6 <= uVar7 - uVar5)) {
      pvVar2 = operator_new__(uVar6);
      if (uVar5 + uVar6 <= uVar7) {
        _memcpy(pvVar2,(void *)(*(long *)(param_1 + 0x10) + uVar5),uVar6);
        *(ulong *)(param_1 + 0x18) = uVar5 + uVar6;
      }
      std::string::append((char *)&local_2a8,(ulong)pvVar2);
      operator_delete__(pvVar2);
    }
  }
  uStack_78 = 0;
  local_80 = 0;
  uStack_68 = 0;
  uStack_70 = 0;
  uStack_98 = 0;
  local_a0 = 0;
  uStack_88 = 0;
  uStack_90 = 0;
  uStack_b8 = 0;
  local_c0 = 0;
  uStack_a8 = 0;
  uStack_b0 = 0;
  uStack_d8 = 0;
  local_e0 = 0;
  uStack_c8 = 0;
  uStack_d0 = 0;
  uStack_f8 = 0;
  local_100 = 0;
  uStack_e8 = 0;
  uStack_f0 = 0;
  uStack_118 = 0;
  local_120 = 0;
  uStack_108 = 0;
  uStack_110 = 0;
  uStack_138 = 0;
  local_140 = 0;
  uStack_128 = 0;
  uStack_130 = 0;
  uStack_158 = 0;
  local_160 = 0;
  uStack_148 = 0;
  uStack_150 = 0;
  uStack_178 = 0;
  local_180 = 0;
  uStack_168 = 0;
  uStack_170 = 0;
  uStack_198 = 0;
  local_1a0 = 0;
  uStack_188 = 0;
  uStack_190 = 0;
  uStack_1b8 = 0;
  local_1c0 = 0;
  uStack_1a8 = 0;
  uStack_1b0 = 0;
  uStack_1d8 = 0;
  local_1e0 = 0;
  uStack_1c8 = 0;
  uStack_1d0 = 0;
  uStack_1f8 = 0;
  local_200 = 0;
  uStack_1e8 = 0;
  uStack_1f0 = 0;
  uStack_218 = 0;
  local_220 = 0;
  uStack_208 = 0;
  uStack_210 = 0;
  uStack_238 = 0;
  local_240 = 0;
  uStack_228 = 0;
  uStack_230 = 0;
  uStack_258 = 0;
  local_260 = 0;
  uStack_248 = 0;
  uStack_250 = 0;
  pcVar3 = (char *)CStringManager::GetString(0x8d0);
  _snprintf((char *)&local_260,0x200,pcVar3);
  puVar1 = PTR_s_instance_100f7db88;
  Game::SetWarning(*(Game **)PTR_s_instance_100f7db88,(char *)&local_260,false,true,2,false);
  this_00 = (DlgMsgBox *)Game::GetCurMsgBox(*(Game **)puVar1);
  DlgMsgBox::SetLastMsgLocked(this_00,true);
  if ((long)local_298 < 0) {
    operator_delete(local_2a8);
  }
  if ((long)local_280 < 0) {
    operator_delete(local_290);
  }
  if (local_268 < 0) {
    operator_delete(local_278);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_58) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}

// ==== SendSpellCast @ 100068dcc ====

/* CGameSession::SendSpellCast(unsigned int, unsigned long long) */

void __thiscall CGameSession::SendSpellCast(CGameSession *this,uint param_1,ulonglong param_2)

{
  long lVar1;
  ButtonSwitch *this_00;
  undefined **local_190;
  undefined8 local_188;
  uint *local_180;
  undefined8 local_178;
  undefined8 local_170;
  undefined8 uStack_168;
  undefined2 local_160;
  uint local_15c;
  ulonglong local_158;
  long local_58;
  
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  lVar1 = *(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178);
  if ((lVar1 != 0) && (*(char *)(lVar1 + 0x7fc) == '\x01')) {
    this_00 = *(ButtonSwitch **)(lVar1 + 600);
    if (this_00 != (ButtonSwitch *)0x0 &&
        *(DlgShortcutBar **)(lVar1 + 0x2a0) != (DlgShortcutBar *)0x0) {
      DlgShortcutBar::BeforeAttack(*(DlgShortcutBar **)(lVar1 + 0x2a0),param_1);
      ButtonSwitch::BeforeAttack(this_00,param_1);
    }
  }
  local_178 = 0;
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
  local_160 = 0x247;
  local_190 = &PTR_FUN_100e709f8;
  local_188 = 0x100;
  uStack_168 = 0xc;
  local_170 = 0xc;
  local_180 = &local_15c;
  local_15c = param_1;
  local_158 = param_2;
  LootPrizeRouting::SpellRequested(param_1,param_2);
  CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_190);
  RuntimeSample::ObserveForwarded(param_1);
  local_190 = &PTR_FUN_100e709f8;
  if ((local_180 != (uint *)0x0) && (local_180 != &local_15c)) {
    operator_delete__(local_180);
  }
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

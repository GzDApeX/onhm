// ==== HandleSpellCastFailed @ 100069e8c ====

/* CGameSession::HandleSpellCastFailed(INetPacket&) */

void __thiscall CGameSession::HandleSpellCastFailed(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  undefined *puVar2;
  bool bVar3;
  uint uVar4;
  Unit *pUVar5;
  long lVar6;
  Unit *pUVar7;
  ulong uVar8;
  ulong uVar9;
  ulong uVar10;
  ulonglong uVar11;
  uint uVar12;
  uint uVar13;
  ButtonSwitch *this_00;
  long lVar14;
  
  uVar8 = *(ulong *)(param_1 + 0x18);
  uVar9 = uVar8 + 8;
  uVar10 = *(ulong *)(param_1 + 0x28);
  if (uVar10 < uVar9) {
    uVar11 = 0;
    uVar9 = uVar8;
  }
  else {
    uVar11 = *(ulonglong *)(*(long *)(param_1 + 0x10) + uVar8);
    *(ulong *)(param_1 + 0x18) = uVar9;
  }
  uVar8 = uVar9 + 4;
  if (uVar10 < uVar8) {
    uVar12 = 0;
  }
  else {
    uVar12 = *(uint *)(*(long *)(param_1 + 0x10) + uVar9);
    *(ulong *)(param_1 + 0x18) = uVar8;
    uVar1 = uVar9 + 8;
    uVar9 = uVar8;
    uVar8 = uVar1;
  }
  if (uVar10 < uVar8) {
    uVar13 = 0;
  }
  else {
    uVar13 = *(uint *)(*(long *)(param_1 + 0x10) + uVar9);
    *(ulong *)(param_1 + 0x18) = uVar8;
  }
  LootPrizeRouting::SpellFailed(uVar11,uVar12,uVar13);
  lVar14 = *(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178);
  if ((lVar14 == 0) || (*(char *)(lVar14 + 0x7fc) != '\x01')) {
    bVar3 = false;
  }
  else {
    this_00 = *(ButtonSwitch **)(lVar14 + 600);
    if (this_00 != (ButtonSwitch *)0x0 &&
        *(DlgShortcutBar **)(lVar14 + 0x2a0) != (DlgShortcutBar *)0x0) {
      DlgShortcutBar::AfterAttack(*(DlgShortcutBar **)(lVar14 + 0x2a0),uVar12);
      ButtonSwitch::AfterAttack(this_00,uVar12);
    }
    if (*(long *)(lVar14 + 0x4a8) != 0) {
      DlgBusinessSkills::onSpellFailed((uint)*(long *)(lVar14 + 0x4a8),uVar12);
    }
    bVar3 = true;
  }
  pUVar5 = (Unit *)ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,uVar11);
  puVar2 = PTR_s_instance_100f7dbe0;
  if (pUVar5 != (Unit *)0x0) {
    if (((uVar13 & 0xfffffffe) == 0x8008) &&
       (lVar6 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0),
       0 < *(int *)(lVar6 + 0x5c4))) {
      ObjectMgr::GetHero(*(ObjectMgr **)puVar2);
      Hero::ReportError(uVar13);
      return;
    }
    uVar4 = StateManager::GetState(*(StateManager **)(pUVar5 + 0x498),2);
    if ((uVar4 & 0xfffff7ff) == 0x3000) {
      StateManager::SetState(*(StateManager **)(pUVar5 + 0x498),0x800,0);
    }
    pUVar7 = (Unit *)ObjectMgr::GetHero(*(ObjectMgr **)puVar2);
    if (pUVar5 == pUVar7) {
      ObjectMgr::GetHero(*(ObjectMgr **)puVar2);
      Hero::ReportError(uVar13);
      if ((uVar13 & 0xfffffffe) == 0x8008) {
        return;
      }
    }
    bVar3 = uVar13 != 0x8014;
    Unit::SetSpellCastTime(pUVar5,0,0,1,uVar12);
    SpellEffectMgr::RemoveSpellEffectByGuid(*(SpellEffectMgr **)PTR_s_instance_100f7db08,uVar11,1);
  }
  if (lVar14 != 0 && bVar3) {
    SfxUI::Play2DSfx(4,0,0);
    return;
  }
  return;
}

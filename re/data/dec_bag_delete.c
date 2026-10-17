// ==== SendDestoryItem @ 10004b418 ====

/* WARNING: Removing unreachable block (ram,0x00010004b4a4) */
/* CGameSession::SendDestoryItem(unsigned long long, int, unsigned int) */

void __thiscall
CGameSession::SendDestoryItem(CGameSession *this,ulonglong param_1,int param_2,uint param_3)

{
  undefined **local_180;
  undefined8 local_178;
  ulonglong *local_170;
  undefined8 local_168;
  undefined8 local_160;
  undefined8 uStack_158;
  undefined2 local_150;
  ulonglong local_14c;
  int local_144;
  uint uStack_140;
  long local_48;
  
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  local_168 = 0;
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
  local_150 = 0x318;
  local_180 = &PTR_FUN_100e709f8;
  local_178 = 0x100;
  uStack_158 = 0x10;
  local_160 = 0x10;
  local_170 = &local_14c;
  local_14c = param_1;
  local_144 = param_2;
  uStack_140 = param_3;
  CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_180);
  local_180 = &PTR_FUN_100e709f8;
  if ((local_170 != (ulonglong *)0x0) && (local_170 != &local_14c)) {
    operator_delete__(local_170);
  }
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}



// no function at 0x100023e7e8

// ==== HandleItemUpdateCount @ 10004e860 ====

/* CGameSession::HandleItemUpdateCount(INetPacket&) */

void CGameSession::HandleItemUpdateCount(INetPacket *param_1)

{
  ulong uVar1;
  Object *this;
  long in_x1;
  uint in_w2;
  uint in_w8;
  ulong uVar2;
  ulong uVar3;
  ulong uVar4;
  
  uVar2 = *(ulong *)(in_x1 + 0x18);
  uVar3 = uVar2 + 4;
  uVar4 = *(ulong *)(in_x1 + 0x28);
  if (uVar3 <= uVar4) {
    in_w8 = *(uint *)(*(long *)(in_x1 + 0x10) + uVar2);
    *(ulong *)(in_x1 + 0x18) = uVar3;
    uVar2 = uVar3;
  }
  uVar1 = uVar2 + 8;
  if (uVar1 <= uVar4) {
    uVar3 = *(ulong *)(*(long *)(in_x1 + 0x10) + uVar2);
    *(ulong *)(in_x1 + 0x18) = uVar1;
    uVar2 = uVar1;
  }
  if (uVar2 + 4 <= uVar4) {
    in_w2 = *(uint *)(*(long *)(in_x1 + 0x10) + uVar2);
    *(ulong *)(in_x1 + 0x18) = uVar2 + 4;
  }
  if (((in_w8 < 0x1d1) &&
      (this = *(Object **)(*(long *)(*(long *)(param_1 + 0x5c0) + 0x8900) + (ulong)in_w8 * 8 + 0x70)
      , this != (Object *)0x0)) && (*(ulong *)(this + 8) == uVar3)) {
    Object::SetU32Value(this,3,in_w2);
    IGM::RefreshItemDlg(*(IGM **)(*(long *)PTR_s_instance_100f7db88 + 0x178));
    return;
  }
  return;
}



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




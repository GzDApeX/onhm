// ==== HandleSpellDamageLog @ 10006ac08 ====

/* CGameSession::HandleSpellDamageLog(INetPacket&) */

void __thiscall CGameSession::HandleSpellDamageLog(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  undefined4 uVar2;
  int iVar3;
  CombatLog *pCVar4;
  ulonglong uVar5;
  Unit *this_00;
  ulong uVar6;
  ulonglong uVar7;
  int iVar8;
  uint uVar9;
  ulong uVar10;
  ulong uVar11;
  
  pCVar4 = operator_new(0x70);
  *(undefined8 *)(pCVar4 + 8) = 0;
  *(undefined8 *)pCVar4 = 0;
  *(undefined8 *)(pCVar4 + 0x18) = 0;
  *(undefined8 *)(pCVar4 + 0x10) = 0;
  uVar2 = System::GetAppTime();
  *(undefined4 *)(pCVar4 + 0x20) = uVar2;
  *(undefined4 *)(pCVar4 + 0x68) = 0;
  uVar11 = *(ulong *)(param_1 + 0x18);
  uVar6 = uVar11 + 8;
  uVar10 = *(ulong *)(param_1 + 0x28);
  if (uVar10 < uVar6) {
    uVar5 = 0;
  }
  else {
    uVar5 = *(ulonglong *)(*(long *)(param_1 + 0x10) + uVar11);
    *(ulonglong *)(pCVar4 + 0x10) = uVar5;
    *(ulong *)(param_1 + 0x18) = uVar6;
    uVar1 = uVar11 + 0x10;
    uVar11 = uVar6;
    uVar6 = uVar1;
  }
  if (uVar10 < uVar6) {
    uVar7 = 0;
  }
  else {
    uVar7 = *(ulonglong *)(*(long *)(param_1 + 0x10) + uVar11);
    *(ulonglong *)(pCVar4 + 8) = uVar7;
    *(ulong *)(param_1 + 0x18) = uVar6;
    uVar11 = uVar6;
  }
  uVar6 = uVar11 + 4;
  if (uVar10 < uVar6) {
    uVar9 = 0;
  }
  else {
    uVar9 = *(uint *)(*(long *)(param_1 + 0x10) + uVar11);
    *(ulong *)(param_1 + 0x18) = uVar6;
    uVar1 = uVar11 + 8;
    uVar11 = uVar6;
    uVar6 = uVar1;
  }
  if (uVar10 < uVar6) {
    iVar3 = 0;
    uVar1 = uVar6;
  }
  else {
    iVar3 = *(int *)(*(long *)(param_1 + 0x10) + uVar11);
    *(int *)pCVar4 = iVar3;
    *(ulong *)(param_1 + 0x18) = uVar6;
    uVar1 = uVar6 + 4;
    uVar11 = uVar6;
  }
  if (uVar10 < uVar1) {
    iVar8 = 0;
  }
  else {
    iVar8 = *(int *)(*(long *)(param_1 + 0x10) + uVar11);
    *(int *)(pCVar4 + 4) = iVar8;
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar11 = uVar1;
  }
  if (uVar11 + 8 <= uVar10) {
    *(undefined8 *)(pCVar4 + 0x18) = *(undefined8 *)(*(long *)(param_1 + 0x10) + uVar11);
    *(ulong *)(param_1 + 0x18) = uVar11 + 8;
  }
  DlgHUD::NotifyHeroDamageLog(uVar5,uVar7,iVar3,iVar8,true,uVar9);
  this_00 = (Unit *)ObjectMgr::GetUnit(*(ObjectMgr **)PTR_s_instance_100f7dbe0,
                                       *(ulonglong *)(pCVar4 + 8));
  if (this_00 != (Unit *)0x0) {
    Unit::SetDefendResult(this_00,*(int *)pCVar4,*(ulonglong *)(pCVar4 + 0x10),300,0);
    Unit::DisplayCombatLog(this_00,pCVar4,true);
    if ((*(int *)pCVar4 == 0x14) &&
       (uVar6 = (**(code **)(*(long *)this_00 + 0x240))(this_00), (uVar6 & 1) == 0)) {
      iVar3 = Unit::GetSoundIDByState(this_00,8);
      Unit::Play3DSfx(this_00,iVar3,(vector3d *)0x0);
    }
  }
  operator_delete(pCVar4);
  return;
}

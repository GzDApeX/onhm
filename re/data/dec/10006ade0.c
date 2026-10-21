// ==== HandleSpellEat @ 10006ade0 ====

/* CGameSession::HandleSpellEat(INetPacket&) */

void __thiscall CGameSession::HandleSpellEat(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  short sVar2;
  int iVar3;
  Unit *pUVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  ulonglong uVar7;
  StateManager *pSVar8;
  
  uVar1 = *(long *)(param_1 + 0x18) + 8;
  if (*(ulong *)(param_1 + 0x28) < uVar1) {
    uVar7 = 0;
  }
  else {
    uVar7 = *(ulonglong *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  sVar2 = *(short *)(param_1 + 0x30);
  pUVar4 = (Unit *)ObjectMgr::GetUnit(*(ObjectMgr **)PTR_s_instance_100f7dbe0,uVar7);
  if (pUVar4 == (Unit *)0x0) {
    return;
  }
  pSVar8 = *(StateManager **)(pUVar4 + 0x498);
  if (sVar2 == 0x254) {
    uVar5 = Unit::GetSoundIDByState(pUVar4,7);
    uVar6 = 0x7000;
  }
  else {
    iVar3 = StateManager::GetState(pSVar8,2);
    if (iVar3 != 0x7000) {
      return;
    }
    pSVar8 = *(StateManager **)(pUVar4 + 0x498);
    uVar6 = 0x800;
    uVar5 = 0;
  }
  StateManager::SetState(pSVar8,uVar6,uVar5);
  return;
}

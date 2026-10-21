// ==== HandleRuneConsumptionResponse @ 10003f4c8 ====

/* CGameSession::HandleRuneConsumptionResponse(INetPacket&) */

CGameSession * __thiscall
CGameSession::HandleRuneConsumptionResponse(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  int iVar2;
  undefined *puVar3;
  bool bVar4;
  CGameSession *pCVar5;
  ulong uVar6;
  ulong uVar7;
  DlgStoreDeathMsg *this_00;
  STOREM *pSVar8;
  
  uVar6 = *(ulong *)(param_1 + 0x18);
  uVar7 = uVar6 + 4;
  if (*(ulong *)(param_1 + 0x28) < uVar7) {
    bVar4 = false;
    uVar1 = uVar7;
  }
  else {
    iVar2 = *(int *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar7;
    bVar4 = iVar2 == 2;
    uVar1 = uVar6 + 8;
    uVar6 = uVar7;
  }
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    uVar7 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  puVar3 = PTR_s_instance_100f7dba0;
  if (bVar4) {
    if (*(long *)PTR_s_instance_100f7db78 == 0) {
      this_00 = (DlgStoreDeathMsg *)0x0;
    }
    else {
      this_00 = *(DlgStoreDeathMsg **)(*(long *)PTR_s_instance_100f7db78 + 1000);
    }
    if ((int)uVar7 == 2) {
      pSVar8 = *(STOREM **)PTR_s_instance_100f7dba0;
      if (pSVar8 == (STOREM *)0x0) {
        pSVar8 = operator_new(0x6f8);
        STOREM::STOREM(pSVar8);
        (**(code **)(*(long *)pSVar8 + 0x10))(pSVar8,0);
        pSVar8 = *(STOREM **)puVar3;
        if (pSVar8 == (STOREM *)0x0) {
          pSVar8 = operator_new(0x6f8);
          STOREM::STOREM(pSVar8);
          (**(code **)(*(long *)pSVar8 + 0x10))(pSVar8,0);
        }
      }
      this = (CGameSession *)0x0;
      if (*(DlgStore **)(pSVar8 + 0x240) != (DlgStore *)0x0) {
        this = (CGameSession *)DlgStore::ShowMsgToOpenStore(*(DlgStore **)(pSVar8 + 0x240),0,2);
      }
      if (this_00 != (DlgStoreDeathMsg *)0x0) {
        *(undefined4 *)(this_00 + 0x328) = 0;
        *(undefined1 *)(*(long *)(this_00 + 0x278) + 0x103) = 1;
                    /* WARNING: Could not recover jumptable at 0x00010003f5f8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        pCVar5 = (CGameSession *)(**(code **)(*(long *)this_00 + 0x88))(this_00,1,1);
        return pCVar5;
      }
    }
    else if (((int)uVar7 == 3) && (this_00 != (DlgStoreDeathMsg *)0x0)) {
      pCVar5 = (CGameSession *)DlgStoreDeathMsg::ReviveFailed(this_00);
      return pCVar5;
    }
  }
  return this;
}

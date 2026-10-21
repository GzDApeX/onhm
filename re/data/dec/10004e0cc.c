// ==== HandleItemChangeSlot @ 10004e0cc ====

/* CGameSession::HandleItemChangeSlot(INetPacket&) */

void __thiscall CGameSession::HandleItemChangeSlot(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  int iVar3;
  long lVar4;
  long *plVar5;
  INetPacket *pIVar6;
  ulong uVar7;
  ulong uVar8;
  ulong uVar9;
  int unaff_w19;
  ItemStorage *this_00;
  
  uVar9 = *(ulong *)(param_1 + 0x18);
  uVar8 = uVar9 + 8;
  uVar7 = *(ulong *)(param_1 + 0x28);
  pIVar6 = param_1;
  if (uVar8 <= uVar7) {
    pIVar6 = *(INetPacket **)(*(long *)(param_1 + 0x10) + uVar9);
    *(ulong *)(param_1 + 0x18) = uVar8;
    uVar9 = uVar8;
  }
  uVar1 = uVar9 + 4;
  if (uVar1 <= uVar7) {
    uVar8 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar9);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar2 = uVar9 + 8;
    uVar9 = uVar1;
    uVar1 = uVar2;
  }
  if (uVar1 <= uVar7) {
    unaff_w19 = *(int *)(*(long *)(param_1 + 0x10) + uVar9);
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  this_00 = *(ItemStorage **)(*(long *)(this + 0x5c0) + 0x8900);
  if ((((((uint)uVar8 < 0x1d1) &&
        (lVar4 = *(long *)(this_00 + (uVar8 & 0xffffffff) * 8 + 0x70), lVar4 != 0)) &&
       (*(INetPacket **)(lVar4 + 8) == pIVar6)) ||
      (lVar4 = ItemStorage::GetItemByGuid(this_00,(ulonglong)pIVar6), lVar4 != 0)) &&
     (iVar3 = ItemStorage::SwapItem(this_00,*(int *)(lVar4 + 0x20),unaff_w19), iVar3 != 0)) {
    plVar5 = (long *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
                    /* WARNING: Could not recover jumptable at 0x00010004e1b4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(*plVar5 + 0x3b8))();
    return;
  }
  return;
}

// ==== HandleItemStorageUpgradeResp @ 10004fce0 ====

/* CGameSession::HandleItemStorageUpgradeResp(INetPacket&) */

void __thiscall CGameSession::HandleItemStorageUpgradeResp(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  undefined *puVar2;
  int iVar3;
  long *plVar4;
  undefined8 uVar5;
  ScrollCycle *this_00;
  ulong uVar6;
  ulong uVar7;
  ulong uVar8;
  long lVar9;
  int unaff_w21;
  ulong uVar10;
  undefined4 unaff_w23;
  
  uVar8 = *(ulong *)(param_1 + 0x18);
  uVar10 = uVar8 + 4;
  uVar6 = *(ulong *)(param_1 + 0x28);
  if (uVar6 < uVar10) {
    uVar7 = uVar10;
    if (uVar10 <= uVar6) goto LAB_10004fd1c;
LAB_10004fd54:
    uVar10 = 0;
    uVar1 = uVar7;
  }
  else {
    unaff_w21 = *(int *)(*(long *)(param_1 + 0x10) + uVar8);
    *(ulong *)(param_1 + 0x18) = uVar10;
    uVar7 = uVar8 + 8;
    uVar8 = uVar10;
    if (uVar6 < uVar7) goto LAB_10004fd54;
LAB_10004fd1c:
    uVar10 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar8);
    *(ulong *)(param_1 + 0x18) = uVar7;
    uVar1 = uVar7 + 4;
    uVar8 = uVar7;
  }
  if (uVar1 <= uVar6) {
    unaff_w23 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar8);
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  plVar4 = (long *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  puVar2 = PTR_s_instance_100f7db78;
  lVar9 = *(long *)(*(long *)PTR_s_instance_100f7db78 + 0x3d0);
  if (unaff_w21 == 1) {
    *(undefined4 *)(plVar4[0x1120] + uVar10 * 4 + 0xf00) = unaff_w23;
    (**(code **)(*plVar4 + 0x3b0))();
    if (lVar9 != 0) {
      uVar5 = CStringManager::GetString(0x4bf);
      DlgMsgBox::ShowMsg(lVar9,uVar5,0,10,2,3,0,0,1,"","",0,0x10,DAT_100fdb420,DAT_100fdb420,0);
    }
    plVar4 = *(long **)(*(long *)puVar2 + 0x518);
    if ((((plVar4 == (long *)0x0) || (iVar3 = (**(code **)(*plVar4 + 0xa0))(plVar4), iVar3 == 0)) ||
        ((ScrollCycle *)plVar4[0x4c] == (ScrollCycle *)0x0)) || (plVar4[0x4b] == 0))
    goto LAB_10004ff4c;
    ScrollCycle::SetCurItemPointerBottom((ScrollCycle *)plVar4[0x4c]);
    this_00 = (ScrollCycle *)plVar4[0x4b];
    iVar3 = (int)plVar4[0x4d];
  }
  else {
    if (unaff_w21 != 0) {
      return;
    }
    *(undefined4 *)(plVar4[0x1120] + uVar10 * 4 + 0xef8) = unaff_w23;
    (**(code **)(*plVar4 + 0x3b0))();
    if (lVar9 != 0) {
      uVar5 = CStringManager::GetString(0x4be);
      DlgMsgBox::ShowMsg(lVar9,uVar5,0,10,2,3,0,0,1,"","",0,0x10,DAT_100fdb420,DAT_100fdb420,0);
    }
    plVar4 = *(long **)(*(long *)puVar2 + 0x2e8);
    if (((plVar4 != (long *)0x0) && (iVar3 = (**(code **)(*plVar4 + 0xa0))(plVar4), iVar3 != 0)) &&
       ((ScrollCycle *)plVar4[0x45] != (ScrollCycle *)0x0)) {
      ScrollCycle::SetCurItemPointerBottom((ScrollCycle *)plVar4[0x45]);
    }
    plVar4 = *(long **)(*(long *)puVar2 + 0x518);
    if (((plVar4 == (long *)0x0) || (iVar3 = (**(code **)(*plVar4 + 0xa0))(plVar4), iVar3 == 0)) ||
       (((ScrollCycle *)plVar4[0x4b] == (ScrollCycle *)0x0 || (plVar4[0x4c] == 0))))
    goto LAB_10004ff4c;
    ScrollCycle::SetCurItemPointerBottom((ScrollCycle *)plVar4[0x4b]);
    this_00 = (ScrollCycle *)plVar4[0x4c];
    iVar3 = *(int *)((long)plVar4 + 0x26c);
  }
  ScrollCycle::SetCurItemPointer(this_00,iVar3,0.0);
LAB_10004ff4c:
  DlgStore::RequestStone();
  return;
}

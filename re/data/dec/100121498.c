// ==== LoadFromCreatePacket @ 100121498 ====

/* ItemStorage::LoadFromCreatePacket(INetPacket&) */

void __thiscall ItemStorage::LoadFromCreatePacket(ItemStorage *this,INetPacket *param_1)

{
  uint uVar1;
  int iVar2;
  long *plVar3;
  long lVar4;
  ulong uVar5;
  long lVar6;
  ulong uVar7;
  long unaff_x23;
  
  CleanStorage(this);
  lVar4 = *(long *)(param_1 + 0x18);
  uVar7 = lVar4 + 4;
  uVar5 = *(ulong *)(param_1 + 0x28);
  if (uVar5 < uVar7) {
    if (uVar7 <= uVar5) goto LAB_100121518;
LAB_1001214d4:
    if (uVar7 <= uVar5) goto LAB_100121540;
LAB_1001214dc:
    if (uVar7 <= uVar5) goto LAB_100121568;
LAB_1001214e4:
    if (uVar5 < uVar7) goto LAB_10012160c;
  }
  else {
    *(undefined4 *)(this + 0xef8) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar4);
    lVar6 = *(long *)(param_1 + 0x18);
    lVar4 = lVar6 + 4;
    *(long *)(param_1 + 0x18) = lVar4;
    uVar5 = *(ulong *)(param_1 + 0x28);
    uVar7 = lVar6 + 8;
    if (uVar5 < uVar7) goto LAB_1001214d4;
LAB_100121518:
    *(undefined4 *)(this + 0xefc) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar4);
    lVar6 = *(long *)(param_1 + 0x18);
    lVar4 = lVar6 + 4;
    *(long *)(param_1 + 0x18) = lVar4;
    uVar5 = *(ulong *)(param_1 + 0x28);
    uVar7 = lVar6 + 8;
    if (uVar5 < uVar7) goto LAB_1001214dc;
LAB_100121540:
    *(undefined4 *)(this + 0xf00) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar4);
    lVar6 = *(long *)(param_1 + 0x18);
    lVar4 = lVar6 + 4;
    *(long *)(param_1 + 0x18) = lVar4;
    uVar5 = *(ulong *)(param_1 + 0x28);
    uVar7 = lVar6 + 8;
    if (uVar5 < uVar7) goto LAB_1001214e4;
LAB_100121568:
    *(undefined4 *)(this + 0xf04) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar4);
    lVar6 = *(long *)(param_1 + 0x18);
    lVar4 = lVar6 + 4;
    *(long *)(param_1 + 0x18) = lVar4;
    uVar7 = lVar6 + 8;
    if (*(ulong *)(param_1 + 0x28) < uVar7) goto LAB_10012160c;
  }
  iVar2 = *(int *)(*(long *)(param_1 + 0x10) + lVar4);
  *(ulong *)(param_1 + 0x18) = uVar7;
  for (; iVar2 != 0; iVar2 = iVar2 + -1) {
    uVar7 = *(long *)(param_1 + 0x18) + 8;
    if (uVar7 <= *(ulong *)(param_1 + 0x28)) {
      unaff_x23 = *(long *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
      *(ulong *)(param_1 + 0x18) = uVar7;
    }
    plVar3 = (long *)CreateItemByPacket(this,param_1);
    if (plVar3 != (long *)0x0) {
      plVar3[1] = unaff_x23;
      uVar1 = *(uint *)(plVar3 + 4);
      if (uVar1 < 0x1d1) {
        if (*(long *)(this + (ulong)uVar1 * 8 + 0x70) == 0) {
          *(long **)(this + (ulong)uVar1 * 8 + 0x70) = plVar3;
        }
        else {
          (**(code **)(*plVar3 + 8))();
        }
      }
    }
  }
LAB_10012160c:
  (**(code **)(**(long **)(this + 8) + 0x3b8))();
                    /* WARNING: Could not recover jumptable at 0x000100121638. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(**(long **)(this + 8) + 0x3b0))();
  return;
}

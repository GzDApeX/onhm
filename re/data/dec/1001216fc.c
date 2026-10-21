// ==== LoadFromBankPacket @ 1001216fc ====

/* ItemStorage::LoadFromBankPacket(INetPacket&) */

void __thiscall ItemStorage::LoadFromBankPacket(ItemStorage *this,INetPacket *param_1)

{
  uint uVar1;
  int iVar2;
  long *plVar3;
  long lVar4;
  long lVar5;
  ulong uVar6;
  ulong uVar7;
  long unaff_x23;
  
  lVar4 = *(long *)(param_1 + 0x18);
  uVar6 = lVar4 + 4;
  uVar7 = *(ulong *)(param_1 + 0x28);
  if (uVar7 < uVar6) {
    if (uVar6 <= uVar7) goto LAB_100121768;
LAB_100121734:
    if (uVar7 < uVar6) goto LAB_10012180c;
  }
  else {
    *(undefined4 *)(this + 0xf00) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar4);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar4 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar4;
    uVar7 = *(ulong *)(param_1 + 0x28);
    uVar6 = lVar5 + 8;
    if (uVar7 < uVar6) goto LAB_100121734;
LAB_100121768:
    *(undefined4 *)(this + 0xf04) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar4);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar4 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar4;
    uVar6 = lVar5 + 8;
    if (*(ulong *)(param_1 + 0x28) < uVar6) goto LAB_10012180c;
  }
  iVar2 = *(int *)(*(long *)(param_1 + 0x10) + lVar4);
  *(ulong *)(param_1 + 0x18) = uVar6;
  for (; iVar2 != 0; iVar2 = iVar2 + -1) {
    uVar6 = *(long *)(param_1 + 0x18) + 8;
    if (uVar6 <= *(ulong *)(param_1 + 0x28)) {
      unaff_x23 = *(long *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
      *(ulong *)(param_1 + 0x18) = uVar6;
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
LAB_10012180c:
  (**(code **)(**(long **)(this + 8) + 0x3b8))();
                    /* WARNING: Could not recover jumptable at 0x000100121838. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(**(long **)(this + 8) + 0x3b0))();
  return;
}

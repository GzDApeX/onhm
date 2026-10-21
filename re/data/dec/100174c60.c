// ==== FUN_100174c60 @ 100174c60 ====

/* WARNING: Removing unreachable block (ram,0x000100174dfc) */

void FUN_100174c60(undefined4 *param_1,long param_2)

{
  ulong uVar1;
  long *plVar2;
  ulong uVar3;
  ulong uVar4;
  undefined8 *puVar5;
  int in_w8;
  long lVar6;
  ulong uVar7;
  ulong uVar8;
  ulong uVar9;
  int unaff_w21;
  undefined8 local_78;
  void *local_70;
  undefined8 uStack_68;
  long local_60;
  undefined8 local_58;
  undefined8 uStack_50;
  undefined8 local_48;
  
  uVar8 = *(ulong *)(param_2 + 0x18);
  uVar1 = uVar8 + 4;
  uVar7 = *(ulong *)(param_2 + 0x28);
  if (uVar1 <= uVar7) {
    in_w8 = *(int *)(*(long *)(param_2 + 0x10) + uVar8);
    *(ulong *)(param_2 + 0x18) = uVar1;
    uVar9 = uVar8 + 8;
    uVar8 = uVar1;
    uVar1 = uVar9;
  }
  uVar4 = uVar1;
  uVar9 = uVar8;
  if (uVar1 <= uVar7) {
    uVar8 = (ulong)*(uint *)(*(long *)(param_2 + 0x10) + uVar8);
    *(ulong *)(param_2 + 0x18) = uVar1;
    uVar4 = uVar1 + 4;
    uVar9 = uVar1;
  }
  uVar1 = uVar4;
  uVar3 = uVar9;
  if (uVar4 <= uVar7) {
    uVar9 = (ulong)*(uint *)(*(long *)(param_2 + 0x10) + uVar9);
    *(ulong *)(param_2 + 0x18) = uVar4;
    uVar1 = uVar4 + 4;
    uVar3 = uVar4;
  }
  if (uVar1 <= uVar7) {
    unaff_w21 = *(int *)(*(long *)(param_2 + 0x10) + uVar3);
    *(ulong *)(param_2 + 0x18) = uVar1;
  }
  if (in_w8 == 2) {
    param_1[1] = (int)uVar8;
    param_1[3] = (int)uVar9;
    lVar6 = 0x28;
  }
  else {
    if (in_w8 != 0) {
      return;
    }
    *param_1 = (int)uVar8;
    param_1[2] = (int)uVar9;
    lVar6 = 0x10;
  }
  plVar2 = (long *)((long)param_1 + lVar6);
  for (lVar6 = plVar2[1]; *plVar2 != lVar6; lVar6 = lVar6 + -0x38) {
  }
  plVar2[1] = *plVar2;
  local_70 = (void *)0x0;
  uStack_68 = 0;
  local_60 = 0;
  if (0 < unaff_w21) {
    do {
      FUN_100175c28(&local_78,param_2);
      puVar5 = (undefined8 *)plVar2[1];
      if (puVar5 < (undefined8 *)plVar2[2]) {
        *puVar5 = local_78;
        if (local_60 < 0) {
          FUN_10000f614(puVar5 + 1,local_70,uStack_68);
        }
        else {
          puVar5[3] = local_60;
          puVar5[2] = uStack_68;
          puVar5[1] = local_70;
        }
        puVar5[6] = local_48;
        puVar5[5] = uStack_50;
        puVar5[4] = local_58;
        puVar5 = puVar5 + 7;
        plVar2[1] = (long)puVar5;
      }
      else {
        puVar5 = (undefined8 *)FUN_100175ee0(plVar2,&local_78);
      }
      plVar2[1] = (long)puVar5;
      unaff_w21 = unaff_w21 + -1;
    } while (unaff_w21 != 0);
    if (local_60 < 0) {
      operator_delete(local_70);
    }
  }
  return;
}

// ==== HandleTalentResetResp @ 10006dbdc ====

/* CGameSession::HandleTalentResetResp(INetPacket&) */

void __thiscall CGameSession::HandleTalentResetResp(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  long lVar5;
  ulong uVar6;
  ulong uVar7;
  int iVar8;
  int iVar9;
  undefined4 unaff_w24;
  uint unaff_w25;
  undefined8 *puVar10;
  undefined8 *puVar11;
  undefined8 *puStack_88;
  uint uStack_80;
  undefined4 uStack_7c;
  undefined4 uStack_78;
  uint uStack_74;
  undefined4 uStack_70;
  undefined4 uStack_6c;
  long lStack_68;
  
  lStack_68 = *(long *)PTR____stack_chk_guard_100f7c500;
  uVar6 = *(ulong *)(param_1 + 0x28);
  lVar5 = *(long *)(param_1 + 0x10);
  uVar7 = *(ulong *)(param_1 + 0x18);
  uVar1 = uVar7 + 4;
  if (uVar1 <= uVar6) {
    uStack_74 = *(uint *)(lVar5 + uVar7);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar2 = uVar7 + 8;
    uVar7 = uVar1;
    uVar1 = uVar2;
  }
  uVar2 = uVar1;
  if (uVar1 <= uVar6) {
    uStack_80 = *(uint *)(lVar5 + uVar7);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar2 = uVar1 + 4;
    uVar7 = uVar1;
  }
  if (uVar2 <= uVar6) {
    uStack_70 = *(undefined4 *)(lVar5 + uVar7);
    *(ulong *)(param_1 + 0x18) = uVar2;
    uVar7 = uVar2;
    uVar2 = uVar2 + 4;
  }
  uVar1 = uVar2;
  if (uVar2 <= uVar6) {
    uStack_7c = *(undefined4 *)(lVar5 + uVar7);
    *(ulong *)(param_1 + 0x18) = uVar2;
    uVar1 = uVar2 + 4;
    uVar7 = uVar2;
  }
  uVar2 = uVar1;
  if (uVar1 <= uVar6) {
    uStack_6c = *(undefined4 *)(lVar5 + uVar7);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar2 = uVar1 + 4;
    uVar7 = uVar1;
  }
  if (uVar2 <= uVar6) {
    uStack_78 = *(undefined4 *)(lVar5 + uVar7);
    *(ulong *)(param_1 + 0x18) = uVar2;
  }
  Hero::SetSkillsetId(*(Hero **)(this + 0x5c0),&uStack_74);
  Hero::SetTalentUsedPoint(*(Hero **)(this + 0x5c0),&uStack_80);
  lVar5 = *(long *)(this + 0x5c0);
  iVar8 = (int)lVar5 + 0x8000;
  puVar3 = (undefined8 *)(lVar5 + 0x8888);
  puStack_88 = puVar3;
  FUN_10000b79c(&puStack_88,*(undefined8 *)(lVar5 + 0x8888));
  *(undefined8 **)(lVar5 + 0x8880) = puVar3;
  *(undefined8 *)(lVar5 + 0x8890) = 0;
  *puVar3 = 0;
  uVar1 = *(long *)(param_1 + 0x18) + 4;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    iVar8 = *(int *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
    if (iVar8 == 0) goto LAB_100069728;
  }
  iVar9 = 0;
  do {
    uVar7 = *(ulong *)(param_1 + 0x18);
    uVar1 = uVar7 + 4;
    if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
      unaff_w25 = *(uint *)(*(long *)(param_1 + 0x10) + uVar7);
      *(ulong *)(param_1 + 0x18) = uVar1;
      uVar6 = uVar7 + 8;
      uVar7 = uVar1;
      uVar1 = uVar6;
    }
    if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
      unaff_w24 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar7);
      *(ulong *)(param_1 + 0x18) = uVar1;
    }
    lVar5 = *(long *)(this + 0x5c0);
    puVar3 = *(undefined8 **)(lVar5 + 0x8888);
    if (*(undefined8 **)(lVar5 + 0x8888) == (undefined8 *)0x0) {
      puVar10 = (undefined8 *)(lVar5 + 0x8888);
      puVar11 = (undefined8 *)(lVar5 + 0x8888);
    }
    else {
      do {
        while (puVar4 = puVar3, puVar10 = puVar4, unaff_w25 < *(uint *)((long)puVar4 + 0x1c)) {
          puVar3 = (undefined8 *)*puVar4;
          puVar11 = puVar4;
          if ((undefined8 *)*puVar4 == (undefined8 *)0x0) goto LAB_1000696f0;
        }
        if (unaff_w25 <= *(uint *)((long)puVar4 + 0x1c)) goto LAB_100069648;
        puVar3 = (undefined8 *)puVar4[1];
      } while ((undefined8 *)puVar4[1] != (undefined8 *)0x0);
      puVar11 = puVar4 + 1;
    }
LAB_1000696f0:
    puVar4 = operator_new(0x28);
    *(uint *)((long)puVar4 + 0x1c) = unaff_w25;
    *(undefined4 *)(puVar4 + 4) = 0;
    *puVar4 = 0;
    puVar4[1] = 0;
    puVar4[2] = puVar10;
    *puVar11 = puVar4;
    if (**(long **)(lVar5 + 0x8880) != 0) {
      *(long *)(lVar5 + 0x8880) = **(long **)(lVar5 + 0x8880);
    }
    FUN_10000b484(*(undefined8 *)(lVar5 + 0x8888),puVar4);
    *(long *)(lVar5 + 0x8890) = *(long *)(lVar5 + 0x8890) + 1;
LAB_100069648:
    *(undefined4 *)(puVar4 + 4) = unaff_w24;
    iVar9 = iVar9 + 1;
  } while (iVar9 != iVar8);
LAB_100069728:
  if (*(long *)PTR____stack_chk_guard_100f7c500 != lStack_68) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}

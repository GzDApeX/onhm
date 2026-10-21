// ==== ~DlgPVPBattleResult @ 1002857ec ====

/* DlgPVPBattleResult::~DlgPVPBattleResult() */

DlgPVPBattleResult * __thiscall DlgPVPBattleResult::~DlgPVPBattleResult(DlgPVPBattleResult *this)

{
  DlgPVPBattleResult *pDVar1;
  undefined8 *puVar2;
  long *plVar3;
  long *plVar4;
  void *pvVar5;
  long lVar6;
  long lVar7;
  undefined8 *puVar8;
  DlgPVPBattleResult *pDVar9;
  DlgPVPBattleResult *pDStack_38;
  
  *(undefined ***)this = &PTR_ShowEffectFinish_100e7dd88;
  *(undefined8 *)(this + 0xd8) = 0;
  lVar6 = *(long *)(this + 0x20);
  if (lVar6 == 0) {
LAB_1001cc4c4:
    plVar4 = *(long **)(this + 0x18);
  }
  else {
    plVar4 = *(long **)(lVar6 + 0x18);
    do {
      plVar3 = plVar4;
      if (plVar3 == (long *)(lVar6 + 0x10)) goto LAB_1001cc4c4;
      plVar4 = (long *)plVar3[1];
    } while ((DlgPVPBattleResult *)plVar3[2] != this);
    lVar7 = *plVar3;
    *(long **)(lVar7 + 8) = plVar4;
    *plVar4 = lVar7;
    *(long *)(lVar6 + 0x20) = *(long *)(lVar6 + 0x20) + -1;
    operator_delete(plVar3);
    plVar4 = *(long **)(this + 0x18);
  }
  if (plVar4 != (long *)0x0) {
    (**(code **)(*plVar4 + 8))();
    *(undefined8 *)(this + 0x18) = 0;
  }
  if (*(long **)(this + 0x20) != (long *)0x0) {
    (**(code **)(**(long **)(this + 0x20) + 8))();
    *(undefined8 *)(this + 0x20) = 0;
  }
  puVar8 = *(undefined8 **)(this + 0x28);
  puVar2 = *(undefined8 **)(this + 0x30);
  if (puVar8 != puVar2) {
    do {
      if ((void *)*puVar8 != (void *)0x0) {
        operator_delete((void *)*puVar8);
      }
      puVar8 = puVar8 + 1;
    } while (puVar8 != puVar2);
    puVar8 = *(undefined8 **)(this + 0x28);
  }
  *(undefined8 **)(this + 0x30) = puVar8;
  *(undefined8 *)(this + 0x48) = *(undefined8 *)(this + 0x40);
  pDVar1 = this + 0x238;
  pDStack_38 = pDVar1;
  FUN_10000b79c(&pDStack_38,*(undefined8 *)(this + 0x238));
  *(DlgPVPBattleResult **)(this + 0x230) = pDVar1;
  *(undefined8 *)(this + 0x240) = 0;
  *(undefined8 *)pDVar1 = 0;
  pvVar5 = *(void **)(this + 0x208);
  if (pvVar5 != (void *)0x0) {
    *(void **)(this + 0x210) = pvVar5;
    operator_delete(pvVar5);
  }
  pvVar5 = *(void **)(this + 0x1d0);
  if (pvVar5 != (void *)0x0) {
    *(void **)(this + 0x1d8) = pvVar5;
    operator_delete(pvVar5);
  }
  pvVar5 = *(void **)(this + 0x1b8);
  if (pvVar5 != (void *)0x0) {
    *(void **)(this + 0x1c0) = pvVar5;
    operator_delete(pvVar5);
  }
  pvVar5 = *(void **)(this + 0x1a0);
  if (pvVar5 != (void *)0x0) {
    *(void **)(this + 0x1a8) = pvVar5;
    operator_delete(pvVar5);
  }
  pvVar5 = *(void **)(this + 0x188);
  if (pvVar5 != (void *)0x0) {
    *(void **)(this + 400) = pvVar5;
    operator_delete(pvVar5);
  }
  ButtonUnitGroupEX::~ButtonUnitGroupEX((ButtonUnitGroupEX *)(this + 0xe8));
  if (*(long *)(this + 0xd0) != 0) {
    pDVar1 = *(DlgPVPBattleResult **)(this + 200);
    plVar4 = *(long **)(*(long *)(this + 0xc0) + 8);
    lVar6 = *(long *)pDVar1;
    *(long **)(lVar6 + 8) = plVar4;
    *plVar4 = lVar6;
    *(undefined8 *)(this + 0xd0) = 0;
    while (pDVar1 != this + 0xc0) {
      pDVar9 = *(DlgPVPBattleResult **)(pDVar1 + 8);
      operator_delete(pDVar1);
      pDVar1 = pDVar9;
    }
  }
  if (*(long *)(this + 0xb8) != 0) {
    pDVar1 = *(DlgPVPBattleResult **)(this + 0xb0);
    plVar4 = *(long **)(*(long *)(this + 0xa8) + 8);
    lVar6 = *(long *)pDVar1;
    *(long **)(lVar6 + 8) = plVar4;
    *plVar4 = lVar6;
    *(undefined8 *)(this + 0xb8) = 0;
    while (pDVar1 != this + 0xa8) {
      pDVar9 = *(DlgPVPBattleResult **)(pDVar1 + 8);
      operator_delete(pDVar1);
      pDVar1 = pDVar9;
    }
  }
  if ((char)this[0x9f] < '\0') {
    operator_delete(*(void **)(this + 0x88));
  }
  pvVar5 = *(void **)(this + 0x40);
  if (pvVar5 != (void *)0x0) {
    *(void **)(this + 0x48) = pvVar5;
    operator_delete(pvVar5);
  }
  pvVar5 = *(void **)(this + 0x28);
  if (pvVar5 != (void *)0x0) {
    *(void **)(this + 0x30) = pvVar5;
    operator_delete(pvVar5);
  }
  return this;
}

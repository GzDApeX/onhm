// ==== DealTeleport @ 100282590 ====

/* WARNING: Removing unreachable block (ram,0x0001002826b4) */
/* WARNING: Removing unreachable block (ram,0x00010028263c) */
/* WARNING: Removing unreachable block (ram,0x000100282638) */
/* WARNING: Removing unreachable block (ram,0x00010028264c) */
/* WARNING: Removing unreachable block (ram,0x0001002826b0) */
/* WARNING: Removing unreachable block (ram,0x0001002826c4) */
/* DlgNPCChat::DealTeleport(unsigned long long, bool) */

void __thiscall DlgNPCChat::DealTeleport(DlgNPCChat *this,ulonglong param_1,bool param_2)

{
  void *pvVar1;
  undefined8 *puVar2;
  vector *pvVar3;
  long *plVar4;
  undefined8 *puVar5;
  long *plVar6;
  void *pvVar7;
  void *pvVar8;
  undefined8 *puVar9;
  
  if ((((param_2) && (pvVar3 = *(vector **)(this + 0x2a8), pvVar3 != (vector *)0x0)) &&
      (*(long *)(pvVar3 + 8) != *(long *)pvVar3)) &&
     (((*(vector **)(this + 0x2b0) != (vector *)0x0 && (param_1 == *(ulonglong *)(this + 0x2a0))) &&
      (*(DlgAreaMap **)(*(long *)PTR_s_instance_100f7db78 + 0x360) != (DlgAreaMap *)0x0)))) {
    DlgAreaMap::ShowMapTeleport
              (*(DlgAreaMap **)(*(long *)PTR_s_instance_100f7db78 + 0x360),pvVar3,
               *(vector **)(this + 0x2b0));
  }
  plVar6 = *(long **)(this + 0x2b0);
  if (plVar6 != (long *)0x0) {
    pvVar7 = (void *)*plVar6;
    pvVar1 = (void *)plVar6[1];
    if (pvVar7 == pvVar1) {
joined_r0x00010028266c:
      if (pvVar7 != (void *)0x0) {
        pvVar8 = (void *)plVar6[1];
        pvVar1 = pvVar7;
        if (pvVar7 != pvVar8) {
          do {
            pvVar1 = *(void **)((long)pvVar8 + -0x38);
            if (pvVar1 != (void *)0x0) {
              *(void **)((long)pvVar8 + -0x30) = pvVar1;
              operator_delete(pvVar1);
            }
            pvVar8 = (void *)((long)pvVar8 + -0x98);
          } while (pvVar8 != pvVar7);
          pvVar1 = (void *)*plVar6;
        }
        plVar6[1] = (long)pvVar7;
        operator_delete(pvVar1);
      }
      operator_delete(plVar6);
    }
    else {
      do {
        pvVar8 = *(void **)((long)pvVar1 + -0x38);
        if (pvVar8 != (void *)0x0) {
          *(void **)((long)pvVar1 + -0x30) = pvVar8;
          operator_delete(pvVar8);
        }
        pvVar1 = (void *)((long)pvVar1 + -0x98);
      } while (pvVar1 != pvVar7);
      plVar4 = *(long **)(this + 0x2b0);
      plVar6[1] = (long)pvVar7;
      if (plVar4 != (long *)0x0) {
        pvVar7 = (void *)*plVar4;
        plVar6 = plVar4;
        goto joined_r0x00010028266c;
      }
    }
    *(undefined8 *)(this + 0x2b0) = 0;
  }
  plVar6 = *(long **)(this + 0x2a8);
  if (plVar6 == (long *)0x0) {
    return;
  }
  puVar9 = (undefined8 *)*plVar6;
  puVar5 = (undefined8 *)plVar6[1];
  plVar4 = plVar6;
  if (puVar9 != puVar5) {
    do {
      puVar5 = puVar5 + -10;
      (**(code **)*puVar5)(puVar5);
    } while (puVar5 != puVar9);
    plVar4 = *(long **)(this + 0x2a8);
    plVar6[1] = (long)puVar9;
    if (plVar4 == (long *)0x0) goto LAB_100282780;
    puVar9 = (undefined8 *)*plVar4;
  }
  if (puVar9 != (undefined8 *)0x0) {
    puVar5 = (undefined8 *)plVar4[1];
    puVar2 = puVar9;
    if (puVar9 != puVar5) {
      do {
        puVar5 = puVar5 + -10;
        (**(code **)*puVar5)(puVar5);
      } while (puVar5 != puVar9);
      puVar2 = (undefined8 *)*plVar4;
    }
    plVar4[1] = (long)puVar9;
    operator_delete(puVar2);
  }
  operator_delete(plVar4);
LAB_100282780:
  *(undefined8 *)(this + 0x2a8) = 0;
  return;
}

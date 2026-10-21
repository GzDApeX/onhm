// ==== RegisterDisplayCallback @ 100286a04 ====

/* DlgPVPBattleResult::RegisterDisplayCallback(void (*)(gameswf::render_state&, void*)) */

void __thiscall
DlgPVPBattleResult::RegisterDisplayCallback
          (DlgPVPBattleResult *this,_func_void_render_state_ptr_void_ptr *param_1)

{
  ulong uVar1;
  long lVar2;
  undefined8 *puVar3;
  undefined *puVar4;
  bool bVar5;
  undefined4 *puVar6;
  int *piVar7;
  void *pvVar8;
  ulong uVar9;
  ulong uVar10;
  void *pvVar11;
  undefined8 *puVar12;
  size_t sVar13;
  long lVar14;
  DlgPVPBattleResult *pDVar15;
  
  puVar4 = PTR_s_instance_100f7db78;
  lVar14 = 0;
  pDVar15 = this + 0x268;
  do {
    puVar6 = operator_new(0x90);
    lVar2 = 0;
    if (*(long *)puVar4 != 0) {
      lVar2 = *(long *)puVar4 + 8;
    }
    *puVar6 = (int)lVar14;
    *(long *)(puVar6 + 2) = lVar2;
    *(undefined1 *)(puVar6 + 4) = 0;
    puVar3 = *(undefined8 **)(this + 0x30);
    if (puVar3 < *(undefined8 **)(this + 0x38)) {
      puVar12 = puVar3 + 1;
      *puVar3 = puVar6;
    }
    else {
      pvVar11 = *(void **)(this + 0x28);
      sVar13 = (long)puVar3 - (long)pvVar11;
      uVar1 = ((long)sVar13 >> 3) + 1;
      if (uVar1 >> 0x3d != 0) goto LAB_100286c5c;
      uVar9 = (long)*(undefined8 **)(this + 0x38) - (long)pvVar11;
      uVar10 = (long)uVar9 >> 2;
      if (uVar10 <= uVar1) {
        uVar10 = uVar1;
      }
      if (0x7ffffffffffffff7 < uVar9) {
        uVar10 = 0x1fffffffffffffff;
      }
      if (uVar10 >> 0x3d != 0) goto LAB_100286c60;
      pvVar8 = operator_new(uVar10 * 8);
      puVar3 = (undefined8 *)((long)pvVar8 + sVar13);
      puVar12 = puVar3 + 1;
      *puVar3 = puVar6;
      _memcpy(puVar3 + -((long)sVar13 >> 3),pvVar11,sVar13);
      *(undefined8 **)(this + 0x28) = puVar3 + -((long)sVar13 >> 3);
      *(undefined8 **)(this + 0x30) = puVar12;
      *(void **)(this + 0x38) = (void *)((long)pvVar8 + uVar10 * 8);
      if (pvVar11 != (void *)0x0) {
        operator_delete(pvVar11);
      }
    }
    *(undefined8 **)(this + 0x30) = puVar12;
    RenderFX::RegisterDisplayCallback
              (*(RenderFX **)(*(long *)puVar4 + 0x28),*(character **)pDVar15,param_1,puVar6);
    lVar14 = lVar14 + 1;
    pDVar15 = pDVar15 + 0x50;
  } while (lVar14 != 4);
  lVar14 = -4;
  pDVar15 = this + 0x3a8;
  do {
    piVar7 = operator_new(0x90);
    lVar2 = 0;
    if (*(long *)puVar4 != 0) {
      lVar2 = *(long *)puVar4 + 8;
    }
    *piVar7 = (int)lVar14 + 8;
    *(long *)(piVar7 + 2) = lVar2;
    *(undefined1 *)(piVar7 + 4) = 0;
    puVar3 = *(undefined8 **)(this + 0x30);
    if (puVar3 < *(undefined8 **)(this + 0x38)) {
      puVar12 = puVar3 + 1;
      *puVar3 = piVar7;
    }
    else {
      pvVar11 = *(void **)(this + 0x28);
      sVar13 = (long)puVar3 - (long)pvVar11;
      uVar1 = ((long)sVar13 >> 3) + 1;
      if (uVar1 >> 0x3d != 0) {
LAB_100286c5c:
                    /* WARNING: Subroutine does not return */
        FUN_10000b98c();
      }
      uVar9 = (long)*(undefined8 **)(this + 0x38) - (long)pvVar11;
      uVar10 = (long)uVar9 >> 2;
      if (uVar10 <= uVar1) {
        uVar10 = uVar1;
      }
      if (0x7ffffffffffffff7 < uVar9) {
        uVar10 = 0x1fffffffffffffff;
      }
      if (uVar10 >> 0x3d != 0) {
LAB_100286c60:
                    /* WARNING: Subroutine does not return */
        FUN_10000b650();
      }
      pvVar8 = operator_new(uVar10 * 8);
      puVar3 = (undefined8 *)((long)pvVar8 + sVar13);
      puVar12 = puVar3 + 1;
      *puVar3 = piVar7;
      _memcpy(puVar3 + -((long)sVar13 >> 3),pvVar11,sVar13);
      *(undefined8 **)(this + 0x28) = puVar3 + -((long)sVar13 >> 3);
      *(undefined8 **)(this + 0x30) = puVar12;
      *(void **)(this + 0x38) = (void *)((long)pvVar8 + uVar10 * 8);
      if (pvVar11 != (void *)0x0) {
        operator_delete(pvVar11);
      }
    }
    *(undefined8 **)(this + 0x30) = puVar12;
    RenderFX::RegisterDisplayCallback
              (*(RenderFX **)(*(long *)puVar4 + 0x28),*(character **)pDVar15,param_1,piVar7);
    bVar5 = lVar14 == -1;
    lVar14 = lVar14 + 1;
    pDVar15 = pDVar15 + 0x50;
    if (bVar5) {
      return;
    }
  } while( true );
}

// ==== UpdateAllLottoItemList @ 1002d537c ====

/* CStoreLotto::UpdateAllLottoItemList(INetPacket&) */

void __thiscall CStoreLotto::UpdateAllLottoItemList(CStoreLotto *this,INetPacket *param_1)

{
  long lVar1;
  ulong uVar2;
  undefined4 uVar3;
  long lVar4;
  void *pvVar5;
  ulong uVar6;
  ulong uVar7;
  void *pvVar8;
  CStoreLotto *pCVar9;
  undefined4 unaff_w21;
  long lVar10;
  long lVar11;
  undefined4 *puVar12;
  undefined4 *puVar13;
  size_t sVar14;
  uint unaff_w27;
  uint uVar15;
  
  uVar2 = *(long *)(param_1 + 0x18) + 4;
  if (*(ulong *)(param_1 + 0x28) < uVar2) {
    lVar10 = 0;
  }
  else {
    lVar10 = (long)*(int *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar2;
  }
  lVar11 = 0;
  do {
    pCVar9 = this + lVar11 * 0x18 + 0x540;
    puVar12 = *(undefined4 **)pCVar9;
    *(undefined4 **)(pCVar9 + 8) = puVar12;
    lVar4 = lVar11 * 0x48;
    *(undefined8 *)(this + lVar4 + 0x338) = 0;
    *(undefined4 *)(this + lVar4 + 0x340) = 0;
    if (lVar11 < lVar10) {
      uVar2 = *(long *)(param_1 + 0x18) + 4;
      if (uVar2 <= *(ulong *)(param_1 + 0x28)) {
        unaff_w27 = *(uint *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
        *(ulong *)(param_1 + 0x18) = uVar2;
      }
      uVar15 = unaff_w27;
      if (0 < (int)unaff_w27) {
        do {
          uVar2 = *(long *)(param_1 + 0x18) + 4;
          if (uVar2 <= *(ulong *)(param_1 + 0x28)) {
            unaff_w21 = *(undefined4 *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
            *(ulong *)(param_1 + 0x18) = uVar2;
          }
          if (puVar12 < *(undefined4 **)(pCVar9 + 0x10)) {
            puVar13 = puVar12 + 1;
            *puVar12 = unaff_w21;
          }
          else {
            pvVar8 = *(void **)pCVar9;
            sVar14 = (long)puVar12 - (long)pvVar8;
            uVar2 = ((long)sVar14 >> 2) + 1;
            if (uVar2 >> 0x3e != 0) {
                    /* WARNING: Subroutine does not return */
              FUN_10000b98c();
            }
            uVar6 = (long)*(undefined4 **)(pCVar9 + 0x10) - (long)pvVar8;
            uVar7 = (long)uVar6 >> 1;
            if (uVar7 <= uVar2) {
              uVar7 = uVar2;
            }
            if (0x7ffffffffffffffb < uVar6) {
              uVar7 = 0x3fffffffffffffff;
            }
            if (uVar7 >> 0x3e != 0) {
                    /* WARNING: Subroutine does not return */
              FUN_10000b650();
            }
            pvVar5 = operator_new(uVar7 * 4);
            puVar12 = (undefined4 *)((long)pvVar5 + sVar14);
            puVar13 = puVar12 + 1;
            *puVar12 = unaff_w21;
            _memcpy(puVar12 + -((long)sVar14 >> 2),pvVar8,sVar14);
            *(undefined4 **)pCVar9 = puVar12 + -((long)sVar14 >> 2);
            *(undefined4 **)(pCVar9 + 8) = puVar13;
            *(void **)(pCVar9 + 0x10) = (void *)((long)pvVar5 + uVar7 * 4);
            if (pvVar8 != (void *)0x0) {
              operator_delete(pvVar8);
            }
          }
          *(undefined4 **)(pCVar9 + 8) = puVar13;
          uVar15 = uVar15 - 1;
          puVar12 = puVar13;
        } while (uVar15 != 0);
        if (2 < (int)unaff_w27) {
          lVar1 = *(long *)pCVar9 + (ulong)unaff_w27 * 4;
          uVar3 = *(undefined4 *)(lVar1 + -4);
          *(undefined8 *)(this + lVar4 + 0x338) = *(undefined8 *)(lVar1 + -0xc);
          *(undefined4 *)(this + lVar4 + 0x340) = uVar3;
        }
      }
    }
    lVar11 = lVar11 + 1;
    if (lVar11 == 3) {
      return;
    }
  } while( true );
}

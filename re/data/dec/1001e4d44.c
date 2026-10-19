// ==== _calDataInfo @ 1001e4d44 ====

/* BusinessSkillData::_calDataInfo(std::vector<BusinessSkillData::DataInfo,
   std::allocator<BusinessSkillData::DataInfo> >&, std::vector<ProductsData*,
   std::allocator<ProductsData*> >&) */

void __thiscall
BusinessSkillData::_calDataInfo(BusinessSkillData *this,vector *param_1,vector *param_2)

{
  bool bVar1;
  int *piVar2;
  long lVar3;
  long lVar4;
  uint uVar5;
  undefined *puVar6;
  void *pvVar7;
  ulong uVar8;
  undefined8 *puVar9;
  ulong uVar10;
  undefined8 *puVar11;
  undefined8 *puVar12;
  size_t sVar13;
  ulong uVar14;
  undefined8 *puVar15;
  long *plVar16;
  int iVar17;
  undefined1 uStack_61;
  
  puVar6 = PTR_nothrow_100f7c398;
  lVar3 = *(long *)param_2;
  lVar4 = *(long *)(param_2 + 8);
  uVar14 = lVar4 - lVar3 >> 3;
  uVar10 = uVar14;
  if ((long)uVar14 < 0x81) {
    pvVar7 = (void *)0x0;
    uVar10 = 0;
  }
  else {
    do {
      pvVar7 = operator_new(uVar10 << 3,(nothrow_t *)puVar6);
      if (pvVar7 != (void *)0x0) goto LAB_1001e4dc8;
      uVar8 = uVar10 >> 1;
      bVar1 = 1 < uVar10;
      uVar10 = uVar8;
    } while (bVar1);
    pvVar7 = (void *)0x0;
  }
LAB_1001e4dc8:
  FUN_1001e7ad8(lVar3,lVar4,&uStack_61,uVar14,pvVar7,uVar10);
  if (pvVar7 != (void *)0x0) {
    operator_delete(pvVar7);
  }
  puVar12 = *(undefined8 **)param_1;
  puVar15 = *(undefined8 **)(param_1 + 8);
  if (puVar12 != puVar15) {
    uVar10 = (long)puVar15 + (-8 - (long)puVar12);
    puVar9 = puVar12;
    if (0x37 < uVar10) {
      uVar10 = (uVar10 >> 3) + 1;
      uVar8 = uVar10 & 0x3ffffffffffffff8;
      puVar9 = puVar12 + uVar8;
      puVar11 = puVar12 + 4;
      uVar14 = uVar8;
      do {
        puVar11[-3] = 0xffffffff;
        puVar11[-4] = 0xffffffff;
        puVar11[-1] = 0xffffffff;
        puVar11[-2] = 0xffffffff;
        puVar11[1] = 0xffffffff;
        *puVar11 = 0xffffffff;
        puVar11[3] = 0xffffffff;
        puVar11[2] = 0xffffffff;
        uVar14 = uVar14 - 8;
        puVar11 = puVar11 + 8;
      } while (uVar14 != 0);
      if (uVar10 == uVar8) goto LAB_1001e4e54;
    }
    do {
      puVar11 = puVar9 + 1;
      *puVar9 = 0xffffffff;
      puVar9 = puVar11;
    } while (puVar11 != puVar15);
  }
LAB_1001e4e54:
  plVar16 = *(long **)param_2;
  if (plVar16 != *(long **)(param_2 + 8)) {
    iVar17 = 0;
    do {
      uVar5 = *(uint *)(*plVar16 + 4);
      while( true ) {
        sVar13 = (long)puVar15 - (long)puVar12;
        uVar10 = (long)sVar13 >> 3;
        if (uVar5 < uVar10) break;
        if (puVar15 < *(undefined8 **)(param_1 + 0x10)) {
          puVar9 = puVar15 + 1;
          *puVar15 = 0xffffffff;
        }
        else {
          uVar8 = (long)*(undefined8 **)(param_1 + 0x10) - (long)puVar12;
          uVar14 = (long)uVar8 >> 2;
          if (uVar14 <= uVar10 + 1) {
            uVar14 = uVar10 + 1;
          }
          if (0x7ffffffffffffff7 < uVar8) {
            uVar14 = 0x1fffffffffffffff;
          }
          if (uVar14 >> 0x3d != 0) {
                    /* WARNING: Subroutine does not return */
            FUN_10000b650();
          }
          pvVar7 = operator_new(uVar14 * 8);
          puVar15 = (undefined8 *)((long)pvVar7 + sVar13);
          puVar9 = puVar15 + 1;
          *puVar15 = 0xffffffff;
          _memcpy(puVar15 + -uVar10,puVar12,sVar13);
          *(undefined8 **)param_1 = puVar15 + -uVar10;
          *(undefined8 **)(param_1 + 8) = puVar9;
          *(void **)(param_1 + 0x10) = (void *)((long)pvVar7 + uVar14 * 8);
          if (puVar12 != (undefined8 *)0x0) {
            operator_delete(puVar12);
          }
        }
        *(undefined8 **)(param_1 + 8) = puVar9;
        puVar12 = *(undefined8 **)param_1;
        puVar15 = puVar9;
      }
      piVar2 = (int *)(puVar12 + uVar5);
      piVar2[1] = piVar2[1] + 1;
      if (*piVar2 == -1) {
        *piVar2 = iVar17;
      }
      plVar16 = plVar16 + 1;
      iVar17 = iVar17 + 1;
    } while (plVar16 != *(long **)(param_2 + 8));
  }
  return;
}

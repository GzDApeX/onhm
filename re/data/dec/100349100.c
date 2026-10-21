// ==== FUN_100349100 @ 100349100 ====

void FUN_100349100(undefined2 *param_1,long param_2)

{
  byte bVar1;
  ulong uVar2;
  ulong uVar3;
  undefined4 *puVar4;
  long lVar5;
  ulong uVar6;
  ulong uVar7;
  uint uVar8;
  long lVar9;
  
  uVar2 = *(ulong *)(param_2 + 0x18);
  uVar6 = uVar2 + 2;
  uVar3 = *(ulong *)(param_2 + 0x28);
  if (uVar6 <= uVar3) {
    *param_1 = *(undefined2 *)(*(long *)(param_2 + 0x10) + uVar2);
    lVar5 = *(long *)(param_2 + 0x18);
    uVar2 = lVar5 + 2;
    *(ulong *)(param_2 + 0x18) = uVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
    uVar6 = lVar5 + 4;
  }
  if (uVar6 <= uVar3) {
    param_1[1] = *(undefined2 *)(*(long *)(param_2 + 0x10) + uVar2);
    uVar2 = *(long *)(param_2 + 0x18) + 2;
    *(ulong *)(param_2 + 0x18) = uVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
  }
  uVar6 = uVar2 + 4;
  if (uVar3 < uVar6) {
    if (uVar6 <= uVar3) goto LAB_1003492f0;
LAB_10034916c:
    if (uVar6 <= uVar3) goto LAB_100349318;
LAB_100349174:
    if (uVar6 <= uVar3) goto LAB_100349340;
LAB_10034917c:
    if (uVar6 <= uVar3) goto LAB_100349368;
LAB_100349184:
    if (uVar6 <= uVar3) goto LAB_100349390;
LAB_10034918c:
    if (uVar6 <= uVar3) goto LAB_1003493b8;
LAB_100349194:
    if (uVar6 <= uVar3) goto LAB_1003493e0;
LAB_10034919c:
    if (uVar6 <= uVar3) goto LAB_100349408;
LAB_1003491a4:
    if (uVar6 <= uVar3) goto LAB_100349430;
LAB_1003491ac:
    if (uVar6 <= uVar3) goto LAB_100349458;
LAB_1003491b4:
    if (uVar3 < uVar6) goto LAB_1003491d4;
  }
  else {
    *(undefined4 *)(param_1 + 4) = *(undefined4 *)(*(long *)(param_2 + 0x10) + uVar2);
    lVar5 = *(long *)(param_2 + 0x18);
    uVar2 = lVar5 + 4;
    *(ulong *)(param_2 + 0x18) = uVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
    uVar6 = lVar5 + 8;
    if (uVar3 < uVar6) goto LAB_10034916c;
LAB_1003492f0:
    *(undefined4 *)(param_1 + 6) = *(undefined4 *)(*(long *)(param_2 + 0x10) + uVar2);
    lVar5 = *(long *)(param_2 + 0x18);
    uVar2 = lVar5 + 4;
    *(ulong *)(param_2 + 0x18) = uVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
    uVar6 = lVar5 + 8;
    if (uVar3 < uVar6) goto LAB_100349174;
LAB_100349318:
    *(undefined4 *)(param_1 + 0x10) = *(undefined4 *)(*(long *)(param_2 + 0x10) + uVar2);
    lVar5 = *(long *)(param_2 + 0x18);
    uVar2 = lVar5 + 4;
    *(ulong *)(param_2 + 0x18) = uVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
    uVar6 = lVar5 + 8;
    if (uVar3 < uVar6) goto LAB_10034917c;
LAB_100349340:
    *(undefined4 *)(param_1 + 0xe) = *(undefined4 *)(*(long *)(param_2 + 0x10) + uVar2);
    lVar5 = *(long *)(param_2 + 0x18);
    uVar2 = lVar5 + 4;
    *(ulong *)(param_2 + 0x18) = uVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
    uVar6 = lVar5 + 8;
    if (uVar3 < uVar6) goto LAB_100349184;
LAB_100349368:
    *(undefined4 *)(param_1 + 0x14) = *(undefined4 *)(*(long *)(param_2 + 0x10) + uVar2);
    lVar5 = *(long *)(param_2 + 0x18);
    uVar2 = lVar5 + 4;
    *(ulong *)(param_2 + 0x18) = uVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
    uVar6 = lVar5 + 8;
    if (uVar3 < uVar6) goto LAB_10034918c;
LAB_100349390:
    *(undefined4 *)(param_1 + 0x12) = *(undefined4 *)(*(long *)(param_2 + 0x10) + uVar2);
    lVar5 = *(long *)(param_2 + 0x18);
    uVar2 = lVar5 + 4;
    *(ulong *)(param_2 + 0x18) = uVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
    uVar6 = lVar5 + 8;
    if (uVar3 < uVar6) goto LAB_100349194;
LAB_1003493b8:
    *(undefined4 *)(param_1 + 0x18) = *(undefined4 *)(*(long *)(param_2 + 0x10) + uVar2);
    lVar5 = *(long *)(param_2 + 0x18);
    uVar2 = lVar5 + 4;
    *(ulong *)(param_2 + 0x18) = uVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
    uVar6 = lVar5 + 8;
    if (uVar3 < uVar6) goto LAB_10034919c;
LAB_1003493e0:
    *(undefined4 *)(param_1 + 0x16) = *(undefined4 *)(*(long *)(param_2 + 0x10) + uVar2);
    lVar5 = *(long *)(param_2 + 0x18);
    uVar2 = lVar5 + 4;
    *(ulong *)(param_2 + 0x18) = uVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
    uVar6 = lVar5 + 8;
    if (uVar3 < uVar6) goto LAB_1003491a4;
LAB_100349408:
    *(undefined4 *)(param_1 + 0x1c) = *(undefined4 *)(*(long *)(param_2 + 0x10) + uVar2);
    lVar5 = *(long *)(param_2 + 0x18);
    uVar2 = lVar5 + 4;
    *(ulong *)(param_2 + 0x18) = uVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
    uVar6 = lVar5 + 8;
    if (uVar3 < uVar6) goto LAB_1003491ac;
LAB_100349430:
    *(undefined4 *)(param_1 + 0x1a) = *(undefined4 *)(*(long *)(param_2 + 0x10) + uVar2);
    lVar5 = *(long *)(param_2 + 0x18);
    uVar2 = lVar5 + 4;
    *(ulong *)(param_2 + 0x18) = uVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
    uVar6 = lVar5 + 8;
    if (uVar3 < uVar6) goto LAB_1003491b4;
LAB_100349458:
    *(undefined4 *)(param_1 + 0x20) = *(undefined4 *)(*(long *)(param_2 + 0x10) + uVar2);
    lVar5 = *(long *)(param_2 + 0x18);
    uVar2 = lVar5 + 4;
    *(ulong *)(param_2 + 0x18) = uVar2;
    if (*(ulong *)(param_2 + 0x28) < lVar5 + 8U) goto LAB_1003491d4;
  }
  *(undefined4 *)(param_1 + 0x1e) = *(undefined4 *)(*(long *)(param_2 + 0x10) + uVar2);
  uVar2 = *(long *)(param_2 + 0x18) + 4;
  *(ulong *)(param_2 + 0x18) = uVar2;
LAB_1003491d4:
  puVar4 = (undefined4 *)(param_1 + 0x28);
  lVar5 = 5;
  do {
    uVar6 = uVar2 + 4;
    uVar3 = *(ulong *)(param_2 + 0x28);
    if (uVar3 < uVar6) {
      if (uVar6 <= uVar3) goto LAB_100349240;
LAB_100349204:
      if (uVar6 <= uVar3) goto LAB_100349268;
LAB_10034920c:
      if (uVar6 <= uVar3) {
LAB_100349290:
        puVar4[-3] = *(undefined4 *)(*(long *)(param_2 + 0x10) + uVar2);
        uVar2 = *(long *)(param_2 + 0x18) + 4;
        *(ulong *)(param_2 + 0x18) = uVar2;
      }
    }
    else {
      puVar4[-2] = *(undefined4 *)(*(long *)(param_2 + 0x10) + uVar2);
      lVar9 = *(long *)(param_2 + 0x18);
      uVar2 = lVar9 + 4;
      *(ulong *)(param_2 + 0x18) = uVar2;
      uVar3 = *(ulong *)(param_2 + 0x28);
      uVar6 = lVar9 + 8;
      if (uVar3 < uVar6) goto LAB_100349204;
LAB_100349240:
      puVar4[-1] = *(undefined4 *)(*(long *)(param_2 + 0x10) + uVar2);
      lVar9 = *(long *)(param_2 + 0x18);
      uVar2 = lVar9 + 4;
      *(ulong *)(param_2 + 0x18) = uVar2;
      uVar3 = *(ulong *)(param_2 + 0x28);
      uVar6 = lVar9 + 8;
      if (uVar3 < uVar6) goto LAB_10034920c;
LAB_100349268:
      *puVar4 = *(undefined4 *)(*(long *)(param_2 + 0x10) + uVar2);
      lVar9 = *(long *)(param_2 + 0x18);
      uVar2 = lVar9 + 4;
      *(ulong *)(param_2 + 0x18) = uVar2;
      if (lVar9 + 8U <= *(ulong *)(param_2 + 0x28)) goto LAB_100349290;
    }
    puVar4 = puVar4 + 4;
    lVar5 = lVar5 + -1;
    if (lVar5 == 0) {
      uVar6 = uVar2 + 1;
      uVar3 = *(ulong *)(param_2 + 0x28);
      if (uVar3 < uVar6) {
        uVar8 = 0;
        uVar7 = uVar6;
      }
      else {
        uVar8 = (uint)*(byte *)(*(long *)(param_2 + 0x10) + uVar2);
        *(ulong *)(param_2 + 0x18) = uVar6;
        uVar7 = uVar2 + 2;
        uVar2 = uVar6;
      }
      *(uint *)(param_1 + 0x4a) = uVar8;
      if (uVar7 <= uVar3) {
        uVar8 = (uint)*(byte *)(*(long *)(param_2 + 0x10) + uVar2);
        *(ulong *)(param_2 + 0x18) = uVar7;
        uVar2 = uVar7;
        uVar7 = uVar7 + 1;
      }
      *(uint *)(param_1 + 0x4c) = uVar8;
      if (uVar7 <= uVar3) {
        bVar1 = *(byte *)(*(long *)(param_2 + 0x10) + uVar2);
        *(ulong *)(param_2 + 0x18) = uVar7;
        *(uint *)(param_1 + 2) = (uint)bVar1;
        return;
      }
      *(undefined4 *)(param_1 + 2) = 0;
      return;
    }
  } while( true );
}

// ==== addItem @ 1001e0990 ====

/* BusinessSkillData::addItem(unsigned int) */

undefined8 __thiscall BusinessSkillData::addItem(BusinessSkillData *this,uint param_1)

{
  int *piVar1;
  vector *pvVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  undefined *puVar6;
  Hero *this_00;
  long lVar7;
  long lVar8;
  BusinessSkillData *this_01;
  ulong uVar9;
  ulong uVar10;
  uint uVar11;
  ulong uVar12;
  long lVar13;
  uint uVar14;
  long lVar15;
  uint *puVar16;
  int local_94;
  uint uStack_90;
  uint local_8c;
  uint *local_88;
  undefined8 **local_80;
  int *piStack_78;
  uint *local_70;
  undefined8 *local_68;
  
  puVar6 = PTR_s_instance_100f7dbe0;
  lVar7 = *(long *)(this + 0x18);
  lVar15 = *(long *)(this + 0x20) - lVar7;
  if (lVar15 != 0) {
    uVar9 = 1;
    uVar12 = 0;
    do {
      uVar10 = uVar9;
      if (param_1 == **(uint **)(lVar7 + uVar12 * 8)) {
        return 0;
      }
      uVar9 = (ulong)((int)uVar10 + 1);
      uVar12 = uVar10;
    } while (uVar10 < (ulong)(lVar15 >> 3));
  }
  lVar7 = *(long *)(this + 0x48);
  lVar15 = *(long *)(this + 0x50) - lVar7;
  if (lVar15 != 0) {
    uVar9 = 1;
    uVar12 = 0;
    do {
      uVar10 = uVar9;
      if (param_1 == **(uint **)(lVar7 + uVar12 * 8)) {
        return 0;
      }
      uVar9 = (ulong)((int)uVar10 + 1);
      uVar12 = uVar10;
    } while (uVar10 < (ulong)(lVar15 >> 3));
  }
  this_00 = (Hero *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  lVar7 = Hero::GetSpellProto(this_00,param_1);
  if (lVar7 == 0) {
    return 0;
  }
  lVar15 = *(long *)(lVar7 + 0x110);
  iVar3 = *(int *)(lVar7 + 4);
  if (lVar15 == 0) {
    if (2 < iVar3 - 0x17U) goto LAB_1001e0a6c;
  }
  else if (*(int *)(lVar15 + 0x5c) != 0 || 2 < iVar3 - 0x17U) {
LAB_1001e0a6c:
    if (3 < iVar3 - 0x17U) {
      return 0;
    }
    local_88 = operator_new(0x28);
    puVar16 = local_88 + 2;
    local_88[4] = 0;
    local_88[5] = 0;
    puVar16[0] = 0;
    puVar16[1] = 0;
    local_88[8] = 0;
    local_88[9] = 0;
    local_88[6] = 0;
    local_88[7] = 0;
    uVar14 = *(uint *)(lVar7 + 0x30);
    *local_88 = param_1;
    local_88[1] = uVar14;
    lVar7 = ObjectMgr::GetHero(*(ObjectMgr **)puVar6);
    if (*(long *)(lVar7 + 0x8900) != 0) {
      lVar7 = 0;
      *puVar16 = *(uint *)(lVar15 + 0x5c);
      uVar14 = 0x7fffffff;
      do {
        piVar1 = (int *)(lVar15 + 4 + lVar7 * 8);
        iVar4 = *piVar1;
        if (iVar4 == 0) break;
        uStack_90 = piVar1[1];
        local_94 = iVar4;
        lVar8 = ObjectMgr::GetHero(*(ObjectMgr **)puVar6);
        puVar16 = local_88;
        lVar8 = *(long *)(lVar8 + 0x8900);
        if ((lVar8 == 0) || (uVar9 = (ulong)*(uint *)(lVar8 + 0xef8), *(uint *)(lVar8 + 0xef8) == 0)
           ) {
          local_8c = 0;
        }
        else {
          local_8c = 0;
          uVar11 = 0x15;
          do {
            if (((uVar11 < 0x1d1) &&
                (lVar13 = *(long *)(lVar8 + 0x70 + (ulong)uVar11 * 8), lVar13 != 0)) &&
               (*(int *)(lVar13 + 0x24) == iVar4)) {
              uVar5 = *(uint *)(*(long *)(lVar13 + 0x18) + 0xc);
              if (uVar5 < 2) {
                uVar5 = 1;
              }
              local_8c = uVar5 + local_8c;
            }
            uVar11 = uVar11 + 1;
            uVar9 = uVar9 - 1;
          } while (uVar9 != 0);
        }
        local_70 = local_88 + 4;
        local_68 = *(undefined8 **)(local_88 + 6);
        local_80 = &local_68;
        piStack_78 = &local_94;
        if (local_68 < *(undefined8 **)(local_88 + 8)) {
          *local_68 = CONCAT44(uStack_90,local_94);
          *(uint *)(local_68 + 1) = local_8c;
          local_68 = (undefined8 *)((long)local_68 + 0xc);
        }
        else {
          FUN_1000dcf88(&local_80);
        }
        *(undefined8 **)(puVar16 + 6) = local_68;
        uVar11 = 0;
        if (uStack_90 != 0) {
          uVar11 = local_8c / uStack_90;
        }
        if ((int)uVar11 <= (int)uVar14) {
          uVar14 = uVar11;
        }
        lVar7 = lVar7 + 1;
      } while (lVar7 != 6);
      local_88[3] = uVar14;
    }
    pvVar2 = (vector *)(this + 0x48);
    if (iVar3 != 0x1a) {
      pvVar2 = (vector *)(this + 0x18);
    }
    lVar7 = 0x60;
    if (iVar3 != 0x1a) {
      lVar7 = 0x30;
    }
    this_01 = (BusinessSkillData *)FUN_10012abf8(pvVar2,&local_88);
    _calDataInfo(this_01,(vector *)(this + lVar7),pvVar2);
    return 1;
  }
  if (*(int *)(this + 0x14) < *(int *)(lVar7 + 0x30)) {
    *(int *)(this + 0x14) = *(int *)(lVar7 + 0x30);
  }
  return 1;
}

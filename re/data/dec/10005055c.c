// ==== GetLocalFeatured @ 10005055c ====

/* PersonalLoot::GetLocalFeatured(unsigned long long, PersonalLoot::CatalogRow&) */

ulong PersonalLoot::GetLocalFeatured(ulonglong param_1,CatalogRow *param_2)

{
  long lVar1;
  long lVar2;
  ulong uVar3;
  uint uVar4;
  long lVar5;
  undefined4 *puVar6;
  
  lVar1 = ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,param_1);
  if ((lVar1 == 0) || (((**(uint **)(lVar1 + 0x18) ^ 0xffffffff) & 0x40a) != 0)) {
    ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    uVar3 = 0;
  }
  else {
    lVar2 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    uVar3 = 0;
    if ((lVar2 != 0) && (uVar3 = FUN_1000506b4(), (int)uVar3 != 0)) {
      uVar4 = 0;
      if (DAT_100fdb5c8 - DAT_100fdb5c0 != 0) {
        lVar5 = (DAT_100fdb5c8 - DAT_100fdb5c0 >> 2) * -0x3333333333333333;
        puVar6 = (undefined4 *)(DAT_100fdb5c0 + 0xc);
        do {
          if ((puVar6[-2] == *(int *)(lVar1 + 0x760)) &&
             (uVar4 = *(int *)(*(long *)(lVar2 + 0x18) + 0x84) - 1,
             uVar4 < 4 && (1 << (ulong)(uVar4 & 0x1f) & puVar6[1]) != 0)) {
            uVar3 = FUN_100050864(lVar2,*puVar6,param_2,0);
            uVar4 = 1;
            break;
          }
          puVar6 = puVar6 + 5;
          lVar5 = lVar5 + -1;
          uVar4 = 0;
        } while (lVar5 != 0);
      }
      uVar3 = (ulong)(uVar4 & (uint)uVar3);
    }
  }
  return uVar3;
}

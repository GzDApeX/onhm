// ==== CanCast @ 10011477c ====

/* WARNING: Type propagation algorithm not settling */
/* Hero::CanCast(unsigned int, bool) */

int __thiscall Hero::CanCast(Hero *this,uint param_1,bool param_2)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  ulong uVar5;
  long lVar6;
  CTableCache *pCVar7;
  LocatableObject *pLVar8;
  Unit *pUVar9;
  long *plVar10;
  uint *puVar11;
  Item *this_00;
  int *piVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  SpellCastTarget aSStack_68 [24];
  
  if ((param_1 == 4) || (param_1 == 9)) {
    return 0x8000;
  }
  if (0 < *(int *)(this + 0x5c4)) {
    return 0x8008;
  }
  uVar5 = (**(code **)(*(long *)this + 0x240))(this);
  if ((uVar5 & 1) != 0) {
    return 0x800d;
  }
  for (plVar10 = *(long **)(*(long *)(this + 0x87b8) + 8); plVar10 != (long *)0x0;
      plVar10 = (long *)*plVar10) {
    while (*(uint *)(plVar10 + 4) <= param_1) {
      if (param_1 <= *(uint *)(plVar10 + 4)) {
        if ((plVar10 == (long *)(*(long *)(this + 0x87b8) + 8)) ||
           (piVar12 = (int *)plVar10[5], piVar12 == (int *)0x0)) goto LAB_100114840;
        goto LAB_100114898;
      }
      plVar10 = (long *)plVar10[1];
      if (plVar10 == (long *)0x0) goto LAB_100114840;
    }
  }
LAB_100114840:
  LoadSpellProto(this,param_1);
  plVar10 = *(long **)(*(long *)(this + 0x87b8) + 8);
  if (plVar10 == (long *)0x0) {
    return 0x8005;
  }
  do {
    if (param_1 < *(uint *)(plVar10 + 4)) {
      plVar10 = (long *)*plVar10;
    }
    else {
      if (param_1 <= *(uint *)(plVar10 + 4)) {
        if (plVar10 == (long *)(*(long *)(this + 0x87b8) + 8)) {
          return 0x8005;
        }
        piVar12 = (int *)plVar10[5];
        if (piVar12 == (int *)0x0) {
          return 0x8005;
        }
LAB_100114898:
        lVar6 = *(long *)(this + 0x89e8);
        if (lVar6 == 0) {
          pCVar7 = DatabaseMgr::GetTable<MapInfo>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
          lVar6 = (**(code **)(*(long *)pCVar7 + 0x38))(pCVar7,*(undefined4 *)(this + 0x1c4));
          *(long *)(this + 0x89e8) = lVar6;
          if (lVar6 != 0) goto LAB_1001148c8;
        }
        else {
LAB_1001148c8:
          if (((uint)piVar12[0x24] >> (ulong)(*(int *)(lVar6 + 8) - 1U & 0x1f) & 1) != 0) {
            return 0x8013;
          }
        }
        if (((piVar12[0x36] & 0x80010U) == 0x10) &&
           (uVar5 = (**(code **)(*(long *)this + 0x1a0))(this), (uVar5 & 1) != 0)) {
          return 0x8015;
        }
        pLVar8 = (LocatableObject *)Unit::GetTarget((Unit *)this);
        if (pLVar8 == (LocatableObject *)0x0) {
LAB_100114990:
          SpellCastTarget::SpellCastTarget(aSStack_68);
          iVar2 = SpellCastTarget::CheckCastTarget(aSStack_68,this,piVar12[0x29]);
          if (iVar2 == 0x8000) {
            pLVar8 = (LocatableObject *)0x0;
          }
          else {
            uVar4 = piVar12[0x29];
            if (((uVar4 < 8) && ((1 << (ulong)(uVar4 & 0x1f) & 0xa8U) != 0)) || (param_2)) {
              return 0x800e;
            }
            fVar13 = (float)(**(code **)(*(long *)this + 0x178))(this);
            pUVar9 = (Unit *)GetNearestTarget(this,fVar13,uVar4 != 6,uVar4 == 6);
            if (pUVar9 == (Unit *)0x0) {
              return 0x800e;
            }
            TargetEnemy(this,pUVar9);
            pLVar8 = (LocatableObject *)Unit::GetTarget((Unit *)this);
            if (pLVar8 == (LocatableObject *)0x0) {
              return 0x800e;
            }
          }
        }
        else {
          if ((((((**(uint **)(pLVar8 + 0x18) ^ 0xffffffff) & 0x12) != 0) &&
               ((uVar4 = piVar12[0x29], 9 < uVar4 || ((1 << (ulong)(uVar4 & 0x1f) & 0x205U) == 0))))
              && ((((**(uint **)(pLVar8 + 0x18) ^ 0xffffffff) & 10) != 0 ||
                  ((iVar2 = (**(code **)(*(long *)this + 0x148))(this,pLVar8), iVar2 == 0 ||
                   (uVar4 != 4)))))) &&
             (uVar5 = Unit::IsBlockedFromTarget((Unit *)this,pLVar8,1.5), (uVar5 & 1) != 0)) {
            return 0x800a;
          }
          if (((((**(uint **)(pLVar8 + 0x18) ^ 0xffffffff) & 0x12) == 0) && (piVar12[0x29] != 0)) &&
             (lVar6 = ObjectMgr::GetStaticObject
                                (*(ObjectMgr **)PTR_s_instance_100f7dbe0,
                                 *(ulonglong *)(this + 0x508)), param_1 != *(uint *)(lVar6 + 0x650))
             ) goto LAB_100114990;
        }
        uVar4 = piVar12[0x17];
        if ((uVar4 == 0xffffffff) || ((*(byte *)(piVar12 + 0x36) >> 3 & 1) != 0))
        goto LAB_100114b10;
        if ((uVar4 < 0x1d1) &&
           ((this_00 = *(Item **)(*(long *)(this + 0x8900) + (ulong)uVar4 * 8 + 0x70),
            this_00 != (Item *)0x0 && (lVar6 = Item::GetProto(this_00), lVar6 != 0)))) {
          iVar2 = piVar12[0x18];
          uVar4 = piVar12[0x19];
          if (iVar2 == 0) {
            if (uVar4 != 0) {
              bVar1 = false;
              goto LAB_100114adc;
            }
          }
          else {
            lVar6 = Item::GetProto(this_00);
            bVar1 = iVar2 != *(int *)(lVar6 + 4);
            if (uVar4 == 0) {
              if (bVar1) goto LAB_100114af4;
            }
            else {
LAB_100114adc:
              lVar6 = Item::GetProto(this_00);
              if (((uVar4 >> (ulong)(*(uint *)(lVar6 + 8) & 0x1f) & 1) == 0) || (bVar1))
              goto LAB_100114af4;
            }
          }
        }
        else {
LAB_100114af4:
          if (piVar12[0x17] - 0xdU < 3) {
            return piVar12[0x17] + 0x8009;
          }
        }
LAB_100114b10:
        if (pLVar8 != (LocatableObject *)0x0) {
          if (((((**(uint **)(pLVar8 + 0x18) ^ 0xffffffff) & 10) == 0) &&
              (uVar5 = (**(code **)(*(long *)pLVar8 + 0x240))(pLVar8), (uVar5 & 1) == 0)) &&
             ((4 < (uint)piVar12[0x29] || ((1 << (ulong)(piVar12[0x29] & 0x1f) & 0x15U) == 0)))) {
            fVar13 = (float)LocatableObject::GetDistanceFrom((LocatableObject *)this,pLVar8);
            fVar14 = (float)(**(code **)(*(long *)this + 0x178))(this);
            puVar11 = *(uint **)(pLVar8 + 0x18);
            if (((*puVar11 ^ 0xffffffff) & 0x40a) == 0) {
              fVar15 = fVar14 + (float)puVar11[0x33] * (float)puVar11[0x32];
            }
            else {
              fVar15 = fVar14 + 1.0;
              if (((*puVar11 ^ 0xffffffff) & 0x20a) != 0) {
                fVar15 = fVar14;
              }
            }
            fVar14 = (float)piVar12[0x20];
            if ((float)piVar12[0x20] <= fVar15) {
              fVar14 = fVar15;
            }
            if ((fVar14 < fVar13) || (fVar13 < (float)piVar12[0x1f])) {
              return 0x800a;
            }
          }
          if (((**(uint **)(pLVar8 + 0x18) ^ 0xffffffff) & 10) == 0) {
            uVar3 = (**(code **)(*(long *)pLVar8 + 0x240))(pLVar8);
            uVar4 = (**(code **)(*(long *)this + 0x148))(this,pLVar8);
            iVar2 = piVar12[0x29];
            if (iVar2 != 6) {
              if (iVar2 == 5) {
                if (((uVar4 | uVar3 ^ 0xffffffff) & 1) != 0) {
                  return 0x8002;
                }
                goto LAB_100114be0;
              }
              if (iVar2 != 1) goto LAB_100114be0;
              uVar4 = uVar4 ^ 0xffffffff;
            }
            iVar2 = 0x8004;
            if (uVar3 == 0) {
              iVar2 = 0x8002;
            }
            if (((uVar3 | uVar4) & 1) != 0) {
              return iVar2;
            }
          }
        }
LAB_100114be0:
        if ((piVar12[1] == 0x65) &&
           (((EntityHouse::CurrentHeroHouse != 0 &&
             ((*(uint *)(EntityHouse::CurrentHeroHouse + 0xa4) & 0xfffffffe) == 2)) ||
            ((iVar2 = (**(code **)(*(long *)this + 0x128))(), iVar2 != 0 &&
             (((iVar2 = *piVar12, iVar2 != 0x316b && (iVar2 != 0x31e1)) && (iVar2 != 0x317b))))))))
        {
          return 0x8005;
        }
        if ((*(byte *)(piVar12 + 0x21) >> 3 & 1) == 0) {
          uVar4 = piVar12[0x36];
        }
        else {
          iVar2 = (**(code **)(*(long *)this + 0x250))();
          uVar4 = piVar12[0x36];
          if ((iVar2 != 0) && ((uVar4 >> 0x13 & 1) == 0)) {
            return 0x8006;
          }
        }
        if (((uVar4 >> 0x14 & 1) != 0) &&
           ((this[0x94] != (Hero)0x1 || (*(int *)(*(long *)(this + 0xa8) + 0x38) != *piVar12)))) {
          return 0x8016;
        }
        if (piVar12[0x29] == 10 && pLVar8 == (LocatableObject *)0x0) {
          return 0x800e;
        }
        return 0x8000;
      }
      plVar10 = (long *)plVar10[1];
    }
    if (plVar10 == (long *)0x0) {
      return 0x8005;
    }
  } while( true );
}

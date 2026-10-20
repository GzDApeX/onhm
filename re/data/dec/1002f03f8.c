// ==== DoSummon @ 1002f03f8 ====

/* DlgSummon::DoSummon(gameswf::character*) */

void __thiscall DlgSummon::DoSummon(DlgSummon *this,character *param_1)

{
  undefined *puVar1;
  Hero *this_00;
  long lVar2;
  DlgSummon *pDVar3;
  ButtonUnit *pBVar4;
  DlgSummon *pDVar5;
  DlgSummon *pDVar6;
  DlgSummon *pDVar7;
  ulong uVar8;
  
  puVar1 = PTR_s_instance_100f7dbe0;
  this_00 = (Hero *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (this_00 != (Hero *)0x0) {
    if (*(long *)(this_00 + 0x8918) == 0) {
      DlgBase::Show((DlgBase *)this,false,true);
      return;
    }
    lVar2 = ObjectMgr::GetStaticObject(*(ObjectMgr **)puVar1,*(ulonglong *)(this + 0xd8));
    if (param_1 == (character *)0x0) {
      Hero::CastSpell(this_00,*(uint *)(lVar2 + 0x650),0);
      lVar2 = 0;
      do {
        pBVar4 = (ButtonUnit *)
                 ButtonUnitGroup::GetButton
                           ((ButtonUnitGroup *)(this + 0x230),
                            *(character **)(this + lVar2 * 8 + 0x270));
        ButtonUnit::EnableButton(pBVar4,false);
        if (lVar2 == 2) {
          return;
        }
        uVar8 = *(ulong *)(this + lVar2 * 8 + 0x270);
        pDVar5 = *(DlgSummon **)(this + 0x290);
        pDVar6 = this + 0x290;
        while (pDVar7 = pDVar6, pDVar5 != (DlgSummon *)0x0) {
          while (pDVar3 = pDVar5, pDVar6 = pDVar3, *(ulong *)(pDVar3 + 0x20) <= uVar8) {
            if (uVar8 <= *(ulong *)(pDVar3 + 0x20)) goto LAB_1002f0628;
            pDVar5 = *(DlgSummon **)(pDVar3 + 8);
            if (*(DlgSummon **)(pDVar3 + 8) == (DlgSummon *)0x0) {
              pDVar7 = pDVar3 + 8;
              goto LAB_1002f069c;
            }
          }
          pDVar5 = *(DlgSummon **)pDVar3;
        }
LAB_1002f069c:
        pDVar3 = operator_new(0x38);
        *(ulong *)(pDVar3 + 0x20) = uVar8;
        *(undefined8 *)(pDVar3 + 0x28) = 0;
        *(undefined4 *)(pDVar3 + 0x30) = 0;
        *(undefined8 *)pDVar3 = 0;
        *(undefined8 *)(pDVar3 + 8) = 0;
        *(DlgSummon **)(pDVar3 + 0x10) = pDVar6;
        *(DlgSummon **)pDVar7 = pDVar3;
        if (**(long **)(this + 0x288) != 0) {
          *(long *)(this + 0x288) = **(long **)(this + 0x288);
        }
        FUN_10000b484(*(undefined8 *)(this + 0x290),pDVar3);
        *(long *)(this + 0x298) = *(long *)(this + 0x298) + 1;
LAB_1002f0628:
        *(undefined4 *)(pDVar3 + 0x30) = 1;
        lVar2 = lVar2 + 1;
      } while (lVar2 != 3);
    }
    else {
      pDVar5 = *(DlgSummon **)(this + 0x290);
      pDVar6 = this + 0x290;
      while (pDVar7 = pDVar6, pDVar5 != (DlgSummon *)0x0) {
        while (pDVar3 = pDVar5, pDVar6 = pDVar3, *(character **)(pDVar3 + 0x20) <= param_1) {
          if (param_1 <= *(character **)(pDVar3 + 0x20)) goto LAB_1002f04e8;
          pDVar5 = *(DlgSummon **)(pDVar3 + 8);
          if (*(DlgSummon **)(pDVar3 + 8) == (DlgSummon *)0x0) {
            pDVar7 = pDVar3 + 8;
            goto LAB_1002f049c;
          }
        }
        pDVar5 = *(DlgSummon **)pDVar3;
      }
LAB_1002f049c:
      pDVar3 = operator_new(0x38);
      *(character **)(pDVar3 + 0x20) = param_1;
      *(undefined8 *)(pDVar3 + 0x28) = 0;
      *(undefined4 *)(pDVar3 + 0x30) = 0;
      *(undefined8 *)pDVar3 = 0;
      *(undefined8 *)(pDVar3 + 8) = 0;
      *(DlgSummon **)(pDVar3 + 0x10) = pDVar6;
      *(DlgSummon **)pDVar7 = pDVar3;
      if (**(long **)(this + 0x288) != 0) {
        *(long *)(this + 0x288) = **(long **)(this + 0x288);
      }
      FUN_10000b484(*(undefined8 *)(this + 0x290),pDVar3);
      *(long *)(this + 0x298) = *(long *)(this + 0x298) + 1;
LAB_1002f04e8:
      if (*(ulonglong *)(pDVar3 + 0x28) != 0) {
        Hero::CastSpell(this_00,*(uint *)(lVar2 + 0x650),*(ulonglong *)(pDVar3 + 0x28));
        pBVar4 = (ButtonUnit *)ButtonUnitGroup::GetButton((ButtonUnitGroup *)(this + 0x230),param_1)
        ;
        ButtonUnit::EnableButton(pBVar4,false);
        pDVar5 = *(DlgSummon **)(this + 0x290);
        pDVar6 = this + 0x290;
        while (pDVar7 = pDVar6, pDVar5 != (DlgSummon *)0x0) {
          while (pDVar3 = pDVar5, pDVar6 = pDVar3, *(character **)(pDVar3 + 0x20) <= param_1) {
            if (param_1 <= *(character **)(pDVar3 + 0x20)) goto LAB_1002f059c;
            pDVar5 = *(DlgSummon **)(pDVar3 + 8);
            if (*(DlgSummon **)(pDVar3 + 8) == (DlgSummon *)0x0) {
              pDVar7 = pDVar3 + 8;
              goto LAB_1002f0550;
            }
          }
          pDVar5 = *(DlgSummon **)pDVar3;
        }
LAB_1002f0550:
        pDVar3 = operator_new(0x38);
        *(character **)(pDVar3 + 0x20) = param_1;
        *(undefined8 *)(pDVar3 + 0x28) = 0;
        *(undefined4 *)(pDVar3 + 0x30) = 0;
        *(undefined8 *)pDVar3 = 0;
        *(undefined8 *)(pDVar3 + 8) = 0;
        *(DlgSummon **)(pDVar3 + 0x10) = pDVar6;
        *(DlgSummon **)pDVar7 = pDVar3;
        if (**(long **)(this + 0x288) != 0) {
          *(long *)(this + 0x288) = **(long **)(this + 0x288);
        }
        FUN_10000b484(*(undefined8 *)(this + 0x290),pDVar3);
        *(long *)(this + 0x298) = *(long *)(this + 0x298) + 1;
LAB_1002f059c:
        *(undefined4 *)(pDVar3 + 0x30) = 1;
      }
    }
  }
  return;
}

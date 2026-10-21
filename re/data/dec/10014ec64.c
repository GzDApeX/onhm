// ==== HandleCombatLogString @ 10014ec64 ====

/* Unit::HandleCombatLogString(CombatLog*) */

void __thiscall Unit::HandleCombatLogString(Unit *this,CombatLog *param_1)

{
  int iVar1;
  uint uVar2;
  Unit *pUVar3;
  uint uVar4;
  long lVar5;
  char acStack_68 [64];
  long local_28;
  
  local_28 = *(long *)PTR____stack_chk_guard_100f7c500;
  pUVar3 = (Unit *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  *(undefined4 *)(param_1 + 0x68) = 0;
  uVar4 = *(uint *)param_1;
  uVar2 = uVar4 & 0xffff7fff;
  if ((int)uVar2 < 5) {
    if ((int)uVar2 < 2) {
      if (uVar2 == 0) {
        iVar1 = 0xb;
      }
      else {
        if (uVar2 != 1) goto LAB_10014ed90;
        iVar1 = 0xc;
      }
    }
    else if (uVar2 == 2) {
      iVar1 = 0xd;
    }
    else {
      if (uVar2 != 4) goto LAB_10014ed90;
      if (*(int *)(param_1 + 4) < 0) {
        if (*(long *)PTR____stack_chk_guard_100f7c500 == local_28) {
          uVar2 = -*(int *)(param_1 + 4);
          goto LAB_10014ee00;
        }
        goto LAB_10014ee88;
      }
      iVar1 = 0xe;
    }
LAB_10014ed5c:
    pUVar3 = (Unit *)CStringManager::GetString(iVar1);
    if (*(long *)PTR____stack_chk_guard_100f7c500 == local_28) {
      _strcpy((char *)(param_1 + 0x28),(char *)pUVar3);
      return;
    }
    goto LAB_10014ee88;
  }
  if ((int)uVar2 < 0xc) {
    if (uVar2 != 5) {
      if (uVar2 == 0xb) {
        iVar1 = 0xf;
        goto LAB_10014ed5c;
      }
      goto LAB_10014ed90;
    }
LAB_10014ed18:
    *(undefined4 *)(param_1 + 0x68) = 1;
    uVar4 = *(uint *)(param_1 + 4);
    if (this == pUVar3) goto LAB_10014eddc;
    lVar5 = *(long *)PTR____stack_chk_guard_100f7c500;
    uVar2 = uVar4;
  }
  else {
    if (uVar2 == 0xc || uVar2 == 0x13) goto LAB_10014ed18;
LAB_10014ed90:
    if (this == pUVar3) {
      uVar4 = *(uint *)(param_1 + 4);
LAB_10014eddc:
      uVar2 = -uVar4;
      if (-1 < (int)uVar4) {
        uVar2 = uVar4;
      }
    }
    else {
      if ((int)uVar4 < 0x800e) {
        if ((uVar4 == 0xe) || (uVar4 == 0x10)) {
LAB_10014ee2c:
          CStringManager::FormatNumber(*(int *)(param_1 + 4),acStack_68,0x40);
          uVar2 = _snprintf((char *)(param_1 + 0x28),0x40,"+%s");
          pUVar3 = (Unit *)(ulong)uVar2;
          if (*(long *)PTR____stack_chk_guard_100f7c500 == local_28) {
            return;
          }
          goto LAB_10014ee88;
        }
      }
      else if ((uVar4 == 0x8010) || (uVar4 == 0x800e)) goto LAB_10014ee2c;
      uVar2 = *(uint *)(param_1 + 4);
    }
    pUVar3 = (Unit *)(ulong)uVar2;
    lVar5 = *(long *)PTR____stack_chk_guard_100f7c500;
  }
  if (lVar5 == local_28) {
LAB_10014ee00:
    CStringManager::FormatNumber(uVar2,(char *)(param_1 + 0x28),0x40);
    return;
  }
LAB_10014ee88:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail(pUVar3);
}

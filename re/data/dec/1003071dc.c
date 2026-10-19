// ==== SetOperation @ 1003071dc ====

/* DlgTeam::SetOperation() */

void __thiscall DlgTeam::SetOperation(DlgTeam *this)

{
  long *plVar1;
  bool bVar2;
  Unit *this_00;
  long lVar3;
  int iVar4;
  long *plVar5;
  long *plVar6;
  
  this_00 = (Unit *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  lVar3 = Unit::GetTarget(this_00);
  if (lVar3 == 0) {
    return;
  }
  if (**(int **)(lVar3 + 0x18) != 0x20a) {
    IGM::SelectEnemy((int)*(undefined8 *)PTR_s_instance_100f7db78);
    return;
  }
  lVar3 = *(long *)(this_00 + 0x8918);
  if (lVar3 != 0) {
    if (*(long *)(lVar3 + 8) != *(long *)(this_00 + 8)) {
      iVar4 = 3;
      goto LAB_1003072dc;
    }
    plVar5 = *(long **)(lVar3 + 0x30);
    if (plVar5 != (long *)(lVar3 + 0x38)) {
      do {
        if (plVar5[4] == *(long *)(this_00 + 0x508)) {
          iVar4 = 2;
          goto LAB_1003072dc;
        }
        plVar6 = plVar5;
        plVar1 = (long *)plVar5[1];
        if ((long *)plVar5[1] == (long *)0x0) {
          do {
            plVar5 = (long *)plVar6[2];
            bVar2 = plVar6 != (long *)*plVar5;
            plVar6 = plVar5;
          } while (bVar2);
        }
        else {
          do {
            plVar5 = plVar1;
            plVar1 = (long *)*plVar5;
          } while ((long *)*plVar5 != (long *)0x0);
        }
      } while (plVar5 != (long *)(lVar3 + 0x38));
    }
  }
  iVar4 = 1;
LAB_1003072dc:
  SetOperation(this,iVar4);
  return;
}

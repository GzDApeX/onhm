// ==== UpdateTitleList @ 1001b2bc8 ====

/* DlgAchievement::UpdateTitleList() */

void __thiscall DlgAchievement::UpdateTitleList(DlgAchievement *this)

{
  int iVar1;
  undefined *puVar2;
  long lVar3;
  int *piVar4;
  int *piVar5;
  int *piVar6;
  uint uVar7;
  ulong uVar8;
  ulong uVar9;
  
  if ((((this[0x256] == (DlgAchievement)0x1) && (*(long *)(this + 0x698) != 0)) &&
      (this[0x9a9] = (DlgAchievement)0x0, puVar2 = PTR_s_instance_100f7dbe0,
      *(int *)(*(long *)(this + 0x698) + 0x168) != 0)) &&
     ((*(ObjectMgr **)PTR_s_instance_100f7dbe0 != (ObjectMgr *)0x0 &&
      (lVar3 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0), lVar3 != 0)))) {
    lVar3 = ObjectMgr::GetHero(*(ObjectMgr **)puVar2);
    piVar4 = *(int **)(lVar3 + 0x698);
    piVar6 = *(int **)(lVar3 + 0x6a0);
    if (piVar4 != piVar6) {
      iVar1 = *(int *)(*(long *)(this + 0x698) + 0x168);
      uVar8 = (long)piVar6 + (-4 - (long)piVar4);
      uVar7 = (uint)uVar8;
      if ((~uVar7 & 0xc) != 0) {
        uVar9 = (ulong)((uVar7 >> 2) + 1) & 3;
        piVar5 = piVar4;
        do {
          piVar4 = piVar5 + 1;
          if (*piVar5 == iVar1) goto LAB_1001b2cb4;
          uVar9 = uVar9 - 1;
          piVar5 = piVar4;
        } while (uVar9 != 0);
      }
      if (0xb < uVar8) {
        do {
          if (((*piVar4 == iVar1) || (piVar4[1] == iVar1)) ||
             ((piVar4[2] == iVar1 || (piVar4[3] == iVar1)))) {
LAB_1001b2cb4:
            this[0x9a9] = (DlgAchievement)0x1;
            return;
          }
          piVar4 = piVar4 + 4;
        } while (piVar4 != piVar6);
      }
    }
  }
  return;
}

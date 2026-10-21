// ==== ShowContent @ 10028a964 ====

/* DlgPVPTopList::ShowContent() */

void __thiscall DlgPVPTopList::ShowContent(DlgPVPTopList *this)

{
  int *piVar1;
  long lVar2;
  int iVar3;
  long lVar4;
  long lVar5;
  long lVar6;
  bool bVar7;
  int iVar8;
  
  ScrollCycle::Reset(*(ScrollCycle **)(this + 0x228));
  iVar3 = *(int *)(this + 600);
  bVar7 = iVar3 == 0;
  *(bool *)(*(long *)(this + 0x380) + 0x103) = !bVar7;
  *(bool *)(*(long *)(this + 0x388) + 0x103) = bVar7;
  lVar6 = DAT_100fd7610;
  lVar5 = DAT_100fd7608;
  lVar4 = DAT_100fd75f8;
  lVar2 = DAT_100fd75f0;
  piVar1 = &DAT_100fd75e8;
  if (!bVar7) {
    piVar1 = &DAT_100fd75ec;
  }
  iVar8 = *piVar1;
  piVar1 = &DAT_100fd75e0;
  if (!bVar7) {
    piVar1 = &DAT_100fd75e4;
  }
  ScrollCycle::SetItems(*(ScrollCycle **)(this + 0x228),*piVar1);
  if (iVar8 < 1) {
    iVar8 = 0;
  }
  else {
    if (iVar3 != 0) {
      lVar2 = lVar5;
      lVar4 = lVar6;
    }
    iVar8 = iVar8 + ((int)((ulong)(lVar4 - lVar2) >> 3) * -0x49249249) / 2;
    if (iVar8 < 4) {
      iVar8 = 3;
    }
    iVar8 = iVar8 + -3;
  }
  ScrollCycle::SetCurTopOrLeftIndex(*(ScrollCycle **)(this + 0x228),iVar8);
  return;
}

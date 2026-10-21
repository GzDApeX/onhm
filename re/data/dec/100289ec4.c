// ==== IsAllCurScrolldataInList @ 100289ec4 ====

/* DlgPVPTopList::IsAllCurScrolldataInList(int&) */

bool __thiscall DlgPVPTopList::IsAllCurScrolldataInList(DlgPVPTopList *this,int *param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  long *plVar4;
  int *piVar5;
  bool bVar6;
  
  *param_1 = -1;
  if (*(int *)(this + 600) == 0) {
    plVar4 = &DAT_100fd75f0;
    piVar5 = &DAT_100fd75e8;
  }
  else {
    if (*(int *)(this + 600) != 2) {
      return true;
    }
    plVar4 = &DAT_100fd7608;
    piVar5 = &DAT_100fd75ec;
  }
  iVar1 = *piVar5;
  iVar2 = iVar1 + (int)((ulong)(plVar4[1] - *plVar4) >> 3) * -0x49249249;
  uVar3 = ScrollCycle::GetElementItemData(*(ScrollCycle **)(this + 0x228),0);
  if ((int)uVar3 < 0) {
    bVar6 = true;
  }
  else {
    bVar6 = iVar1 <= (int)uVar3 && (int)uVar3 < iVar2;
    if ((*param_1 < 0) || (uVar3 < (uint)*param_1)) {
      *param_1 = uVar3;
    }
  }
  uVar3 = ScrollCycle::GetElementItemData(*(ScrollCycle **)(this + 0x228),1);
  if (-1 < (int)uVar3) {
    bVar6 = (bool)((iVar1 <= (int)uVar3 && (int)uVar3 < iVar2) & bVar6);
    if ((*param_1 < 0) || (uVar3 < (uint)*param_1)) {
      *param_1 = uVar3;
    }
  }
  uVar3 = ScrollCycle::GetElementItemData(*(ScrollCycle **)(this + 0x228),2);
  if (-1 < (int)uVar3) {
    bVar6 = (bool)((iVar1 <= (int)uVar3 && (int)uVar3 < iVar2) & bVar6);
    if ((*param_1 < 0) || (uVar3 < (uint)*param_1)) {
      *param_1 = uVar3;
    }
  }
  uVar3 = ScrollCycle::GetElementItemData(*(ScrollCycle **)(this + 0x228),3);
  if (-1 < (int)uVar3) {
    bVar6 = (bool)((iVar1 <= (int)uVar3 && (int)uVar3 < iVar2) & bVar6);
    if ((*param_1 < 0) || (uVar3 < (uint)*param_1)) {
      *param_1 = uVar3;
    }
  }
  uVar3 = ScrollCycle::GetElementItemData(*(ScrollCycle **)(this + 0x228),4);
  if (-1 < (int)uVar3) {
    bVar6 = (bool)((iVar1 <= (int)uVar3 && (int)uVar3 < iVar2) & bVar6);
    if ((*param_1 < 0) || (uVar3 < (uint)*param_1)) {
      *param_1 = uVar3;
    }
  }
  uVar3 = ScrollCycle::GetElementItemData(*(ScrollCycle **)(this + 0x228),5);
  if (-1 < (int)uVar3) {
    bVar6 = (bool)((iVar1 <= (int)uVar3 && (int)uVar3 < iVar2) & bVar6);
    if ((*param_1 < 0) || (uVar3 < (uint)*param_1)) {
      *param_1 = uVar3;
    }
  }
  uVar3 = ScrollCycle::GetElementItemData(*(ScrollCycle **)(this + 0x228),6);
  if (-1 < (int)uVar3) {
    bVar6 = (bool)((iVar1 <= (int)uVar3 && (int)uVar3 < iVar2) & bVar6);
    if ((*param_1 < 0) || (uVar3 < (uint)*param_1)) {
      *param_1 = uVar3;
    }
  }
  uVar3 = ScrollCycle::GetElementItemData(*(ScrollCycle **)(this + 0x228),7);
  if (-1 < (int)uVar3) {
    bVar6 = (bool)((iVar1 <= (int)uVar3 && (int)uVar3 < iVar2) & bVar6);
    if ((*param_1 < 0) || (uVar3 < (uint)*param_1)) {
      *param_1 = uVar3;
    }
  }
  return bVar6;
}

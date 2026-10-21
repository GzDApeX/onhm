// ==== SetItemStatus @ 10025f1dc ====

/* DlgLoot::SetItemStatus(unsigned long long, int, int) */

void __thiscall DlgLoot::SetItemStatus(DlgLoot *this,ulonglong param_1,int param_2,int param_3)

{
  long *plVar1;
  ulong uVar2;
  long lVar3;
  
  if (*(ulonglong *)(this + 0xd8) == param_1) {
    uVar2 = (*(long *)(this + 0x388) - *(long *)(this + 0x380) >> 3) * 0x3e0f83e1;
    if (1 < (int)uVar2) {
      plVar1 = (long *)(*(long *)(this + 0x380) + 0x120);
      lVar3 = (uVar2 & 0x7fffffff) - 1;
      do {
        if ((*(int *)(*plVar1 + 0xc) != 0) && ((int)plVar1[1] == param_2)) {
          *(int *)(plVar1 + 0x1d) = param_3;
          return;
        }
        plVar1 = plVar1 + 0x21;
        lVar3 = lVar3 + -1;
      } while (lVar3 != 0);
    }
  }
  return;
}

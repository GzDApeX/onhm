// ==== SummonReceiveResp @ 1002f06dc ====

/* DlgSummon::SummonReceiveResp(unsigned long long) */

void __thiscall DlgSummon::SummonReceiveResp(DlgSummon *this,ulonglong param_1)

{
  DlgSummon *pDVar1;
  bool bVar2;
  DlgSummon *pDVar3;
  DlgSummon *pDVar4;
  
  ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  pDVar3 = *(DlgSummon **)(this + 0x288);
  while( true ) {
    if (pDVar3 == this + 0x290) {
      return;
    }
    if (*(ulonglong *)(pDVar3 + 0x28) == param_1) break;
    pDVar4 = pDVar3;
    pDVar1 = *(DlgSummon **)(pDVar3 + 8);
    if (*(DlgSummon **)(pDVar3 + 8) == (DlgSummon *)0x0) {
      do {
        pDVar3 = *(DlgSummon **)(pDVar4 + 0x10);
        bVar2 = pDVar4 != *(DlgSummon **)pDVar3;
        pDVar4 = pDVar3;
      } while (bVar2);
    }
    else {
      do {
        pDVar3 = pDVar1;
        pDVar1 = *(DlgSummon **)pDVar3;
      } while (*(DlgSummon **)pDVar3 != (DlgSummon *)0x0);
    }
  }
  *(undefined4 *)(pDVar3 + 0x30) = 0;
  _InitList(this);
  return;
}

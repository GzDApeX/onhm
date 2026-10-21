// ==== UpdateProcess @ 100bbcb98 ====

/* Achievement::UpdateProcess(int, int const*, int, bool, bool) */

undefined8 __thiscall
Achievement::UpdateProcess
          (Achievement *this,int param_1,int *param_2,int param_3,bool param_4,bool param_5)

{
  int iVar1;
  ulong uVar2;
  Achievement *pAVar3;
  Achievement *pAVar4;
  Achievement *pAVar5;
  ulong uVar6;
  
  if (((byte)this[0x194] & 1) == 0) {
    uVar2 = (ulong)*(uint *)(this + 0x18);
    if ((int)*(uint *)(this + 0x18) < 1) {
      if (!param_5) goto LAB_100bbcc88;
    }
    else {
      pAVar3 = this + 0xbc;
      pAVar4 = this + 0x4c;
      pAVar5 = pAVar3;
      uVar6 = uVar2;
      do {
        if ((((*(int *)(pAVar5 + -0xa0) != 0 && *(int *)(pAVar5 + -0xa0) == param_1) &&
             (*(int *)(pAVar4 + -8) == 0 || *(int *)(pAVar4 + -8) == *param_2)) &&
            (*(int *)(pAVar4 + -4) == 0 || *(int *)(pAVar4 + -4) == param_2[1])) &&
           (((*(int *)pAVar4 == 0 || (*(int *)pAVar4 == param_2[2])) &&
            (iVar1 = *(int *)(pAVar5 + 0xb0), iVar1 != *(int *)pAVar5)))) {
          if (!param_4) {
            iVar1 = 0;
          }
          *(int *)(pAVar5 + 0xb0) = param_3 + iVar1;
        }
        pAVar5 = pAVar5 + 4;
        pAVar4 = pAVar4 + 0xc;
        uVar6 = uVar6 - 1;
      } while (uVar6 != 0);
      if (!param_5) {
        do {
          if (*(int *)(pAVar3 + 0xb0) < *(int *)pAVar3) {
            return 0;
          }
          uVar2 = uVar2 - 1;
          pAVar3 = pAVar3 + 4;
        } while (uVar2 != 0);
LAB_100bbcc88:
        this[0x194] = (Achievement)0x1;
        return 1;
      }
      do {
        if (*(int *)pAVar3 <= *(int *)(pAVar3 + 0xb0)) goto LAB_100bbcc88;
        uVar2 = uVar2 - 1;
        pAVar3 = pAVar3 + 4;
      } while (uVar2 != 0);
    }
  }
  return 0;
}

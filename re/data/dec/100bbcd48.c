// ==== ClearProcess @ 100bbcd48 ====

/* Achievement::ClearProcess(int) */

byte __thiscall Achievement::ClearProcess(Achievement *this,int param_1)

{
  uint uVar1;
  Achievement AVar2;
  ulong uVar3;
  long lVar4;
  ulong uVar5;
  ulong uVar6;
  Achievement *pAVar7;
  
  AVar2 = this[0x194];
  if (((byte)AVar2 & 1) == 0) {
    uVar1 = *(uint *)(this + 0x18);
    uVar3 = (ulong)uVar1;
    if (0 < (int)uVar1) {
      if (uVar1 < 4) {
        uVar5 = 0;
      }
      else {
        uVar5 = uVar3 & 0x7ffffffc;
        uVar6 = uVar5;
        pAVar7 = this;
        do {
          if ((int)*(undefined8 *)(pAVar7 + 0x1c) == param_1) {
            *(undefined4 *)(pAVar7 + 0x16c) = 0;
          }
          if ((int)((ulong)*(undefined8 *)(pAVar7 + 0x1c) >> 0x20) == param_1) {
            *(undefined4 *)(pAVar7 + 0x170) = 0;
          }
          if ((int)*(undefined8 *)(pAVar7 + 0x24) == param_1) {
            *(undefined4 *)(pAVar7 + 0x174) = 0;
          }
          if ((int)((ulong)*(undefined8 *)(pAVar7 + 0x24) >> 0x20) == param_1) {
            *(undefined4 *)(pAVar7 + 0x178) = 0;
          }
          pAVar7 = pAVar7 + 0x10;
          uVar6 = uVar6 - 4;
        } while (uVar6 != 0);
        if (uVar5 == uVar3) goto LAB_100bbcdf0;
      }
      pAVar7 = this + uVar5 * 4;
      lVar4 = uVar3 - uVar5;
      do {
        if (*(int *)(pAVar7 + 0x1c) == param_1) {
          *(undefined4 *)(pAVar7 + 0x16c) = 0;
        }
        pAVar7 = pAVar7 + 4;
        lVar4 = lVar4 + -1;
      } while (lVar4 != 0);
    }
  }
LAB_100bbcdf0:
  return (byte)AVar2 ^ 1;
}

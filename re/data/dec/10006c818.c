// ==== FUN_10006c818 @ 10006c818 ====

undefined8 FUN_10006c818(long *param_1,long *param_2,int param_3)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  long *plVar5;
  long *plVar6;
  long lVar7;
  long lVar8;
  ulong uVar9;
  long lVar10;
  long lVar11;
  long lVar12;
  long lVar13;
  
  iVar1 = (int)param_2[3];
  if (iVar1 == 0) {
    if (((*(int *)((long)param_2 + 0x1c) == param_3 && (int)*param_2 == 0) &&
        *(int *)((long)param_2 + 0x24) == 7) && (int)param_2[1] == 2) {
      if (param_2[6] != 0) {
        if (((*(char *)((long)param_1 + 0x2a) != '\x01') || (*param_1 != param_2[6])) ||
           ((int)param_1[1] != param_3)) {
          FUN_10006af14();
          *(undefined1 *)((long)param_1 + 0x2a) = 1;
          *param_1 = param_2[6];
          *(int *)(param_1 + 1) = param_3;
        }
        if (*(uint *)((long)param_1 + 0xc) < *(uint *)(param_2 + 4)) {
          *(uint *)((long)param_1 + 0xc) = *(uint *)(param_2 + 4);
        }
        return 1;
      }
      return 0;
    }
  }
  else if ((((char)param_1[5] == '\x01') && (iVar1 == (int)param_1[2])) &&
          (iVar2 = (int)*param_2, iVar2 == (int)param_1[4])) {
    if (*(int *)((long)param_2 + 4) != *(int *)((long)param_1 + 0x24)) {
      return 0;
    }
    if (*(int *)((long)param_2 + 0x1c) != param_3) {
      return 0;
    }
    if ((((iVar2 == 0) || (param_2[6] == *param_1)) || (*(int *)((long)param_2 + 0x24) == 0x4c0)) &&
       (((int)param_1[9] != iVar1 ||
        (*(uint *)((long)param_1 + 0x3c) <= *(uint *)((long)param_2 + 0xc))))) {
      if (*(uint *)((long)param_1 + 0xc) < *(uint *)(param_2 + 4)) {
        *(uint *)((long)param_1 + 0xc) = *(uint *)(param_2 + 4);
      }
      iVar1 = (int)param_2[1];
      iVar4 = *(int *)((long)param_2 + 0x24);
      if (((iVar2 == 0) && (iVar1 == 2)) && (iVar4 == 7)) {
        *param_1 = param_2[6];
        *(int *)(param_1 + 1) = param_3;
        *(undefined1 *)((long)param_1 + 0x2b) = 1;
        iVar4 = *(int *)((long)param_2 + 0x24);
      }
      if ((iVar1 == 2) && (iVar4 == 0x4c0)) {
        *(undefined2 *)((long)param_1 + 0x2b) = 0;
        *param_1 = 0;
        *(int *)((long)param_1 + 0x1c) = *(int *)((long)param_1 + 0x1c) + 1;
        iVar4 = *(int *)((long)param_2 + 0x24);
      }
      if ((iVar1 == 2) && (iVar4 == 5)) {
        lVar7 = param_2[7];
        if (param_2[8] != lVar7) {
          lVar8 = 0;
          uVar9 = 0;
          do {
            plVar5 = (long *)(lVar7 + lVar8);
            plVar6 = param_1 + (ulong)((int)*plVar5 - 1) * 5 + 0x10;
            lVar7 = *plVar5;
            *(char *)(plVar6 + 1) = (char)plVar5[1];
            *plVar6 = lVar7;
            std::string::operator=((string *)(plVar6 + 2),(string *)(plVar5 + 2));
            uVar9 = uVar9 + 1;
            lVar7 = param_2[7];
            lVar8 = lVar8 + 0x28;
          } while (uVar9 < (ulong)((param_2[8] - lVar7 >> 3) * -0x3333333333333333));
        }
        *(undefined1 *)((long)param_1 + 0x2c) = 1;
        iVar4 = *(int *)((long)param_2 + 0x24);
      }
      if (((int)param_2[1] == 2) && (iVar4 == 2)) {
        plVar5 = (long *)param_2[7];
        uVar3 = *(int *)((long)param_2 + 4) - 1;
        lVar7 = *plVar5;
        *(char *)(param_1 + (ulong)uVar3 * 5 + 0x11) = (char)plVar5[1];
        param_1[(ulong)uVar3 * 5 + 0x10] = lVar7;
        std::string::operator=((string *)(param_1 + (ulong)uVar3 * 5 + 0x12),(string *)(plVar5 + 2))
        ;
      }
      lVar8 = param_2[1];
      lVar7 = *param_2;
      lVar11 = param_2[3];
      lVar10 = param_2[2];
      lVar13 = param_2[5];
      lVar12 = param_2[4];
      param_1[0xc] = param_2[6];
      param_1[9] = lVar11;
      param_1[8] = lVar10;
      param_1[0xb] = lVar13;
      param_1[10] = lVar12;
      param_1[7] = lVar8;
      param_1[6] = lVar7;
      if (param_1 + 6 != param_2) {
        FUN_10006f8e8(param_1 + 0xd,param_2[7],param_2[8],
                      (param_2[8] - param_2[7] >> 3) * -0x3333333333333333);
      }
      *(int *)(param_1 + 3) = (int)param_1[3] + 1;
      if ((int)param_2[1] != 2) {
        return 1;
      }
      *(undefined2 *)(param_1 + 5) = 0;
      return 1;
    }
  }
  return 0;
}

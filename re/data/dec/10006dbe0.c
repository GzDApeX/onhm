// ==== FUN_10006dbe0 @ 10006dbe0 ====

undefined1 FUN_10006dbe0(long *param_1)

{
  long *plVar1;
  char cVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  ulong uVar8;
  ulong uVar9;
  ulong uVar10;
  int iVar11;
  
  cVar2 = *(char *)((long)param_1 + 0x17);
  uVar10 = (ulong)cVar2;
  if ((long)uVar10 < 0) {
    uVar8 = param_1[1];
    if (param_1[1] == 0) {
      return 0;
    }
  }
  else {
    uVar8 = uVar10;
    if (cVar2 == '\0') {
      return 0;
    }
  }
  if (0x20 < uVar8) {
    return 0;
  }
  plVar1 = (long *)*param_1;
  uVar8 = param_1[1];
  if (-1 < cVar2) {
    plVar1 = param_1;
    uVar8 = uVar10;
  }
  iVar11 = 9;
  uVar10 = 0;
  while( true ) {
    if (uVar8 <= uVar10) {
      return 1;
    }
    uVar3 = (uint)*(byte *)((long)plVar1 + uVar10);
    if ((char)*(byte *)((long)plVar1 + uVar10) < '\0') {
      if (uVar3 - 0xc2 < 0x1e) {
        uVar4 = 0x80;
        iVar5 = 2;
        uVar6 = 0x1f;
      }
      else if ((uVar3 & 0xf0) == 0xe0) {
        uVar4 = 0x800;
        iVar5 = 3;
        uVar6 = 0xf;
      }
      else {
        if (4 < uVar3 - 0xf0) {
          return 0;
        }
        uVar4 = 0x10000;
        iVar5 = 4;
        uVar6 = 7;
      }
      if (uVar10 + 1 == uVar8) {
        return 0;
      }
      uVar7 = (uint)*(byte *)((long)plVar1 + uVar10 + 1);
      if ((uVar7 & 0xc0) != 0x80) {
        return 0;
      }
      iVar5 = iVar5 + (int)uVar10;
      uVar3 = uVar7 & 0x3f | (uVar6 & uVar3) << 6;
      uVar9 = uVar10 + 2;
      if (iVar5 != (int)uVar9) {
        if (uVar9 == uVar8) {
          return 0;
        }
        if ((*(byte *)((long)plVar1 + uVar9) & 0xc0) != 0x80) {
          return 0;
        }
        uVar3 = *(byte *)((long)plVar1 + uVar9) & 0x3f | uVar3 << 6;
        uVar9 = uVar10 + 3;
        if (iVar5 != (int)uVar9) {
          if (uVar9 == uVar8) {
            return 0;
          }
          if ((*(byte *)((long)plVar1 + uVar9) & 0xc0) != 0x80) {
            return 0;
          }
          uVar3 = *(byte *)((long)plVar1 + uVar9) & 0x3f | uVar3 << 6;
          uVar9 = uVar10 + 4;
        }
      }
    }
    else {
      uVar4 = 0;
      uVar9 = uVar10 + 1;
    }
    if (uVar3 < uVar4 || 0x10 < uVar3 >> 0x10) {
      return 0;
    }
    if (uVar3 < 0x20 || (uVar3 & 0x1ff800) == 0xd800) {
      return 0;
    }
    if (uVar3 - 0x7f < 0x21) {
      return 0;
    }
    iVar11 = iVar11 + -1;
    if (iVar11 == 0) {
      return 0;
    }
    if (uVar3 == 0x1680) {
      return 0;
    }
    if ((uVar3 & 0x1fff7f) == 0x20) break;
    if (0xfffffff4 < uVar3 - 0x200b) {
      return 0;
    }
    if ((uVar3 & 0x1ffffe) == 0x2028) {
      return 0;
    }
    if (uVar3 == 0x3000) {
      return 0;
    }
    if (uVar3 == 0x202f) {
      return 0;
    }
    uVar10 = uVar9;
    if (uVar3 == 0x205f) {
      return 0;
    }
  }
  return 0;
}

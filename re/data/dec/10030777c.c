// ==== SetTeamMate @ 10030777c ====

/* DlgTeam::SetTeamMate(unsigned long long, int, int, bool) */

undefined8 __thiscall
DlgTeam::SetTeamMate(DlgTeam *this,ulonglong param_1,int param_2,int param_3,bool param_4)

{
  character *pcVar1;
  DlgTeam *pDVar2;
  bool bVar3;
  DlgTeam *pDVar4;
  undefined8 uVar5;
  DlgTeam *pDVar6;
  character *pcVar7;
  DlgTeam *pDVar8;
  long lVar9;
  DlgTeam *pDVar10;
  DlgTeam *pDVar11;
  character *pcVar12;
  
  pDVar11 = this + 0x2b8;
  pDVar6 = *(DlgTeam **)(this + 0x2b8);
  for (pDVar8 = pDVar6; pDVar8 != (DlgTeam *)0x0; pDVar8 = *(DlgTeam **)(pDVar8 + 8)) {
    while (param_1 < *(ulong *)(pDVar8 + 0x20)) {
      pDVar8 = *(DlgTeam **)pDVar8;
      if (pDVar8 == (DlgTeam *)0x0) goto LAB_1003077f0;
    }
    if (param_1 <= *(ulong *)(pDVar8 + 0x20)) {
      if (pDVar11 != pDVar8) goto LAB_10030785c;
      break;
    }
  }
LAB_1003077f0:
  pDVar8 = *(DlgTeam **)(this + 0x2b0);
  if (pDVar8 != pDVar11) {
    pDVar10 = pDVar8;
    do {
      if (*(long *)(this + 0x280) == *(long *)(pDVar10 + 0x28)) {
        lVar9 = 1;
        pDVar10 = pDVar8;
        goto LAB_100307a1c;
      }
      pDVar4 = pDVar10;
      pDVar2 = *(DlgTeam **)(pDVar10 + 8);
      if (*(DlgTeam **)(pDVar10 + 8) == (DlgTeam *)0x0) {
        do {
          pDVar10 = *(DlgTeam **)(pDVar4 + 0x10);
          bVar3 = pDVar4 != *(DlgTeam **)pDVar10;
          pDVar4 = pDVar10;
        } while (bVar3);
      }
      else {
        do {
          pDVar10 = pDVar2;
          pDVar2 = *(DlgTeam **)pDVar10;
        } while (*(DlgTeam **)pDVar10 != (DlgTeam *)0x0);
      }
    } while (pDVar10 != pDVar11);
  }
  lVar9 = 0;
  goto LAB_100307890;
LAB_10030785c:
  do {
    if (param_1 < *(ulong *)(pDVar6 + 0x20)) {
      pDVar6 = *(DlgTeam **)pDVar6;
    }
    else {
      pDVar8 = pDVar6;
      if (param_1 <= *(ulong *)(pDVar6 + 0x20)) break;
      pDVar6 = *(DlgTeam **)(pDVar6 + 8);
    }
    pDVar8 = pDVar11;
  } while (pDVar6 != (DlgTeam *)0x0);
  pcVar12 = *(character **)(pDVar8 + 0x28);
  if (pcVar12 == (character *)0x0) {
    return 1;
  }
  goto LAB_10030791c;
  while( true ) {
    pDVar4 = pDVar10;
    pDVar2 = *(DlgTeam **)(pDVar10 + 8);
    if (*(DlgTeam **)(pDVar10 + 8) == (DlgTeam *)0x0) {
      do {
        pDVar10 = *(DlgTeam **)(pDVar4 + 0x10);
        bVar3 = pDVar4 != *(DlgTeam **)pDVar10;
        pDVar4 = pDVar10;
      } while (bVar3);
    }
    else {
      do {
        pDVar10 = pDVar2;
        pDVar2 = *(DlgTeam **)pDVar10;
      } while (*(DlgTeam **)pDVar10 != (DlgTeam *)0x0);
    }
    if (pDVar10 == pDVar11) break;
LAB_100307a1c:
    if (*(long *)(this + 0x288) == *(long *)(pDVar10 + 0x28)) {
      lVar9 = 2;
      pDVar10 = pDVar8;
      goto LAB_100307a74;
    }
  }
  goto LAB_100307890;
  while( true ) {
    pDVar4 = pDVar10;
    pDVar2 = *(DlgTeam **)(pDVar10 + 8);
    if (*(DlgTeam **)(pDVar10 + 8) == (DlgTeam *)0x0) {
      do {
        pDVar10 = *(DlgTeam **)(pDVar4 + 0x10);
        bVar3 = pDVar4 != *(DlgTeam **)pDVar10;
        pDVar4 = pDVar10;
      } while (bVar3);
    }
    else {
      do {
        pDVar10 = pDVar2;
        pDVar2 = *(DlgTeam **)pDVar10;
      } while (*(DlgTeam **)pDVar10 != (DlgTeam *)0x0);
    }
    if (pDVar10 == pDVar11) break;
LAB_100307a74:
    if (*(long *)(this + 0x290) == *(long *)(pDVar10 + 0x28)) goto LAB_100307ab0;
  }
LAB_100307890:
  pcVar12 = *(character **)(this + 0x280 + lVar9 * 8);
  while (pDVar10 = pDVar11, pDVar6 != (DlgTeam *)0x0) {
    while (pDVar4 = pDVar6, pDVar11 = pDVar4, *(ulong *)(pDVar4 + 0x20) <= param_1) {
      if (param_1 <= *(ulong *)(pDVar4 + 0x20)) goto LAB_100307914;
      pDVar6 = *(DlgTeam **)(pDVar4 + 8);
      if (*(DlgTeam **)(pDVar4 + 8) == (DlgTeam *)0x0) {
        pDVar10 = pDVar4 + 8;
        goto LAB_1003078d0;
      }
    }
    pDVar6 = *(DlgTeam **)pDVar4;
  }
LAB_1003078d0:
  pDVar4 = operator_new(0x30);
  *(ulonglong *)(pDVar4 + 0x20) = param_1;
  *(undefined8 *)(pDVar4 + 0x28) = 0;
  *(undefined8 *)pDVar4 = 0;
  *(undefined8 *)(pDVar4 + 8) = 0;
  *(DlgTeam **)(pDVar4 + 0x10) = pDVar11;
  *(DlgTeam **)pDVar10 = pDVar4;
  if (*(long *)pDVar8 != 0) {
    *(long *)(this + 0x2b0) = *(long *)pDVar8;
  }
  FUN_10000b484(*(undefined8 *)(this + 0x2b8),pDVar4);
  *(long *)(this + 0x2c0) = *(long *)(this + 0x2c0) + 1;
LAB_100307914:
  *(character **)(pDVar4 + 0x28) = pcVar12;
  if (pcVar12 == (character *)0x0) {
LAB_100307ab0:
    uVar5 = 0;
  }
  else {
LAB_10030791c:
    pDVar11 = *(DlgTeam **)(this + 0x2d0);
    if (*(DlgTeam **)(this + 0x2d0) == (DlgTeam *)0x0) {
      pDVar8 = this + 0x2d0;
      pDVar10 = this + 0x2d0;
    }
    else {
      do {
        while (pDVar6 = pDVar11, pDVar8 = pDVar6, *(character **)(pDVar6 + 0x20) <= pcVar12) {
          if (pcVar12 <= *(character **)(pDVar6 + 0x20)) goto LAB_1003079a8;
          pDVar11 = *(DlgTeam **)(pDVar6 + 8);
          if (*(DlgTeam **)(pDVar6 + 8) == (DlgTeam *)0x0) {
            pDVar10 = pDVar6 + 8;
            goto LAB_100307960;
          }
        }
        pDVar11 = *(DlgTeam **)pDVar6;
        pDVar10 = pDVar6;
      } while (*(DlgTeam **)pDVar6 != (DlgTeam *)0x0);
    }
LAB_100307960:
    pDVar6 = operator_new(0x30);
    *(character **)(pDVar6 + 0x20) = pcVar12;
    *(undefined8 *)(pDVar6 + 0x28) = 0;
    *(undefined8 *)pDVar6 = 0;
    *(undefined8 *)(pDVar6 + 8) = 0;
    *(DlgTeam **)(pDVar6 + 0x10) = pDVar8;
    *(DlgTeam **)pDVar10 = pDVar6;
    if (**(long **)(this + 0x2c8) != 0) {
      *(long *)(this + 0x2c8) = **(long **)(this + 0x2c8);
    }
    FUN_10000b484(*(undefined8 *)(this + 0x2d0),pDVar6);
    *(long *)(this + 0x2d8) = *(long *)(this + 0x2d8) + 1;
LAB_1003079a8:
    pcVar7 = *(character **)(pDVar6 + 0x28);
    pcVar1 = pcVar12;
    if (!param_4) {
      pcVar1 = pcVar7;
    }
    pcVar12[0x103] = (character)param_4;
    pcVar7[0x103] = (character)!param_4;
    SetMateValue(this,pcVar1,param_1,param_2,param_3,param_4);
    (**(code **)(*(long *)this + 0x88))(this,1,1);
    uVar5 = 1;
    *(undefined1 *)(*(long *)(this + 0x268) + 0x103) = 1;
  }
  return uVar5;
}

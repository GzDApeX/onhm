// ==== RemoveDailyEventData @ 1003494e8 ====

/* WARNING: Removing unreachable block (ram,0x000100349824) */
/* WARNING: Removing unreachable block (ram,0x000100349820) */
/* WARNING: Removing unreachable block (ram,0x000100349834) */
/* CLeaderBoard::RemoveDailyEventData(INetPacket&) */

void __thiscall CLeaderBoard::RemoveDailyEventData(CLeaderBoard *this,INetPacket *param_1)

{
  ulong uVar1;
  bool bVar2;
  CLeaderBoard *pCVar3;
  CLeaderBoard *pCVar4;
  DlgEventBook *this_00;
  CLeaderBoard *pCVar5;
  CLeaderBoard *pCVar6;
  CLeaderBoard *pCVar7;
  CLeaderBoard *pCVar8;
  ushort uVar9;
  long *plVar10;
  long lVar11;
  ushort local_52;
  
  uVar1 = *(long *)(param_1 + 0x18) + 2;
  if (*(ulong *)(param_1 + 0x28) < uVar1) {
    uVar9 = 0;
  }
  else {
    local_52 = *(ushort *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar9 = local_52;
  }
  pCVar3 = *(CLeaderBoard **)(this + 0x10);
  for (pCVar7 = pCVar3; pCVar7 != (CLeaderBoard *)0x0; pCVar7 = *(CLeaderBoard **)(pCVar7 + 8)) {
    while (uVar9 < *(ushort *)(pCVar7 + 0x1c)) {
      pCVar7 = *(CLeaderBoard **)pCVar7;
      if (pCVar7 == (CLeaderBoard *)0x0) goto LAB_1003495d4;
    }
    if (uVar9 <= *(ushort *)(pCVar7 + 0x1c)) {
      if (pCVar7 != this + 0x10) {
        pCVar6 = pCVar7;
        pCVar8 = *(CLeaderBoard **)(pCVar7 + 8);
        if (*(CLeaderBoard **)(pCVar7 + 8) == (CLeaderBoard *)0x0) {
          do {
            pCVar5 = *(CLeaderBoard **)(pCVar6 + 0x10);
            bVar2 = pCVar6 != *(CLeaderBoard **)pCVar5;
            pCVar6 = pCVar5;
          } while (bVar2);
        }
        else {
          do {
            pCVar5 = pCVar8;
            pCVar8 = *(CLeaderBoard **)pCVar5;
          } while (*(CLeaderBoard **)pCVar5 != (CLeaderBoard *)0x0);
        }
        if (*(CLeaderBoard **)(this + 8) == pCVar7) {
          *(CLeaderBoard **)(this + 8) = pCVar5;
        }
        *(long *)(this + 0x18) = *(long *)(this + 0x18) + -1;
        FUN_100054440(pCVar3,pCVar7);
        operator_delete(pCVar7);
      }
      break;
    }
  }
LAB_1003495d4:
  pCVar3 = *(CLeaderBoard **)(this + 0x70);
  for (pCVar7 = pCVar3; pCVar7 != (CLeaderBoard *)0x0; pCVar7 = *(CLeaderBoard **)(pCVar7 + 8)) {
    while (uVar9 < *(ushort *)(pCVar7 + 0x20)) {
      pCVar7 = *(CLeaderBoard **)pCVar7;
      if (pCVar7 == (CLeaderBoard *)0x0) goto LAB_100349674;
    }
    if (uVar9 <= *(ushort *)(pCVar7 + 0x20)) {
      if (pCVar7 != this + 0x70) {
        pCVar6 = pCVar7;
        pCVar8 = *(CLeaderBoard **)(pCVar7 + 8);
        if (*(CLeaderBoard **)(pCVar7 + 8) == (CLeaderBoard *)0x0) {
          do {
            pCVar5 = *(CLeaderBoard **)(pCVar6 + 0x10);
            bVar2 = pCVar6 != *(CLeaderBoard **)pCVar5;
            pCVar6 = pCVar5;
          } while (bVar2);
        }
        else {
          do {
            pCVar5 = pCVar8;
            pCVar8 = *(CLeaderBoard **)pCVar5;
          } while (*(CLeaderBoard **)pCVar5 != (CLeaderBoard *)0x0);
        }
        if (*(CLeaderBoard **)(this + 0x68) == pCVar7) {
          *(CLeaderBoard **)(this + 0x68) = pCVar5;
        }
        *(long *)(this + 0x78) = *(long *)(this + 0x78) + -1;
        FUN_100054440(pCVar3,pCVar7);
        operator_delete(pCVar7);
      }
      break;
    }
  }
LAB_100349674:
  pCVar3 = *(CLeaderBoard **)(this + 0x58);
  for (pCVar7 = pCVar3; pCVar7 != (CLeaderBoard *)0x0; pCVar7 = *(CLeaderBoard **)(pCVar7 + 8)) {
    while (uVar9 < *(ushort *)(pCVar7 + 0x20)) {
      pCVar7 = *(CLeaderBoard **)pCVar7;
      if (pCVar7 == (CLeaderBoard *)0x0) goto LAB_100349714;
    }
    if (uVar9 <= *(ushort *)(pCVar7 + 0x20)) {
      if (pCVar7 != this + 0x58) {
        pCVar6 = pCVar7;
        pCVar8 = *(CLeaderBoard **)(pCVar7 + 8);
        if (*(CLeaderBoard **)(pCVar7 + 8) == (CLeaderBoard *)0x0) {
          do {
            pCVar5 = *(CLeaderBoard **)(pCVar6 + 0x10);
            bVar2 = pCVar6 != *(CLeaderBoard **)pCVar5;
            pCVar6 = pCVar5;
          } while (bVar2);
        }
        else {
          do {
            pCVar5 = pCVar8;
            pCVar8 = *(CLeaderBoard **)pCVar5;
          } while (*(CLeaderBoard **)pCVar5 != (CLeaderBoard *)0x0);
        }
        if (*(CLeaderBoard **)(this + 0x50) == pCVar7) {
          *(CLeaderBoard **)(this + 0x50) = pCVar5;
        }
        *(long *)(this + 0x60) = *(long *)(this + 0x60) + -1;
        FUN_100054440(pCVar3,pCVar7);
        operator_delete(pCVar7);
      }
      break;
    }
  }
LAB_100349714:
  pCVar3 = this + 0x40;
  pCVar7 = *(CLeaderBoard **)pCVar3;
  if (pCVar7 != (CLeaderBoard *)0x0) {
    pCVar8 = this + 0x38;
    pCVar6 = pCVar7;
    do {
      while (uVar9 < *(ushort *)(pCVar6 + 0x20)) {
        pCVar6 = *(CLeaderBoard **)pCVar6;
        if (pCVar6 == (CLeaderBoard *)0x0) goto LAB_100349878;
      }
      if (uVar9 <= *(ushort *)(pCVar6 + 0x20)) {
        if (pCVar6 != pCVar3) goto LAB_100349768;
        break;
      }
      pCVar6 = *(CLeaderBoard **)(pCVar6 + 8);
    } while (pCVar6 != (CLeaderBoard *)0x0);
  }
  goto LAB_100349878;
  while( true ) {
    if (uVar9 <= *(ushort *)(pCVar6 + 0x20)) goto LAB_10034994c;
    pCVar3 = *(CLeaderBoard **)(pCVar6 + 8);
    if (*(CLeaderBoard **)(pCVar6 + 8) == (CLeaderBoard *)0x0) break;
LAB_1003498cc:
    pCVar6 = pCVar3;
    if (uVar9 < *(ushort *)(pCVar6 + 0x20)) {
      pCVar3 = *(CLeaderBoard **)pCVar6;
      pCVar5 = pCVar6;
      if (*(CLeaderBoard **)pCVar6 == (CLeaderBoard *)0x0) goto LAB_1003498f8;
      goto LAB_1003498cc;
    }
  }
  pCVar5 = pCVar6 + 8;
LAB_1003498f8:
  pCVar3 = operator_new(0x40);
  *(ushort *)(pCVar3 + 0x20) = uVar9;
  *(undefined8 *)(pCVar3 + 0x30) = 0;
  *(undefined8 *)(pCVar3 + 0x38) = 0;
  *(undefined8 *)(pCVar3 + 0x28) = 0;
  *(undefined8 *)pCVar3 = 0;
  *(undefined8 *)(pCVar3 + 8) = 0;
  *(CLeaderBoard **)(pCVar3 + 0x10) = pCVar6;
  *(CLeaderBoard **)pCVar5 = pCVar3;
  if (**(long **)pCVar8 != 0) {
    *(long *)pCVar8 = **(long **)pCVar8;
  }
  FUN_10000b484(*(undefined8 *)(this + 0x28),pCVar3);
  *(long *)(this + 0x30) = *(long *)(this + 0x30) + 1;
  pCVar6 = pCVar3;
LAB_10034994c:
  plVar10 = *(long **)(pCVar6 + 0x28);
  do {
    pCVar6 = *(CLeaderBoard **)pCVar7;
    pCVar3 = pCVar7;
    while (pCVar5 = pCVar3, pCVar6 != (CLeaderBoard *)0x0) {
      while (pCVar4 = pCVar6, pCVar3 = pCVar4, *(ushort *)(pCVar4 + 0x20) <= uVar9) {
        if (uVar9 <= *(ushort *)(pCVar4 + 0x20)) goto LAB_1003499ec;
        pCVar6 = *(CLeaderBoard **)(pCVar4 + 8);
        if (*(CLeaderBoard **)(pCVar4 + 8) == (CLeaderBoard *)0x0) {
          pCVar5 = pCVar4 + 8;
          goto LAB_10034999c;
        }
      }
      pCVar6 = *(CLeaderBoard **)pCVar4;
    }
LAB_10034999c:
    pCVar4 = operator_new(0x40);
    *(ushort *)(pCVar4 + 0x20) = uVar9;
    *(undefined8 *)(pCVar4 + 0x30) = 0;
    *(undefined8 *)(pCVar4 + 0x38) = 0;
    *(undefined8 *)(pCVar4 + 0x28) = 0;
    *(undefined8 *)pCVar4 = 0;
    *(undefined8 *)(pCVar4 + 8) = 0;
    *(CLeaderBoard **)(pCVar4 + 0x10) = pCVar3;
    *(CLeaderBoard **)pCVar5 = pCVar4;
    if (**(long **)pCVar8 != 0) {
      *(long *)pCVar8 = **(long **)pCVar8;
    }
    FUN_10000b484(*(undefined8 *)(this + 0x28),pCVar4);
    *(long *)(this + 0x30) = *(long *)(this + 0x30) + 1;
LAB_1003499ec:
    if (plVar10 == *(long **)(pCVar4 + 0x30)) break;
    if ((long *)*plVar10 != (long *)0x0) {
      (**(code **)(*(long *)*plVar10 + 8))();
      *plVar10 = 0;
    }
    plVar10 = plVar10 + 1;
  } while( true );
  pCVar3 = *(CLeaderBoard **)pCVar7;
  while (pCVar6 = pCVar7, pCVar3 != (CLeaderBoard *)0x0) {
    while (pCVar5 = pCVar3, pCVar7 = pCVar5, *(ushort *)(pCVar5 + 0x20) <= uVar9) {
      if (uVar9 <= *(ushort *)(pCVar5 + 0x20)) goto LAB_100349aa4;
      pCVar3 = *(CLeaderBoard **)(pCVar5 + 8);
      if (*(CLeaderBoard **)(pCVar5 + 8) == (CLeaderBoard *)0x0) {
        pCVar6 = pCVar5 + 8;
        goto LAB_100349a54;
      }
    }
    pCVar3 = *(CLeaderBoard **)pCVar5;
  }
LAB_100349a54:
  pCVar5 = operator_new(0x40);
  *(ushort *)(pCVar5 + 0x20) = uVar9;
  *(undefined8 *)(pCVar5 + 0x30) = 0;
  *(undefined8 *)(pCVar5 + 0x38) = 0;
  *(undefined8 *)(pCVar5 + 0x28) = 0;
  *(undefined8 *)pCVar5 = 0;
  *(undefined8 *)(pCVar5 + 8) = 0;
  *(CLeaderBoard **)(pCVar5 + 0x10) = pCVar7;
  *(CLeaderBoard **)pCVar6 = pCVar5;
  if (**(long **)pCVar8 != 0) {
    *(long *)pCVar8 = **(long **)pCVar8;
  }
  FUN_10000b484(*(undefined8 *)(this + 0x28),pCVar5);
  *(long *)(this + 0x30) = *(long *)(this + 0x30) + 1;
LAB_100349aa4:
  *(undefined8 *)(pCVar5 + 0x30) = *(undefined8 *)(pCVar5 + 0x28);
  FUN_10034bf74(pCVar8,&local_52);
  goto LAB_100349ab8;
  while( true ) {
    if (uVar9 <= *(ushort *)(pCVar6 + 0x20)) goto LAB_1003497e8;
    pCVar7 = *(CLeaderBoard **)(pCVar6 + 8);
    if (*(CLeaderBoard **)(pCVar6 + 8) == (CLeaderBoard *)0x0) break;
LAB_100349768:
    pCVar6 = pCVar7;
    if (uVar9 < *(ushort *)(pCVar6 + 0x20)) {
      pCVar7 = *(CLeaderBoard **)pCVar6;
      pCVar5 = pCVar6;
      if (*(CLeaderBoard **)pCVar6 == (CLeaderBoard *)0x0) goto LAB_100349794;
      goto LAB_100349768;
    }
  }
  pCVar5 = pCVar6 + 8;
LAB_100349794:
  pCVar7 = operator_new(0x40);
  *(ushort *)(pCVar7 + 0x20) = uVar9;
  *(undefined8 *)(pCVar7 + 0x30) = 0;
  *(undefined8 *)(pCVar7 + 0x38) = 0;
  *(undefined8 *)(pCVar7 + 0x28) = 0;
  *(undefined8 *)pCVar7 = 0;
  *(undefined8 *)(pCVar7 + 8) = 0;
  *(CLeaderBoard **)(pCVar7 + 0x10) = pCVar6;
  *(CLeaderBoard **)pCVar5 = pCVar7;
  if (**(long **)pCVar8 != 0) {
    *(long *)pCVar8 = **(long **)pCVar8;
  }
  FUN_10000b484(*(undefined8 *)(this + 0x40),pCVar7);
  *(long *)(this + 0x48) = *(long *)(this + 0x48) + 1;
  pCVar6 = pCVar7;
LAB_1003497e8:
  for (lVar11 = *(long *)(pCVar6 + 0x30); *(long *)(pCVar6 + 0x28) != lVar11;
      lVar11 = lVar11 + -0x50) {
  }
  *(long *)(pCVar6 + 0x30) = *(long *)(pCVar6 + 0x28);
  for (pCVar7 = *(CLeaderBoard **)pCVar3; pCVar7 != (CLeaderBoard *)0x0;
      pCVar7 = *(CLeaderBoard **)pCVar7) {
    while (*(ushort *)(pCVar7 + 0x20) <= uVar9) {
      if (uVar9 <= *(ushort *)(pCVar7 + 0x20)) {
        if (pCVar7 != pCVar3) {
          FUN_10034be88(pCVar8);
        }
        goto LAB_100349878;
      }
      pCVar7 = *(CLeaderBoard **)(pCVar7 + 8);
      if (pCVar7 == (CLeaderBoard *)0x0) goto LAB_100349878;
    }
  }
LAB_100349878:
  pCVar7 = this + 0x28;
  pCVar3 = *(CLeaderBoard **)pCVar7;
  if (pCVar3 != (CLeaderBoard *)0x0) {
    pCVar8 = this + 0x20;
    pCVar6 = pCVar3;
    do {
      while (uVar9 < *(ushort *)(pCVar6 + 0x20)) {
        pCVar6 = *(CLeaderBoard **)pCVar6;
        if (pCVar6 == (CLeaderBoard *)0x0) goto LAB_100349ab8;
      }
      if (uVar9 <= *(ushort *)(pCVar6 + 0x20)) {
        if (pCVar6 != pCVar7) goto LAB_1003498cc;
        break;
      }
      pCVar6 = *(CLeaderBoard **)(pCVar6 + 8);
    } while (pCVar6 != (CLeaderBoard *)0x0);
  }
LAB_100349ab8:
  pCVar3 = *(CLeaderBoard **)(this + 0x88);
  for (pCVar7 = pCVar3; pCVar7 != (CLeaderBoard *)0x0; pCVar7 = *(CLeaderBoard **)pCVar7) {
    while (*(ushort *)(pCVar7 + 0x1c) <= local_52) {
      if (local_52 <= *(ushort *)(pCVar7 + 0x1c)) {
        if (pCVar7 != this + 0x88) {
          pCVar6 = pCVar7;
          pCVar8 = *(CLeaderBoard **)(pCVar7 + 8);
          if (*(CLeaderBoard **)(pCVar7 + 8) == (CLeaderBoard *)0x0) {
            do {
              pCVar5 = *(CLeaderBoard **)(pCVar6 + 0x10);
              bVar2 = pCVar6 != *(CLeaderBoard **)pCVar5;
              pCVar6 = pCVar5;
            } while (bVar2);
          }
          else {
            do {
              pCVar5 = pCVar8;
              pCVar8 = *(CLeaderBoard **)pCVar5;
            } while (*(CLeaderBoard **)pCVar5 != (CLeaderBoard *)0x0);
          }
          if (*(CLeaderBoard **)(this + 0x80) == pCVar7) {
            *(CLeaderBoard **)(this + 0x80) = pCVar5;
          }
          *(long *)(this + 0x90) = *(long *)(this + 0x90) + -1;
          FUN_100054440(pCVar3,pCVar7);
          operator_delete(pCVar7);
        }
        goto LAB_100349b5c;
      }
      pCVar7 = *(CLeaderBoard **)(pCVar7 + 8);
      if (pCVar7 == (CLeaderBoard *)0x0) goto LAB_100349b5c;
    }
  }
LAB_100349b5c:
  pCVar3 = *(CLeaderBoard **)(this + 0xa0);
  for (pCVar7 = pCVar3; pCVar7 != (CLeaderBoard *)0x0; pCVar7 = *(CLeaderBoard **)pCVar7) {
    while (*(ushort *)(pCVar7 + 0x1c) <= local_52) {
      if (local_52 <= *(ushort *)(pCVar7 + 0x1c)) {
        if (pCVar7 != this + 0xa0) {
          pCVar6 = pCVar7;
          pCVar8 = *(CLeaderBoard **)(pCVar7 + 8);
          if (*(CLeaderBoard **)(pCVar7 + 8) == (CLeaderBoard *)0x0) {
            do {
              pCVar5 = *(CLeaderBoard **)(pCVar6 + 0x10);
              bVar2 = pCVar6 != *(CLeaderBoard **)pCVar5;
              pCVar6 = pCVar5;
            } while (bVar2);
          }
          else {
            do {
              pCVar5 = pCVar8;
              pCVar8 = *(CLeaderBoard **)pCVar5;
            } while (*(CLeaderBoard **)pCVar5 != (CLeaderBoard *)0x0);
          }
          if (*(CLeaderBoard **)(this + 0x98) == pCVar7) {
            *(CLeaderBoard **)(this + 0x98) = pCVar5;
          }
          *(long *)(this + 0xa8) = *(long *)(this + 0xa8) + -1;
          FUN_100054440(pCVar3,pCVar7);
          operator_delete(pCVar7);
        }
        goto LAB_100349c00;
      }
      pCVar7 = *(CLeaderBoard **)(pCVar7 + 8);
      if (pCVar7 == (CLeaderBoard *)0x0) goto LAB_100349c00;
    }
  }
LAB_100349c00:
  if ((*(long *)PTR_s_instance_100f7db78 != 0) &&
     (this_00 = *(DlgEventBook **)(*(long *)PTR_s_instance_100f7db78 + 0x5c8),
     this_00 != (DlgEventBook *)0x0)) {
    DlgEventBook::OnEventListUpdate(this_00);
  }
  return;
}

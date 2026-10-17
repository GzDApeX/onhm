// refs to 0x100bf79c8:
//   from Entry Point  (no fn)
//   from 10119d22e  (no fn)
//   from 100bf4784  in URLSession:task:didCompleteWithError: @ 100bf44d0

// ==== URLSession:task:didCompleteWithError: @ 100bf44d0 ====

/* WARNING: Function: _objc_retain replaced with injection: _objc_retain_fixup */
/* WARNING: Function: _objc_release replaced with injection: _objc_release_fixup */
/* Function Stack Size: 0x28 bytes */

void ONHMIOSAuthDelegate::URLSession_task_didCompleteWithError_
               (ID param_1,SEL param_2,ID param_3,ID param_4,ID param_5)

{
  long *plVar1;
  undefined1 *puVar2;
  char cVar3;
  bool bVar4;
  int iVar5;
  long *plVar6;
  undefined8 *******pppppppuVar7;
  undefined4 uVar8;
  undefined8 uVar9;
  undefined8 *******pppppppuVar10;
  undefined1 *puVar11;
  ulong uVar13;
  undefined8 *puVar14;
  ulong uVar15;
  ulong uVar16;
  long lVar17;
  undefined8 ******ppppppuVar18;
  undefined8 ******ppppppuVar19;
  undefined8 ******ppppppuVar20;
  undefined8 ******local_78;
  ulong uStack_70;
  undefined8 local_68;
  long local_60;
  long *local_58;
  undefined1 *puVar12;
  
  if (*(long *)(param_1 + 0x10) == 0) {
    return;
  }
  plVar6 = (long *)std::__shared_weak_count::lock();
  if (plVar6 == (long *)0x0) {
    return;
  }
  lVar17 = *(long *)(param_1 + 8);
  local_60 = lVar17;
  local_58 = plVar6;
  if ((lVar17 == 0) || (param_4 != *(ID *)(lVar17 + 0x200))) goto LAB_100bf45d8;
  if (param_5 == 0) {
    if (*(long *)(lVar17 + 0x1f0) == 200) {
      puVar12 = *(undefined1 **)(lVar17 + 0x1d0);
      puVar2 = *(undefined1 **)(lVar17 + 0x1d8);
      uVar16 = (long)puVar2 - (long)puVar12;
      if (0x7ffffffffffffff6 < uVar16) {
                    /* WARNING: Subroutine does not return */
        FUN_100009bf0();
      }
      if (uVar16 < 0x17) {
        local_68 = CONCAT17((char)uVar16,(undefined7)local_68);
        pppppppuVar7 = &local_78;
      }
      else {
        uVar15 = (uVar16 & 0x7ffffffffffffff8) + 8;
        uVar13 = 0x19;
        if (uVar15 != 0x18) {
          uVar13 = uVar15;
        }
        pppppppuVar7 = operator_new(uVar13);
        local_68 = uVar13 | 0x8000000000000000;
        local_78 = pppppppuVar7;
        uStack_70 = uVar16;
      }
      pppppppuVar10 = pppppppuVar7;
      if (puVar12 != puVar2) {
        if ((0x1f < uVar16) && (0x1f < (ulong)((long)pppppppuVar7 - (long)puVar12))) {
          uVar13 = uVar16 & 0x7fffffffffffffe0;
          pppppppuVar10 = (undefined8 *******)((long)pppppppuVar7 + uVar13);
          puVar14 = (undefined8 *)(puVar12 + 0x10);
          pppppppuVar7 = pppppppuVar7 + 2;
          uVar15 = uVar13;
          do {
            ppppppuVar18 = (undefined8 ******)puVar14[-2];
            ppppppuVar20 = (undefined8 ******)puVar14[1];
            ppppppuVar19 = (undefined8 ******)*puVar14;
            pppppppuVar7[-1] = (undefined8 ******)puVar14[-1];
            pppppppuVar7[-2] = ppppppuVar18;
            pppppppuVar7[1] = ppppppuVar20;
            *pppppppuVar7 = ppppppuVar19;
            puVar14 = puVar14 + 4;
            pppppppuVar7 = pppppppuVar7 + 4;
            uVar15 = uVar15 - 0x20;
          } while (uVar15 != 0);
          pppppppuVar7 = pppppppuVar10;
          puVar12 = puVar12 + uVar13;
          if (uVar16 == uVar13) goto LAB_100bf46dc;
        }
        do {
          puVar11 = puVar12 + 1;
          *(undefined1 *)pppppppuVar7 = *puVar12;
          pppppppuVar10 = (undefined8 *******)((long)pppppppuVar7 + 1);
          pppppppuVar7 = (undefined8 *******)((long)pppppppuVar7 + 1);
          puVar12 = puVar11;
        } while (puVar11 != puVar2);
      }
LAB_100bf46dc:
      *(undefined1 *)pppppppuVar10 = 0;
      lVar17 = local_60;
      if (*(char *)(local_60 + 0x1e8) == '\x01') {
        uVar16 = onhm_ios_auth::ParsePolicyResponse((string *)&local_78,(map *)(local_60 + 0x158));
        if ((uVar16 & 1) == 0) {
          uVar8 = 2;
          goto LAB_100bf47b8;
        }
        iVar5 = FUN_10007faf4(lVar17 + 0x158,lVar17,0x30e0a,1);
        if (iVar5 == 2) {
          std::mutex::lock();
          if ((DAT_101029d00 == lVar17) &&
             (uVar16 = FUN_100bf4c04(&DAT_101029c70,lVar17 + 0x68,lVar17), (uVar16 & 1) != 0)) {
            DAT_101029cf0 = 0;
            if ((DAT_101029cf1 & 1) == 0) {
              DAT_101029cf2 = 0;
              std::mutex::unlock();
              uVar9 = 0;
              *(undefined1 *)(lVar17 + 0x78) = 1;
              if (*(int *)(lVar17 + 0x68) != 1) {
                FUN_100bf4c54(&local_60,0);
                goto LAB_100bf47c0;
              }
            }
            else {
              std::mutex::unlock();
              uVar9 = 3;
            }
            FUN_100bf48b8(&local_60,uVar9);
          }
          else {
            std::mutex::unlock();
          }
        }
        else {
          uVar8 = 2;
          if (iVar5 != 0) {
            uVar8 = 3;
          }
          FUN_100bf48b8(&local_60,uVar8);
        }
      }
      else {
        iVar5 = onhm_ios_auth::ParseAuthResponse((string *)&local_78,(Result *)(local_60 + 0x68));
        if (iVar5 == 0) {
          uVar8 = 8;
        }
        else {
          uVar8 = 5;
          if ((*(char *)(lVar17 + 0x79) == '\x01') && (uVar8 = 5, *(char *)(lVar17 + 0xc0) == '\0'))
          {
            uVar8 = 0;
          }
        }
LAB_100bf47b8:
        FUN_100bf48b8(&local_60,uVar8);
      }
LAB_100bf47c0:
      if ((long)local_68 < 0) {
        operator_delete(local_78);
      }
      plVar6 = local_58;
      if (local_58 == (long *)0x0) {
        return;
      }
      goto LAB_100bf45d8;
    }
  }
  else {
    objc_stub::code(param_5);
  }
  _NSLog(&cf_ONHMnativeauthtransportpolicy__dHTTP__lderror__ld);
  uVar8 = 4;
  if (*(char *)(lVar17 + 0x1e8) != '\0') {
    uVar8 = 1;
  }
  FUN_100bf48b8(&local_60,uVar8);
LAB_100bf45d8:
  plVar1 = plVar6 + 1;
  do {
    lVar17 = *plVar1;
    cVar3 = '\x01';
    bVar4 = (bool)ExclusiveMonitorPass(plVar1,0x10);
    if (bVar4) {
      *plVar1 = lVar17 + -1;
      cVar3 = ExclusiveMonitorsStatus();
    }
  } while (cVar3 != '\0');
  if (lVar17 == 0) {
    (**(code **)(*plVar6 + 0x10))(plVar6);
    std::__shared_weak_count::__release_weak();
  }
  return;
}




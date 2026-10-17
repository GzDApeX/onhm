// ==== FUN_100bf585c @ 100bf585c ====

ID FUN_100bf585c(undefined8 param_1,undefined8 *param_2,int param_3)

{
  long *plVar1;
  char cVar2;
  bool bVar3;
  int *piVar4;
  int iVar5;
  ID IVar6;
  ulong uVar7;
  void *pvVar8;
  long *plVar9;
  long lVar10;
  long lVar11;
  undefined8 *puVar12;
  undefined8 uVar13;
  undefined8 uVar14;
  undefined8 uVar15;
  undefined8 *local_48;
  
  IVar6 = NSThread::isMainThread((ID)PTR__OBJC_CLASS___NSThread_100f82f58);
  if ((int)IVar6 != 0) {
    std::mutex::lock();
    if ((DAT_101029d00 == 0) ||
       (uVar7 = FUN_100bf5d74(DAT_101029d00,param_1), piVar4 = DAT_101029d10, (uVar7 & 1) != 0)) {
      if (((DAT_101029d10 == (int *)0x0) ||
          (((*DAT_101029d10 != param_3 || ((DAT_101029c80 & 1) == 0)) ||
           (*DAT_101029d10 != DAT_101029c70)))) ||
         (((DAT_101029d10[1] != DAT_101029c74 || (*(long *)(DAT_101029d10 + 2) != DAT_101029c78)) ||
          (iVar5 = FUN_100bf5d74(param_1,&DAT_101029c88), piVar4 = DAT_101029d10, iVar5 == 0)))) {
        std::mutex::unlock();
        return 0;
      }
      iVar5 = DAT_101029d10[8];
      uVar15 = *(undefined8 *)DAT_101029d10;
      uVar14 = *(undefined8 *)(DAT_101029d10 + 6);
      uVar13 = *(undefined8 *)(DAT_101029d10 + 4);
      param_2[1] = *(undefined8 *)(DAT_101029d10 + 2);
      *param_2 = uVar15;
      param_2[3] = uVar14;
      param_2[2] = uVar13;
      *(int *)(param_2 + 4) = iVar5;
      if (*(char *)((long)param_2 + 0x3f) < '\0') {
        operator_delete((void *)param_2[5]);
        param_2[5] = 0;
        param_2[6] = 0;
        param_2[7] = 0;
      }
      uVar14 = *(undefined8 *)(piVar4 + 0xc);
      uVar13 = *(undefined8 *)(piVar4 + 10);
      param_2[7] = *(undefined8 *)(piVar4 + 0xe);
      param_2[6] = uVar14;
      param_2[5] = uVar13;
      *(undefined1 *)((long)piVar4 + 0x3f) = 0;
      *(undefined1 *)(piVar4 + 10) = 0;
      if (*(char *)((long)param_2 + 0x57) < '\0') {
        operator_delete((void *)param_2[8]);
        param_2[8] = 0;
        param_2[9] = 0;
        param_2[10] = 0;
      }
      uVar14 = *(undefined8 *)(piVar4 + 0x12);
      uVar13 = *(undefined8 *)(piVar4 + 0x10);
      param_2[10] = *(undefined8 *)(piVar4 + 0x14);
      param_2[9] = uVar14;
      param_2[8] = uVar13;
      *(undefined1 *)((long)piVar4 + 0x57) = 0;
      *(undefined1 *)(piVar4 + 0x10) = 0;
      FUN_100bf61e8(param_2 + 0xb,piVar4 + 0x16);
      puVar12 = param_2 + 0x1f;
      local_48 = puVar12;
      FUN_1000807f0(&local_48,*puVar12);
      plVar9 = (long *)(piVar4 + 0x3e);
      lVar10 = *plVar9;
      param_2[0x1e] = *(undefined8 *)(piVar4 + 0x3c);
      param_2[0x1f] = lVar10;
      lVar11 = *(long *)(piVar4 + 0x40);
      param_2[0x20] = lVar11;
      if (lVar11 == 0) {
        param_2[0x1e] = puVar12;
      }
      else {
        *(undefined8 **)(lVar10 + 0x10) = puVar12;
        *(long **)(piVar4 + 0x3c) = plVar9;
        *plVar9 = 0;
        piVar4[0x40] = 0;
        piVar4[0x41] = 0;
      }
      piVar4 = DAT_101029d10;
      DAT_101029d10 = (int *)0x0;
      if (piVar4 != (int *)0x0) {
        pvVar8 = (void *)FUN_10025aab0();
        operator_delete(pvVar8);
      }
      lVar10 = 1;
      if (1 < DAT_101029c78 + 1U) {
        lVar10 = DAT_101029c78 + 1;
      }
      DAT_101029c80 = 0;
      DAT_101029c78 = lVar10;
    }
    else {
      lVar10 = 1;
      if (1 < DAT_101029c78 + 1U) {
        lVar10 = DAT_101029c78 + 1;
      }
      DAT_101029c80 = 0;
      DAT_101029d10 = (int *)0x0;
      DAT_101029c78 = lVar10;
      if (piVar4 != (int *)0x0) {
        pvVar8 = (void *)FUN_10025aab0();
        operator_delete(pvVar8);
      }
    }
    plVar9 = DAT_101029d08;
    lVar10 = DAT_101029d00;
    DAT_101029d00 = 0;
    DAT_101029d08 = (long *)0x0;
    std::mutex::unlock();
    if (lVar10 == 0) {
      IVar6 = 1;
    }
    else {
      objc_stub::invalidateAndCancel(*(ID *)(lVar10 + 0x1f8));
      IVar6 = FUN_100bf5d74(lVar10,param_1);
    }
    if (plVar9 != (long *)0x0) {
      plVar1 = plVar9 + 1;
      do {
        lVar11 = *plVar1;
        cVar2 = '\x01';
        bVar3 = (bool)ExclusiveMonitorPass(plVar1,0x10);
        if (bVar3) {
          *plVar1 = lVar11 + -1;
          cVar2 = ExclusiveMonitorsStatus();
        }
      } while (cVar2 != '\0');
      if (lVar11 == 0) {
        (**(code **)(*plVar9 + 0x10))(lVar10,plVar9);
        std::__shared_weak_count::__release_weak();
      }
    }
  }
  return IVar6;
}




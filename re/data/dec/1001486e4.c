// ==== Remove @ 1001486e4 ====

/* Team::Remove(unsigned long long, bool) */

void __thiscall Team::Remove(Team *this,ulonglong param_1,bool param_2)

{
  ulonglong *puVar1;
  void *pvVar2;
  void *pvVar3;
  ulonglong *puVar4;
  ulonglong *puVar5;
  undefined *puVar6;
  int iVar7;
  char *pcVar8;
  undefined8 uVar9;
  ulonglong *puVar10;
  uint uVar11;
  ulong uVar12;
  ulong uVar13;
  Team *pTVar14;
  Team *pTVar15;
  char acStack_157 [255];
  long local_58;
  
  puVar6 = PTR_s_instance_100f7db78;
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  pTVar14 = this + 0x38;
  pTVar15 = *(Team **)pTVar14;
  if (pTVar15 != (Team *)0x0) {
    do {
      while (*(ulong *)(pTVar15 + 0x20) <= param_1) {
        if (param_1 <= *(ulong *)(pTVar15 + 0x20)) {
          if (pTVar15 != pTVar14) {
            if (param_2) {
              iVar7 = 0x4da;
            }
            else {
              iVar7 = 0x4db;
            }
            pcVar8 = (char *)CStringManager::GetString(iVar7);
            _snprintf(acStack_157,0xff,pcVar8);
            if (*(long *)puVar6 != 0) {
              IGM::ReceiveMsg(*(long *)puVar6,9,0,"",0,"",acStack_157,0,0xffffffff);
            }
          }
          goto LAB_1001487cc;
        }
        pTVar15 = *(Team **)(pTVar15 + 8);
        if (pTVar15 == (Team *)0x0) goto LAB_1001487cc;
      }
      pTVar15 = *(Team **)pTVar15;
    } while (pTVar15 != (Team *)0x0);
LAB_1001487cc:
    for (pTVar15 = *(Team **)(this + 0x38); pTVar15 != (Team *)0x0; pTVar15 = *(Team **)pTVar15) {
      while (*(ulong *)(pTVar15 + 0x20) <= param_1) {
        if (param_1 <= *(ulong *)(pTVar15 + 0x20)) {
          if (pTVar15 == pTVar14) goto LAB_100148838;
          FUN_100148d98(this + 0x30);
          puVar4 = *(ulonglong **)(this + 0x48);
          puVar5 = *(ulonglong **)(this + 0x50);
          if (puVar4 == puVar5) goto LAB_100148930;
          uVar12 = (long)puVar5 + (-8 - (long)puVar4);
          uVar11 = (uint)uVar12;
          puVar10 = puVar4;
          if ((~uVar11 & 0x18) == 0) goto LAB_100148898;
          uVar13 = (ulong)((uVar11 >> 3) + 1) & 3;
          goto LAB_100148880;
        }
        pTVar15 = *(Team **)(pTVar15 + 8);
        if (pTVar15 == (Team *)0x0) goto LAB_100148838;
      }
    }
  }
LAB_100148838:
  uVar9 = 0;
  goto LAB_10014883c;
  while( true ) {
    puVar10 = puVar10 + 1;
    uVar13 = uVar13 - 1;
    if (uVar13 == 0) break;
LAB_100148880:
    if (*puVar10 == param_1) goto LAB_1001488fc;
  }
LAB_100148898:
  if (0x17 < uVar12) {
    puVar10 = puVar10 + 2;
    while( true ) {
      if (puVar10[-2] == param_1) {
        puVar10 = puVar10 + -2;
        goto LAB_1001488fc;
      }
      if (puVar10[-1] == param_1) break;
      if (*puVar10 == param_1) goto LAB_1001488fc;
      if (puVar10[1] == param_1) {
        puVar10 = puVar10 + 1;
        goto LAB_1001488fc;
      }
      puVar1 = puVar10 + 2;
      puVar10 = puVar10 + 4;
      if (puVar1 == puVar5) goto LAB_100148930;
    }
    puVar10 = puVar10 + -1;
LAB_1001488fc:
    if ((uint)((ulong)((long)puVar10 - (long)puVar4) >> 3) < *(uint *)(this + 0x60)) {
      *(uint *)(this + 0x60) = *(uint *)(this + 0x60) - 1;
    }
    pvVar3 = (void *)((long)puVar4 + ((long)puVar10 - (long)puVar4));
    pvVar2 = (void *)((long)pvVar3 + 8);
    _memmove(pvVar3,pvVar2,(long)puVar5 - (long)pvVar2);
    *(ulonglong **)(this + 0x50) = puVar5 + -1;
  }
LAB_100148930:
  *(int *)this = (int)*(undefined8 *)(this + 0x40);
  uVar9 = 1;
LAB_10014883c:
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_58) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail(uVar9);
  }
  return;
}

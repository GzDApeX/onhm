// ==== LoadTeamByPacket @ 100147528 ====

/* Team::LoadTeamByPacket(INetPacket&) */

void __thiscall Team::LoadTeamByPacket(Team *this,INetPacket *param_1)

{
  Team *pTVar1;
  void *pvVar2;
  Team *pTVar3;
  undefined4 uVar4;
  long lVar5;
  Team *pTVar6;
  undefined8 *puVar7;
  uint uVar8;
  ulong uVar9;
  long lVar10;
  ulong uVar11;
  Team *pTVar12;
  Team *pTVar13;
  Team *pTVar14;
  Team *pTVar15;
  Team *local_100;
  void *local_f8;
  undefined8 uStack_f0;
  long local_e8;
  void *pvStack_e0;
  undefined8 local_d8;
  long lStack_d0;
  undefined8 local_c8;
  undefined8 uStack_c0;
  undefined8 local_b8;
  undefined8 uStack_b0;
  undefined8 local_a8;
  undefined4 uStack_a0;
  undefined4 uStack_9c;
  undefined4 uStack_98;
  undefined8 uStack_94;
  undefined8 **local_88;
  undefined1 *puStack_80;
  Team *local_78;
  undefined8 *local_70 [2];
  
  lVar5 = *(long *)(param_1 + 0x18);
  uVar9 = *(ulong *)(param_1 + 0x28);
  if (lVar5 + 8U <= uVar9) {
    *(undefined8 *)(this + 8) = *(undefined8 *)(*(long *)(param_1 + 0x10) + lVar5);
    lVar5 = *(long *)(param_1 + 0x18) + 8;
    *(long *)(param_1 + 0x18) = lVar5;
    uVar9 = *(ulong *)(param_1 + 0x28);
  }
  uVar11 = lVar5 + 4;
  if (uVar11 <= uVar9) {
    *(undefined4 *)(this + 0x10) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar5);
    lVar10 = *(long *)(param_1 + 0x18);
    lVar5 = lVar10 + 4;
    *(long *)(param_1 + 0x18) = lVar5;
    uVar9 = *(ulong *)(param_1 + 0x28);
    uVar11 = lVar10 + 8;
  }
  if (uVar11 <= uVar9) {
    *(undefined4 *)(this + 0x14) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar5);
    lVar5 = *(long *)(param_1 + 0x18) + 4;
    *(long *)(param_1 + 0x18) = lVar5;
    uVar9 = *(ulong *)(param_1 + 0x28);
  }
  if (uVar9 < lVar5 + 2U) {
    uVar8 = 0;
    if (-1 < (char)this[0x2f]) goto LAB_1001475e8;
LAB_100147608:
    **(undefined1 **)(this + 0x18) = 0;
    *(undefined8 *)(this + 0x20) = 0;
  }
  else {
    uVar8 = (uint)*(ushort *)(*(long *)(param_1 + 0x10) + lVar5);
    *(ulong *)(param_1 + 0x18) = lVar5 + 2U;
    if ((char)this[0x2f] < '\0') goto LAB_100147608;
LAB_1001475e8:
    this[0x18] = (Team)0x0;
    this[0x2f] = (Team)0x0;
  }
  lVar5 = *(long *)(param_1 + 0x18);
  uVar9 = *(ulong *)(param_1 + 0x28);
  if ((uVar8 != 0) && (uVar11 = (ulong)uVar8, uVar11 <= uVar9 - lVar5)) {
    if ((char)this[0x2f] < '\0') {
      **(undefined1 **)(this + 0x18) = 0;
      *(undefined8 *)(this + 0x20) = 0;
    }
    else {
      this[0x18] = (Team)0x0;
      this[0x2f] = (Team)0x0;
    }
    pvVar2 = operator_new__(uVar11);
    uVar9 = *(long *)(param_1 + 0x18) + uVar11;
    if (uVar9 <= *(ulong *)(param_1 + 0x28)) {
      _memcpy(pvVar2,(void *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),uVar11);
      *(ulong *)(param_1 + 0x18) = uVar9;
    }
    std::string::append((char *)(this + 0x18),(ulong)pvVar2);
    operator_delete__(pvVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    uVar9 = *(ulong *)(param_1 + 0x28);
  }
  if (lVar5 + 4U <= uVar9) {
    *(undefined4 *)this = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar5);
    *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 4;
  }
  pTVar14 = this + 0x38;
  local_100 = pTVar14;
  FUN_100148d18(&local_100,*(undefined8 *)pTVar14);
  pTVar13 = this + 0x48;
  *(undefined8 *)(this + 0x38) = 0;
  *(undefined8 *)(this + 0x40) = 0;
  *(Team **)(this + 0x30) = pTVar14;
  *(undefined8 *)(this + 0x50) = *(undefined8 *)pTVar13;
  if ((*(long *)(*(long *)PTR_s_instance_100f7dbe0 + 0x88) == 0) ||
     (*(long *)(*(long *)PTR_s_instance_100f7dbe0 + 0x88) != *(long *)(this + 8))) {
    *(int *)(this + 0x60) = *(int *)this;
    uVar4 = 0;
    if (*(int *)this == 0) goto LAB_1001478d8;
  }
  else {
    *(undefined4 *)(this + 0x60) = 0;
    if (*(int *)this == 0) {
      uVar4 = 0;
      goto LAB_1001478d8;
    }
  }
  uVar8 = 0;
  do {
    local_a8 = 0;
    uStack_a0 = 0;
    uStack_f0 = 0;
    local_f8 = (void *)0x0;
    pvStack_e0 = (void *)0x0;
    local_e8 = 0;
    lStack_d0 = 0;
    local_d8 = 0;
    FUN_100147914(&local_100,param_1);
    pTVar1 = local_100;
    pTVar6 = *(Team **)pTVar14;
    pTVar12 = pTVar14;
    while (pTVar15 = pTVar12, pTVar6 != (Team *)0x0) {
      while (pTVar3 = pTVar6, *(Team **)(pTVar3 + 0x20) <= local_100) {
        if (local_100 <= *(Team **)(pTVar3 + 0x20)) goto LAB_100147834;
        pTVar6 = *(Team **)(pTVar3 + 8);
        if (*(Team **)(pTVar3 + 8) == (Team *)0x0) {
          pTVar12 = pTVar3 + 8;
          pTVar15 = pTVar3;
          goto LAB_1001477c0;
        }
      }
      pTVar12 = pTVar3;
      pTVar6 = *(Team **)pTVar3;
    }
LAB_1001477c0:
    pTVar3 = operator_new(0xa0);
    *(Team **)(pTVar3 + 0x20) = pTVar1;
    *(undefined8 *)(pTVar3 + 0x30) = 0;
    *(undefined8 *)(pTVar3 + 0x28) = 0;
    *(undefined8 *)(pTVar3 + 0x40) = 0;
    *(undefined8 *)(pTVar3 + 0x38) = 0;
    *(undefined8 *)(pTVar3 + 0x50) = 0;
    *(undefined8 *)(pTVar3 + 0x48) = 0;
    *(undefined8 *)(pTVar3 + 0x60) = 0;
    *(undefined8 *)(pTVar3 + 0x58) = 0;
    *(undefined8 *)(pTVar3 + 0x70) = 0;
    *(undefined8 *)(pTVar3 + 0x68) = 0;
    *(undefined8 *)(pTVar3 + 0x80) = 0;
    *(undefined8 *)(pTVar3 + 0x78) = 0;
    *(undefined8 *)(pTVar3 + 0x90) = 0;
    *(undefined8 *)(pTVar3 + 0x88) = 0;
    *(undefined8 *)(pTVar3 + 0x98) = 0;
    *(undefined8 *)pTVar3 = 0;
    *(undefined8 *)(pTVar3 + 8) = 0;
    *(Team **)(pTVar3 + 0x10) = pTVar15;
    *(Team **)pTVar12 = pTVar3;
    if (**(long **)(this + 0x30) != 0) {
      *(long *)(this + 0x30) = **(long **)(this + 0x30);
    }
    FUN_10000b484(*(undefined8 *)(this + 0x38),pTVar3);
    *(long *)(this + 0x40) = *(long *)(this + 0x40) + 1;
LAB_100147834:
    *(Team **)(pTVar3 + 0x28) = local_100;
    std::string::operator=((string *)(pTVar3 + 0x30),(string *)&local_f8);
    std::string::operator=((string *)(pTVar3 + 0x48),(string *)&pvStack_e0);
    *(undefined8 *)(pTVar3 + 0x68) = uStack_c0;
    *(undefined8 *)(pTVar3 + 0x60) = local_c8;
    *(undefined8 *)(pTVar3 + 0x78) = uStack_b0;
    *(undefined8 *)(pTVar3 + 0x70) = local_b8;
    *(ulong *)(pTVar3 + 0x88) = CONCAT44(uStack_9c,uStack_a0);
    *(undefined8 *)(pTVar3 + 0x80) = local_a8;
    *(undefined8 *)(pTVar3 + 0x94) = uStack_94;
    *(ulong *)(pTVar3 + 0x8c) = CONCAT44(uStack_98,uStack_9c);
    local_70[0] = *(undefined8 **)(this + 0x50);
    local_88 = local_70;
    local_78 = pTVar13;
    if (local_70[0] < *(undefined8 **)(this + 0x58)) {
      *local_70[0] = local_100;
      puVar7 = local_70[0] + 1;
      puStack_80 = (undefined1 *)&local_100;
    }
    else {
      puStack_80 = (undefined1 *)&local_100;
      FUN_100015a00(&local_88);
      puVar7 = local_70[0];
    }
    *(undefined8 **)(this + 0x50) = puVar7;
    if (lStack_d0 < 0) {
      operator_delete(pvStack_e0);
    }
    if (local_e8 < 0) {
      operator_delete(local_f8);
    }
    uVar8 = uVar8 + 1;
  } while (uVar8 < *(uint *)this);
  uVar4 = *(undefined4 *)(this + 0x40);
LAB_1001478d8:
  *(undefined4 *)this = uVar4;
  return;
}

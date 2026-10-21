// ==== HandleCheckVIPQuests @ 1000448e0 ====

/* CGameSession::HandleCheckVIPQuests(INetPacket&) */

CGameSession * __thiscall CGameSession::HandleCheckVIPQuests(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  uint uVar2;
  byte bVar3;
  undefined *puVar4;
  long *plVar5;
  ulong uVar6;
  ulong uVar7;
  ulong uVar8;
  ulong uVar9;
  STOREM *pSVar10;
  undefined8 local_78;
  undefined8 uStack_70;
  undefined4 local_68;
  ulong **local_60;
  undefined8 *puStack_58;
  undefined8 *local_50;
  ulong *local_48;
  
  uVar8 = *(ulong *)(param_1 + 0x18) + 8;
  uVar6 = *(ulong *)(param_1 + 0x28);
  uVar9 = *(ulong *)(param_1 + 0x18);
  if (uVar8 <= uVar6) {
    *(ulong *)(param_1 + 0x18) = uVar8;
    uVar9 = uVar8;
  }
  uVar8 = uVar9 + 4;
  if (uVar6 < uVar8) {
    DAT_100fd7430 = DlgVIPActiveness::s_VIPQuests;
    uVar8 = uVar9;
  }
  else {
    uVar2 = *(uint *)(*(long *)(param_1 + 0x10) + uVar9);
    uVar9 = (ulong)uVar2;
    *(ulong *)(param_1 + 0x18) = uVar8;
    DAT_100fd7430 = DlgVIPActiveness::s_VIPQuests;
    if (uVar2 != 0) {
      local_48 = DlgVIPActiveness::s_VIPQuests;
      do {
        local_78 = 0;
        uStack_70 = 0;
        local_68 = 0;
        uVar6 = *(ulong *)(param_1 + 0x18);
        uVar8 = uVar6 + 4;
        uVar7 = *(ulong *)(param_1 + 0x28);
        DAT_100fd7430 = local_48;
        if (uVar8 <= uVar7) {
          local_78 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar6);
          *(ulong *)(param_1 + 0x18) = uVar8;
          uVar1 = uVar6 + 8;
          uVar6 = uVar8;
          uVar8 = uVar1;
        }
        uVar1 = uVar8;
        if (uVar8 <= uVar7) {
          uStack_70 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar6);
          *(ulong *)(param_1 + 0x18) = uVar8;
          uVar1 = uVar8 + 4;
          uVar6 = uVar8;
        }
        uVar8 = uVar1;
        if (uVar1 <= uVar7) {
          local_78 = CONCAT44(*(undefined4 *)(*(long *)(param_1 + 0x10) + uVar6),
                              (undefined4)local_78);
          *(ulong *)(param_1 + 0x18) = uVar1;
          uVar8 = uVar1 + 4;
          uVar6 = uVar1;
        }
        if (uVar8 <= uVar7) {
          uStack_70 = CONCAT44(*(undefined4 *)(*(long *)(param_1 + 0x10) + uVar6),
                               (undefined4)uStack_70);
          *(ulong *)(param_1 + 0x18) = uVar8;
          uVar6 = uVar8;
          uVar8 = uVar8 + 4;
        }
        if (uVar8 <= uVar7) {
          local_68 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar6);
          *(ulong *)(param_1 + 0x18) = uVar8;
        }
        local_50 = &DlgVIPActiveness::s_VIPQuests;
        local_60 = &local_48;
        puStack_58 = &local_78;
        if (local_48 < DAT_100fd7438) {
          *(undefined4 *)(local_48 + 2) = local_68;
          local_48[1] = uStack_70;
          *local_48 = local_78;
          local_48 = (ulong *)((long)local_48 + 0x14);
        }
        else {
          this = (CGameSession *)FUN_1000496c0(&local_60);
        }
        DAT_100fd7430 = local_48;
        uVar9 = uVar9 - 1;
      } while (uVar9 != 0);
      uVar6 = *(ulong *)(param_1 + 0x28);
      uVar8 = *(ulong *)(param_1 + 0x18);
    }
  }
  if ((uVar6 == uVar8 || uVar6 < uVar8 + 1) ||
     (bVar3 = *(byte *)(*(long *)(param_1 + 0x10) + uVar8), *(ulong *)(param_1 + 0x18) = uVar8 + 1,
     (bVar3 & 1) != 0)) {
    puVar4 = PTR_s_instance_100f7dba0;
    pSVar10 = *(STOREM **)PTR_s_instance_100f7dba0;
    if (pSVar10 == (STOREM *)0x0) {
      pSVar10 = operator_new(0x6f8);
      STOREM::STOREM(pSVar10);
      (**(code **)(*(long *)pSVar10 + 0x10))(pSVar10,0);
      pSVar10 = *(STOREM **)puVar4;
      if (pSVar10 == (STOREM *)0x0) {
        pSVar10 = operator_new(0x6f8);
        STOREM::STOREM(pSVar10);
        (**(code **)(*(long *)pSVar10 + 0x10))(pSVar10,0);
      }
    }
    plVar5 = *(long **)(pSVar10 + 0x290);
    this = (CGameSession *)0x0;
    if (plVar5 != (long *)0x0) {
      this = (CGameSession *)(**(code **)(*plVar5 + 0x88))(plVar5,1,1);
    }
  }
  return this;
}

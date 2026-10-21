// ==== HandleResponse @ 1001bef5c ====

/* EventArena::HandleResponse(INetPacket&) */

void __thiscall EventArena::HandleResponse(EventArena *this,INetPacket *param_1)

{
  long *plVar1;
  undefined8 uVar2;
  long lVar3;
  undefined4 *puVar4;
  int iVar5;
  ulong uVar6;
  long lVar7;
  ulong uVar8;
  EventArena *pEVar9;
  long *plVar10;
  uint uVar11;
  undefined4 local_64;
  undefined4 **local_60;
  undefined4 *puStack_58;
  EventArena *local_50;
  undefined4 *local_48;
  
  lVar3 = *(long *)(param_1 + 0x18);
  uVar8 = lVar3 + 4;
  uVar6 = *(ulong *)(param_1 + 0x28);
  if (uVar8 <= uVar6) {
    *(undefined4 *)(this + 0x20) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar3);
    lVar7 = *(long *)(param_1 + 0x18);
    lVar3 = lVar7 + 4;
    *(long *)(param_1 + 0x18) = lVar3;
    uVar6 = *(ulong *)(param_1 + 0x28);
    uVar8 = lVar7 + 8;
  }
  if (uVar6 < uVar8) {
    iVar5 = *(int *)(this + 0x40);
  }
  else {
    iVar5 = *(int *)(*(long *)(param_1 + 0x10) + lVar3);
    *(int *)(this + 0x40) = iVar5;
    *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 4;
  }
  pEVar9 = this + 0x28;
  *(undefined4 **)(this + 0x30) = *(undefined4 **)pEVar9;
  if (iVar5 != 0) {
    uVar11 = 0;
    puVar4 = *(undefined4 **)pEVar9;
    do {
      local_64 = 0;
      uVar8 = *(long *)(param_1 + 0x18) + 4;
      if (uVar8 <= *(ulong *)(param_1 + 0x28)) {
        local_64 = *(undefined4 *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
        *(ulong *)(param_1 + 0x18) = uVar8;
      }
      local_60 = &local_48;
      puStack_58 = &local_64;
      local_50 = pEVar9;
      local_48 = puVar4;
      if (puVar4 < *(undefined4 **)(this + 0x38)) {
        *puVar4 = local_64;
        puVar4 = puVar4 + 1;
      }
      else {
        FUN_10001aedc(&local_60);
        puVar4 = local_48;
      }
      *(undefined4 **)(this + 0x30) = puVar4;
      uVar11 = uVar11 + 1;
    } while (uVar11 < *(uint *)(this + 0x40));
  }
  plVar10 = *(long **)(this + 8);
  if (plVar10 != *(long **)(this + 0x10)) {
    do {
      plVar1 = (long *)*plVar10;
      if (plVar1 != (long *)0x0) {
        (**(code **)(*plVar1 + 0x10))(plVar1,0);
        if ((long *)*plVar10 != (long *)0x0) {
          (**(code **)(*(long *)*plVar10 + 8))();
        }
      }
      plVar10 = plVar10 + 1;
    } while (plVar10 != *(long **)(this + 0x10));
    plVar10 = *(long **)(this + 8);
  }
  *(long **)(this + 0x10) = plVar10;
  uVar2 = gameswf::tu_timer::get_systime();
  *(undefined8 *)(this + 0x48) = uVar2;
  return;
}

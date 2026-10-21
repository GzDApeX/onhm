// ==== ReceiveMountPacket @ 10015156c ====

/* Unit::ReceiveMountPacket(INetPacket&) */

void __thiscall Unit::ReceiveMountPacket(Unit *this,INetPacket *param_1)

{
  undefined8 *puVar1;
  CTableCache *pCVar2;
  long lVar3;
  ulong uVar4;
  ulong uVar5;
  long lVar6;
  MountPrototype *this_00;
  
  puVar1 = *(undefined8 **)(this + 0xb0);
  if (puVar1 == (undefined8 *)0x0) {
    puVar1 = operator_new(0x14);
    *puVar1 = 0;
    puVar1[1] = 0;
    *(undefined4 *)(puVar1 + 2) = 0;
    *(undefined8 **)(this + 0xb0) = puVar1;
  }
  lVar3 = *(long *)(param_1 + 0x18);
  uVar5 = lVar3 + 4;
  uVar4 = *(ulong *)(param_1 + 0x28);
  if (uVar4 < uVar5) {
    if (uVar4 < uVar5) goto LAB_1001515b8;
LAB_100151604:
    *(undefined4 *)((long)puVar1 + 4) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar3);
    lVar6 = *(long *)(param_1 + 0x18);
    lVar3 = lVar6 + 4;
    *(long *)(param_1 + 0x18) = lVar3;
    uVar4 = *(ulong *)(param_1 + 0x28);
    uVar5 = lVar6 + 8;
    if (uVar5 <= uVar4) goto LAB_10015162c;
LAB_1001515c0:
    if (uVar4 < uVar5) goto LAB_1001515c8;
LAB_100151654:
    *(undefined4 *)(puVar1 + 2) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar3);
    lVar6 = *(long *)(param_1 + 0x18);
    lVar3 = lVar6 + 4;
    *(long *)(param_1 + 0x18) = lVar3;
    if (lVar6 + 8U <= *(ulong *)(param_1 + 0x28)) goto LAB_10015167c;
  }
  else {
    *(undefined4 *)puVar1 = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar3);
    lVar6 = *(long *)(param_1 + 0x18);
    lVar3 = lVar6 + 4;
    *(long *)(param_1 + 0x18) = lVar3;
    uVar4 = *(ulong *)(param_1 + 0x28);
    uVar5 = lVar6 + 8;
    if (uVar5 <= uVar4) goto LAB_100151604;
LAB_1001515b8:
    if (uVar4 < uVar5) goto LAB_1001515c0;
LAB_10015162c:
    *(undefined4 *)(puVar1 + 1) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar3);
    lVar6 = *(long *)(param_1 + 0x18);
    lVar3 = lVar6 + 4;
    *(long *)(param_1 + 0x18) = lVar3;
    uVar4 = *(ulong *)(param_1 + 0x28);
    uVar5 = lVar6 + 8;
    if (uVar5 <= uVar4) goto LAB_100151654;
LAB_1001515c8:
    if (uVar5 <= uVar4) {
LAB_10015167c:
      *(undefined4 *)((long)puVar1 + 0xc) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar3);
      *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 4;
      this_00 = *(MountPrototype **)(this + 0xa8);
      goto joined_r0x000100151698;
    }
  }
  this_00 = *(MountPrototype **)(this + 0xa8);
joined_r0x000100151698:
  if (this_00 == (MountPrototype *)0x0) {
    this_00 = operator_new(0x60);
    MountPrototype::MountPrototype(this_00);
    *(MountPrototype **)(this + 0xa8) = this_00;
  }
  if (**(int **)(this + 0xb0) == *(int *)this_00) {
    return;
  }
  pCVar2 = DatabaseMgr::GetTable<MountPrototype>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
                    /* WARNING: Could not recover jumptable at 0x0001001516f8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(long *)pCVar2 + 0x18))
            (pCVar2,**(undefined4 **)(this + 0xb0),*(undefined8 *)(this + 0xa8));
  return;
}
